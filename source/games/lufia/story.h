// The story, step by step, in our own words. A step is over when one of its marks is set in the game's memory.
// The guide shows the first open step after the last finished one. "any" steps can be done in any order: a finished
// one says nothing about the steps before it.
#define F(n)  (n)                       // story flag
#define C(n)  (0x1000 + (n))            // chest opened
#define I(n)  (0x2000 + (n))            // item held
#define SEVEN 0x3000                    // seven pieces of Alumina held
typedef struct { u8 any, map; u16 x, y, done[3]; const char *what, *where; } Step;      // map 0: nowhere to go to, the scene goes on by itself
static const Step STORY[] = {
    { 0, 0x97, 7, 10, { F(0x80) }, "Climb up the Fortress", "Beat the four Sinistrals" },
    { 0, 0, 0, 0, { F(0x0B) }, "Watch the story", "99 years go by" },
    { 0, 0x06, 31, 39, { F(0x0C) }, "Go to Sheran", "North-west of Alekia" },
    { 0, 0x04, 104, 13, { F(0x0F) }, "Go home and see Lufia", "The inn in Alekia" },
    { 0, 0x04, 53, 49, { F(0x10), F(0xC5) }, "Go downstairs and outside", "Alekia" },
    { 0, 0x01, 272, 46, { F(0x10) }, "Leave Alekia for Sheran", "Out of the town" },
    { 0, 0x64, 32, 20, { F(0x6D) }, "Find the hurt boy", "Cave by Sheran" },
    { 0, 0x75, 4, 74, { F(0x11) }, "Find Lilah below the castle", "Sheran castle, in the cellar" },
    { 0, 0x06, 16, 12, { F(0x71) }, "Take Lilah out of the castle", "Sheran" },
    { 0, 0x07, 18, 62, { F(0x14), F(0x15) }, "Speak to Lilah", "Alekia castle" },
    { 0, 0x05, 34, 17, { F(0x15) }, "Go to Chatam", "Through the cave by Sheran" },
    { 0, 0x08, 50, 49, { F(0x1A) }, "Ask for a ship in Treck", "The harbor, west of Sheran" },
    { 0, 0x2F, 10, 14, { F(0x1D) }, "Go through the cave", "East of Treck" },
    { 0, 0x08, 30, 52, { F(0x1B) }, "Speak to the big man", "Treck" },
    { 0, 0x01, 204, 30, { F(0x1E) }, "Find Maberia", "Island past the Treck cave" },
    { 0, 0x08, 96, 4, { F(0x64) }, "Report to the captain", "Treck" },
    { 0, 0x08, 43, 51, { F(0x72) }, "Get on the ship", "Treck harbor" },
    { 0, 0x0B, 104, 48, { F(0x47) }, "Visit the big shop", "Lorbenia" },
    { 0, 0x0B, 62, 53, { F(0x61) }, "Rest at the inn", "Lorbenia" },
    { 0, 0x0B, 60, 59, { F(0xC4) }, "Leave the inn", "Lorbenia" },
    { 0, 0x0C, 61, 48, { F(0x22) }, "Ask about Artea in Grenoble", "West of Lorbenia" },
    { 0, 0x0C, 61, 44, { F(0x81), C(0x77), F(0x62) }, "Take an Old Cave job", "Grenoble, the man beside him" },
    { 0, 0x89, 25, 2, { C(0x77), I(0xFD), F(0x62) }, "Get the Fairy Kiss", "Old Cave, 2nd level" },
    { 0, 0x0C, 61, 48, { F(0x62) }, "Bring the Fairy Kiss back", "Grenoble" },
    { 0, 0x17, 59, 47, { F(0x63) }, "Show the letter in the tower", "North-west of Grenoble" },
    { 0, 0x0E, 39, 13, { F(0x67) }, "Go to Kirof", "Far to the west" },
    { 0, 0x0D, 18, 10, { F(0x9D) }, "Go to Medan", "East of Kirof" },
    { 0, 0x66, 85, 72, { F(0x23) }, "See the king of Medan", "Medan castle" },
    { 0, 0x0D, 18, 11, { F(0x24) }, "Go back into the town", "Medan" },
    { 0, 0x0E, 19, 41, { F(0x26) }, "Go back to Kirof", "West of Medan" },
    { 0, 0x7A, 25, 20, { F(0x27) }, "Search the cave", "North of Kirof" },
    { 0, 0x16, 26, 35, { F(0x28) }, "Go to Belgen", "Through the cave by Medan" },
    { 0, 0x16, 72, 9, { F(0xB7), F(0x2A) }, "Speak to Jerin's friend", "Belgen" },
    { 0, 0x1A, 43, 4, { F(0x2A), I(0xF2) }, "Ask for the Dais Key", "Cave south-west of Belgen" },
    { 0, 0x1A, 43, 2, { C(0x182), I(0xF2) }, "Take the Dais Key", "In the chest behind him" },
    { 0, 0x18, 14, 19, { F(0x32), F(0x34) }, "Go into the monster's cave", "West of Belgen" },
    { 0, 0x18, 21, 35, { F(0x34) }, "Go on through the cave", "West of Belgen" },
    { 0, 0x1B, 50, 48, { F(0x35) }, "Save Jerin", "Behind the cave" },
    { 0, 0x16, 15, 38, { F(0x2B) }, "Bring Jerin back", "Belgen" },
    { 0, 0x1D, 13, 17, { F(0x36) }, "Go to the elf's house", "East, just before the forest" },
    { 0, 0x11, 51, 6, { F(0x54) }, "Buy the thirsty man a drink", "Jenoba, past the lost forest" },
    { 1, 0x7E, 83, 50, { F(0x69) }, "Beat the ghost in the tower", "Blue Tower, by Jenoba" },
    { 1, 0x7E, 17, 25, { C(0x1B9), I(0xF9) }, "Take the Blue Jade", "Blue Tower" },
    { 1, 0x7C, 63, 17, { C(0x1AC), I(0xF7) }, "Take the Green Jade", "Green Tower, by Jenoba" },
    { 1, 0x7C, 75, 47, { F(0x8D) }, "Set the jade on its stand", "Green Tower" },
    { 0, 0x7D, 61, 60, { F(0x8E) }, "Look for the sapphire", "Red Tower, by Jenoba" },
    { 0, 0x27, 31, 5, { F(0x5D), I(0xF8) }, "Ask the miner for a red gem", "Medan mine, north of town" },
    { 0, 0x7E, 83, 50, { F(0xA3) }, "Bring the gems to the fairy", "Blue Tower, by Jenoba" },
    { 0, 0x22, 38, 14, { F(0xC9), F(0x6A) }, "Meet Artea in Elfrea", "Near the three towers" },
    { 0, 0x81, 57, 16, { F(0x21) }, "Ask about the ship in Odel", "Shrine under Elfrea, south" },
    { 0, 0x80, 90, 12, { F(0xB8), F(0xB9) }, "Ask the way to Arus", "Odel castle" },
    { 0, 0x80, 77, 60, { F(0xB9), F(0xBA) }, "Ask about the bridge", "Odel castle" },
    { 0, 0x6F, 18, 11, { F(0xBA) }, "Find the bridge builder", "Lyden, south-east of Odel" },
    { 0, 0x80, 77, 60, { F(0xBB) }, "Go back to the planner", "Odel castle" },
    { 0, 0x82, 5, 34, { F(0xBC) }, "Look for the builder", "Cave west of Odel" },
    { 0, 0x80, 77, 60, { F(0xBD) }, "Tell the planner", "Odel castle" },
    { 0, 0x82, 5, 35, { F(0xBE) }, "Go back to the builder", "Cave west of Odel" },
    { 0, 0x82, 9, 30, { F(0xBF) }, "Leave with the builder", "Cave west of Odel" },
    { 0, 0x2D, 16, 12, { F(0x55), F(0x3C) }, "Go to Arus", "Through the caves, west" },
    { 0, 0x2E, 77, 38, { F(0x3C) }, "Meet the elder", "Tower of Grief, west of Arus" },
    { 0, 0x25, 113, 8, { F(0x57) }, "Find Professor Raile", "Shaia Lab 1, in Platina" },
    { 0, 0x36, 16, 86, { F(0x37) }, "Sail to the professor", "Shaia Lab 3, over the sea" },
    { 0, 0x29, 26, 17, { F(0x7A) }, "Ask for Cooper", "Bakku, west of Shaia Lab 3" },
    { 0, 0x0C, 61, 44, { F(0x84), F(0x85), F(0x86) }, "Do Old Cave jobs to level 5", "Grenoble, the man with jobs" },
    { 0, 0x8C, 37, 5, { F(0x7B) }, "Find Cooper", "Old Cave, 5th level" },
    { 0, 0x36, 16, 86, { F(0x7C) }, "Go back to the professor", "Shaia Lab 3" },
    { 1, 0x2A, 166, 48, { C(0x22E), I(0xF5), SEVEN }, "Take the Light Key", "Tower of Light, by Bakku" },
    { 1, 0x33, 9, 19, { C(0x23F), SEVEN, F(0x40) }, "Find Alumina (7 needed)", "Cave north of Shaia Lab 3" },
    { 1, 0x37, 30, 44, { C(0x25E), SEVEN, F(0x40) }, "Find Alumina (7 needed)", "Cave in the far west" },
    { 1, 0x38, 31, 13, { C(0x264), SEVEN, F(0x40) }, "Find Alumina (7 needed)", "Cave on the western land" },
    { 1, 0x38, 50, 8, { C(0x26B), SEVEN, F(0x40) }, "Find Alumina (7 needed)", "In the same cave" },
    { 1, 0x39, 39, 31, { F(0x38), F(0x39), SEVEN }, "Save Brant", "Below, on Loire Island" },
    { 1, 0x01, 103, 136, { F(0x39), SEVEN, F(0x40) }, "See Brant outside", "He has Alumina (7 needed)" },
    { 1, 0x73, 31, 2, { C(0x26E), SEVEN, F(0x40) }, "Find Alumina (7 needed)", "Cave on the western land" },
    { 1, 0x31, 68, 69, { F(0x5A), F(0x5E), F(0x40) }, "Visit the king of Herat", "Herat castle, far to the west" },
    { 1, 0x6F, 65, 15, { F(0x5B), F(0x5E), F(0x40) }, "Ask the famous cook", "Lyden" },
    { 1, 0x32, 39, 28, { C(0x2AF), F(0x5E), F(0x40) }, "Find the Purple Newt", "Cave east of Herat" },
    { 1, 0x6F, 65, 15, { I(0xFC), F(0x3F), F(0x40) }, "Bring the newt to the cook", "Lyden" },
    { 1, 0x31, 51, 56, { F(0x3F), F(0x5E), F(0x40) }, "Bring the flavor to the cook", "Herat castle" },
    { 1, 0x31, 68, 69, { F(0x5E), F(0x40) }, "See the king again", "Herat castle" },
    { 1, 0x31, 70, 45, { C(0x298), SEVEN, F(0x40) }, "Take the cellar Alumina", "Herat castle" },
    { 0, 0x36, 10, 12, { F(0x93) }, "Bring the Alumina", "Shaia Lab 3" },
    { 0, 0x3C, 40, 51, { F(0x76), F(0x3E) }, "Beat the pirates", "Tower on Aisen Island" },
    { 0, 0x3C, 39, 44, { C(0x2BC), I(0xF4), F(0x42) }, "Take the Pirate Key", "In the chest behind them" },
    { 0, 0x3C, 58, 46, { F(0x42), F(0x94) }, "Free the prisoners", "Pirate tower" },
    { 0, 0x36, 17, 86, { F(0x45) }, "Get the ship that dives", "Shaia Lab 3" },
    { 0, 0x9A, 15, 47, { F(0x46) }, "Find the Dual Blade", "Dive inside Ring Island" },
    { 0, 0x36, 17, 86, { F(0x4A) }, "Go back to the professor", "Shaia Lab 3" },
    { 0, 0x41, 40, 13, { F(0xC0) }, "Ask about the oil", "Epro" },
    { 0, 0x01, 53, 72, { F(0xC1), I(0xF6) }, "Speak to the man outside", "West of Epro" },
    { 0, 0x44, 29, 17, { F(0x49) }, "Look for the Power Oil", "Oil cave, north-west of Epro" },
    { 0, 0x44, 29, 15, { C(0x2F9), I(0xE7), F(0x4F) }, "Take the Power Oil", "In the chest" },
    { 0, 0x45, 58, 12, { F(0x4F), F(0xA4) }, "Have the ship made to fly", "Frederia" },
    { 0, 0x48, 26, 17, { C(0x319), I(0xFB), F(0x43) }, "Find the Glasdar Key", "Fly to the north-west caves" },
    { 0, 0x5C, 8, 11, { F(0x6B), F(0x43) }, "Climb the Glasdar tower", "Behind the mountains" },
    { 0, 0x9B, 3, 9, { F(0x4E) }, "Beat the Sinistrals", "Doom Island, in the south" },
    { 0, 0, 0, 0, { F(0xFFF) }, "The story is over", "Well done!" },
};
#define STEPS ((int)(sizeof STORY / sizeof *STORY))
static int items_held(int n) {
    if (n >= 0xF0) return pram[0x15EF + ((n - 0xF0) >> 3)] >> (n & 7) & 1;          // the special things are kept as bits
    for (unsigned a = 0x14F7; a < 0x156F; a += 2) if (pram[a] == n) return pram[a + 1];
    return 0;
}
static int step_done(const Step *s) {
    for (int i = 0; i < 3; i++) {
        unsigned c = s->done[i], n = c & 0xFFF;
        if (!c || c == 0xFFF) continue;
        if (c < 0x1000 ? pram[0x1296 + (n >> 3)] >> (n & 7) & 1 : c < 0x2000 ? pram[0x12B6 + (n >> 3)] >> (n & 7) & 1 : c < 0x3000 ? items_held((int)n) : items_held(0xE6) >= 7) return 1;
    }
    return 0;
}
static int story_step(void) {
    int i = STEPS - 1;
    while (i > 0 && (STORY[i - 1].any || !step_done(&STORY[i - 1]))) i--;
    while (i < STEPS - 1 && step_done(&STORY[i])) i++;
    return i;
}
#undef F
#undef C
#undef I
