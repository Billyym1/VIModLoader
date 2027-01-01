#pragma once
#include <stddef.h>
#include <stdint.h>

#include "keymap.h"

namespace vp {

constexpr int kPcKeyCount = 15;
struct PcKey {
    uint32_t button;
    uint32_t vk;
    const char* name;
    const char* shown;
};
PcKey pckey(int i);
const PcKey& pckey_usual(int i);
int pckey_index(uint32_t vk);

struct PcKeysFrame {
    uint32_t hide;
    uint32_t take;
    bool panel;
    uint16_t down, up;
    uint16_t slots_down, slots_up;
    KeyMap map;
};
PcKeysFrame pckeys_frame(uint32_t now, uint32_t ms);
bool pckeys_chord();
uint16_t pckeys_forget(uint32_t now);

const char* pckeys_text(const char* s, char* out, size_t room, bool symbols = false);
const char* pckeys_key(const char* s, char* out, size_t room, bool symbols = false);

}
