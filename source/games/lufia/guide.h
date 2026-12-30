// The guide on the map page: which step of the story is next, and which way to go from here.
// Works on the core that draws the page, a little at a time, so that the picture never waits for it.
#include "way.h"
#include "story.h"
static struct {
    const char *what, *where;
    int map, kind, x, y, tx, ty, wx, wy, flip, door, toship;              // kind: 0 no way known (yet), 1 the goal (tx, ty) is on this map, the way to it ends at wx, wy, 2 go through the door at tx, ty
    u32 price;                                      // what that way costs, WALL and more: through walls
    const char *note;                                                   // takes the place of `where`: what to do first
} guide;

// Walls and doors as they are now: some open during the story
static int now(void) {
    unsigned rec = ground(), def = R16(0x4D);
    if (M.world || (M.two && rec == 0x64) || (int)R16(rec + 2) != M.w || (int)R16(rec + 4) != M.h || R8(0x799) > 120) return 0;
    for (int l = 0; l <= M.two; l++, rec = 0x64) {
        unsigned a = R16(rec);
        for (int i = 0; i < M.size; i++, a += 2) { unsigned b = def + (bank7f16(a) & 0x3FF) * 9; M.attr[i + l * M.size] = current(bank7f(b + 8), M.flow ? bank7f16(b) : 0); }
    }
    guards();
    unsigned e = R16(0x7A2);
    for (int i = 0; i < M.ndoors && i < R8(0x799); i++, e += 12) {
        Door *d = &M.door[i];
        if (d->flags & 1 || bank7f16(e + 4) != d->x0 || bank7f16(e + 6) != d->y0) return 1;
        int shut = bank7f(e) & 0x80 ? 2 : 0; if (shut == d->flags) continue;
        d->flags = (u8)shut;
        for (int y = d->y0; y < d->y1 && y < M.h; y++) for (int x = d->x0; x < d->x1 && x < M.w; x++) M.doorat[y * M.w + x] = shut ? 0 : (u8)(i + 1);
    }
    return 1;
}
static int flag_on(int n) { if (n >= 0x1000) return pram[0x12B6 + ((n & 0xFFF) >> 3)] >> (n & 7) & 1; return pram[0x1296 + (n >> 3)] >> (n & 7) & 1; }
#define SWITCHES ((int)(sizeof SWITCH / sizeof *SWITCH))
static void guide_work(int on) {
    static int ready, aimed = -1, was = -1, tick;
    if (ready < 0) return;
    if (!ready) {                                   // the list of all doors, ready about two seconds after the start; the ways through walls come later
        if (!way_init()) { ready = -1; return; }
        for (u32 until = G.work + 100000; G.work < until;) if (graph_step()) { keep_world(); ready = 1; break; }
        panel_again = 1;                            // the map is on the screen already: go on at once
    } else if (G.have < 2 && R8(0x548) != 3) {
        for (u32 until = G.work + 60000; G.work < until;) if (graph_step()) { aimed = -1; break; }
    }
    guide.what = guide.where = "";
    if (!on) { aimed = was = -1; guide.kind = 0; return; }
    int step = story_step(), m = R8(0x77F), x = (int)R16(0x7FF + ABOARD), y = (int)R16(0x802 + ABOARD), up = R8(0x75) == 1; const Step *g = &STORY[step];
    guide.what = g->what; guide.where = g->where;
    if (!g->map || !map_ok(m) || R8(0x548) == 3 || copy_map != m) { guide.kind = 0; was = -1; return; }
    if (ready != 1) { guide.kind = 0; return; }
    if (m == 1 && R8(0x78F) > 1 && R8(0x78F) != 0xFF) { guide.kind = 0; was = -1; return; }     // getting on or off the ship
    // the sea ship comes in the middle of the story, near its end it flies
    int s = flag_on(0x57) != 0, f = flag_on(0x4F) || flag_on(0xA4), key = step + 1 + s * 256 + f * 512 + (R8(0x78F) == 1) * 1024 + (s ? (int)(R16(0x794) + R16(0x796) * 320) * 2048 : 0);
    for (int i = 0; i < SWITCHES; i++) key = (int)((unsigned)key * 31u + (unsigned)flag_on(SWITCH[i].flag));
    key = (int)(((unsigned)key * 257u + (unsigned)m) & 0x7FFFFFFF);                                            // a switch thrown or another map: look again if one stands wrong
    static int ox, oy;
    int place = m << 18 | y << 9 | x | (R8(0x78F) == 1) << 30, new = aimed != key || abs(x - ox) + abs(y - oy) > 8;    // or the party came out somewhere else
    ox = x; oy = y;
    if (!new && was == place && ++tick % 16) return;
    static int fs = -1, fx, fy; if (fs != step) { fs = step; fx = g->x; fy = g->y; front(g->map, &fx, &fy); }
    travel = R8(0x78F) == 1 ? R8(0x793) == 2 ? 2 : 1 : 0;
    int bx = (int)R16(0x794), by = (int)R16(0x796);
    if (new) {
        ship = s; fly = f; guide.flip = -1; guide.toship = 0; aim(g->map, fx, fy);
        if (s && !travel && bx < 320 && by < 256) {                 // on foot: is it better to walk, or to go back to the ship?
            int tx, ty, d; u32 sail = world_best(bx, by, g->map, fx, fy), walk = FAR_AWAY;
            ship = fly = 0; aim(g->map, fx, fy); map_load(m); if (m != 1) now();
            if (choose(m, x, y, up, g->map, fx, fy, &tx, &ty, &d)) walk = chosen;
            aim(1, bx, by); map_load(m); if (m != 1) now();
            if (choose(m, x, y, up, 1, bx, by, &tx, &ty, &d) && plus(chosen, sail) + 20 < walk) guide.toship = 1; else aim(g->map, fx, fy);
        }
    }
    was = place;
    map_load(m);
    if (m != 1 && !now()) { guide.kind = 0; was = -1; return; }      // the map is just changing
    int door = 0;
    guide.map = m;
    int gm = guide.toship ? 1 : g->map, gx = guide.toship ? bx : fx, gy = guide.toship ? by : fy;
    if (guide.flip >= 0) gm = SWITCH[guide.flip].map, gx = SWITCH[guide.flip].x, gy = SWITCH[guide.flip].y;
    guide.kind = choose(m, x, y, up, gm, gx, gy, &guide.tx, &guide.ty, &door);
    if (new && guide.kind == 2) {                                   // is there a switch to throw first?
        int flag = wrong_switch(m, door, flag_on); u32 best = FAR_AWAY;
        for (int i = 0; flag && i < SWITCHES; i++) if (SWITCH[i].flag == flag) {
            aim(SWITCH[i].map, SWITCH[i].x, SWITCH[i].y); map_load(m); if (m != 1) now();
            int tx, ty, d; if (!choose(m, x, y, up, SWITCH[i].map, SWITCH[i].x, SWITCH[i].y, &tx, &ty, &d) || chosen >= best) continue;
            best = chosen; guide.flip = i;
        }
        if (guide.flip >= 0) {
            int i = guide.flip; aim(SWITCH[i].map, SWITCH[i].x, SWITCH[i].y); map_load(m); if (m != 1) now();
            guide.kind = choose(m, x, y, up, SWITCH[i].map, SWITCH[i].x, SWITCH[i].y, &guide.tx, &guide.ty, &door);
        }
    }
    aimed = key; guide.price = chosen;
    if (m != 1 && guide.price != FAR_AWAY && guide.price >= 9 * WALL + goal_wall) { guide.kind = 0; was = -1; M.map = -1; return; }     // through that many walls: the party is not in its place yet
    guide.wx = guide.tx; guide.wy = guide.ty;
    if (guide.kind == 1 && guide.flip < 0 && !guide.toship) { guide.tx = g->x; guide.ty = g->y; }       // the dot is on the person, the way ends in front of them
    guide.door = door;
    M.map = m == 1 ? 1 : -1;                                        // it holds the walls of this moment
    // the dot has no words: what it cannot say stands in the second line of the box
    static const char *const talk[] = { "Ask", "Speak", "See", "Meet", "Tell", "Show", "Rest", "Visit", "Save", "Beat", "Free" }; int said = 0;
    for (unsigned i = 0; i < sizeof talk / sizeof *talk; i++) said |= strstr(g->what, talk[i]) != NULL;
    int sw = guide.flip >= 0 ? SWITCH[guide.flip].map : 0;
    guide.note = guide.kind != 1 ? NULL : sw && sw != 0x7B && sw != 0x3C ? sw == 0x87 ? "First take the lift" : "First throw the switch" : guide.toship ? "First board your ship"
        : !sw && goal_talk && !said ? "Talk to the person there" : NULL;
}
static void guide_marks(int map) {
    if (guide.kind && guide.map == map) rpg_goal(sx(guide.tx), sy(guide.ty), NULL);
}
