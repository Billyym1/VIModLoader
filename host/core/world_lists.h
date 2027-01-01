// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
#pragma once
#include <stdint.h>

#include "world.h"

namespace vp {

enum class Kind { Ped, Car, Object };
constexpr int kKinds = 3;
struct ListGame {
    uint64_t pools[kKinds];
    uint64_t name_of;
    uint64_t air_names;
    uint64_t air;
    uint64_t air_push;
    uint64_t label_text;
    uint64_t air_cycle, air_state;
};
void lists_install(const ListGame& game);

bool list_size(Kind kind, int* used, int* room);
int list_all(Kind kind, WorldRef* out, int room);

constexpr uint32_t kNoPoolNumber = 0x1FFFF;
bool list_name_of(uint64_t object, WorldRef* out);
uint32_t list_pool_number(Kind kind, uint64_t object);

const char* game_label(uint32_t label);

struct AirRow { int32_t place; float value, second; };
struct AirChange {
    int32_t kind, count;
    const AirRow* rows;
    uint8_t none[0x20];
    uint16_t parts, more_none[3];
    uint32_t name;
    uint8_t last_none[0xC];
    uint32_t flags, more;
    int32_t priority, curve;
    float strength, last;
};
static_assert(sizeof(AirChange) == 0x60 && __builtin_offsetof(AirChange, parts) == 0x30 && __builtin_offsetof(AirChange, name) == 0x38 &&
              __builtin_offsetof(AirChange, flags) == 0x48 && __builtin_offsetof(AirChange, strength) == 0x58, "un cambio");
struct AirVar { int32_t place; uint32_t blend; float normal, now; };
bool air_var(uint32_t name, AirVar* out);
bool air_var_at(int place, AirVar* out);
AirRow air_row(const AirVar& var, float value);
AirChange air_change(const AirRow* rows, int count, int32_t priority);
void air_put(const AirChange* change, float strength, int32_t priority);
constexpr int32_t kAirLast = 13100;
int air_changes(const AirChange* const** out);
struct AirLine { const AirChange* change; float strength; int32_t priority; uint8_t none[8]; };
int air_line(bool main, const AirLine** out);
struct AirState {
    int32_t script;
    float script_strength;
    int32_t next;
    float next_strength, next_rate;
    uint8_t leaves;
    float inside, scale;
    uint32_t from[4], to[4];
    int others;
};
bool air_state(AirState* out);

constexpr int kAirMost = 256;
bool air_known(uint32_t name);
bool air_get(uint32_t name, float* value);
bool air_set(uint32_t name, float value);
void air_clear(uint32_t name);
void air_frame();

}
