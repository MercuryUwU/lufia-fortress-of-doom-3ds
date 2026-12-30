// skip_test ROM STATE FRAMES SEED : a random player who walks about and talks, and presses START as soon as a text opens.
// Counts the talks skipped to their end and the choices met, and checks that no choice gets answered by the skip.
// Build: gcc -D_GNU_SOURCE -O2 -w -Ibuild -Iruntime games/lufia/{tests/skip_test,panel}.c runtime/{cpu,cpu_sa1,sa1,snes,apu,ppu,panel,font,rpg}.c test/no_recomp.c -lm
#include <stdio.h>
#include <stdlib.h>
#include "snes.h"
#include "panel.h"
extern int g_skip_render;
static u8 *rd(const char *f, size_t *n) { FILE *h = fopen(f, "rb"); if (!h) exit(1); fseek(h, 0, 2); *n = ftell(h); rewind(h); u8 *b = malloc(*n); fread(b, 1, *n, h); fclose(h); return b; }
static int choice(void) { return S.ram[0x94] == 0xFF && S.ram[0xD3C] & 0x80; }
static void run(u16 p) { g_pad[0] = talk_pad(p); snes_run_frame(); }
int main(int c, char **v) {
    size_t n; u8 *r = rd(v[1], &n); snes_load(r, n); snes_reset(); u8 *s = rd(v[2], &n); if (snes_state_load(s, n)) return 2;
    static const u16 dir[4] = { PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT };
    int N = atoi(v[3]), talks = 0, choices = 0, bad = 0, stuck = 0, early = 0, f = 0; unsigned x = (unsigned)atoi(v[4]) * 7919 + 1; g_skip_render = 1;
    while (f < N) {
        x = x * 1103515245 + 12345; int a = x >> 16 & 7, t = game_talk();
        if (t == 2) {
            run(0); run(PAD_START); f += 2; int k = 0; talks++;
            while (talk_skip && k++ < 80000) run(0), f++;
            if (k >= 80000) stuck++;
            if (!choice() && S.ram[0x548] != 2 && S.ram[0x548] != 3) { for (int i = 0; i < 400; i++) if (run(0), f++, S.ram[0x94] == 0xFF) { early++; break; } }     // the scene went on after the skip had ended
            if (choice()) { choices++; for (int i = 0; i < 90; i++) { run(0); if (!choice()) { bad++; break; } } for (int i = 0; i < 6; i++) run(x >> 20 & 1 ? PAD_A : PAD_B); for (int i = 0; i < 20; i++) run(0); f += 116; }
        } else if (choice() || S.ram[0x548] == 2) { for (int i = 0; i < 12; i++) run(i < 6 ? (x >> 20 & 1 ? PAD_A : PAD_B) : 0); f += 12; }
        else if (a < 5) { u16 d = dir[x >> 20 & 3]; int l = 8 + (x >> 22 & 63); for (int i = 0; i < l && game_talk() < 1; i++) run(d), f++; }
        else for (int i = 0; i < 12; i++) run(i < 6 ? PAD_A : 0), f++;
    }
    printf("talks %d choices %d answered by the skip %d stuck %d early %d map %02x\n", talks, choices, bad, stuck, early, S.ram[0x77F]); return bad || stuck; }
