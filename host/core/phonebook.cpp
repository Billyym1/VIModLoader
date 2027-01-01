// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
// Based on ViceHook (MIT). See THIRD-PARTY.md.
#include "phonebook.h"

#include <string.h>

#include "game_clock.h"
#include "phonebook_ids.h"
#include "scripts.h"

namespace vp {
namespace {

enum { kThreads, kStates, kContacts, kSims, kOrder, kLeads, kSimLists, kArrays };
constexpr int kAlike = kOrder;
constexpr struct { ScriptType type; uint32_t size; const char* missing; } kArrayOf[kArrays] = {
    {kTypeThreads, 24, "the message threads aren't in the scripts' memory"},
    {kTypeStates, 8, "the messages' read state isn't in the scripts' memory"},
    {kTypeContacts, 44, "the contacts aren't in the scripts' memory"},
    {kTypeSims, 28, "the SIMs aren't in the scripts' memory"},
    {kTypeOrder, 4, "the order of the threads isn't in the scripts' memory"},
    {kTypeLeads, 16, "the SIMs' owners aren't in the scripts' memory"},
    {kTypeSimLists, 24, "the SIMs' threads aren't in the scripts' memory"},
};
enum { kMessageList, kThreadList, kObjects };
constexpr ScriptType kObjectOf[kObjects] = {kTypeMessageList, kTypeThreadList};

struct Slot { int32_t hash, next; uint32_t key, value; };
struct ListSlot { int32_t hash, next; uint32_t key, pad; uint64_t list; };
struct List { uint64_t type, items; uint32_t count, version; };
struct State { uint32_t message, flags; };
struct Contact { uint32_t contact, sims[8], count, flag; };
struct Sim { uint32_t sim, unknown[5], newest; };
static_assert(sizeof(Slot) == 16 && sizeof(ListSlot) == 24 && sizeof(Contact) == 44 && sizeof(Sim) == 28, "formas de los guiones del juego");

constexpr uint32_t kStaleMs = 30000, kAgainMs = 10000;
constexpr uint64_t kNursery = 2u << 20;
constexpr uint32_t kMostMessages = 4096;
constexpr int kTries = 3, kMostAlike = 64;

struct Found {
    uint64_t element[kArrays], object[kObjects], phone_list;
    uint64_t at[kArrays];
    uint32_t used[kArrays];
};
Found g_found;
bool g_looked;
uint32_t g_looked_at;
const char *g_why = "", *g_lacks = "";

template <class T> T at(uint64_t p) { T v; memcpy(&v, reinterpret_cast<const void*>(p), sizeof v); return v; }
template <class T> T item(const ScriptArray& a, uint32_t i) { T v; memcpy(&v, a.items + size_t{i} * sizeof v, sizeof v); return v; }
const char* no(const char* why) { return g_why = why; }

bool list_at(const ScriptHeap& heap, uint64_t p, uint64_t type, uint64_t element, ScriptArray* out) {
    if (!scripts_object(heap, p, type, sizeof(List) - 8)) return false;
    const List l = at<List>(p);
    if (!l.items && !l.count) return *out = {nullptr, 0}, true;
    if (!scripts_array(heap, l.items, element, 4, out) || l.count > out->length || l.count > kMostMessages) return false;
    return out->length = l.count, true;
}

uint32_t used(const ScriptHeap& heap, const Found& f, int kind, const ScriptArray& a) {
    uint32_t n = 0;
    ScriptArray unused;
    for (uint32_t i = 0; i < a.length; i++) switch (kind) {
        case kThreads: {
            const ListSlot s = item<ListSlot>(a, i);
            n += s.hash >= 0 && s.list && list_at(heap, s.list, f.object[kMessageList], 0, &unused);
            break;
        }
        case kStates: n += item<State>(a, i).message != 0; break;
        case kContacts: n += item<Contact>(a, i).contact != 0; break;
        default: n += item<Sim>(a, i).sim != 0;
    }
    return n;
}
uint32_t speaks_of(const ScriptHeap& heap, const Found& f, int kind, const ScriptArray& a) {
    const int by = kind == kOrder ? kThreads : kSims;
    ScriptArray known, unused;
    if (!f.at[by] || !scripts_array(heap, f.at[by], f.element[by], kArrayOf[by].size, &known)) return 0;
    const auto is_known = [&](uint32_t key) {
        for (uint32_t i = 0; key && i < known.length; i++)
            if (by == kSims ? item<Sim>(known, i).sim == key : item<ListSlot>(known, i).hash >= 0 && item<ListSlot>(known, i).key == key) return true;
        return false;
    };
    uint32_t n = 0;
    for (uint32_t i = 0; i < a.length; i++) {
        if (kind == kOrder) {
            const uint32_t thread = item<uint32_t>(a, i);
            if (thread && !is_known(thread)) return 0;
            n += thread != 0;
        } else if (kind == kLeads) {
            const Slot s = item<Slot>(a, i);
            n += s.hash >= 0 && is_known(s.value);
        } else {
            const ListSlot s = item<ListSlot>(a, i);
            n += s.hash >= 0 && is_known(s.key) && list_at(heap, s.list, f.object[kThreadList], f.phone_list, &unused);
        }
    }
    return n;
}

struct Finds { uint64_t alike[kArrays - kAlike][kMostAlike]; int alike_count[kArrays - kAlike]; };
void walk(const ScriptHeap& heap, uint64_t from, uint64_t to, Found* f, Finds* finds) {
    const uint64_t array_type = scripts_array_type();
    for (uint64_t p = from; p < to; p += 8) {
        const uint64_t type = at<uint64_t>(p) & kScriptHeader;
        if (type != array_type || to - p <= kArrayItems) continue;
        const uint64_t element = at<uint64_t>(p + kArrayElement);
        for (int k = 0; k < kArrays; k++) {
            ScriptArray a;
            if (!element || element != f->element[k] || !scripts_array(heap, p, f->element[k], kArrayOf[k].size, &a)) continue;
            if (k >= kAlike) {
                if (int& count = finds->alike_count[k - kAlike]; count < kMostAlike) finds->alike[k - kAlike][count++] = p;
                continue;
            }
            const uint32_t n = used(heap, *f, k, a);
            if (n > f->used[k]) f->used[k] = n, f->at[k] = p;
        }
    }
}
void look(const ScriptHeap& heap) {
    Found f = {};
    static Finds finds;
    finds = {};
    for (int k = 0; k < kArrays; k++) f.element[k] = scripts_type(kArrayOf[k].type);
    for (int k = 0; k < kObjects; k++) f.object[k] = scripts_type(kObjectOf[k]);
    f.phone_list = scripts_type(kTypePhoneList);
    g_looked = f.element[kThreads] && f.object[kMessageList], g_looked_at = clock_ms();
    if (!g_looked) return void(g_found = {});
    const uint64_t lived = heap.end - heap.begin > kNursery ? heap.begin + kNursery : heap.end;
    walk(heap, lived, heap.end, &f, &finds);
    for (int k = 0; k < kArrays; k++)
        if (f.at[k]) f.used[k] = ~0u;
    walk(heap, heap.begin, lived, &f, &finds);
    for (int k = kAlike; k < kArrays; k++)
        for (int i = 0; i < finds.alike_count[k - kAlike]; i++) {
            ScriptArray a;
            const uint64_t p = finds.alike[k - kAlike][i];
            const uint32_t n = scripts_array(heap, p, f.element[k], kArrayOf[k].size, &a) ? speaks_of(heap, f, k, a) : 0;
            if (n > f.used[k]) f.used[k] = n, f.at[k] = p;
        }
    g_found = f;
}

bool there(const ScriptHeap& heap, int kind, ScriptArray* out) { return g_found.at[kind] && scripts_array(heap, g_found.at[kind], g_found.element[kind], kArrayOf[kind].size, out); }
template <class F> int read(F question, const char* missing) {
    ScriptHeap heap;
    for (int i = 0; i < kTries; i++) {
        if (!scripts_heap(&heap)) return no("the scripts' memory isn't there, or is being tidied up"), -1;
        const uint32_t age = clock_ms() - g_looked_at;
        int n = -1;
        g_lacks = "";
        bool found = g_looked && age < kStaleMs && question(heap, &n);
        if (!found && (!g_looked || age >= kAgainMs)) look(heap), found = question(heap, &n);
        if (scripts_still(heap)) return no(found ? g_lacks : g_looked ? missing : "the story's scripts aren't running"), found ? n : -1;
        g_looked = false;
    }
    return no("the game keeps tidying up the scripts' memory"), -1;
}

uint32_t place_in(const ScriptArray& order, uint32_t thread) {
    for (uint32_t i = 0; i < order.length; i++)
        if (item<uint32_t>(order, i) == thread) return i;
    return ~0u;
}
template <class F> int each_thread(const ScriptHeap& heap, const ScriptArray& threads, F f) {
    int n = 0;
    for (uint32_t i = 0; i < threads.length; i++) {
        const ListSlot s = item<ListSlot>(threads, i);
        ScriptArray keys;
        if (s.hash >= 0 && s.list && list_at(heap, s.list, g_found.object[kMessageList], 0, &keys)) f(n++, s.key, keys);
    }
    return n;
}

constexpr uint32_t kReadBits = 0xFF000, kUnread = 0x1000;
constexpr int kMostThreads = 256;
struct Row { uint32_t thread, place; ScriptArray keys; int32_t unread; };
Row g_rows[kMostThreads];

}

const char* phonebook_why() { return g_why; }

int phonebook_threads(PhoneThread* out, int cap) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray threads, states, order;
        if (!there(heap, kThreads, &threads)) return false;
        const bool known = cap && there(heap, kStates, &states), sorted = cap && there(heap, kOrder, &order);
        *n = each_thread(heap, threads, [&](int i, uint32_t thread, const ScriptArray& keys) {
            if (i < kMostThreads) g_rows[i] = {thread, sorted ? place_in(order, thread) : 0, keys, known ? 0 : -1};
        });
        if (!cap || !*n) return true;
        g_lacks = !known ? kArrayOf[kStates].missing : !sorted ? kArrayOf[kOrder].missing : "";
        const int rows = *n < kMostThreads ? *n : kMostThreads;
        for (uint32_t i = 0; known && i < states.length; i++) {
            const State s = item<State>(states, i);
            if (!s.message || (s.flags & kReadBits) != kUnread) continue;
            for (int r = 0; r < rows; r++)
                if (place_in(g_rows[r].keys, s.message) != ~0u) { g_rows[r].unread++; break; }
        }
        for (int i = 1; i < rows; i++) {
            const Row row = g_rows[i];
            int to = i;
            for (; to > 0 && g_rows[to - 1].place > row.place; to--) g_rows[to] = g_rows[to - 1];
            g_rows[to] = row;
        }
        for (int i = 0; i < rows && i < cap; i++) {
            const Row& r = g_rows[i];
            out[i] = {r.thread, static_cast<int32_t>(r.keys.length), r.keys.length ? item<uint32_t>(r.keys, r.keys.length - 1) : 0, r.unread};
        }
        return true;
    }, kArrayOf[kThreads].missing);
}

