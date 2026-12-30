#ifndef WAY_H_
#define WAY_H_
// Finding the way: every map, its walls and its doors come out of the player's ROM.
// A map file in the ROM holds the blocks, the doors, the places a door leads to and the people of one map (or of the world).
// The way to a goal is worked out backwards once (from the goal through all doors); then one look around the player
// tells which door to take. Walls count as very expensive instead of closed: some open during the story.
#include <stdlib.h>
typedef struct { u8 flags, dest, ent;     // flags: 1 opened by a script, 2 shut at first, 4 only when there is no other way
    u16 x0, y0, x1, y1; } Door;
#define MAPS 0x9C
#define WMAX (320 * 256)
#define WALL 3000u                          // the price of a step through a wall
#define FAR_AWAY 0xFFFFFFFFu
static struct {
    u8 *file, *attr, *doorat, *turn;        // the map file, how each block may be walked on, door + 1 on each block, and
                                            // where the party changes to the other storey (bridges): 1 = to the ground, 2 = up
    int sky;                                // the map is a tower in the open air: who steps on a block with 20 falls down to its foot (elsewhere it is water)
    int size, two;                          // blocks of one storey; two = the map has bridges, the upper storey follows in attr and dist
    u32 *queue, *next, *dist;
    int map, w, h, ndoors, nents, npeople, ntrigs, world, atdef, flow;
    Door door[128]; u16 ex[128], ey[128]; u8 el[128]; int people, trigs;
} M;
// ways that a script opens instead of a door: map, spot (number of the place that starts the script), and where it leads
// (01 to 4F: the flying ship comes to Doom Island and can land on its southern part; who flies on over rows 52, 69 or columns 9, 36 leaves it again)
static const u8 LINK[][4] = {
    { 0x01, 4, 0x4F, 0 }, { 0x28, 0, 0x28, 7 }, { 0x28, 1, 0x28, 8 }, { 0x32, 0, 0x32, 16 }, { 0x32, 1, 0x32, 15 }, { 0x32, 1, 0x32, 17 },
    { 0x32, 2, 0x32, 15 }, { 0x32, 2, 0x32, 16 }, { 0x33, 0, 0x33, 44 }, { 0x33, 0, 0x33, 42 }, { 0x33, 1, 0x33, 43 }, { 0x33, 2, 0x33, 43 },
    { 0x37, 0, 0x38, 1 }, { 0x37, 0, 0x38, 2 }, { 0x38, 0, 0x37, 1 }, { 0x38, 1, 0x37, 1 }, { 0x39, 1, 0x01, 77 }, { 0x39, 2, 0x39, 15 },
    { 0x39, 2, 0x39, 17 }, { 0x39, 3, 0x39, 16 }, { 0x39, 4, 0x39, 16 }, { 0x48, 0, 0x48, 12 }, { 0x48, 0, 0x48, 13 }, { 0x48, 2, 0x48, 11 },
    { 0x48, 3, 0x48, 11 }, 
    { 0x75, 1, 0x75, 25 }, { 0x75, 2, 0x75, 26 }, { 0x77, 1, 0x77, 17 }, { 0x77, 2, 0x77, 19 }, { 0x77, 3, 0x77, 21 },
    { 0x77, 4, 0x77, 23 }, { 0x77, 5, 0x77, 25 }, { 0x7B, 0, 0x01, 107 }, { 0x7B, 1, 0x01, 34 },
    { 0x7D, 1, 0x7D, 11 }, { 0x7D, 2, 0x7D, 9 }, { 0x7D, 3, 0x7D, 5 }, { 0x7D, 4, 0x7D, 7 }, { 0x7D, 5, 0x7D, 12 }, { 0x7D, 6, 0x7D, 10 },
    { 0x7D, 7, 0x7D, 6 }, { 0x7D, 8, 0x7D, 8 }, { 0x7E, 1, 0x7E, 2 }, { 0x7E, 1, 0x7E, 39 }, { 0x7E, 2, 0x7E, 1 }, { 0x7E, 3, 0x7E, 1 },
    { 0x87, 0, 0x88, 2 }, { 0x87, 0, 0x89, 0 }, { 0x87, 0, 0x8A, 0 }, { 0x87, 0, 0x8B, 0 }, { 0x87, 0, 0x8C, 0 }, { 0x87, 0, 0x8D, 0 }, { 0x87, 0, 0x8E, 6 },
    { 0x88, 0, 0x87, 0 }, { 0x89, 0, 0x87, 0 }, { 0x8A, 0, 0x87, 0 }, { 0x8B, 0, 0x87, 0 }, { 0x8C, 0, 0x87, 0 }, { 0x8D, 0, 0x87, 0 }, { 0x8E, 0, 0x87, 0 },
    { 0x91, 0, 0x98, 0 }, { 0x96, 1, 0x97, 0 }, { 0x96, 1, 0x9B, 0 }, { 0x97, 4, 0x96, 1 }, { 0x9B, 5, 0x96, 1 }, { 0x98, 1, 0x91, 3 },
};
// some of them only work while a switch is down (1) or up (0): map, where it leads (map, entrance), story flag of the switch, state
static const u16 NEED[][5] = {
    { 0x75, 0x75, 25, 0x99, 1 }, { 0x32, 0x32, 15, 0x9F, 1 }, { 0x32, 0x32, 16, 0x9F, 0 }, { 0x32, 0x32, 17, 0x9F, 0 },
    { 0x33, 0x33, 42, 0x30, 1 }, { 0x33, 0x33, 44, 0x30, 0 }, { 0x37, 0x38, 1, 0x31, 0 }, { 0x37, 0x38, 2, 0x31, 1 },
    { 0x48, 0x48, 12, 0x56, 0 }, { 0x48, 0x48, 13, 0x56, 1 },
    { 0x7D, 0x7D, 11, 0xA1, 0 }, { 0x7D, 0x7D, 9, 0xA1, 0 }, { 0x7D, 0x7D, 5, 0xA1, 1 }, { 0x7D, 0x7D, 7, 0xA1, 1 },
    { 0x87, 0x88, 2, 0xAB, 1 }, { 0x87, 0x89, 0, 0xAC, 1 }, { 0x87, 0x8A, 0, 0xAD, 1 }, { 0x87, 0x8B, 0, 0xAE, 1 }, { 0x87, 0x8C, 0, 0xAF, 1 },
    { 0x87, 0x8D, 0, 0xB0, 1 }, { 0x87, 0x8E, 6, 0xB1, 1 }, { 0x7B, 0x01, 34, 0xF3, 1 }, { 0x83, 0x83, 4, 0x11F5, 1 }, { 0x37, 0x37, 19, 0x125F, 1 }, { 0x38, 0x38, 3, 0x9B, 1 }, { 0x3C, 0x3C, 33, 0xA0, 1 }, { 0x3C, 0x3C, 34, 0xA0, 1 },           // the lift of the Old Cave
};
static const struct { u16 flag; u8 map; u16 x, y; } SWITCH[] = {
    { 0x99, 0x75, 50, 54 }, { 0x9F, 0x32, 2, 11 }, { 0x30, 0x33, 21, 1 }, { 0x31, 0x37, 39, 5 }, { 0x56, 0x48, 31, 22 }, { 0xA1, 0x7D, 5, 15 }, { 0xA1, 0x7D, 21, 54 },
    { 0xAB, 0x87, 8, 1 }, { 0xAC, 0x87, 8, 1 }, { 0xAD, 0x87, 8, 1 }, { 0xAE, 0x87, 8, 1 }, { 0xAF, 0x87, 8, 1 }, { 0xB0, 0x87, 8, 1 }, { 0xB1, 0x87, 8, 1 },
    { 0xF0, 0x7B, 8, 6 }, { 0xF1, 0x7B, 18, 5 }, { 0xF2, 0x7B, 22, 17 }, { 0xF3, 0x7B, 12, 21 }, { 0x11F5, 0x83, 15, 13 }, { 0x125F, 0x37, 34, 41 }, { 0x9B, 0x38, 21, 36 },
    { 0xF4, 0x3C, 12, 47 }, { 0xF5, 0x3C, 14, 49 }, { 0xF6, 0x3C, 12, 49 }, { 0xF7, 0x3C, 14, 47 }, { 0xA0, 0x3C, 13, 45 },      // the turns through the lost forest
};
// blocks where somebody always stops the party
static const struct { u8 map, x, y; } GUARD[] = { { 0x0C, 25, 16 }, { 0x36, 7, 10 }, { 0x37, 30, 45 } };
// blocks that the story opens before a way over them is needed (the mended bridge of the cave west of Odel)
static const struct { u8 map, x, y, attr; } OPEN[] = { { 0x82, 5, 31, 1 }, { 0x82, 5, 32, 1 }, { 0x82, 5, 33, 1 }, { 0x82, 6, 31, 2 }, { 0x82, 6, 32, 2 }, { 0x82, 6, 33, 2 } };
static void guards(void) {
    for (unsigned i = 0; i < sizeof GUARD / sizeof *GUARD; i++) if (GUARD[i].map == M.map) for (int l = 0; l <= M.two; l++) M.attr[l * M.size + GUARD[i].y * M.w + GUARD[i].x] = 15;
    if (M.map == 1) for (int y = 138; y < 146; y++) for (int x = 298; x < 312; x++) if (M.attr[y * M.w + x] == 0x20) M.attr[y * M.w + x] = 0x1F;      // the lake by Jenoba is filled as soon as the map is there
    for (unsigned i = 0; i < sizeof OPEN / sizeof *OPEN; i++) if (OPEN[i].map == M.map) M.attr[OPEN[i].y * M.w + OPEN[i].x] = OPEN[i].attr;
}
// The undersea caves have currents: such a block carries the ship its own way. Kept as 80 + 16 * direction (see DIR) in M.attr
static u8 current(u8 attr, unsigned tile) {
    if (!M.flow || !(attr & 0x20)) return attr;
    return tile == 0x0803 ? 0x80 : tile == 0x4803 ? 0x90 : tile == 0x0802 ? 0xA0 : tile == 0x8802 ? 0xB0 : attr;
}
#define CARRIED(p, k) (M.attr[p] & 0x80 && (M.attr[p] >> 4 & 3) != (k))      // the current at p does not let the ship go direction k
static unsigned fw(unsigned a) { return M.file[a & 0xFFFF] | (unsigned)M.file[(a + 1) & 0xFFFF] << 8; }

