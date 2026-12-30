# Lufia & the Fortress of Doom for 3DS

> **Version 1.0.** Earlier versions were played on a real New 2DS. In a PC test build, a test player that follows this version's guide went through the whole story, from the first step to the ending. It could not lose a battle, so difficulty and balance are untested.

The Super Nintendo RPG, with its code recompiled to run directly on the New 3DS and New 2DS XL.

![cover](images/cover.png)

![screens](images/screens.png)

*Pictures from test saves in a 3DS emulator.*

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 1.0 (.zip)](downloads/Lufia-3DS-v1.0.zip): `.cia` for FBI and `.3dsx` for the Homebrew Launcher.
  SHA-256 `8ac261cfcb4a2b7c418384fca08638afecd76b74eed0efcf8aded385c0ebc574`

**No ROM is included.** You need your own copy: Lufia & the Fortress of Doom (USA), 1 MB, SHA-1 `904bba17f5a37fdc714c91be80082444136586ea`.

## Install

Your New 3DS, New 3DS XL or New 2DS XL needs custom firmware (Luma3DS).
1. Unzip the download.
2. Put your ROM (`.sfc` or `.smc`, any file name) in `/3ds/Lufia/` (or `/roms/snes/`) on the SD card.
3. Install `Lufia.cia` with FBI, or start `Lufia.3dsx` from the Homebrew Launcher.

## Bottom screen

- **Map:** the place you are in or the world map, with you as a white dot. The party is beside it, with faces, level, HP and MP. In a battle, the enemies and their HP take the place of the map. In caves and towers only the room you are in is shown. Tap the map to see further.
- **Where to go:** the NEXT box says what to do to go on with the story, up to the ending. One red dot on the map shows the place, or the way out to take.
- **Items:** what you carry and how many.
- **Save:** quick save and load, 3 slots, and screen size (Original, 4:3, Full).
- **Speed:** 1x, 2x or 4x.

The game's own saves are kept in `/3ds/Lufia/Lufia.srm`, a format other SNES programs use too. Quick saves are separate.

## Controls

| 3DS | Game |
|---|---|
| D-Pad or Circle Pad | Move |
| A / B / X / Y | A / B / X / Y |
| L / R | L / R |
| SELECT | Select |
| START | Start. While people are talking: skip the dialogue |

Skipping stops when the game asks you something. Press any button to stop it earlier.

## Known limits

- The guide covers the main story, not side quests. In places with switches or blocks to push it shows the way, not the solution.
- When the guide is not sure of the way, it shows only the text, no dot.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version, `/3ds/Lufia/log.txt` and a photo of the screen.

## Build it yourself

See [source/BUILD.txt](source/BUILD.txt). It needs your own ROM. Code and data made from the ROM are not in this repository's source.

## More 3DS ports

- [Beetle Adventure Racing! (N64)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds)
- [Ogre Battle 64: Person of Lordly Caliber (N64)](https://github.com/MercuryUwU/ogre-battle-64-3ds)
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- [Hybrid Heaven (N64)](https://github.com/MercuryUwU/hybrid-heaven-3ds)
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- [007 The World Is Not Enough (N64)](https://github.com/MercuryUwU/007-the-world-is-not-enough-3ds)
- [GoldenEye 007 (N64)](https://github.com/MercuryUwU/goldeneye-007-3ds)
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- [Harvest Moon 64 (N64)](https://github.com/MercuryUwU/harvest-moon-64-3ds)
- [40 Winks (N64)](https://github.com/MercuryUwU/40-winks-3ds)
- [AeroGauge (N64)](https://github.com/MercuryUwU/aerogauge-3ds)
- [The New Tetris (N64)](https://github.com/MercuryUwU/the-new-tetris-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- **Lufia & the Fortress of Doom (SNES)** ⬅ this repo
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- Sound processor and reference picture code from [LakeSnes](https://github.com/angelo-wf/LakeSnes) (MIT)
- OpenDSP (BSD-2), [devkitPro](https://github.com/devkitPro), libctru, citro3d and citro2d
- Bottom-screen font: DejaVu Sans (Bitstream Vera license)
- Cover, icon and banner: the game's own cover and logo, which belong to their owners

License: MIT (see LICENSE). Other licenses are in [licenses](licenses).

Lufia is a trademark of its owners. This is a free fan project, not made, approved or supported by the game's publishers. Please don't ask for ROMs or share them.
