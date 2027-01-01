#pragma once
#include "../choices.h"
#include "catalog.h"

namespace manage {

enum class Verb { Look, On, Off, Install, Delete, Reset, Stop, Keys, AllKeys, Logo, Notices };
struct Order { Verb verb = Verb::Look; uint32_t id = 0; bool replace = false; std::string mod = {}, before = {}, after = {}; };
const char* verb_name(Verb v);
bool read_order(const char* text, size_t size, Order* out);

struct Row { Unit unit; std::string have, keys_id = {}, keys = {}, asked = {}; };
struct Operation {
    unsigned number;
    std::string verb, name;
    uint32_t id;
    std::string stage;
    std::string why, what;
};
struct Board {
    std::vector<Row> mods, usb;
    std::string keys;
    Choices choices = {1, 1};
    int drives = 0;
    uint64_t free = 0;
    bool ready = false;
    Operation op = {0, "", "", 0, "", "", ""};

    const Row* find(uint32_t id) const;
    std::string json(const char* busy, const Meter& meter, unsigned long long changes) const;
};
std::string quoted(const std::string& text);
bool rules_is_log(const std::string& name);

}
