// Lufia: a map of where the party is with the party beside it (the enemies during a battle), where to go next, and the items.
// Everything here only reads the game's memory and the player's own ROM; no picture, name or map is in here.
// Where things are in RAM (found in the USA ROM):
//   0548 = 3 in battle, 2 in the menu        077F map number        07FF / 0802 leader x / y in tiles
//   14B6 names, 6 each        14CE party size        14CF gold (3 bytes)        14D2 who stands in each place
//   0CE9 which figure each of the four is (0-3 the heroes, 4-7 the party of the opening)
//   14F7 items: number, count 156F levels            157B state of each: 02 stone, 20 down, others an illness
//   157F HP, 1587 MP, 16E0 most HP, 16E8 most MP (words)
//   0799, 07A2 ways out of the map: how many, address in bank 7F
//   0054 ground layer, 0064 upper layer: address in bank 7F, width, height        0081 set on the world map
//   0075 = 1 while the party walks on the upper layer (bridges)
//   0094 = FF while a story text is up; 0D3C is negative while the player chooses an answer in it
//   0D26, 07B4 a script waits for time / for a movement        0D9E a scene that START skips by itself
//   004D 16 dot blocks: 4 tile words and a byte each            004F 32 dot blocks: 4 block numbers each
//   137A eight enemies, FF = none or beaten        E500 their records, 80 each: name, 42: HP
//   1296 story flags        12B6 chests opened (story.h)
#include <stdlib.h>
#include "rpg.h"

typedef struct { int hp, mhp, mp, mmp, level, state, who; char name[8]; } Member;
typedef struct { int n; Member m[4]; unsigned gold; int map; char place[20]; } Status;

#define R8(a)  (pram[a])
#define R16(a) ((unsigned)(pram[a] | pram[(a) + 1] << 8))
#define ABOARD (R8(0x78F) && R8(0x78F) != 0xFF ? 0xA0 : 0)      // in the ship, its own record says where the party is
static u8 bank7f(unsigned a) { return pram[0x10000 | (a & 0xFFFF)]; }
static unsigned bank7f16(unsigned a) { return bank7f(a) | (unsigned)bank7f(a + 1) << 8; }
#define ROM16(o) ((unsigned)(g_rom[o] | g_rom[(o) + 1] << 8))
// in the ROM: tables of 2-byte pointers, and the town that each map belongs to
#define ITEM_PTR  0x55800u
#define PLACE_PTR 0x0E84Eu
#define PLACE_OF  0x0E93Eu