int phonebook_messages(uint32_t thread, uint32_t* out, int cap) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray threads;
        if (!there(heap, kThreads, &threads)) return false;
        each_thread(heap, threads, [&](int, uint32_t key, const ScriptArray& keys) {
            if (key != thread) return;
            *n = static_cast<int>(keys.length);
            for (int i = 0; i < *n && i < cap; i++) out[i] = item<uint32_t>(keys, static_cast<uint32_t>(i));
        });
        return true;
    }, kArrayOf[kThreads].missing);
}

int phonebook_message_state(uint32_t message) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray states;
        if (!there(heap, kStates, &states)) return false;
        for (uint32_t i = 0; message && i < states.length; i++)
            if (const State s = item<State>(states, i); s.message == message) return *n = static_cast<int>(s.flags & ~0u >> 1), true;
        return true;
    }, kArrayOf[kStates].missing);
}

int phonebook_contacts(PhoneContact* out, int cap) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray contacts;
        if (!there(heap, kContacts, &contacts)) return false;
        *n = 0;
        for (uint32_t i = 0; i < contacts.length; i++) {
            const Contact c = item<Contact>(contacts, i);
            if (!c.contact || c.count > 8) continue;
            if (*n < cap) {
                out[*n] = {c.contact, static_cast<int32_t>(c.count), {}};
                for (uint32_t s = 0; s < c.count && s < 4; s++) out[*n].sims[s] = c.sims[s];
            }
            ++*n;
        }
        return true;
    }, kArrayOf[kContacts].missing);
}