// file number n of the ROM's packed files; returns its size
static unsigned unpack(int n, unsigned to) {
    const u8 *t = &g_rom[0x60000 + 3 * n], *p = &g_rom[(t[2] & 0x7F) * 0x8000 + ((t[0] | t[1] << 8) & 0x7FFF)], *end = g_rom + g_rom_size - 4;
    unsigned size = p[0] | (unsigned)p[1] << 8, o = 0; u8 *d = M.file + to;
    if (to + size > 0x10000) size = 0x10000 - to;
    p += 2;
    while (o < size && p < end) {
        int bits = *p++;
        for (int k = 8; k && o < size && p < end;) {
            int c = *p++;
            if (c < 0x80) { d[o++] = (u8)c; continue; }     // only bytes from 80 up use one of the 8 marks
            k--; bits <<= 1;
            if (!(bits & 0x100)) { d[o++] = (u8)c; continue; }
            int b = *p++, back = 0xF000 | c << 4 | b >> 4, len = (b & 15) + 2;
            if (!(b & 15)) { int e = *p++; back = (back << 2 | e >> 6) & 0xFFFF; len = (e & 63) + 3; }
            back = 0x10000 - back;
            for (; len && o < size; len--, o++) d[o] = back <= (int)o ? d[o - (unsigned)back] : 0;
        }
    }
    return size;
}
static int way_init(void) {                  // also needed before unpack
    if (M.file) return 1;
    M.file = malloc(0x10000); M.attr = malloc(WMAX); M.doorat = malloc(WMAX); M.turn = malloc(WMAX);
    M.queue = malloc(WMAX * 4); M.next = malloc(WMAX * 4); M.dist = malloc(WMAX * 4);
    M.map = -1;
    return M.queue && M.next && M.dist && M.attr && M.doorat && M.turn;
}
static int map_ok(int m) { return m == 1 || (m >= 4 && m < MAPS); }
static void map_load(int m) {
    static const u8 size[8] = { 12, 6, 14, 12, 12, 9, 0, 0 };           // doors, entrances, people, spots, chests, stairs
    if (M.map == m) return;
    M.map = m; M.w = M.h = M.ndoors = M.nents = M.npeople = M.ntrigs = 0;
    if (!map_ok(m)) return;
    memset(M.file, 0xFF, 0x10000);
    unsigned n = unpack(g_rom[0xE19B + m] + 0xB2, 0);
    M.world = m == 1; M.flow = m >= 0x1F && m <= 0x21;
    if (!M.world) unpack(g_rom[0xE140 + M.file[8]] + 0xB1, n);
    unsigned c = fw(0x38), kind = fw(0x3E), p = c + 0x2A, at[8];
    if (kind >= 0x3376) p += 0x10;
    if (kind >= 0x3276) p += 0x80;
    if (kind >= 0x3376) p += 1 + 5 * M.file[p & 0xFFFF];
    for (int i = 0; i < 8; i++) { at[i] = p; p += (unsigned)size[i] * M.file[(c + (unsigned)i) & 0xFFFF]; }
    M.people = (int)at[2]; M.npeople = M.file[c + 2]; M.trigs = (int)at[3]; M.ntrigs = M.file[c + 3];
    M.w = (int)fw(0x12); M.h = (int)fw(0x14);
    if (M.w * M.h > WMAX || !M.w || !M.h) { M.w = M.h = 0; return; }
    M.size = M.w * M.h; M.two = 0;
    int bridges = M.file[(c + 5) & 0xFFFF];
    for (int i = 0; i < M.file[c + 1]; i++) if (M.file[(at[1] + 6 * (unsigned)i) & 0xFFFF] == 1) M.two = 1;
    if (bridges) M.two = 1;
    if (M.world || M.size * 2 > WMAX) M.two = 0;
    unsigned def = fw(0x24), group = def + 9 * fw(0x1E), layer = fw(0x28), own = fw(0x1E), pair = 0;
    if (!M.world) { const u8 *t = &g_rom[0xE14B + 3 * M.file[8]]; pair = (unsigned)(t[2] & 0x1F) * 0x8000 + ((t[0] | (unsigned)t[1] << 8) & 0x7FFF); }
    for (int y = 0; y < M.h; y++) for (int x = 0; x < M.w; x++) {
        unsigned b;
        if (M.world) b = M.file[(group + (fw(layer + ((unsigned)(y >> 1) * (unsigned)(M.w >> 1) + (unsigned)(x >> 1)) * 2) & 0xFFF) * 4 + (y & 1) * 2 + (x & 1)) & 0xFFFF];
        else b = fw(layer + ((unsigned)y * (unsigned)M.w + (unsigned)x) * 2) & 0x3FF;
        if (!M.world && b >= own) {                                     // two pictures in one number: the ground and what is above it
            const u8 *t = &g_rom[pair + (b - own) * 4]; b = (t[0] | (unsigned)t[1] << 8) & 0x3FF;
            if (M.two) M.attr[M.size + y * M.w + x] = M.file[(def + ((t[2] | (unsigned)t[3] << 8) & 0x3FF) * 9 + 8) & 0xFFFF];
        } else if (M.two) M.attr[M.size + y * M.w + x] = 0;
        M.attr[y * M.w + x] = current(M.file[(def + b * 9 + 8) & 0xFFFF], fw(def + b * 9));
    }
    if (M.two) {
        memset(M.turn, 0, (size_t)M.size);
        for (int i = 0; i < bridges; i++) {
            unsigned e = at[5] + 9 * (unsigned)i;
            for (unsigned y = fw(e + 3); y < fw(e + 7) && y < (unsigned)M.h; y++) for (unsigned x = fw(e + 1); x < fw(e + 5) && x < (unsigned)M.w; x++) M.turn[y * (unsigned)M.w + x] = M.file[e & 0xFFFF] ? 1 : 2;
        }
    }
    guards();
    M.sky = 0; for (int i = 0; i < M.size; i++) M.sky += (M.attr[i] & 0x20) != 0;
    M.sky = M.sky > 1000 || m == 0x5C || m == 0x55;
    memset(M.doorat, 0, (size_t)(M.w * M.h));
    for (int i = 0; i < M.file[c] && M.ndoors < 120; i++) {
        unsigned e = at[0] + 12 * (unsigned)i; Door *d = &M.door[M.ndoors];
        *d = (Door){ M.file[e] & 0x80 ? 2 : 0, M.file[e + 2] ? M.file[e + 2] : (u8)m, M.file[e] & 0x7F, (u16)fw(e + 4), (u16)fw(e + 6), (u16)fw(e + 8), (u16)fw(e + 10) };
        M.ndoors++;
    }
    for (unsigned i = 0; i < sizeof LINK / sizeof *LINK; i++) if (LINK[i][0] == m && LINK[i][1] < M.ntrigs) {
        unsigned e = at[3] + 12u * LINK[i][1];
        if (M.ndoors < 126) M.door[M.ndoors++] = (Door){ m == 0x77 ? 5 : 1, LINK[i][2], LINK[i][3], (u16)fw(e + 4), (u16)fw(e + 6), (u16)fw(e + 8), (u16)fw(e + 10) };
    }
    for (int i = 0; i < M.ndoors; i++) for (int y = M.door[i].y0; y < M.door[i].y1 && y < M.h; y++) for (int x = M.door[i].x0; x < M.door[i].x1 && x < M.w; x++)
        if (!M.doorat[y * M.w + x] && !(M.door[i].flags & 2)) M.doorat[y * M.w + x] = (u8)(i + 1);
    if (m == 1) for (int i = 0; i < M.ndoors; i++) {                    // some places on the world map lie under solid rock and are never used (4F comes up late in the story)
        Door *d = &M.door[i]; int solid = d->dest != 0x4F;
        for (int y = d->y0; y < d->y1; y++) for (int x = d->x0; x < d->x1; x++) if ((M.attr[y * M.w + x] & 0x1F) != 15) solid = 0;
        if (solid) d->dest = 0xFF;
    }
    M.nents = M.file[c + 1] > 127 ? 127 : M.file[c + 1];
    for (int i = 0; i < M.nents; i++) { M.ex[i] = (u16)fw(at[1] + 6 * (unsigned)i + 2); M.ey[i] = (u16)fw(at[1] + 6 * (unsigned)i + 4); M.el[i] = M.file[(at[1] + 6 * (unsigned)i) & 0xFFFF] == 1; }
}
// Price from x, y to every block (back = 0), or from every block to x, y (back = 1). Doors end a walk.
// ship: water costs nothing; fly: nothing stops the party (world map)
static int ship, fly;
static int travel;                              // now, on the world map: 0 on foot, 1 in the ship, 2 in the air
static const struct { u8 bit; signed char x, y; } DIR[4] = { { 1, 1, 0 }, { 2, -1, 0 }, { 4, 0, 1 }, { 8, 0, -1 } };
static int go_qb, go_wb, nowall;                 // nowall: the flood stays on free ground
static void go(int n, u32 d, int shut) {
    if (!shut) { if (M.dist[n] > d + 1 && go_qb < WMAX) { M.dist[n] = d + 1; M.queue[go_qb++] = (u32)n; } }
    else if (!nowall && M.dist[n] > d + WALL && go_wb < WMAX) { M.dist[n] = d + WALL; M.next[go_wb++] = (u32)n; }
}
static int storey(int p, int l) { return M.two ? M.turn[p] ? M.turn[p] - 1 : l : 0; }          // after stepping on block p
#define STORM(x, y) ((x) >= 79 && (x) <= 98 && (y) >= 33 && (y) <= 46)     // around the Glasdar tower the wind turns the ship back
static int is_shut(int p, int l, int k) {
    int a = M.attr[p + l * M.size];
    if (M.map == 0x4F && travel == 2) return p / M.w == 52 || p / M.w == 69 || p % M.w == 9 || p % M.w == 36;
    if (M.world && travel == 2 && STORM(p % M.w, p / M.w)) return 1;
    return M.world ? travel == 2 || (travel && a & 0x10) ? 0 : a & DIR[k].bit : a & (DIR[k].bit | (M.sky ? 0x20 : 0));
}
static int ashore(int p, int n) { return M.world && travel == 1 && M.attr[n] & 0x10 && !(M.attr[p] & 0x10); }     // the ship stays where the party left it
static void flood(int sx, int sy, int up, int back) {
    int w = M.w, h = M.h, start = sy * w + sx, qa = 0, wa = 0; u32 *q = M.queue, *wq = M.next;
    memset(M.dist, 0xFF, (size_t)(M.size << M.two) * 4);
    go_qb = go_wb = 0;
    if (sx < 0 || sy < 0 || sx >= w || sy >= h) return;
    if (!back) up = storey(start, up);              // the game changes the storey a moment after the step
    for (int l = 0; l <= M.two; l++) if (back || l == (up && M.two)) { q[go_qb++] = (u32)(start + l * M.size); M.dist[start + l * M.size] = 0; }
    while (qa < go_qb || wa < go_wb) {          // two queues, both in order: free steps, steps through a wall
        int s = (int)(qa < go_qb && (wa == go_wb || M.dist[q[qa]] <= M.dist[wq[wa]]) ? q[qa++] : wq[wa++]);
        int l = s >= M.size, p = s - l * M.size, x = p % w, y = p / w; u32 d = M.dist[s];
        if (p != start && (M.doorat[p] || (l && (M.attr[s] & 15) == 15))) continue;      // nothing leads on through a wall of the upper storey: behind it is only air
        for (int k = 0; k < 4; k++) {
            int a = back ? x - DIR[k].x : x + DIR[k].x, b = back ? y - DIR[k].y : y + DIR[k].y, n = b * w + a;
            if (a < 0 || b < 0 || a >= w || b >= h) continue;
            if (M.flow && (back ? CARRIED(n, k) : CARRIED(p, k))) continue;
            if (!back) go(n + storey(n, l) * M.size, d, is_shut(n, l, k) || ashore(p, n));
            else for (int f = 0; f <= M.two; f++) if (storey(p, f) == l) go(n + f * M.size, d, is_shut(p, f, k));
        }
    }
}
static u32 dist_at(int x, int y) {
    u32 a = M.dist[y * M.w + x]; if (M.two && M.dist[M.size + y * M.w + x] < a) a = M.dist[M.size + y * M.w + x];
    return a;
}
// price to walk to door i after flood(from the party), and the block of the door to walk to
static u32 door_price(int i, int *bx, int *by) {
    const Door *d = &M.door[i]; u32 best = FAR_AWAY;
    for (int y = d->y0; y < d->y1 && y < M.h; y++) for (int x = d->x0; x < d->x1 && x < M.w; x++) {
        u32 c = dist_at(x, y); if (!c) c = 2;
        if (c < best) { best = c; if (bx) { *bx = x; *by = y; } }
    }
    return best == FAR_AWAY ? best : best + (d->flags & 2 ? 2 * WALL : 0) + (d->flags & 4 ? 8 * WALL : 0);
}