// ------------------------------------------------------------------ party
static int looks_running(void) {
    int n = R8(0x14CE);
    if (n < 1 || n > 4 || R8(0x77F) > 0x9C) return 0;
    for (int i = 0; i < n; i++) {
        int c = R8(0x14D2 + i);
        if (c > 3 || !R16(0x16E0 + c * 2) || R16(0x16E0 + c * 2) > 999 || !R8(0x156F + c) || R8(0x156F + c) > 99) return 0;
    }
    return 1;
}
// The game itself has names only for its towns. The other places, in our own words
static const struct { u8 map; const char *name; } NAMES[] = {
    { 0x07, "Alekia castle" }, { 0x09, "Treck cave" }, { 0x0F, "Medan cave" }, { 0x13, "Ranqs cave" }, { 0x14, "Ranqs cave" }, { 0x17, "Letter tower" },
    { 0x18, "Monster's cave" }, { 0x19, "Belgen cave" }, { 0x1A, "Dais cave" }, { 0x1B, "Monster's cave" }, { 0x1D, "Elf's house" }, { 0x1F, "Under the sea" },
    { 0x20, "Under the sea" }, { 0x21, "Under the sea" }, { 0x23, "Under the sea" }, { 0x24, "North-west cave" }, { 0x26, "Linze cave" }, { 0x27, "Medan mine" },
    { 0x2A, "Tower of Light" }, { 0x2B, "Shrine" }, { 0x2C, "Arus cave" }, { 0x2E, "Tower of Grief" }, { 0x2F, "Countryside" }, { 0x31, "Herat castle" }, { 0x32, "Herat cave" },
    { 0x33, "Alumina cave" }, { 0x34, "Alumina cave" }, { 0x36, "Shaia Lab 3" }, { 0x37, "Far west cave" }, { 0x38, "Western cave" }, { 0x39, "Loire cave" },
    { 0x3A, "Shrine" }, { 0x3B, "Shrine" }, { 0x3C, "Pirate tower" }, { 0x3D, "Under the sea" }, { 0x42, "Oil cave" }, { 0x43, "Oil cave" }, { 0x44, "Oil cave" },
    { 0x48, "North-west cave" }, { 0x4C, "Glasdar cave" }, { 0x4D, "Glasdar cave" }, { 0x4F, "Doom Island" }, { 0x55, "Glasdar tower" }, { 0x56, "Glasdar tower" },
    { 0x59, "Glasdar tower" }, { 0x5A, "Glasdar tower" }, { 0x5C, "Glasdar tower" }, { 0x64, "Sheran cave" }, { 0x66, "Medan castle" }, { 0x73, "Western cave" },
    { 0x75, "Sheran castle" }, { 0x77, "Shrine" }, { 0x78, "Kirof cave" }, { 0x79, "Kirof cave" }, { 0x7A, "Kirof cave" }, { 0x7B, "Lost forest" },
    { 0x7C, "Green Tower" }, { 0x7D, "Red Tower" }, { 0x7E, "Blue Tower" }, { 0x80, "Odel castle" }, { 0x81, "Shrine" }, { 0x82, "Odel cave" },
    { 0x83, "Odel cave" }, { 0x84, "Shaia Lab 1" }, { 0x87, "Old Cave" }, { 0x88, "Old Cave" }, { 0x89, "Old Cave" }, { 0x8A, "Old Cave" }, { 0x8B, "Old Cave" },
    { 0x8C, "Old Cave" }, { 0x8D, "Old Cave" }, { 0x8E, "Old Cave" }, { 0x8F, "Old Cave" }, { 0x90, "Glasdar cave" }, { 0x91, "Under the sea" },
    { 0x92, "Under the sea" }, { 0x98, "Ring Island" }, { 0x99, "Ring Island" }, { 0x9A, "Ring Island" },
};
static int read_status(Status *s) {
    memset(s, 0, sizeof *s);
    if (!looks_running()) return 0;
    s->n = R8(0x14CE);
    for (int i = 0; i < s->n; i++) {
        int c = R8(0x14D2 + i);
        Member *m = &s->m[i];
        memcpy(m->name, &pram[0x14B6 + c * 6], 6);
        m->level = R8(0x156F + c); m->state = R8(0x157B + c); m->who = R8(0xCE9) == 4 ? c + 4 : c;
        m->hp = (int)R16(0x157F + c * 2); m->mhp = (int)R16(0x16E0 + c * 2);
        m->mp = (int)R16(0x1587 + c * 2); m->mmp = (int)R16(0x16E8 + c * 2);
    }
    s->gold = R16(0x14CF) | (unsigned)R8(0x14D1) << 16;
    s->map = R8(0x77F);
    int t = g_rom[PLACE_OF + s->map];
    if (s->map == 1) strcpy(s->place, "World map");
    else if (s->map >= 0x93 && s->map <= 0x9B) strcpy(s->place, "Fortress");
    else if (t > 0 && t < 30) {
        unsigned a = ROM16(PLACE_PTR + t * 2), b = ROM16(PLACE_PTR + t * 2 + 2);
        for (int i = 0; a + i < b && i < 11; i++) s->place[i] = (char)g_rom[a + i];
    } else if (t >= 0x80) strcpy(s->place, "Cave");
    for (unsigned i = 0; i < sizeof NAMES / sizeof *NAMES; i++) if (NAMES[i].map == s->map) strcpy(s->place, NAMES[i].name);
    return 1;
}
// ------------------------------------------------------------------ map
// Copies of the ground layer's tiles and the colours, taken on the game's core while the map is on the screen.
static u16 tiles[1024 * 16], colours[128];
static volatile int reading, copy_map = -1, copies;
void panel_tick(void) {
    static int wait, was = -1, dark, loads;
    int m = S.ram[0x548], map = S.ram[0x77F];
    if (loads != snes_loads) { loads = snes_loads; copy_map = was = -1; }                       // a saved game: all is new
    // The number changes before the new map is loaded: until the screen has been dark once, the picture is the old map's
    if (map != was) { dark = was < 0 || P.brightness != 15 || P.forcedBlank ? 0 : 120; was = map; }
    if (P.forcedBlank || P.brightness != 15) dark = 0; else if (dark) { dark--; wait = 0; return; }
    if (m == 2 || m == 3 || P.forcedBlank || P.brightness != 15 || P.mode != 1) { wait = 0; return; }
    if (copy_map != map && wait > 8) wait = 7;         // new map: do not wait for the next round
    if (++wait % 32 != 8 || reading) return;
    for (unsigned a = 0; a < 1024 * 16; a += 1024) memcpy(tiles + a, P.vram + ((P.bgLayer[0].tileAdr + a) & 0x7FFF), 2048);
    memcpy(colours, P.cgram, sizeof colours);
    if (copy_map != map) panel_again = 1;
    copy_map = map; copies++;
}
// A 16 dot block as fine * fine colours (1, 2, 4 or 8 a side), worked out when it is first needed; see = how much of it is not see-through
static u16 cell[1024][64];
static u8 see[1024][64];
static int known[1024], fine, learnt;       // known: the round (learnt) in which a block was looked at
static void learn(int b) {
    unsigned def = R16(0x4D) + (unsigned)b * 9; int n = 16 / fine, step = n > 4 ? 2 : 1;
    known[b] = learnt;
    for (int cy = 0; cy < fine; cy++) for (int cx = 0; cx < fine; cx++) {
        int r = 0, g = 0, bl = 0, k = 0, all = 0;
        for (int y = cy * n; y < cy * n + n; y += step) for (int x = cx * n + (n > 2 ? y / step & 1 : 0); x < cx * n + n; x += n > 2 ? 2 : 1) {
            unsigned t = bank7f16(def + (unsigned)((x >> 3) * 2 + (y >> 3)) * 2), adr = (t & 0x3FF) * 16; int px = t & 0x4000 ? x & 7 : 7 - (x & 7), py = t & 0x8000 ? 7 - (y & 7) : y & 7;
            unsigned p = tiles[adr + (unsigned)py], p2 = tiles[adr + (unsigned)py + 8];
            unsigned c = (p >> px & 1) | (p >> (px + 8) & 1) << 1 | (p2 >> px & 1) << 2 | (p2 >> (px + 8) & 1) << 3;
            all++; if (!c) continue;
            c = colours[(t >> 10 & 7) * 16 + c]; r += c & 31; g += c >> 5 & 31; bl += c >> 10 & 31; k++;
        }
        see[b][cy * fine + cx] = k * 2 >= all;
        cell[b][cy * fine + cx] = k ? (u16)(r / k << 11 | g / k << 6 | bl / k) : 0;
    }
}
static int on_the_map(void) {
    int m = R8(0x548);
    return looks_running() && m != 2 && m != 3 && copy_map == R8(0x77F) && R16(0x56) && R16(0x58);
}
// colour of one quarter (qx, qy count 8 dot tiles) with the upper layer in front
// The ground is unpacked to 7F:0040. A few maps (Fortress) have a small backdrop as the first layer and the ground as the second.
static unsigned ground(void) { return !R8(0x81) && R16(0x54) != 0x40 && R16(0x64) == 0x40 ? 0x64 : 0x54; }
static int block_at(int layer, int x, int y) {
    unsigned rec = layer ? 0x64 : ground();
    if (R8(0x81)) {                     // world map
        unsigned e = bank7f16(R16(rec) + ((unsigned)(y >> 1) * (R16(rec + 2) >> 1) + (unsigned)(x >> 1)) * 2) & 0xFFF;
        return bank7f(R16(0x4F) + e * 4 + (y & 1) * 2 + (x & 1));
    }
    return bank7f16(R16(rec) + ((unsigned)y * R16(rec + 2) + (unsigned)x) * 2) & 0x3FF;
}
// colour of the place cx, cy (fine to a block)
static int layers;                      // the upper layer lies over the ground
static u16 colour_at(int cx, int cy) {
    int x = cx / fine, y = cy / fine, q = cy % fine * fine + cx % fine;
    if (layers) { int t = block_at(1, x, y); if (known[t] != learnt) learn(t); if (see[t][q]) return cell[t][q]; }
    int t = block_at(0, x, y); if (known[t] != learnt) learn(t);
    return cell[t][q];
}
static u16 mix(u16 a, u16 b) { return (u16)(((a & 0xF7DE) >> 1) + ((b & 0xF7DE) >> 1)); }

