// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
#pragma once
#include <stdint.h>

namespace vp {

struct TuningGame {
    uint64_t relationship;
    uint64_t weapon_of;
    uint8_t sheet, spread, bloom, recovery, shot;
    uint64_t story_flag;
    uint64_t weapons, weapons_from;
};
void tuning_install(const TuningGame& game);

uint64_t tuning_relationship();
uint64_t tuning_weapon(uint32_t weapon);
uint64_t tuning_about(uint32_t weapon);
int tuning_weapons(uint32_t* out, int most);
uint8_t tuning_story();
const TuningGame& tuning_game();

}