// ---- the whole game's doors: a node for each place a door leads to, an edge for each door that can be reached from there
typedef struct { u32 to : 12, price : 20; } Edge;
#define MAXNODE 1700
#define MAXEDGE 120000
// Pass 0 looks only at ways over free ground: a tenth of the work, and enough nearly everywhere. Pass 1 adds the ways through walls (things
// that the story opens). pass: the one being made; have: how many are finished; until then nothing (have 0) or only free ways (1) are known.
static struct { int maps_seen, maps_done, ent, nnode, nedge, pass, have; u32 work; u16 first[MAPS + 1]; u8 nmap[MAPS]; u32 at[2][MAXNODE + 1]; Edge *edge[2]; u32 *cost; } G;
#define FREEEDGE 20000
static int node_of(int map, int ent) { return map_ok(map) && ent < G.nmap[map] ? G.first[map] + ent : -1; }
// one map at a time, so that the picture does not wait for it; 1 when a pass is done
static int graph_step(void) {
    if (G.pass > 1) return 1;
    if (!G.cost) {
        G.edge[0] = malloc(FREEEDGE * sizeof(Edge)); G.edge[1] = malloc(MAXEDGE * sizeof(Edge)); G.cost = malloc(MAXNODE * 4);
        if (!G.edge[0] || !G.edge[1] || !G.cost) { free(G.edge[0]); free(G.edge[1]); free(G.cost); G.cost = NULL; G.work += 1000000; return 0; }
    }
    if (G.maps_seen < MAPS) {                       // first count the places a door can lead to
        int m = G.maps_seen++; map_load(m); G.work += 4000;
        G.first[m] = (u16)G.nnode; G.nmap[m] = (u8)M.nents; if (G.nnode + M.nents < MAXNODE) G.nnode += M.nents; else G.nmap[m] = 0;
        G.first[MAPS] = (u16)G.nnode;
        return 0;
    }
    int free_only = !G.pass, most = free_only ? FREEEDGE : MAXEDGE; Edge *edge = G.edge[G.pass]; u32 *from = G.at[G.pass];
    if (G.maps_done == MAPS) { from[G.nnode] = (u32)G.nedge; G.have = ++G.pass; G.maps_done = G.ent = G.nedge = 0; return 1; }
    int m = G.maps_done, e = G.ent; u32 until = G.work + 50000; if (M.map != m) G.work += 4000; map_load(m);
    for (; e < G.nmap[m]; e++) {
        if (G.work >= until) { G.ent = e; return 0; }    // a large map: the rest next time
        from[G.first[m] + e] = (u32)G.nedge;
        if (m == 1) continue;                       // the world has its own rule, see world_price
        int same = -1; for (int k = 0; k < e; k++) if (M.ex[k] == M.ex[e] && M.ey[k] == M.ey[e] && M.el[k] == M.el[e]) { same = k; break; }
        if (same >= 0) {
            u32 a = from[G.first[m] + same], b = from[G.first[m] + same + 1];
            for (; a < b && G.nedge < most; a++) edge[G.nedge++] = edge[a];
            continue;
        }
        nowall = free_only; flood(M.ex[e], M.ey[e], M.el[e], 0); nowall = 0; G.work += free_only ? (u32)(go_qb + M.size / 16) : (u32)(M.w * M.h);
        for (int i = 0; i < M.ndoors && G.nedge < most; i++) {
            int to = node_of(M.door[i].dest, M.door[i].ent); u32 c = door_price(i, NULL, NULL);
            if (to < 0 || c == FAR_AWAY || (free_only && c >= WALL)) continue;
            edge[G.nedge++] = (Edge){ (u32)to, c > 0xFFFFF ? 0xFFFFF : c };
        }
    }
    G.maps_done++; G.ent = 0;
    return 0;
}