#include "way.h"
// Many maps are several rooms or caves side by side with nothing between them. Only the piece with the party is shown.
#define PIECE 16384
static u8 piece[PIECE];                 // 1 belongs to it, 2 nothing, 3 another piece
static int bx0, by0, bx1, by1, whole, spread; static u16 empty_colour;
static u16 often[1024]; static int most;    // how many times each block is on the map, and all blocks
static int plain(int x, int y) {        // a solid block of one colour
    int a = bank7f(R16(0x4D) + (unsigned)block_at(0, x, y) * 9 + 8), solid = (a & 15) == 15 || a & 0x20;
    u16 c = colour_at(x * fine, y * fine);
    for (int i = 1; i < fine * fine; i++) { u16 d = colour_at(x * fine + i % fine, y * fine + i / fine); if (abs((d >> 11) - (c >> 11)) + abs((d >> 6 & 31) - (c >> 6 & 31)) + abs((d & 31) - (c & 31)) > 4) return 0; }
    int r = c >> 11, g = c >> 6 & 31, b = c & 31;
    solid |= often[block_at(0, x, y)] > most / 30;                 // some empty blocks can be walked on, if one could get there
    return r + g + b < (solid ? 16 : 6) ? 1 : solid && b > 20 && g > 14 && b >= g && g >= r ? 2 : 0;         // dark, or the sky (water is a deeper blue)
}
static void find_piece(int W, int H) {
    static u16 q[PIECE]; int n = 0, sky = 0, count[3] = { 0 };
    bx0 = by0 = 0; bx1 = W; by1 = H; whole = spread = 1; empty_colour = 0;
    if (R8(0x81) || W * H > PIECE) return;
    memset(often, 0, sizeof often); most = W * H; for (int i = 0; i < W * H; i++) often[block_at(0, i % W, i / W)]++;
    for (int i = 0; i < W * H; i++) { int k = plain(i % W, i / W); piece[i] = k ? 2 : 0; sky += k == 2; if (piece[i] && !count[2]++) empty_colour = colour_at(i % W * fine, i / W * fine); }
    int x = (int)R16(0x7FF + ABOARD), y = (int)R16(0x802 + ABOARD);
    if ((count[2] < W * H / 12 && sky < W * H / 60) || x >= W || y >= H) {                 // no rooms: all but empty lines at its edges
        #define NONE_IN(a, b, n, step) ({ int no = 1; for (int i = 0; i < (n); i++) if (piece[(b) * W + (a) + i * (step)] != 2) { no = 0; break; } no; })
        if (count[2] == W * H) return;
        while (by1 > 1 && NONE_IN(0, by1 - 1, W, 1)) by1--;
        while (by0 < by1 - 1 && NONE_IN(0, by0, W, 1)) by0++;
        while (bx1 > 1 && NONE_IN(bx1 - 1, 0, H, W)) bx1--;
        while (bx0 < bx1 - 1 && NONE_IN(bx0, 0, H, W)) bx0++;
        return;
    }
    whole = 0; bx0 = bx1 = x; by0 = by1 = y;
    // Walk everywhere from the party, then from every other free place; walls belong to the room that is nearest
    static const signed char D[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
    int def = (int)R16(0x4D), start = y * W + x;
    #define FREE(p) (piece[p] == 0 && ((bank7f((unsigned)(def + block_at(0, (p) % W, (p) / W) * 9 + 8)) & 15) != 15 || bank7f((unsigned)(def + block_at(0, (p) % W, (p) / W) * 9 + 8)) & 0x40))
    if (way_init()) {                       // the walk with its bridges
        map_load(R8(0x77F));
        if (M.w == W && M.h == H) {
            nowall = 1; flood(x, y, R8(0x75) == 1, 0); nowall = 0;
            for (int i = 0; i < W * H; i++) if (i != start && (M.dist[i] != FAR_AWAY || (M.two && M.dist[i + W * H] != FAR_AWAY))) { piece[i] = 1; q[n++] = (u16)i; }
        }
    }
    piece[start] = 0;
    int mx0 = W, mx1 = 0, my0 = H, my1 = 0;
    for (int s = -1; s < W * H; s++) {
        int p0 = s < 0 ? start : s, first = s < 0 ? 0 : n, label = s < 0 ? 1 : 3; if (s >= 0 && !FREE(p0)) continue;
        q[n++] = (u16)p0; piece[p0] = (u8)label;
        for (int i = first; i < n; i++) for (int k = 0; k < 4; k++) {
            int a = q[i] % W + D[k][0], b = q[i] / W + D[k][1]; if (a < 0 || b < 0 || a >= W || b >= H || !FREE(b * W + a)) continue;
            piece[b * W + a] = (u8)label; q[n++] = (u16)(b * W + a);
        }
        int rx0 = W, rx1 = 0, ry0 = H, ry1 = 0;
        for (int i = first; i < n; i++) { int a = q[i] % W, b = q[i] / W; if (a < rx0) rx0 = a; if (a > rx1) rx1 = a; if (b < ry0) ry0 = b; if (b > ry1) ry1 = b; }
        if (s < 0) { mx0 = rx0; mx1 = rx1; my0 = ry0; my1 = ry1; }
        else if (sky >= W * H / 60 && rx1 >= mx0 && rx0 <= mx1 && ry1 <= my1 && ry1 >= my0 - 12) for (int i = first; i < n; i++) piece[q[i]] = 1;     // the roofs of a castle one stands before
        if (s >= 0 && n - first < 12) { while (n > first) piece[q[--n]] = 4; }      // too small for a room: some corner behind things
    }
    for (int i = 0; i < W * H; i++) if (piece[i] == 4) piece[i] = 0;
    for (int label = 1; label < 4; label += 2) for (int i = n - 1; i >= 0; i--) if (piece[q[i]] == label)         // three rows of wall over a floor are its room's
        for (int p = q[i] - W, up = 0; up < 3 && p >= 0 && !piece[p]; up++, p -= W) piece[p] = (u8)(label + 4);
    for (int i = 0; i < W * H; i++) if (piece[i] > 4) { piece[i] -= 4; q[n++] = (u16)i; }
    for (int i = 0; i < n; i++) {
        x = q[i] % W; y = q[i] / W; int label = piece[q[i]];
        if (label == 1) { if (x < bx0) bx0 = x; if (x > bx1) bx1 = x; if (y < by0) by0 = y; if (y > by1) by1 = y; }
        for (int b = y - 1; b <= y + 1; b++) for (int a = x - 1; a <= x + 1; a++) if (a >= 0 && b >= 0 && a < W && b < H && !piece[b * W + a]) { piece[b * W + a] = (u8)label; q[n++] = (u16)(b * W + a); }
    }
    bx1++; by1++;
    int in = 0; for (int a = bx0; a < bx1; a++) in += (piece[by0 * W + a] == 1) + (piece[(by1 - 1) * W + a] == 1);
    for (int b = by0; b < by1; b++) in += (piece[b * W + bx0] == 1) + (piece[b * W + bx1 - 1] == 1);
    spread = in * 10 > (bx1 - bx0 + by1 - by0) * 2 * 8;              // a piece of open country: past the edge the edge goes on
}
static int in_piece(int W, int x, int y) { return whole || piece[y * W + x] == 1; }

// The last map drawn stays up in menus, when the game's own map is not in video memory.
static u16 view[RPG_MH][RPG_MW];
static int near = 1, have_map = -1, vx0, vy0, vd, vw;           // screen = block * vd - vx0
static int clamp_view(int at, int from, int to, int size) {     // the piece in the middle if it fits, else the party, without a view past its edge
    if ((to - from) * vd <= size) return (from + to) * vd / 2 - size / 2;
    int v = at * vd + vd / 2 - size / 2;
    return v < from * vd ? from * vd : v > to * vd - size ? to * vd - size : v;
}
static int draw_map(void) {
    static int seen = -1, seen_map = -1, px0, py0, pd;
    reading = 1; __sync_synchronize();
    int ok = on_the_map();
    if (ok) {
        int W = (int)R16(ground() + 2), H = (int)R16(ground() + 4), x = (int)R16(0x7FF + ABOARD), y = (int)R16(0x802 + ABOARD), world = R8(0x81), fresh = seen != copies || seen_map != R8(0x77F);
        layers = !world && R16(0x66) == R16(0x56) && R16(0x68) == R16(0x58);
        if (fresh) { learnt++; if (!fine) fine = 4; }
        if (seen_map != R8(0x77F) || (fresh && !(copies & 7)) || (!whole && x < W && y < H && piece[y * W + x] == 3)) { find_piece(W, H); fresh = 1; }
        vd = (world ? 1 : 2) << near;                           // dots for one 16 dot block; small rooms are shown twice as large
        if (!world && near && (bx1 - bx0) * 8 <= RPG_MW && (by1 - by0) * 8 <= RPG_MH) vd = 8;
        int want = world ? 2 : vd; if (want != fine) { fine = want; learnt++; }
        vw = W; vx0 = clamp_view(x, bx0, bx1, RPG_MW); vy0 = clamp_view(y, by0, by1, RPG_MH);
        if (fresh || vx0 != px0 || vy0 != py0 || vd != pd) for (int sy = 0; sy < RPG_MH; sy++) for (int sx = 0; sx < RPG_MW; sx++) {
            int mx = sx + vx0, my = sy + vy0; u16 c;
            if (spread) {                                       // past the edge the last block goes on
                #define ON(v, from, to) ((v) < (from) * vd ? (from) * vd + ((v) + 4096 * vd) % vd : (v) >= (to) * vd ? ((to) - 1) * vd + (v) % vd : (v))
                mx = ON(mx, bx0, bx1); my = ON(my, by0, by1);
            }
            if (mx < 0 || my < 0 || mx >= W * vd || my >= H * vd || !in_piece(W, mx / vd, my / vd)) c = empty_colour;
            else if (vd == 1) c = mix(mix(colour_at(mx * 2, my * 2), colour_at(mx * 2 + 1, my * 2 + 1)), mix(colour_at(mx * 2 + 1, my * 2), colour_at(mx * 2, my * 2 + 1)));
            else c = colour_at(mx, my);
            view[sy][sx] = c;
        }
        seen = copies; seen_map = R8(0x77F); px0 = vx0; py0 = vy0; pd = vd;
    }
    __sync_synchronize(); reading = 0;
    return ok;
}
static int sx(int x) { return x * vd + vd / 2 - vx0; }
static int sy(int y) { return y * vd + vd / 2 - vy0 + RPG_MY; }

#include "guide.h"

// ------------------------------------------------------------------ pages
const u8 panel_colors[9] = { 70, 18, 34,  205, 115, 118,  188, 46, 58 };      // ground, edges and buttons: shades of one colour
const char *const panel_tabs[] = { "Map", "Items", NULL };
static void title(const char *place, unsigned gold) { char b[24]; snprintf(b, sizeof b, "%u gold", gold); rpg_title(place, b); }

// The upper half of the figure that walks on the map, seen from the front, twice as large
static const u16 *face(int who) {
    static const u32 at[8] = { 0x38180, 0x38600, 0x38A80, 0x38F00, 0x5A400, 0x5A880, 0x5B180, 0x5AD00 };
    static const u8 pal[8] = { 0, 0, 1, 1, 0, 1, 1, 0 };
    static u16 pic[8][1024], people[32];
    if (!people[1]) {                                           // the two sets of colours of the party are in packed file AF
        if (!way_init()) return NULL;
        unpack(0xAF, 0); M.map = -1;
        for (unsigned i = 0; i < 32; i++) people[i] = (u16)fw(0x80 + i * 2);
    }
    who &= 7;
    if (!pic[who][0]) for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
        const u8 *p = &g_rom[at[who] + 32u * (unsigned)(y / 8 * 2 + x / 8)]; int b = 7 - x % 8, l = y % 8 * 2;
        int c = (p[l] >> b & 1) | (p[l + 1] >> b & 1) << 1 | (p[16 + l] >> b & 1) << 2 | (p[17 + l] >> b & 1) << 3;
        u16 v = c ? snes_rgb(people[pal[who] * 16 + c]) : rgb(44, 54, 104);
        u16 *o = &pic[who][y * 64 + x * 2]; o[0] = o[1] = o[32] = o[33] = v;
    }
    return pic[who];
}
static void party(const Status *s) {
    RpgMember m[4];
    for (int i = 0; i < s->n; i++) {
        const Member *a = &s->m[i];
        const char *st = !a->hp || a->state & 0x20 ? "Down" : a->state & 2 ? "Stone" : a->state & 0x1D ? "Ill" : NULL;
        m[i] = (RpgMember){ a->name, a->level, a->hp, a->mhp, a->mp, a->mmp, st, face(a->who), 32, 32 };
    }
    rpg_party(m, s->n);
}
static void enemies(void) {
    RpgEnemy e[8]; char name[8][12]; int n = 0;
    for (int i = 0; i < 8; i++) {
        const u8 *r = &pram[0xE500 + 0x80 * i]; int hp = r[0x42] | r[0x43] << 8, most = r[0x11] | r[0x12] << 8;
        if (R8(0x137A + i) == 0xFF || !hp || r[0] < 'A' || r[0] > 'z') continue;
        for (int k = 0; k < 11; k++) name[n][k] = r[k] == '@' ? ' ' : (char)r[k];
        name[n][11] = 0;
        e[n] = (RpgEnemy){ name[n], hp, most < hp ? hp : most }; n++;
    }
    rpg_enemies(e, n);
}
static int item_page;
static void items(const Status *s) {
    static char name[60][13]; const char *list[60]; int count[60], n = 0;
    title("Items", s->gold);
    for (unsigned a = 0x14F7; a < 0x156F && n < 60; a += 2) {
        if (!R8(a) || !R8(a + 1)) continue;
        const u8 *p = g_rom + ITEM_PTR + ROM16(ITEM_PTR + R8(a) * 2);
        memset(name[n], 0, 13);
        for (int i = 0; i < 12; i++) name[n][i] = p[i] == '@' ? ' ' : (char)p[i];
        for (int i = 11; i >= 0 && name[n][i] == ' '; i--) name[n][i] = 0;
        list[n] = name[n]; count[n++] = R8(a + 1);
    }
    item_page %= rpg_list(list, NULL, count, n, item_page, "No items.");
}
static void map(const Status *s) {
    if (s->place[0] && draw_map()) have_map = s->map;           // a map without a name is only the backdrop of a story scene
    rpg_area(RPG_MH);
    if (have_map < 0) { if (s->place[0]) text_c(&font_14, RPG_MW / 2, RPG_MY + RPG_MH / 2, "One moment...", RPG_GREY); return; }
    for (int y = 0; y < RPG_MH; y++) for (int x = 0; x < RPG_MW; x++) rpg_mpix(x, RPG_MY + y, view[y][x]);
    if (have_map != s->map) return;                             // still the last map, until the new one is there
    rpg_you(sx((int)R16(0x7FF + ABOARD)), sy((int)R16(0x802 + ABOARD)));
    guide_marks(s->map);
}

