// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
#include "../../host/core/phone.h"
#include "../../host/core/phonebook.h"
#include "vicehook.h"

namespace vp {
namespace pe {
namespace {

bool can_ask(int cap, const void* out) { return tick_thread() && cap >= 0 && (!cap || out); }
int told(const char* what, int n) {
    static const char* said[16];
    const char* const why = phonebook_why();
    for (const char*& s : said) {
        if (!*why || s == why) break;
        if (!s) { s = why, logf("[movil] %s: %s", what, why); break; }
    }
    return n;
}

int threads(PhoneThread* out, int cap) { return can_ask(cap, out) ? told("phoneThreads", phonebook_threads(out, cap)) : -1; }
int messages(uint32_t thread, uint32_t* out, int cap) { return can_ask(cap, out) ? told("phoneMessages", phonebook_messages(thread, out, cap)) : -1; }
int message_state(uint32_t message) { return tick_thread() ? told("phoneMessageState", phonebook_message_state(message)) : -1; }
int contacts(PhoneContact* out, int cap) { return can_ask(cap, out) ? told("phoneContacts", phonebook_contacts(out, cap)) : -1; }
int sims(PhoneSim* out, int cap) { return can_ask(cap, out) ? told("phoneSims", phonebook_sims(out, cap)) : -1; }
int sim_threads(uint32_t sim, uint32_t* out, int cap) { return can_ask(cap, out) ? told("phoneSimThreads", phonebook_sim_threads(sim, out, cap)) : -1; }

const Row kRows[] = {
    VP_ROW_AS("phoneThreads", threads), VP_ROW_AS("phoneMessages", messages), VP_ROW_AS("phoneMessageState", message_state), VP_ROW_AS("phoneContacts", contacts),
    VP_ROW_AS("phoneSims", sims), VP_ROW_AS("phoneSimThreads", sim_threads), VP_ROW_AS("phoneReminders", phone_reminders),
};
}

const Family kPhoneFamily = {table_of(kRows), nullptr, nullptr};

}
}
