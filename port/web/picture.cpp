#include "picture.h"

#include <stdint.h>
#include <string.h>

#include <algorithm>
#include <unordered_map>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#define STB_IMAGE_STATIC
namespace {
class Opening {
public:
    explicit Opening(void (*rest)(), size_t most = SIZE_MAX) {
        const uintptr_t me = reinterpret_cast<uintptr_t>(this);
        for (Seat& s : g_seats) {
            uintptr_t at = __atomic_load_n(&s.at, __ATOMIC_RELAXED);
            if (at <= me && me - at < kBelow) __atomic_compare_exchange_n(&s.at, &at, uintptr_t{0}, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED);
        }
        for (Seat& s : g_seats) {
            uintptr_t none = 0;
            if (!__atomic_compare_exchange_n(&s.at, &none, me, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) continue;
            s.rest = rest, s.most = most, seat_ = &s;
            return;
        }
    }
    ~Opening() { if (seat_) __atomic_store_n(&seat_->at, uintptr_t{0}, __ATOMIC_RELEASE); }
    Opening(const Opening&) = delete;
    Opening& operator=(const Opening&) = delete;
    explicit operator bool() const { return seat_ != nullptr; }

    static size_t most() { const Seat* const s = mine(); return s ? s->most : 0; }
    static void pause() {
        const Seat* const s = mine();
        if (s && s->rest) s->rest();
    }

private:
    struct Seat { uintptr_t at; void (*rest)(); size_t most; };
    static const Seat* mine() {
        const uintptr_t here = reinterpret_cast<uintptr_t>(__builtin_frame_address(0));
        const Seat* best = nullptr;
        uintptr_t nearest = UINTPTR_MAX;
        for (const Seat& s : g_seats) {
            const uintptr_t at = __atomic_load_n(&s.at, __ATOMIC_ACQUIRE);
            if (at >= here && at < nearest) best = &s, nearest = at;
        }
        return best;
    }
    static constexpr int kSeats = 32;
    static constexpr uintptr_t kBelow = 16 << 10;
    static Seat g_seats[kSeats];
    Seat* seat_ = nullptr;
};
Opening::Seat Opening::g_seats[Opening::kSeats];

struct Pause {
    template <class T> using Unused = Pause (*)(T*);
    template <class T> operator Unused<T>() const { return nullptr; }
    template <class Z> explicit Pause(const Z* z) {
        constexpr ptrdiff_t kEach = 512, kStep = 4;
        if (((z->zbuffer_end - z->zbuffer) & (kEach - 1)) < kStep) Opening::pause();
    }
    explicit Pause(const unsigned char*) { Opening::pause(); }
};
inline void pause_copy(const void* to, size_t n) {
    constexpr size_t kRow = 1024;
    constexpr uintptr_t kEach = 1 << 16, kNear = 64;
    if (n >= kRow || (reinterpret_cast<uintptr_t>(to) & (kEach - 1)) < kNear) Opening::pause();
}
}

static void* grow(void* p, size_t had, size_t want) {
    if (want > Opening::most()) return nullptr;
    void* const n = malloc(want);
    if (!n) return nullptr;
    constexpr size_t kPiece = 1 << 20;
    for (size_t at = 0, all = had < want ? had : want; p && at < all; at += kPiece) {
        memcpy(static_cast<char*>(n) + at, static_cast<char*>(p) + at, all - at < kPiece ? all - at : kPiece);
        Opening::pause();
    }
    free(p);
    return n;
}
#define STBI_MALLOC(n) (Opening::pause(), malloc(n))
#define STBI_FREE(p) free(p)
#define STBI_REALLOC(p, n) grow(p, 0, n)
#define STBI_REALLOC_SIZED(p, had, n) grow(p, had, n)
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_NO_THREAD_LOCALS
#define STBI_ASSERT(x) ((void)0)
#define STBI_MAX_DIMENSIONS 4096
#pragma push_macro("memcpy")
#undef memcpy
#define memcpy(to, from, n) (pause_copy(to, n), memcpy(to, from, n))
#define stbi__fill_bits(z) stbi__fill_bits(z, Pause(z))
#define stbi__create_png_alpha_expand8(to, from, x, n) stbi__create_png_alpha_expand8(to, from, x, n, Pause(to))
#include "../../ref/stb/stb_image.h"
#undef stbi__create_png_alpha_expand8
#undef stbi__fill_bits
#pragma pop_macro("memcpy")
#pragma clang diagnostic pop

namespace web {
namespace {

constexpr size_t kMostBytes = 10u << 20;

struct Store {
    std::unordered_map<std::string, Ref<Picture>> all;
    std::vector<Picture*> queue;
    uint32_t clock = 0;
};
Store& store() { static Store* s = new Store; return *s; }

void enqueue(Picture* p) {
    std::vector<Picture*>& q = store().queue;
    if (std::find(q.begin(), q.end(), p) == q.end()) q.push_back(p);
}

struct Feed { const std::string* s; size_t at; void (*rest)(); };
int feed_read(void* u, char* to, int n) {
    Feed& f = *static_cast<Feed*>(u);
    const size_t k = std::min(static_cast<size_t>(n), f.s->size() - f.at);
    memcpy(to, f.s->data() + f.at, k);
    f.at += k;
    if (f.rest) f.rest();
    return static_cast<int>(k);
}
void feed_skip(void* u, int n) {
    Feed& f = *static_cast<Feed*>(u);
    const size_t to = f.at + static_cast<size_t>(n);
    f.at = n < 0 ? f.at - std::min(f.at, static_cast<size_t>(-n)) : std::min(to, f.s->size());
}
int feed_eof(void* u) { const Feed& f = *static_cast<Feed*>(u); return f.at >= f.s->size(); }
constexpr stbi_io_callbacks kFeed = {feed_read, feed_skip, feed_eof};

struct Cost { size_t room, grown; };
constexpr size_t kSmall = 256 << 10;

size_t byte_at(const std::string& f, size_t i) { return i < f.size() ? static_cast<uint8_t>(f[i]) : 0; }

Cost png_cost(const std::string& f, size_t w, size_t h) {
    constexpr size_t kName = 12, kDepth = 24, kColour = 25, kInterlace = 28;
    const bool known = f.compare(kName, 4, "IHDR") == 0;
    const size_t depth = known ? byte_at(f, kDepth) : 16, colour = known ? byte_at(f, kColour) : 6;
    const bool interlaced = !known || byte_at(f, kInterlace), palette = colour == 3;
    const size_t parts = colour == 6 ? 4 : colour == 2 ? 3 : colour == 4 ? 2 : 1, px = w * h, wide = depth == 16 ? 2 : 1;
    const size_t raw = (w * depth + 7) / 8 * h * parts + h;
    const size_t whole = interlaced ? 2 * raw : raw;
    const size_t out = px * (parts < 3 ? parts + 1 : 4) * wide;
    const size_t packed = 2 * f.size() + 4096;
    const size_t steps[] = {
        packed + f.size(),
        packed + (interlaced ? raw + whole : raw),
        whole + out + (interlaced ? out / 2 + out / 8 : 0),
        palette ? whole + out + px * 4 : out + (wide == 2 || parts < 3 ? px * 4 * wide : 0),
    };
    return {*std::max_element(steps, steps + 4) + kSmall, std::max(packed, 2 * raw)};
}

Cost jpeg_cost(const std::string& f, size_t w, size_t h) {
    constexpr size_t kMostBlock = 32;
    size_t parts = 4;
    bool progressive = true;
    for (size_t at = 2; at + 9 < f.size() && byte_at(f, at) == 0xFF;) {
        const size_t mark = byte_at(f, at + 1);
        if (mark == 0xFF) { at++; continue; }
        if (mark >= 0xC0 && mark <= 0xC2) { parts = byte_at(f, at + 9), progressive = mark == 0xC2; break; }
        at += 2 + (byte_at(f, at + 2) << 8 | byte_at(f, at + 3));
    }
    const size_t plane = (w + kMostBlock) * (h + kMostBlock);
    return {std::min(parts, size_t{4}) * plane * (progressive ? 3 : 1) + w * h * 4 + kSmall, SIZE_MAX};
}

Cost cost_of(const std::string& f) {
    int w = 0, h = 0;
    if (!picture_size(f, &w, &h)) return {0, 0};
    const auto of = byte_at(f, 0) == 0x89 ? png_cost : jpeg_cost;
    return of(f, static_cast<size_t>(w), static_cast<size_t>(h));
}

struct Taps { std::vector<int> from; std::vector<uint16_t> weight; int n; };
Taps taps(int in, int out) {
    const float step = static_cast<float>(in) / static_cast<float>(out), reach = std::max(1.f, step);
    Taps t{{}, {}, static_cast<int>(reach * 2) + 2};
    for (int i = 0; i < out; i++) {
        const float mid = (static_cast<float>(i) + 0.5f) * step;
        const int first = static_cast<int>(mid - reach + 0.5f);
        std::vector<float> w(static_cast<size_t>(t.n));
        float sum = 0;
        for (int k = 0; k < t.n; k++) {
            const float d = static_cast<float>(first + k) + 0.5f - mid, v = 1 - (d < 0 ? -d : d) / reach;
            sum += w[static_cast<size_t>(k)] = v > 0 ? v : 0;
        }
        int left = 256, biggest = 0;
        const size_t base = t.weight.size();
        for (int k = 0; k < t.n; k++) {
            const int v = static_cast<int>(w[static_cast<size_t>(k)] / sum * 256);
            t.weight.push_back(static_cast<uint16_t>(v)), left -= v;
            if (w[static_cast<size_t>(k)] > w[static_cast<size_t>(biggest)]) biggest = k;
        }
        t.weight[base + static_cast<size_t>(biggest)] = static_cast<uint16_t>(t.weight[base + static_cast<size_t>(biggest)] + left);
        t.from.push_back(first);
    }
    return t;
}

void resize(const uint8_t* in, int iw, int ih, Copy* out) {
    out->px.resize(static_cast<size_t>(out->w) * static_cast<size_t>(out->h));
    const Taps tx = taps(iw, out->w), ty = taps(ih, out->h);
    const size_t row = static_cast<size_t>(out->w) * 4;
    std::vector<uint8_t> wide(row * static_cast<size_t>(ih));
    for (int y = 0; y < ih; y++) {
        if ((y & 7) == 0) breathe();
        const uint8_t* s = in + static_cast<size_t>(y) * static_cast<size_t>(iw) * 4;
        uint8_t* d = &wide[static_cast<size_t>(y) * row];
        for (int x = 0; x < out->w; x++, d += 4) {
            const uint16_t* w = &tx.weight[static_cast<size_t>(x * tx.n)];
            uint32_t c[4] = {128, 128, 128, 128};
            for (int k = 0; k < tx.n; k++) {
                if (!w[k]) continue;
                const uint8_t* p = s + std::min(iw - 1, std::max(0, tx.from[static_cast<size_t>(x)] + k)) * 4;
                for (int i = 0; i < 4; i++) c[i] += p[i] * w[k];
            }
            for (int i = 0; i < 4; i++) d[i] = static_cast<uint8_t>(c[i] >> 8);
        }
    }
    std::vector<uint32_t> sum(row);
    for (int y = 0; y < out->h; y++) {
        if ((y & 7) == 0) breathe();
        std::fill(sum.begin(), sum.end(), 128u);
        const uint16_t* w = &ty.weight[static_cast<size_t>(y * ty.n)];
        for (int k = 0; k < ty.n; k++) {
            if (!w[k]) continue;
            const uint8_t* s = &wide[static_cast<size_t>(std::min(ih - 1, std::max(0, ty.from[static_cast<size_t>(y)] + k))) * row];
            const uint32_t v = w[k];
            for (size_t i = 0; i < row; i++) sum[i] += s[i] * v;
        }
        uint8_t* d = reinterpret_cast<uint8_t*>(&out->px[static_cast<size_t>(y) * static_cast<size_t>(out->w)]);
        for (size_t i = 0; i < row; i++) d[i] = static_cast<uint8_t>(sum[i] >> 8);
    }
}

void trim() {
    for (;;) {
        size_t bytes = 0;
        Picture* owner = nullptr;
        size_t which = 0;
        uint32_t oldest = store().clock;
        for (auto& e : store().all)
            for (size_t i = 0; i < e.second->copies.size(); i++) {
                const Copy& c = e.second->copies[i];
                bytes += c.px.size() * 4;
                if (c.used < oldest) oldest = c.used, owner = e.second.get(), which = i;
            }
        if (bytes <= kMostBytes || !owner) return;
        owner->copies.erase(owner->copies.begin() + static_cast<ptrdiff_t>(which));
    }
}

void fail(Picture* p) { p->state = Picture::Failed, p->want_w = 0, p->file.clear(); }

void make_copy(Picture* p) {
    Feed f{&p->file, 0, host.breathe};
    int w = 0, h = 0, n = 0;
    const Opening opening(host.breathe, cost_of(p->file).grown);
    uint8_t* px = opening ? stbi_load_from_callbacks(&kFeed, &f, &w, &h, &n, 4) : nullptr;
    if (!px) { logf("imagen: no se entiende %s (%s)", p->path.c_str(), stbi_failure_reason()); fail(p); return; }
    if (n == 2 || n == 4)
        for (size_t i = 0, e = static_cast<size_t>(w) * static_cast<size_t>(h); i < e; i++)
            for (int k = 0; k < 3; k++) px[i * 4 + static_cast<size_t>(k)] = static_cast<uint8_t>(px[i * 4 + static_cast<size_t>(k)] * px[i * 4 + 3] / 255);
    Copy c{p->want_w, p->want_h, {}, ++store().clock};
    resize(px, w, h, &c);
    stbi_image_free(px);
    p->want_w = p->want_h = 0;
    p->file = std::string();
    p->copies.push_back(std::move(c));
    trim();
}

}

Ref<Picture> picture(const std::string& path) {
    Ref<Picture>& p = store().all[path];
    if (!p) p = Ref<Picture>(new Picture), p->path = path;
    return p;
}
void picture_want(Picture* p) {
    if (p->state != Picture::Idle) return;
    p->state = Picture::Wanted;
    enqueue(p);
}
const Copy* picture_at(Picture* p, int w, int h) {
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return nullptr;
    for (Copy& c : p->copies) if (c.w == w && c.h == h) return c.used = ++store().clock, &c;
    if (p->state == Picture::Failed) return nullptr;
    p->want_w = w, p->want_h = h;
    picture_want(p);
    enqueue(p);
    return nullptr;
}

Picture* pictures_step(bool* changed) {
    std::vector<Picture*>& q = store().queue;
    *changed = false;
    for (size_t i = 0; i < q.size(); i++) {
        Picture* const p = q[i];
        if (p->state != Picture::Failed && p->file.empty()) {
            const Got got = host.load(p->path.c_str(), &p->file);
            if (got == Got::Waiting) continue;
            if (got == Got::Missing || p->file.empty()) fail(p);
        }
        q.erase(q.begin() + static_cast<ptrdiff_t>(i));
        *changed = true;
        if (p->state == Picture::Failed) return p;
        if (p->state == Picture::Wanted) {
            Feed f{&p->file, 0, host.breathe};
            int n = 0;
            const Opening opening(host.breathe);
            if (!opening || !stbi_info_from_callbacks(&kFeed, &f, &p->w, &p->h, &n)) { fail(p); return p; }
            p->state = Picture::Ready;
        }
        if (p->want_w) make_copy(p);
        return p;
    }
    return nullptr;
}
bool pictures_busy() { return !store().queue.empty(); }
void pictures_drop() { store().queue.clear(), store().all.clear(); }

bool picture_size(const std::string& file, int* w, int* h) {
    Feed f{&file, 0, nullptr};
    int n = 0;
    const Opening opening(nullptr);
    return opening && stbi_info_from_callbacks(&kFeed, &f, w, h, &n);
}
size_t picture_room(const std::string& file) { return cost_of(file).room; }
uint32_t* picture_decode(const std::string& file, int* w, int* h, void (*rest)()) {
    Feed f{&file, 0, rest};
    int n = 0;
    const Opening opening(rest, cost_of(file).grown);
    return opening ? reinterpret_cast<uint32_t*>(stbi_load_from_callbacks(&kFeed, &f, w, h, &n, 4)) : nullptr;
}

bool inflate(const void* from, size_t n, void* to, size_t size) {
    const Opening opening(nullptr);
    return opening && stbi_zlib_decode_buffer(static_cast<char*>(to), static_cast<int>(size), static_cast<const char*>(from), static_cast<int>(n)) == static_cast<int>(size);
}

void picture_shrink(const uint32_t* px, int w, int h, uint32_t* out, int side) {
    for (int y = 0; y < side; y++)
        for (int x = 0; x < side; x++) {
            const int x0 = x * w / side, x1 = std::max(x0 + 1, (x + 1) * w / side), y0 = y * h / side, y1 = std::max(y0 + 1, (y + 1) * h / side);
            uint32_t sum[4] = {};
            for (int v = y0; v < y1; v++)
                for (int u = x0; u < x1; u++) {
                    const uint32_t p = px[v * w + u], a = p >> 24;
                    for (int c = 0; c < 3; c++) sum[c] += (p >> (8 * c) & 255) * a;
                    sum[3] += a;
                }
            const uint32_t n = static_cast<uint32_t>((x1 - x0) * (y1 - y0)), full = n * 255;
            const auto part = [&](int c) { return (sum[c] + full / 2) / full; };
            out[y * side + x] = (sum[3] + n / 2) / n << 24 | part(0) << 16 | part(1) << 8 | part(2);
        }
}

}
