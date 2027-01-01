#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { RULES_CODE = 1, RULES_SCRIPT };
typedef void (*RulesFile)(void* who, const char* path, int runs);
void rules_look(const char* folder, void* who, RulesFile told);

typedef void (*RulesNeed)(void* who, const char* path, const char* what);
void rules_needs(const char* const* folders, int count, void* who, RulesNeed told);

#define RULES_PATH 512
enum { RULES_NOWHERE, RULES_GAME, RULES_LOOSE, RULES_MANY };
int rules_anchor(const char* const* names, int count, char folder[RULES_PATH]);
int rules_place(int is, const char* folder, const char* name, char* out, unsigned long room);
int rules_starts(const char* name);
int rules_is_junk(const char* name);

int rules_is_root(const char* name);
int rules_is_code(const char* name);
int rules_is_model(const char* name);
int rules_is_useless(const char* name);
int rules_ends(const char* name, const char* end);
int rules_runs_here(const char* path);

#ifdef __cplusplus
}
#endif
