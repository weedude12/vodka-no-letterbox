/* VODKA-NoLetterbox: removes GTA VI's cinematic bars on a stock VODKA.
 * GPL-3.0-or-later. Patch site found by DriveLab
 * (https://codefloe.com/eswrg1243124srg/DriveLab, MIT).
 *
 * VODKA loads this DLL from its "mods" folder before the game starts. A thread
 * waits for the game image (larp-image-*.dll), compares the bytes at and around
 * the instruction that makes the letterbox height, and changes two of them in
 * memory, so the height is always 0:
 *     vmulps xmm0, xmm2, xmm0  (c5 e8 59 c0)
 *     vxorps xmm0, xmm2, xmm2  (c5 e8 57 c2)
 * Any other bytes there (another game build): nothing is written. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SITE 0x1914942u
#define SITE_END 0x191494Eu /* the end of the last guard */

static const uint8_t BEFORE[8] = { 0xC5, 0xFB, 0x10, 0x15, 0x92, 0xCD, 0xFA, 0x07 }; /* at SITE - 16 */
static const uint8_t WAS[4] = { 0xC5, 0xE8, 0x59, 0xC0 };
static const uint8_t NOW[4] = { 0xC5, 0xE8, 0x57, 0xC2 };
static const uint8_t AFTER[8] = { 0xC5, 0xF8, 0x13, 0x05, 0x8A, 0xCD, 0xFA, 0x07 };  /* at SITE + 4 */

static wchar_t g_log[MAX_PATH];

static void say(const char *fmt, ...) {
    FILE *f = NULL;
    va_list a;
    if (!g_log[0] || _wfopen_s(&f, g_log, L"a") || !f) return;
    va_start(a, fmt);
    vfprintf(f, fmt, a);
    va_end(a);
    fputc('\n', f);
    fclose(f);
}

static HMODULE find_game_image(void) {
    HMODULE mods[1024];
    DWORD need = 0, i, n;
    char name[MAX_PATH];
    if (!EnumProcessModules(GetCurrentProcess(), mods, sizeof mods, &need)) return NULL;
    n = need / sizeof *mods;
    if (n > 1024) n = 1024;
    for (i = 0; i < n; i++)
        if (GetModuleBaseNameA(GetCurrentProcess(), mods[i], name, sizeof name) && _strnicmp(name, "larp-image-", 11) == 0)
            return mods[i];
    return NULL;
}

enum result { DONE, ALREADY, OTHER, REFUSED };

static enum result patch(HMODULE image) {
    uint8_t *base = (uint8_t *)image, *at = base + SITE;
    MODULEINFO mi;
    DWORD old, back;
    uint16_t two;
    if (!GetModuleInformation(GetCurrentProcess(), image, &mi, sizeof mi) || mi.SizeOfImage < SITE_END) return OTHER;
    if (memcmp(at - 16, BEFORE, sizeof BEFORE) || memcmp(at + 4, AFTER, sizeof AFTER)) return OTHER;
    if (!memcmp(at, NOW, sizeof NOW)) return ALREADY;
    if (memcmp(at, WAS, sizeof WAS)) return OTHER;
    if (!VirtualProtect(at, 4, PAGE_EXECUTE_READWRITE, &old)) return REFUSED;
    /* The two changed bytes are one aligned word, so they change in one go. */
    memcpy(&two, NOW + 2, 2);
    InterlockedExchange16((volatile SHORT *)(at + 2), (SHORT)two);
    VirtualProtect(at, 4, old, &back);
    FlushInstructionCache(GetCurrentProcess(), at, 4);
    return memcmp(at, NOW, sizeof NOW) ? REFUSED : DONE;
}

static DWORD WINAPI worker(LPVOID unused) {
    HMODULE image = NULL;
    enum result r = OTHER;
    int i;
    (void)unused;
    for (i = 0; i < 12000 && !image; i++) { /* 2 minutes */
        image = find_game_image();
        if (!image) Sleep(10);
    }
    if (!image) {
        say("The game never loaded (no larp-image-*.dll), so nothing was changed. Is this VODKA?");
        return 0;
    }
    for (i = 0; i < 50; i++) { /* 5 s, should the image still be on its way */
        r = patch(image);
        if (r != OTHER) break;
        Sleep(100);
    }
    switch (r) {
    case DONE: say("Letterboxing removed."); break;
    case ALREADY: say("Letterboxing was removed already (by VODKA or another mod)."); break;
    case REFUSED: say("Windows did not allow the change (error %lu). Letterboxing is still on.", GetLastError()); break;
    default: say("This is not game build 1.0.2.1, or another mod changed the same spot. Nothing was changed."); break;
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        HANDLE t;
        wchar_t *dot;
        FILE *f = NULL;
        DWORD n = GetModuleFileNameW(self, g_log, MAX_PATH);
        DisableThreadLibraryCalls(self);
        dot = n && n < MAX_PATH ? wcsrchr(g_log, L'.') : NULL;
        if (dot && (size_t)(dot - g_log) + 5 <= MAX_PATH) wcscpy_s(dot, MAX_PATH - (dot - g_log), L".log");
        else g_log[0] = 0;
        if (g_log[0] && !_wfopen_s(&f, g_log, L"w") && f) fclose(f); /* a fresh log each start */
        say("VODKA-NoLetterbox 1.0.0");
        t = CreateThread(NULL, 0, worker, NULL, 0, NULL);
        if (t) CloseHandle(t);
    }
    return TRUE;
}