// ---- the world map: which piece of land each block belongs to, so that far ways need no walk over 80000 blocks
static struct { u8 *land; u8 coast[256]; int ready; } L;
#define SEA 255                                 // the sea; lakes that the ship can reach by diving are 254 and down
#define WATERS 7
#define FIRM(l) ((l) && (l) <= SEA - WATERS)    // a piece of land, not water
static void world_lands(void) {                 // needs the world loaded
    int n = 0, size = M.w * M.h; u32 *q = M.queue;
    if (!L.land) L.land = malloc(WMAX);
    if (!L.land) return;
    memset(L.land, 0, (size_t)size); memset(L.coast, 0, sizeof L.coast);
    int lake = 0, big[WATERS] = { 0 }, id[WATERS] = { 0 };          // the largest waters, first the sea; the ship comes to the others only through a cave
    memset(M.dist, 0, (size_t)size * 4);
    for (int s = 0; s < size; s++) if (M.attr[s] & 0x10 && !M.dist[s]) {
        int nq = 0; q[nq++] = (u32)s; M.dist[s] = (u32)++lake;
        for (int i = 0; i < nq; i++) for (int k = 0; k < 4; k++) {
            int p = (int)q[i], a = p % M.w + DIR[k].x, b = p / M.w + DIR[k].y, t = b * M.w + a;
            if (a >= 0 && b >= 0 && a < M.w && b < M.h && M.attr[t] & 0x10 && !M.dist[t]) { M.dist[t] = (u32)lake; q[nq++] = (u32)t; }
        }
        for (int w = 0; w < WATERS; w++) if (nq > big[w]) {
            for (int j = WATERS - 1; j > w; j--) { big[j] = big[j - 1]; id[j] = id[j - 1]; }
            big[w] = nq; id[w] = lake; break;
        }
    }
    for (int s = 0; s < size; s++) for (int w = 0; M.dist[s] && w < WATERS; w++) if (M.dist[s] == (u32)id[w]) L.land[s] = (u8)(SEA - w);
    for (int w = 0; w < WATERS; w++) L.coast[SEA - w] = (u8)(1 << w);          // coast: the waters that a land touches
    for (int s = 0; s < size; s++) {
        if (L.land[s] || (M.attr[s] & 0x10) || (M.attr[s] & 15) == 15 || M.doorat[s]) continue;            // the lost forest and some caves part the land
        if (n < SEA - WATERS) n++;
        int nq = 0; q[nq++] = (u32)s; L.land[s] = (u8)n;
        for (int i = 0; i < nq; i++) {
            int p = (int)q[i], x = p % M.w, y = p / M.w;
            for (int k = 0; k < 4; k++) {
                int a = x + (k == 0) - (k == 1), b = y + (k == 2) - (k == 3), t = b * M.w + a;
                if (a < 0 || b < 0 || a >= M.w || b >= M.h) continue;
                if (L.land[t] > SEA - WATERS) L.coast[n] |= L.coast[L.land[t]];
                if (!L.land[t] && !(M.attr[t] & (0x10 | DIR[k].bit)) && !(M.attr[p] & DIR[k ^ 1].bit) && (M.attr[t] & 15) != 15 && !M.doorat[t]) { L.land[t] = (u8)n; q[nq++] = (u32)t; }
            }
        }
    }
    L.ready = 1;
}
static int land_at(int x, int y) {
    static const signed char near9[9][2] = { { 0, 0 }, { 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 }, { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } };
    for (int k = 0; k < 9; k++) {
        int a = x + near9[k][0], b = y + near9[k][1];
        if (a >= 0 && b >= 0 && a < 320 && b < 256 && FIRM(L.land[b * 320 + a])) return L.land[b * 320 + a];
    }
    return 0;
}
// the lands a place touches: a place to step off from, or (door) all sides of the door around it
static struct { u16 n; u16 x[256], y[256]; Door d[256]; u16 nd; } wd;     // the world's doors and entrances, kept
typedef struct { u32 key; u8 l[4]; } Sides;
static const u8 *sides(int x, int y, int door) {
    static Sides t[1024]; u32 key = (u32)((y * 320 + x) * 2 + door) + 1; Sides *e = &t[(key * 2654435761u) >> 22];
    if (e->key == key) return e->l;
    e->key = key; memset(e->l, 0, 4);
    int x0 = x, y0 = y, x1 = x + 1, y1 = y + 1, n = 0;
    if (L.land[y * 320 + x]) { e->l[n++] = L.land[y * 320 + x]; if (FIRM(e->l[0])) return e->l; }
    for (int k = 0; door && k < wd.nd; k++) if (x >= wd.d[k].x0 && x < wd.d[k].x1 && y >= wd.d[k].y0 && y < wd.d[k].y1) { x0 = wd.d[k].x0; y0 = wd.d[k].y0; x1 = wd.d[k].x1; y1 = wd.d[k].y1; break; }
    for (int b = y0 - 1; b <= y1; b++) for (int a = x0 - 1; a <= x1; a++) {
        if ((a < x0 || a >= x1) == (b < y0 || b >= y1) || a < 0 || b < 0 || a >= 320 || b >= 256) continue;     // the blocks beside it, not the corners
        int l = L.land[b * 320 + a], k = 0; if (!l) continue;
        while (k < n && e->l[k] != l) k++;
        if (k == n && n < 4) e->l[n++] = (u8)l;
    }
    if (!n) e->l[0] = (u8)land_at(x, y);
    return e->l;
}
static u32 world_price(int x0, int y0, int x1, int y1) {
    u32 d = (u32)(abs(x1 - x0) + abs(y1 - y0)) + 1;
    int sail = ship; if (fly) { if (!STORM(x0, y0) && !STORM(x1, y1)) return d / 8 + 200; sail = 0; }     // far flights are cheap: a cave is no shortcut, the ship would stay behind
    const u8 *a = sides(x0, y0, 0); int coast = 0, shore = 0; u8 from[4]; memcpy(from, a, 4);
    const u8 *b = sides(x1, y1, 1);
    for (int i = 0; i < 4; i++) { if (FIRM(from[i])) for (int k = 0; k < 4; k++) if (b[k] == from[i]) return d; if (from[i]) coast |= L.coast[from[i]]; if (b[i]) shore |= L.coast[b[i]]; }
    if (sail && coast & shore) return d / 8 + 200;
    return d * 8 + 4 * WALL;                    // no way on foot that we know of
}