int phonebook_sims(PhoneSim* out, int cap) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray sims, leads;
        if (!there(heap, kSims, &sims)) return false;
        const bool owners = there(heap, kLeads, &leads);
        g_lacks = owners ? "" : kArrayOf[kLeads].missing;
        *n = 0;
        for (uint32_t i = 0; i < sims.length; i++) {
            const Sim s = item<Sim>(sims, i);
            uint32_t lead = 0;
            for (uint32_t k = 0; owners && s.sim && k < leads.length; k++)
                if (const Slot l = item<Slot>(leads, k); l.hash >= 0 && l.value == s.sim) lead = l.key;
            if (s.sim && *n < cap) out[*n] = {s.sim, lead, s.newest};
            *n += s.sim != 0;
        }
        return true;
    }, kArrayOf[kSims].missing);
}

int phonebook_sim_threads(uint32_t sim, uint32_t* out, int cap) {
    return read([&](const ScriptHeap& heap, int* n) {
        ScriptArray lists, threads;
        if (!there(heap, kSimLists, &lists)) return false;
        for (uint32_t i = 0; sim && i < lists.length; i++) {
            const ListSlot s = item<ListSlot>(lists, i);
            if (s.hash < 0 || s.key != sim || !list_at(heap, s.list, g_found.object[kThreadList], g_found.phone_list, &threads)) continue;
            *n = static_cast<int>(threads.length);
            for (int k = 0; k < *n && k < cap; k++) out[k] = item<uint32_t>(threads, static_cast<uint32_t>(k));
            break;
        }
        return true;
    }, kArrayOf[kSimLists].missing);
}

}
