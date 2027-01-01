// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
// Based on ViceHook (MIT). See THIRD-PARTY.md.
#pragma once
#include "scripts.h"

namespace vp {

constexpr uint32_t kShared = 0x08D17348u, kNative = 0x48391B87u, kCollections = 0xB6CB0CEBu, kSystem = 0xE435BF6Cu;
constexpr ScriptType kTypeThreads = {kShared, 16262, 0x8E2D84BF0488A6DEull}, kTypeStates = {kNative, 3715, 0xE9D21738E920CF31ull};
constexpr ScriptType kTypeContacts = {kNative, 3384, 0xD6060C0FBD7BC5BDull}, kTypeSims = {kNative, 141, 0x083E10FC9E44E1B4ull};
constexpr ScriptType kTypeOrder = {kNative, 1625, 0x6692B2969DBE7167ull}, kTypeLeads = {kCollections, 9685, 0xE11117B05E38B959ull};
constexpr ScriptType kTypeSimLists = {kCollections, 602, 0x0D8AA753B3D22566ull}, kTypeMessageList = {kShared, 6358, 0x37FBC8516B7EF210ull};
constexpr ScriptType kTypeThreadList = {kSystem, 533, 0x3BCBB4E9342CDD57ull}, kTypePhoneList = {kNative, 3972, 0xFB9ED3D410EDB0D9ull};

constexpr uint64_t kReminderList = 0x55DF1EBC096FA077ull, kReminderNode = 0xF01BB5A624D7087Aull, kReminderItem = 0xBEC03CD7F9EF99A4ull;
constexpr uint64_t kReminderText = 0x3656CF6A2E116706ull, kReminderSocial = 0x7F9823C73700F193ull;

}