void panel_draw(int tab) {
    Status s; int on = read_status(&s);
    guide_work(on);
    if (!on) { text_c(&font_14, 160, PANEL_H / 2, "Start or load a game first.", RPG_GREY); return; }
    if (tab == 1) { items(&s); return; }
    party(&s);
    if (R8(0x548) == 3) { title("Battle", s.gold); enemies(); return; }
    static char place[sizeof s.place];                          // the last map stays up in a story scene, and so does its name
    if (s.place[0]) strcpy(place, s.place);
    title(place, s.gold);
    map(&s);
    rpg_next(guide.what, guide.kind && guide.map == s.map && guide.note ? guide.note : guide.where);
}
int panel_tap(int tab, int x, int y) {
    (void)y;
    if (tab == 0 && x < RPG_MW) near ^= 1; else if (tab == 1) item_page++; else return 0;
    return 1;
}

// For skipping dialogue: 2 = a text prints or waits for A, 1 = a scene runs by itself, 0 = no talk,
// -1 = stop (the player has to choose, a battle or a menu). While 0D9E is set the game has its own skip on START.
int game_talk(void) {
    const u8 *r = S.ram;
    if (r[0x548] == 2 || r[0x548] == 3) return -1;
    static int talked, idle;                               // talked: this scene has shown a text
    if (r[0xD9E] || r[0x14CE] < 1 || r[0x14CE] > 4) return talked = 0;
    if (r[0x94] == 0xFF) { talked = 1; idle = 0; return r[0xD3C] & 0x80 ? -1 : 2; }
    // the script waits for time or for somebody to walk, or the picture changes to another map
    if (r[0xD26] || r[0x7B4] || r[0xD33] || (r[0x782] && r[0x782] != 2)) idle = 0;
    else if (++idle > 150) talked = 0;                     // the player is free to walk (some fades look like this for 64 frames)
    return talked;
}
