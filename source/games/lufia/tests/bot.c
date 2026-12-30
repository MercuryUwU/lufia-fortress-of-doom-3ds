// Plays Lufia by its own guide: walks where the red dots lead, talks and fights with A (the party cannot be hurt
// and every blow of theirs is enough). Shows that the way can really be walked and that reaching the pin makes the story go on.
//   compile this in the place of games/lufia/panel.c, then: <pc build> lufia1.sfc FRAMES -load STATE -bot -norender
// Leaves a save state at the start of every step, bot_NN.st, to go on from there.
#include "../panel.c"
static void keep(int step) { char n[32]; snprintf(n, sizeof n, "bot_%02d.st", step); size_t m = snes_state_size(); u8 *b = malloc(m); snes_state_save(b); FILE *o = fopen(n, "wb"); if (o) { fwrite(b, 1, m, o); fclose(o); } free(b); }
static int w16(int a) { return S.ram[a] | S.ram[a + 1] << 8; }
static void p16(int a, int v) { S.ram[a] = (u8)v; S.ram[a + 1] = (u8)(v >> 8); }
static const u16 PADS[4] = { PAD_RIGHT, PAD_LEFT, PAD_DOWN, PAD_UP };      // the order of DIR
u16 panel_bot(void) {
    static int f, still, lx = -1, ly, lm = -1, lk = -1, since, sincek, fight, dir = -1, near_goal, ondoor, lastk, choices; static u32 rnd = 1;
    #define RND(n) (rnd = rnd * 1103515245u + 12345, (int)(rnd >> 16 & 0x7FFF) % (n))
    f++; since++; sincek++;
    int mode = S.ram[0x548], tap = f % 12 < 5;
    if (looks_running() || S.ram[0x14CE]) for (int c = 0; c < 4; c++) if (w16(0x16E0 + c * 2)) { p16(0x157F + c * 2, w16(0x16E0 + c * 2)); p16(0x1587 + c * 2, w16(0x16E8 + c * 2)); S.ram[0x157B + c] = 0; }
    if (mode == 3) {
        if (++fight > 40000) { printf("  STUCK in a battle, map %02X\n", S.ram[0x77F]); keep(99); C.stopped = 1; }
        if (fight > 60 && fight % 60 == 0) for (int i = 0; i < 8; i++) if (S.ram[0x137A + i] != 0xFF && w16(0xE500 + 0x80 * i + 0x42) > 1) p16(0xE500 + 0x80 * i + 0x42, 1);
        return tap ? PAD_A : 0;
    }
    if (fight) { fight = 0; still = 0; }
    if (mode == 2) return tap ? PAD_B : 0;
    memcpy(pram, S.ram, 0x2000);
    int k = story_step();
    if (k != lk) { printf("frame %d step %d: %s (%s)\n", f, k, STORY[k].what, STORY[k].where); fflush(stdout); if (lk >= 0 && k < lk) printf("  BACKWARDS from %d\n", lk); lk = k; sincek = since = 0; keep(k); }
    static u8 bits[128]; for (int i = 0; i < 128; i++) if (bits[i] != S.ram[0x12B6 + i]) { if (f > 1 && getenv("CHESTS")) printf("  frame %d: chests %03X: %02X to %02X\n", f, i * 8, bits[i], S.ram[0x12B6 + i]); bits[i] = S.ram[0x12B6 + i]; }
    int m = pram[0x77F], ab = S.ram[0x78F] && S.ram[0x78F] != 0xFF ? 0xA0 : 0, x = w16(0x7FF + ab), y = w16(0x802 + ab);
    if (m != lm) { printf("  frame %d: map %02X (%d,%d)\n", f, m, x, y); fflush(stdout); lm = m; since = 0; }
    if (since == 90 && getenv("MAPS") && S.ram[0x94] != 0xFF && k < 96) { static u8 have[256]; if (have[m] < 3) { char n[32]; snprintf(n, sizeof n, "map_%02X_%d.st", m, have[m]++); size_t z = snes_state_size(); u8 *b = malloc(z); snes_state_save(b); FILE *o = fopen(n, "wb"); if (o) { fwrite(b, 1, z, o); fclose(o); } free(b); } }
    static int hops; if (since == 1) hops++; if (sincek == 1) hops = 0; if (hops > 150) since = 30000; if (since == 30000 || sincek == 250000) { printf("  STUCK at map %02X (%d,%d) up %d, way kind %d to %d,%d, text %02X\n", m, x, y, S.ram[0x75], lastk, guide.tx, guide.ty, S.ram[0x94]); keep(98); C.stopped = 1; }
    static int menu, pick, told; if (!(S.ram[0xD3C] & 0x80)) menu = 0;
    if (S.ram[0x94] == 0xFF) {
        if (S.ram[0xD3C] & 0x80 && m == 0x87) { if (!menu++) pick = RND(4); return menu < 30 ? 0 : menu < 30 + pick * 24 ? (menu - 30) % 24 < 5 ? PAD_DOWN : 0 : tap ? PAD_A : 0; }      // the lift's levels
        if (S.ram[0xD3C] & 0x80) { if (++choices % 400 > 200 && f % 30 < 5) return PADS[RND(4)]; }      // the first answer, others when that leads nowhere
        told = 1; return tap ? PAD_A : 0;
    }
    if (told) { told = 0; if (still > 50 && !near_goal) still = 59; }       // somebody in the way has said their piece: look for a way around
    if (x != lx || y != ly) { lx = x; ly = y; still = 0; dir = -1; if (!(guide.kind == 2 && guide.map == m && guide.door >= 0 && x >= M.door[guide.door].x0 - 1 && x <= M.door[guide.door].x1 && y >= M.door[guide.door].y0 - 1 && y <= M.door[guide.door].y1)) ondoor = 0; } else still++;
    if (!STORY[k].map) return tap ? PAD_A : 0;
    if (!looks_running() || !map_ok(m)) return 0;
    static int stray, sd;
    if (stray) { if (--stray % 24 == 0) sd = RND(4); if (!stray) { still = 0; dir = -1; } return near_goal && !travel && stray % 24 > 20 ? PAD_A : PADS[sd]; }
    static int looked; if (dir < 0 || still % 60 == 59 || f - looked > 400) {
        looked = f;
        memcpy(pram, S.ram, sizeof pram);
        while (G.have < 2) guide_work(1);
        int dir0 = dir; static int avoid; guide_work(1);
        lastk = guide.kind; near_goal = 0; dir = 4;
        if (guide.kind) {
            int tx = guide.wx, ty = guide.wy, door = guide.door; map_load(m); if (m != 1) now();
            static int av[8][3], na; if (still > 50 && !near_goal && dir0 >= 0 && dir0 < 4) { av[na & 7][0] = m; av[na & 7][1] = x + DIR[dir0].x; av[na & 7][2] = y + DIR[dir0].y; na++; }      // somebody stands there: walk around
            if (f > avoid) { avoid = f + 1500; memset(av, 0, sizeof av); }
            for (int i = 0; i < 8; i++) if (av[i][0] == m && m != 1 && av[i][1] >= 0 && av[i][1] < M.w && av[i][2] >= 0 && av[i][2] < M.h && !M.doorat[av[i][2] * M.w + av[i][1]]) M.attr[av[i][2] * M.w + av[i][1]] = 15;
            if (m == 0x3C) for (int i = 0; i < 4; i++) { int a = 12 + i % 2 * 2, b = 47 + i / 2 * 2; if (a != tx || b != ty) M.attr[b * M.w + a] = 15; }
            flood(x, y, S.ram[0x75] == 1, 0);
            if (m == 0x4F && travel == 2) {                                              // Doom Island: land near the way in
                travel = 0; flood(tx, ty, 0, 1); int bd = 1 << 30, bp = -1;
                for (int p = 0; p < M.w * M.h; p++) if (!M.attr[p] && !M.doorat[p] && M.dist[p] < 1000 && (int)M.dist[p] < bd && RND(8)) bd = (int)M.dist[p], bp = p;
                travel = 2; flood(x, y, 0, 0);
                if (bp < 0) printf("  no place to land in 4F\n"); else { tx = bp % M.w; ty = bp / M.w; if (x == tx && y == ty) { dir = 5; goto chosen_dir; } }
            }
            if (m == 1 && S.ram[0x78F] == 1 && S.ram[0x793] == 8 && !guide.toship) {               // landed: get off if the way on foot is short
                travel = 0; flood(x, y, 0, 0); if (M.dist[way_end(tx, ty)] > 60 && M.dist[way_end(tx, ty)] != 0) { dir = 5; goto chosen_dir; }
            } else if (m == 1 && S.ram[0x78F] == 1 && S.ram[0x792] & 4 && !guide.toship && !(guide.kind == 2 && M.door[door].dest == 0x4F && travel == 2)) {      // in the ship that flies: up, over free land by the goal, down
                if (travel != 2) { dir = 5; goto chosen_dir; }
                const u8 *l = sides(tx, ty, 1); int bd = 1 << 30, bx = -1, by = -1;
                for (int b = 0; b < 256; b++) for (int a = 0; a < 320; a++) { u8 z = L.land[b * 320 + a]; int d = abs(a - tx) + abs(b - ty); if (FIRM(z) && (z == l[0] || z == l[1] || z == l[2] || z == l[3]) && !(M.attr[b * 320 + a] & 0x1F) && d < bd && RND(8)) bd = d, bx = a, by = b; }
                if (bx < 0) printf("  no place to land by %d,%d\n", tx, ty); else { tx = bx; ty = by; if (x == tx && y == ty) { dir = 5; goto chosen_dir; } }
            }
            int at = way_end(tx, ty), last = at; while (M.dist[at] && M.dist[at] != FAR_AWAY) { last = at; if (!step_back(&at)) break; }
            int p = last % M.size, dx = p % M.w - x, dy = p / M.w - y;
            dir = dx > 0 ? 0 : dx < 0 ? 1 : dy > 0 ? 2 : dy < 0 ? 3 : 4;
            if (dir == 4 && guide.kind == 2 && still > 50) dir = y >= M.h - 2 ? 2 : y <= 1 ? 3 : x <= 1 ? 1 : x >= M.w - 2 ? 0 : 2;
            if (dir == 4 && guide.kind == 1) { int a = guide.tx - x, b = guide.ty - y; dir = a > 0 ? 0 : a < 0 ? 1 : b > 0 ? 2 : b < 0 ? 3 : 4; }
            near_goal = guide.kind == 1 && !guide.toship && abs(tx - x) + abs(ty - y) <= 2;
            chosen_dir:
            { static int wk; int nw = k * 256 + m; if (guide.price >= WALL + goal_wall && nw != wk && m != 1) { wk = nw; printf("    walls: %u at %02X (%d,%d) kind %d to %d,%d\n", guide.price / WALL, m, x, y, guide.kind, tx, ty); } }
            if (getenv("DBG")) printf("    flip %d %d,%d up%d travel %d kind %d to %d,%d door %d->%02X dir %d dist %u still %d\n", guide.flip, x, y, S.ram[0x75], travel, guide.kind, tx, ty, door, guide.kind == 2 ? M.door[door].dest : 0, dir, M.dist[way_end(tx, ty)], still);
            M.map = m == 1 ? 1 : -1;
        }
    }
    if (dir == 5) return f % 60 < 5 ? PAD_A : 0;
    if (still > 1200 - 600 * near_goal || (guide.kind == 2 && guide.map == m && ++ondoor > 800)) { stray = 48 + RND(300); ondoor = 0; return 0; }
    if (!near_goal && still > 200 && still < 700 && m != 1) return 0; if (still > 70 && m != 1) return f % 30 < 5 ? PAD_A : dir < 4 && f % 30 > 14 ? PADS[dir] : 0;     // let somebody walk away
    if (near_goal && still > 20 || still > 200 && !(m == 1 && travel)) return f % 30 < 5 ? PAD_A : dir < 4 && f % 30 > 14 ? PADS[dir] : 0;
    return dir < 4 ? PADS[dir] : 0;
}