// ---- where to go
// Works out for every door of the game how far the goal is behind it. Needs the finished list of doors.
static void keep_world(void) {
    map_load(1); world_lands();
    wd.n = (u16)M.nents; for (int i = 0; i < M.nents; i++) { wd.x[i] = M.ex[i]; wd.y[i] = M.ey[i]; }
    wd.nd = (u16)M.ndoors; memcpy(wd.d, M.door, sizeof(Door) * (size_t)M.ndoors);
}
static u32 plus(u32 a, u32 b) { return a == FAR_AWAY || b == FAR_AWAY ? FAR_AWAY : a + b + 1; }
static u32 goal_wall;                           // a chest or a person fills the block of the goal itself
static void aim(int gm, int gx, int gy) {
    const u32 *from = G.at[G.have - 1]; const Edge *edge = G.edge[G.have - 1];
    for (int i = 0; i < G.nnode; i++) G.cost[i] = FAR_AWAY;
    goal_wall = 0;
    if (gm == 1) for (int i = 0; i < G.nmap[1]; i++) G.cost[G.first[1] + i] = world_price(wd.x[i], wd.y[i], gx, gy);
    else {
        map_load(gm); goal_wall = gx < M.w && gy < M.h && (M.attr[gy * M.w + gx] & 15) == 15 ? WALL : 0; flood(gx, gy, 0, 1);
        for (int i = 0; i < G.nmap[gm]; i++) if (M.ey[i] < M.h && M.ex[i] < M.w) G.cost[G.first[gm] + i] = M.dist[M.ey[i] * M.w + M.ex[i] + (M.el[i] && M.two) * M.size];
    }
    for (int round = 0, change = 1; change && round < 60; round++) {
        change = 0;
        for (int i = 0; i < G.nnode; i++) {
            if (i == G.first[1]) i += G.nmap[1];
            if (i >= G.nnode) break;
            u32 best = G.cost[i];
            for (u32 e = from[i]; e < from[i + 1]; e++) { u32 c = plus(edge[e].price, G.cost[edge[e].to]); if (c < best) best = c; }
            if (best < G.cost[i]) { G.cost[i] = best; change = 1; }
        }
        u32 behind[128];
        for (int k = 0; k < wd.nd; k++) { int t = node_of(wd.d[k].dest, wd.d[k].ent); behind[k] = t < 0 ? FAR_AWAY : G.cost[t]; }
        for (int i = 0; i < G.nmap[1]; i++) {
            u32 best = G.cost[G.first[1] + i];
            for (int k = 0; k < wd.nd; k++) if (behind[k] < best) { u32 c = plus(world_price(wd.x[i], wd.y[i], wd.d[k].x0, wd.d[k].y0), behind[k]); if (c < best) best = c; }
            if (best < G.cost[G.first[1] + i]) { G.cost[G.first[1] + i] = best; change = 1; }
        }
    }
}
// Somebody who stands closed in behind a counter: the place in front of the counter, from where one talks to them
static int goal_talk;                           // somebody stands at the goal
static void front(int m, int *x, int *y) {
    goal_talk = 0; map_load(m); if (*x >= M.w || *y >= M.h) return;
    for (int i = 0; i < M.npeople; i++) { unsigned e = (unsigned)M.people + 14 * (unsigned)i; if (abs((int)fw(e + 2) - *x) + abs((int)fw(e + 4) - *y) < 2) goal_talk = 1; }
    if (m == 1) return;
    flood(*x, *y, 0, 1);
    for (int i = 0; i < M.ndoors; i++) if (door_price(i, NULL, NULL) < WALL) return;
    for (int i = 0; i < M.nents; i++) if (M.ex[i] < M.w && M.ey[i] < M.h && dist_at(M.ex[i], M.ey[i]) < WALL) return;
    static const u8 order[4] = { 2, 0, 1, 3 };
    for (int i = 0; i < 4; i++) {
        int k = order[i], a = *x + 2 * DIR[k].x, b = *y + 2 * DIR[k].y; if (a < 0 || b < 0 || a >= M.w || b >= M.h) continue;
        if ((M.attr[(*y + DIR[k].y) * M.w + *x + DIR[k].x] & 0x4F) == 0x4F && (M.attr[b * M.w + a] & 15) != 15) { *x = a; *y = b; return; }
    }
}
// the price from a place on the world map to the goal of the last aim()
static u32 world_best(int x, int y, int gm, int gx, int gy) {
    u32 best = gm == 1 ? world_price(x, y, gx, gy) : FAR_AWAY;
    for (int k = 0; k < wd.nd; k++) { int t = node_of(wd.d[k].dest, wd.d[k].ent); if (t < 0) continue; u32 c = plus(world_price(x, y, wd.d[k].x0, wd.d[k].y0), G.cost[t]); if (c < best) best = c; }
    return best;
}
// From x, y on map m (loaded): the block to walk to. 1 = the goal itself, 2 = a door, 0 = no idea
static u32 chosen;                              // the price of what choose() picked
static int choose(int m, int x, int y, int up, int gm, int gx, int gy, int *tx, int *ty, int *door) {
    u32 best = FAR_AWAY; int kind = 0;
    if (!M.world) flood(x, y, up, 0);             // the world map has its own prices
    if (m == gm && gx < M.w && gy < M.h) {
        best = M.world ? world_price(x, y, gx, gy) : dist_at(gx, gy);        // the same prices as in aim(), or the way would change on the road
        if (best != FAR_AWAY) { kind = 1; *tx = gx; *ty = gy; }
    }
    for (int i = 0; i < M.ndoors; i++) {
        int t = node_of(M.door[i].dest, M.door[i].ent), bx = M.door[i].x0, by = M.door[i].y0; if (t < 0 || G.cost[t] == FAR_AWAY) continue;
        if (m == 0x4F && travel == 2 && by != 50) continue;    // the ship cannot fly over to the northern part
        if (M.world) {                                          // a town or a cave: the middle of it, if one can walk there
            const Door *d = &M.door[i]; int far = 99, cx = (d->x0 + d->x1 - 1) / 2, cy = d->y1 - 1;
            for (int b = d->y0; b < d->y1; b++) for (int a = d->x0; a < d->x1; a++) { int f = abs(a - cx) + abs(b - cy) + ((M.attr[b * M.w + a] & 15) == 15) * 50; if (f < far) { far = f; bx = a; by = b; } }
        }
        u32 c = M.world ? world_price(x, y, M.door[i].x0, M.door[i].y0) : door_price(i, &bx, &by);      // the price as in aim(), but walk to the nearest block of the place
        c = plus(c, G.cost[t]);
        if (c < best) { best = c; kind = 2; *tx = bx; *ty = by; *door = i; }
    }
    chosen = best;
    if (G.have == 1 && best >= WALL + goal_wall) return 0;      // the ways through walls are not known yet, do not guess
    return kind;
}
// The way of the last flood, backwards: *at is a place in M.dist (see way_end); 0 at the start or where the walk did not get
static int way_end(int x, int y) { int p = y * M.w + x; return M.two && M.dist[p + M.size] < M.dist[p] ? p + M.size : p; }
static int step_back(int *at) {
    int s = *at, l = s >= M.size, p = s - l * M.size, x = p % M.w, y = p / M.w; u32 d = M.dist[s];
    if (d == FAR_AWAY || !d) return 0;
    for (int k = 0; k < 4; k++) {
        int a = x - DIR[k].x, b = y - DIR[k].y, n = b * M.w + a; if (a < 0 || b < 0 || a >= M.w || b >= M.h || (M.flow && CARRIED(n, k))) continue;
        for (int f = 0; f <= M.two; f++) if (storey(p, f) == l && !((M.doorat[n] || (f && (M.attr[n + M.size] & 15) == 15)) && M.dist[n + f * M.size]) && M.dist[n + f * M.size] != FAR_AWAY
            && M.dist[n + f * M.size] + (is_shut(p, f, k) || ashore(n, p) ? WALL : 1) == d) { *at = n + f * M.size; return 1; }
    }
    return 0;
}

