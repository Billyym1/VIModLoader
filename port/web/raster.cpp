#include "raster.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace web {
namespace {
constexpr float kPi = 3.14159265f;
int steps_for(float length) { return std::max(2, std::min(24, static_cast<int>(sqrtf(length) * 1.3f) + 1)); }
float apart(Pt a, Pt b) { return fabsf(a.x - b.x) + fabsf(a.y - b.y); }
}

Matrix Matrix::then(const Matrix& in) const {
    return {a * in.a + c * in.b, b * in.a + d * in.b, a * in.c + c * in.d, b * in.c + d * in.d, a * in.e + c * in.f + e, b * in.e + d * in.f + f};
}
float Matrix::size() const { return sqrtf(fabsf(a * d - b * c)); }

void Path::move(Pt p) {
    if (!pts.empty() && (ends.empty() || ends.back() != pts.size())) ends.push_back(static_cast<uint32_t>(pts.size())), closed.push_back(false);
    pts.push_back(p);
}
void Path::line(Pt p) { pts.push_back(p); }
void Path::quad(Pt c, Pt p) {
    const Pt a = pts.back();
    const int n = steps_for(apart(a, c) + apart(c, p));
    for (int i = 1; i <= n; i++) {
        const float t = static_cast<float>(i) / static_cast<float>(n), u = 1 - t;
        line({u * u * a.x + 2 * u * t * c.x + t * t * p.x, u * u * a.y + 2 * u * t * c.y + t * t * p.y});
    }
}
void Path::cubic(Pt c1, Pt c2, Pt p) {
    const Pt a = pts.back();
    const int n = steps_for(apart(a, c1) + apart(c1, c2) + apart(c2, p));
    for (int i = 1; i <= n; i++) {
        const float t = static_cast<float>(i) / static_cast<float>(n), u = 1 - t, k0 = u * u * u, k1 = 3 * u * u * t, k2 = 3 * u * t * t, k3 = t * t * t;
        line({k0 * a.x + k1 * c1.x + k2 * c2.x + k3 * p.x, k0 * a.y + k1 * c1.y + k2 * c2.y + k3 * p.y});
    }
}
void Path::close() {
    if (pts.empty() || (!ends.empty() && ends.back() == pts.size())) return;
    ends.push_back(static_cast<uint32_t>(pts.size())), closed.push_back(true);
}
void Path::ellipse(Pt c, Pt rx, Pt ry) {
    const int n = 4 * steps_for((apart(rx, {0, 0}) + apart(ry, {0, 0})) * 0.8f);
    for (int i = 0; i < n; i++) {
        const float t = 2 * kPi * static_cast<float>(i) / static_cast<float>(n), k = cosf(t), s = sinf(t);
        const Pt p = {c.x + rx.x * k + ry.x * s, c.y + rx.y * k + ry.y * s};
        if (i) line(p);
        else move(p);
    }
    close();
}
void Path::piece(const Pt* p, int n) {
    float area = 0;
    for (int i = 0; i < n; i++) area += p[i].x * p[(i + 1) % n].y - p[(i + 1) % n].x * p[i].y;
    for (int i = 0; i < n; i++) {
        const Pt q = p[area < 0 ? n - 1 - i : i];
        if (i) line(q);
        else move(q);
    }
    close();
}
void Path::bounds(Rect* r) const {
    if (pts.empty()) { *r = Rect{}; return; }
    float x0 = pts[0].x, y0 = pts[0].y, x1 = x0, y1 = y0;
    for (const Pt& p : pts) x0 = std::min(x0, p.x), y0 = std::min(y0, p.y), x1 = std::max(x1, p.x), y1 = std::max(y1, p.y);
    *r = {x0, y0, x1 - x0, y1 - y0};
}

