/* test.exe <larp-image-*.dll> <VODKA-NoLetterbox.dll> <clean|done|other>
 * Maps VODKA's cached game image without running any of it, loads the mod, and
 * checks that only the two bytes changed (clean), or nothing did (done: patched
 * already; other: a guard byte differs). */
#include <windows.h>
#include <psapi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    const size_t site = 0x1914942, from = site - 0x2000, len = 0x4000;
    uint8_t *base, *copy = malloc(0x4000);
    size_t i, changed = 0;
    DWORD old;
    if (argc != 4 || !copy) return 2;
    base = (uint8_t *)LoadLibraryExA(argv[1], NULL, DONT_RESOLVE_DLL_REFERENCES);
    if (!base) { printf("image did not map: %lu\n", GetLastError()); return 2; }
    VirtualProtect(base + from, len, PAGE_EXECUTE_READWRITE, &old);
    if (!strcmp(argv[3], "done")) { base[site + 2] = 0x57; base[site + 3] = 0xC2; }
    if (!strcmp(argv[3], "other")) base[site + 6] ^= 0xFF;
    VirtualProtect(base + from, len, old, &old);
    memcpy(copy, base + from, len);
    if (!LoadLibraryA(argv[2])) { printf("mod did not load: %lu\n", GetLastError()); return 2; }
    Sleep(!strcmp(argv[3], "other") ? 6500 : 1500);
    for (i = 0; i < len; i++)
        if (copy[i] != base[from + i]) { printf("  title+0x%zx: %02x -> %02x\n", from + i, copy[i], base[from + i]); changed++; }
    i = !strcmp(argv[3], "clean") ? 2 : 0;
    printf("%s: %zu bytes changed, %zu expected: %s\n", argv[3], changed, i, changed == i ? "PASS" : "FAIL");
    return changed == i ? 0 : 1;
}