static int map_of(int node) { int m = 0; while (m < MAPS - 1 && G.first[m + 1] <= node) m++; return m; }
// Goes on along the way that choose() picked, from door i of map m to the goal of the last aim(): the first switch that stands
// wrong for it, or 0. on() tells the state of a story flag.
static int wrong_switch(int m, int i, int (*on)(int)) {
    int n = node_of(M.door[i].dest, M.door[i].ent);
    for (int far = 0; n >= 0 && far < 80; far++) {
        int to = map_of(n);
        for (unsigned k = 0; k < sizeof NEED / sizeof *NEED; k++)
            if (NEED[k][0] == m && NEED[k][1] == to && NEED[k][2] == n - G.first[to] && on(NEED[k][3]) != NEED[k][4]) {
                int f = NEED[k][3]; if (f == 0xF3) while (f > 0xF0 && !on(f - 1)) f--;      // one after the other
                if (f == 0xA0) {                        // the pirates' four plates in their order, then the block before the door (it also lifts wrong ones)
                    static const u8 step[4] = { 0xF4, 0xF5, 0xF6, 0xF7 }, down[4] = { 0xF0, 0xF3, 0xF2, 0xF1 };
                    int k = 0; while (k < 4 && on(step[k])) k++;
                    if (k < 4) { f = step[k]; for (int j = k; j < 4; j++) if (on(down[j])) f = 0xA0; }
                }
                return f;
            }
        u32 best = FAR_AWAY; int next = -1; m = to;
        if (m == 1) { int e = n - G.first[1]; for (int k = 0; k < wd.nd; k++) { int t = node_of(wd.d[k].dest, wd.d[k].ent); if (t < 0) continue; u32 c = plus(world_price(wd.x[e], wd.y[e], wd.d[k].x0, wd.d[k].y0), G.cost[t]); if (c < best) { best = c; next = t; } } }
        else { const u32 *from = G.at[G.have - 1]; const Edge *edge = G.edge[G.have - 1]; for (u32 e = from[n]; e < from[n + 1]; e++) { u32 c = plus(edge[e].price, G.cost[edge[e].to]); if (c < best) { best = c; next = (int)edge[e].to; } } }
        if (best > G.cost[n]) break;                // the goal is on this map
        n = next;
    }
    return 0;
}
#endif