namespace {
constexpr int kStripRows = 64;
struct Edge { float top, bottom, slope, dir, x; int y, last; };
bool room(const Path& p, int x0, int y0, int x1, int y1, Mask* out) {
    Rect b;
    p.bounds(&b);
    out->x = std::max(x0, static_cast<int>(floorf(b.x))), out->y = std::max(y0, static_cast<int>(floorf(b.y)));
    out->w = std::min(x1, static_cast<int>(ceilf(b.right())) + 1) - out->x;
    out->h = std::min(y1, static_cast<int>(ceilf(b.bottom())) + 1) - out->y;
    if (out->w > 0 && out->h > 0) return true;
    out->w = out->h = 0;
    return false;
}
inline __attribute__((always_inline)) bool make_edge(Pt a, Pt c, float ox, float oy, int h, Edge* out) {
    a.x -= ox, a.y -= oy, c.x -= ox, c.y -= oy;
    if (a.y == c.y) return false;
    const float dir = a.y < c.y ? 1.f : -1.f;
    if (dir < 0) std::swap(a, c);
    const float slope = (c.x - a.x) / (c.y - a.y);
    if (c.y <= 0 || a.y >= static_cast<float>(h)) return false;
    if (a.y < 0) a.x -= a.y * slope, a.y = 0;
    *out = {a.y, c.y, slope, dir, a.x, static_cast<int>(a.y), std::min(h, static_cast<int>(ceilf(c.y)))};
    return true;
}
inline __attribute__((always_inline)) bool edge_rows(Pt a, Pt c, float oy, int h, int* y, int* last) {
    a.y -= oy, c.y -= oy;
    if (a.y == c.y) return false;
    if (a.y > c.y) std::swap(a, c);
    if (c.y <= 0 || a.y >= static_cast<float>(h)) return false;
    *y = a.y < 0 ? 0 : static_cast<int>(a.y), *last = std::min(h, static_cast<int>(ceilf(c.y)));
    return *y < *last;
}
inline __attribute__((always_inline)) void walk(Edge& e, int first, int end, int w, float* sum) {
    const float right = static_cast<float>(w), e_top = e.top, e_bottom = e.bottom, slope = e.slope, dir = e.dir;
    float x = e.x;
    int y = e.y;
    for (const int last = std::min(e.last, end); y < last; y++) {
        const float top = std::max(static_cast<float>(y), e_top), dy = std::min(static_cast<float>(y + 1), e_bottom) - top;
        if (dy <= 0) continue;
        const float next = x + slope * dy, d = dy * dir;
        float l = std::min(x, next), r = std::max(x, next);
        x = next;
        float* row = &sum[static_cast<size_t>(y - first) * static_cast<size_t>(w + 2)];
        l = std::min(std::max(l, 0.f), right), r = std::min(std::max(r, 0.f), right);
        const float lf = floorf(l);
        const int li = static_cast<int>(lf), ri = static_cast<int>(ceilf(r));
        if (ri <= li + 1) {
            const float mid = (l + r) * 0.5f - lf;
            row[li] += d * (1 - mid), row[li + 1] += d * mid;
        } else {
            const float s = 1 / (r - l), lx = l - lf, a0 = 0.5f * s * (1 - lx) * (1 - lx), rx = r - static_cast<float>(ri) + 1, am = 0.5f * s * rx * rx;
            row[li] += d * a0;
            if (ri == li + 2) row[li + 1] += d * (1 - a0 - am);
            else {
                const float a1 = s * (1.5f - lx);
                row[li + 1] += d * (a1 - a0);
                for (int i = li + 2; i < ri - 1; i++) row[i] += d * s;
                const float a2 = a1 + static_cast<float>(ri - li - 3) * s;
                row[ri - 1] += d * (1 - a2 - am);
            }
            row[ri] += d * am;
        }
    }
    e.x = x, e.y = y;
}
void to_cover(const float* sum, int w, int rows, bool odd, uint8_t* cover) {
    for (int y = 0; y < rows; y++) {
        const float* row = &sum[static_cast<size_t>(y) * static_cast<size_t>(w + 2)];
        uint8_t* to = &cover[static_cast<size_t>(y) * static_cast<size_t>(w)];
        float acc = 0;
        const auto level = [&] {
            float v = fabsf(acc);
            if (odd && v > 1) v -= 2 * floorf(v / 2), v = v > 1 ? 2 - v : v;
            return static_cast<uint8_t>(v >= 1 ? 255 : v * 255 + 0.5f);
        };
        constexpr int kRun = 8;
        for (int x = 0; x < w;) {
            uint64_t steps[kRun / 2];
            if (x + kRun <= w && (memcpy(steps, row + x, sizeof steps), (steps[0] | steps[1] | steps[2] | steps[3]) == 0)) {
                memset(to + x, level(), kRun), x += kRun;
                continue;
            }
            for (const int end = std::min(w, x + kRun); x < end; x++) acc += row[x], to[x] = level();
        }
    }
}
}

