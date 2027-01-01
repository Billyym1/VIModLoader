// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
// Based on ViceHook (MIT). See THIRD-PARTY.md.
#pragma once
#include <stdint.h>

namespace vp {

struct PhoneThread { uint32_t thread; int32_t messages; uint32_t newest; int32_t unread; };
struct PhoneContact { uint32_t contact; int32_t sim_count; uint32_t sims[4]; };
struct PhoneSim { uint32_t sim, lead, newest; };
int phonebook_threads(PhoneThread* out, int cap);
int phonebook_messages(uint32_t thread, uint32_t* out, int cap);
int phonebook_message_state(uint32_t message);
int phonebook_contacts(PhoneContact* out, int cap);
int phonebook_sims(PhoneSim* out, int cap);
int phonebook_sim_threads(uint32_t sim, uint32_t* out, int cap);
const char* phonebook_why();

}
