// How many times in a row the game closed soon after the mods started. The time counts from when they start,
// and closing the game before that is not a failed start.
#pragma once
#ifndef STARTS_PATH
#define STARTS_PATH "/data/viceport/arranques"
#endif
#define STARTS_GOOD_MS 90000
#define STARTS_TELL 2
static int g_starts = -1;
static uint64_t g_starts_from; // when the mods started, 0 while they wait
static void starts_write(int n) {
    FILE* const f = fopen(STARTS_PATH, "w");
    if (!f) return;
    fprintf(f, "%d\n", n), fflush(f), fsync(fileno(f)), fclose(f);
}
static void starts_begin(uint64_t born) {
    static uint64_t counted;
    int n = 0;
    if (counted == born) return;
    counted = born, g_starts_from = 0;
    FILE* const f = fopen(STARTS_PATH, "r");
    if (f) { if (fscanf(f, "%d", &n) != 1 || n < 0) n = 0; fclose(f); }
    if (n >= STARTS_TELL) {
        printf("las ultimas %d veces el juego no llego a durar\n", n);
        notice("VIModLoader: the game closed early the last %d times.\nClose it, open VIModLoader and turn off or reset your mods.", n);
    }
    starts_write(g_starts = n + 1);
}
static void starts_mods(uint64_t now) { g_starts_from = now ? now : 1; }
static void starts_undo(void) { if (g_starts > 0 && !g_starts_from) starts_write(g_starts - 1), g_starts = 0; }
static void starts_look(uint64_t now) { if (g_starts > 0 && g_starts_from && now - g_starts_from >= STARTS_GOOD_MS) starts_write(g_starts = 0); }