namespace {
template <class Rows, class Done> void strips(const Path& p, const Mask& place, bool odd, Rows rows, Done done) {
    const int w = place.w, h = place.h, most = std::min(h, kStripRows), count = (h + most - 1) / most;
    const float ox = static_cast<float>(place.x), oy = static_cast<float>(place.y);
    struct Contour { uint32_t from, to, first; };
    std::vector<Contour> contours;
    uint32_t from = 0, number = 0;
    const auto contour = [&](uint32_t to) {
        if (to > from) contours.push_back({from, to, number}), number += to - from;
        from = to;
    };
    for (uint32_t e : p.ends) contour(e);
    if (from < p.pts.size()) contour(static_cast<uint32_t>(p.pts.size()));
    const Pt* const pts = p.pts.data();
    struct Run { uint32_t begin, end; };
    std::vector<std::vector<Run>> runs(static_cast<size_t>(count));
    if (count == 1) runs[0].push_back({0, number});
    else for (const Contour& c : contours)
        for (uint32_t i = c.from, n = c.first; i < c.to; i++, n++) {
            int y, rows_end;
            if (!edge_rows(pts[i], pts[i + 1 < c.to ? i + 1 : c.from], oy, h, &y, &rows_end)) continue;
            for (int k = y / most, last = (rows_end - 1) / most; k <= last; k++) {
                std::vector<Run>& r = runs[static_cast<size_t>(k)];
                if (!r.empty() && r.back().end == n) r.back().end = n + 1;
                else r.push_back({n, n + 1});
            }
        }
    struct Carry { uint32_t n; float x; int y; };
    std::vector<Carry> carry, next;
    std::vector<float> sum(static_cast<size_t>(w + 2) * static_cast<size_t>(most));
    for (int first = 0, k = 0; first < h; first += most, k++) {
        const int end = std::min(h, first + most);
        std::fill(sum.begin(), sum.end(), 0.f);
        next.clear();
        size_t at = 0, in = 0;
        for (const Run& r : runs[static_cast<size_t>(k)])
            for (uint32_t n = r.begin; n < r.end;) {
                while (contours[in].first + (contours[in].to - contours[in].from) <= n) in++;
                const Contour c = contours[in];
                for (const uint32_t stop = std::min(r.end, c.first + (c.to - c.from)); n < stop; n++) {
                    const uint32_t i = c.from + (n - c.first);
                    Edge e;
                    if (!make_edge(pts[i], pts[i + 1 < c.to ? i + 1 : c.from], ox, oy, h, &e)) continue;
                    if (e.y < first) {
                        while (carry[at].n != n) at++;
                        e.x = carry[at].x, e.y = carry[at].y;
                    }
                    walk(e, first, end, w, sum.data());
                    if (e.y < e.last) next.push_back({n, e.x, e.y});
                }
            }
        carry.swap(next);
        to_cover(sum.data(), w, end - first, odd, rows(first, end - first));
        done(first, end - first);
    }
}
}

void fill_strips(const Path& p, int x0, int y0, int x1, int y1, bool odd, void (*done)(void* user, const Mask& strip), void* user) {
    Mask strip;
    if (!room(p, x0, y0, x1, y1, &strip)) return;
    const int top = strip.y;
    strip.cover.resize(static_cast<size_t>(strip.w) * static_cast<size_t>(std::min(strip.h, kStripRows)));
    const Mask place = strip;
    strips(p, place, odd, [&](int, int) { return strip.cover.data(); }, [&](int first, int n) {
        strip.y = top + first, strip.h = n;
        done(user, strip);
    });
}

void fill(const Path& p, int x0, int y0, int x1, int y1, Mask* out, bool odd) {
    out->cover.clear();
    if (!room(p, x0, y0, x1, y1, out)) return;
    out->cover.resize(static_cast<size_t>(out->w) * static_cast<size_t>(out->h));
    uint8_t* const cover = out->cover.data();
    const int w = out->w;
    strips(p, *out, odd, [&](int first, int) { return cover + static_cast<size_t>(first) * static_cast<size_t>(w); }, [](int, int) {});
}

void stroke(const Path& p, float hx, float hy, Path* out) {
    uint32_t from = 0;
    const auto contour = [&](uint32_t to, bool closed) {
        for (uint32_t i = from; i < to; i++) {
            const Pt a = p.pts[i];
            out->ellipse(a, {hx, 0}, {0, hy});
            if (i + 1 >= to && !closed) break;
            const Pt b = p.pts[i + 1 < to ? i + 1 : from];
            const float dx = (b.x - a.x) / hx, dy = (b.y - a.y) / hy, n = sqrtf(dx * dx + dy * dy);
            if (n < 1e-4f) continue;
            const float nx = -dy / n * hx, ny = dx / n * hy;
            const Pt q[4] = {{a.x + nx, a.y + ny}, {b.x + nx, b.y + ny}, {b.x - nx, b.y - ny}, {a.x - nx, a.y - ny}};
            out->piece(q, 4);
        }
        from = to;
    };
    for (size_t i = 0; i < p.ends.size(); i++) contour(p.ends[i], p.closed[i]);
    if (from < p.pts.size()) contour(static_cast<uint32_t>(p.pts.size()), false);
}

