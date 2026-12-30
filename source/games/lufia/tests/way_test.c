// Checks the guide without a console: walks the doors from each step of the story to the next, and prints every way.
//   cc -O2 -Iruntime -o way_test games/lufia/tests/way_test.c && ./way_test ROM
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;
u8 rom[0x100000], *g_rom = rom, pram[0x20000]; u32 g_rom_size = sizeof rom;
#include "../way.h"
#include "../story.h"
int main(int c, char **v) {
    FILE *f = fopen(v[1], "rb"); if (!f || !fread(rom, 1, sizeof rom, f)) return 1; fclose(f); (void)c;
    way_init(); clock_t t = clock(); for (int pass = 0; pass < (v[2] ? 1 : 2); pass++) {
        while (!graph_step()); if (!pass) keep_world();
        fprintf(stderr, "%d places, %d ways, %.2f s, blocks %u\n", G.nnode, G.at[pass][G.nnode], (double)(clock() - t) / CLOCKS_PER_SEC, G.work);
    }
    int m = 0x93, x = 5, y = 5, up = 0; if (G.nmap[m]) { map_load(m); x = M.ex[0]; y = M.ey[0]; }
    for (int s = 0; s < STEPS; s++) {
        const Step *g = &STORY[s]; if (!g->map) continue;
        if (!strcmp(g->what, "Go to Sheran")) { m = 4; x = 104; y = 14; }
        ship = s > 0 && (g->map == 0x36 || ship); if (g->map == 0x01 && g->y == 192) fly = 1; if (g->map == 0x48) fly = 1;
        int fx = g->x, fy = g->y; front(g->map, &fx, &fy); aim(g->map, fx, fy);
        printf("%2d %-34s %-34s %02x@%d,%d%s:", s, g->what, g->where, g->map, g->x, g->y, fly ? " fly" : ship ? " ship" : "");
        int n = 0, k = 0;
        for (; n < 30; n++) {
            int tx, ty, d = 0; map_load(m); k = choose(m, x, y, up, g->map, fx, fy, &tx, &ty, &d);
            if (!k) { printf(" LOST at %02x@%d,%d", m, x, y); m = g->map; x = g->x; y = g->y; break; }
            u32 far = dist_at(tx, ty), w = far == FAR_AWAY ? 99 : far / WALL;
            if (k == 1) { printf(" goal%s", w ? "" : ""); if (w) printf("(%u walls)", w); x = tx; y = ty; break; }
            printf(" %02x@%d,%d", m, tx, ty); if (w) printf("(%u walls)", w); if (M.door[d].flags) printf("[%s]", M.door[d].flags & 2 ? "shut" : "script");
            int e = M.door[d].ent; m = M.door[d].dest; map_load(m); x = M.ex[e]; y = M.ey[e]; up = M.el[e];
        }
        if (n == 30) { printf(" ROUND AND ROUND"); m = g->map; x = g->x; y = g->y; };
        printf("\n");
    }
    return 0;
}