namespace {
void arc(Path* out, const Matrix& m, Pt from, float rx, float ry, float turn, bool large, bool sweep, Pt to) {
    if (rx == 0 || ry == 0 || (from.x == to.x && from.y == to.y)) { out->line(m.at(to.x, to.y)); return; }
    rx = fabsf(rx), ry = fabsf(ry);
    const float k = cosf(turn), s = sinf(turn), dx = (from.x - to.x) / 2, dy = (from.y - to.y) / 2;
    const float x = k * dx + s * dy, y = -s * dx + k * dy;
    const float over = x * x / (rx * rx) + y * y / (ry * ry);
    if (over > 1) rx *= sqrtf(over), ry *= sqrtf(over);
    const float under = rx * rx * y * y + ry * ry * x * x;
    float f = under > 0 ? sqrtf(std::max(0.f, (rx * rx * ry * ry - under) / under)) : 0;
    if (large == sweep) f = -f;
    const float cx = f * rx * y / ry, cy = -f * ry * x / rx;
    const float mx = k * cx - s * cy + (from.x + to.x) / 2, my = s * cx + k * cy + (from.y + to.y) / 2;
    const float a0 = atan2f((y - cy) / ry, (x - cx) / rx);
    float da = atan2f((-y - cy) / ry, (-x - cx) / rx) - a0;
    if (sweep && da < 0) da += 2 * kPi;
    if (!sweep && da > 0) da -= 2 * kPi;
    const int n = std::max(2, static_cast<int>(fabsf(da) / (2 * kPi) * 4 * static_cast<float>(steps_for((rx + ry) * m.size())))) ;
    for (int i = 1; i <= n; i++) {
        const float t = a0 + da * static_cast<float>(i) / static_cast<float>(n), ex = rx * cosf(t), ey = ry * sinf(t);
        const Pt q = i == n ? to : Pt{mx + k * ex - s * ey, my + s * ex + k * ey};
        out->line(m.at(q.x, q.y));
    }
}
}

void svg_path(const std::string& d, const Matrix& m, Path* out) {
    const char* p = d.c_str();
    char op = 0;
    Pt at{0, 0}, start{0, 0}, control{0, 0};
    char last = 0;
    const auto skip = [&] { while (is_space(*p) || *p == ',') p++; };
    const auto num = [&] { skip(); float v = 0; if (!number(&p, &v) && *p) p++; return v; };
    const auto flag = [&] { skip(); return *p ? *p++ == '1' : false; };
    while (true) {
        skip();
        if (!*p) break;
        if ((*p | 32) >= 'a' && (*p | 32) <= 'z') op = *p++;
        else if (!op) break;
        else if (op == 'M') op = 'L';
        else if (op == 'm') op = 'l';
        const bool rel = op >= 'a';
        const Pt o = rel ? at : Pt{0, 0};
        const auto point = [&] { const float x = num(); const float y = num(); return Pt{o.x + x, o.y + y}; };
        const auto go = [&](Pt q) { return m.at(q.x, q.y); };
        const char kind = static_cast<char>(op | 32);
        Pt c1, c2;
        switch (kind) {
            case 'm': at = start = point(); out->move(go(at)); break;
            case 'l': at = point(); out->line(go(at)); break;
            case 'h': at.x = o.x + num(); out->line(go(at)); break;
            case 'v': at.y = (rel ? at.y : 0) + num(); out->line(go(at)); break;
            case 'c': case 's':
                c1 = kind == 'c' ? point() : last == 'c' || last == 's' ? Pt{2 * at.x - control.x, 2 * at.y - control.y} : at;
                c2 = point(), at = point();
                out->cubic(go(c1), go(c2), go(at));
                control = c2;
                break;
            case 'q': case 't':
                c1 = kind == 'q' ? point() : last == 'q' || last == 't' ? Pt{2 * at.x - control.x, 2 * at.y - control.y} : at;
                at = point();
                out->quad(go(c1), go(at));
                control = c1;
                break;
            case 'a': {
                const float rx = num(), ry = num(), turn = num() * kPi / 180;
                const bool large = flag(), sweep = flag();
                const Pt to = point();
                arc(out, m, at, rx, ry, turn, large, sweep, to);
                at = to;
                break;
            }
            case 'z': out->close(); at = start; skip(); if (*p && !((*p | 32) >= 'a' && (*p | 32) <= 'z')) return; if (*p && (*p | 32) != 'm') out->move(go(at)); break;
            default: return;
        }
        last = kind;
    }
}

}
