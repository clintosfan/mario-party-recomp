# Minigames

Every minigame's state in this recomp, as of v0.2.57 (2026-12-07): how it fills a window wider than 4:3, its issues here
on GitHub, and what play it has had. Work that changes one (a fix, a widening, a play of it) updates its row in the
same PR.

How to read it:
- **Widescreen**, with Aspect Ratio Expand (`patches/widescreen.c` gives each special case's reason):
  - *fills*: the 3D reaches the window's edges by showing more of the stage, never stretched, and a backdrop as wide
    as the screen is stretched with it. The timer, scores and text stay in the 4:3 middle unless the cell says
    they are placed.
  - *narrower: N*: the stage's 3D ends short, so it is drawn out to an aspect of N:1 and black past it. A 16:9 window
    is 1.78:1 and 21:9 is 2.33:1, so a cap above the window's aspect shows no black.
  - *4:3 held*: drawn at 4:3 with black at the sides, for the reason given: mostly a 2D picture the size of the
    screen, which a stretch would distort and the 3D stands on.
  - *widening filed* / *under way*: work to carry it past 4:3 is planned / in progress.
- **Open issues** and **Fixed**: this repo's issues. "gone": closed because the fault no longer showed.
- **Tested**:
  - *auto-played*: the page's shader recording opens it as a board does, and computer players play it to its end.
    It reaches every frame of it, but nobody looked at the picture: nothing more is on record.
  - *played for a fix (vX)* / *played for #N (vX)*: someone played it in the recomp to check a fix that shipped in
    that release.
  - *no record*: no play of it is on record.

| Minigame | Widescreen | Open issues | Fixed | Tested |
|---|---|---|---|---|
| Memory Match (0x00) | fills | | rules-screen seam (PR #217) | auto-played |
| Slot Machine (0x02) | fills | | | auto-played |
| Buried Treasure (0x03) | 4:3 held: the dirt is a screen-sized picture the digging edits | | #35 (v0.1.2), #279 (v0.2.49) | played for a fix (v0.2.49) |
| Treasure Divers (0x04) | 4:3 held: the 2D sea picture ends at 4:3; widening filed | | | auto-played |
| Shell Game (0x05) | fills | | opening coins (v0.2.30) | auto-played |
| Hot Bob-omb (0x07) | fills except black voids at the edges | #314 edge voids | | auto-played |
| Pipe Maze (0x09) | fills | | #140 gone | auto-played |
| Ghost Guess (0x0A) | fills | | | auto-played |
| Musical Mushroom (0x0B) | fills | | #108 (v0.2.19); #144 gone | played for a fix (v0.2.19) |
| Pedal Power (0x0C) | narrower: 1.8 | | | auto-played |
| Crazy Cutter (0x0D) | fills | | #119 (v0.2.19), #191 (v0.2.44) | played for a fix (v0.2.44) |
| Face Lift (0x0E) | 4:3 held: backdrop and 2D hands end at 4:3; widening filed | | #288 (v0.2.47), #330 (v0.2.57) | played for a fix (v0.2.57) |
| Whack-a-Plant (0x0F) | fills | | | auto-played |
| Bash 'n' Cash (0x10) | fills except black voids at the edges | #315 edge voids | #104 (v0.2.26); #148 gone | played for a fix (v0.2.26) |
| Bowl Over (0x11) | narrower: 3.1 | | pin view (engine) | auto-played |
| Ground Pound (0x12) | narrower: 2.05 | | | auto-played |
| Balloon Burst (0x13) | fills | | | auto-played |
| Coin Block Blitz (0x14) | fills except black voids at the edges | #313 edge voids | #114, #115 (v0.2.26), #143 (v0.2.30), #313 blocks (v0.2.57) | played for a fix (v0.2.57) |
| Coin Block Bash (0x15) | fills except black voids at the edges | #317 edge voids | #203 (v0.2.30) | played for a fix (v0.2.30) |
| Skateboard Scamper (0x16) | fills | | #125 (v0.2.27), #197 (v0.2.30), #280 (v0.2.51) | played for a fix (v0.2.51) |
| Box Mountain Mayhem (0x17) | narrower: 1.85 | | #116 (v0.2.30) | played for a fix (v0.2.30) |
| Platform Peril (0x18) | fills | #284 finish floor missing | #102 (v0.2.21); #101 gone | played for a fix (v0.2.21) |
| Teetering Towers (0x19) | fills | | moon line (v0.2.33) | played for a fix (v0.2.33) |
| Mushroom Mix-up (0x1A) | narrower: 1.55, sea widened to it | | #110 (v0.2.23), #189 (v0.2.36) | played for a fix (v0.2.36) |
| Hammer Drop (0x1B) | narrower: 1.65, sea widened to it | | #202 (v0.2.36) | played for a fix (v0.2.36) |
| Grab Bag (0x1C) | narrower: 2.65; voids at the edges | #316 edge voids | #103 (v0.2.18) | played for a fix (v0.2.18) |
| Bobsled Run (0x1D) | fills, 2D extended (progress bar) | | #121, #123, #196 (v0.2.36), walls (v0.2.44), racers (v0.2.45); #122, #124 gone | played for a fix (v0.2.45) |
| Bumper Balls (0x1E) | narrower: 1.6, sea widened to it | | #195 (v0.2.36) | played for a fix (v0.2.36) |
| Tightrope Treachery (0x1F) | narrower: 1.8 | | | auto-played |
| Knock Block Tower (0x20) | fills | | | auto-played |
| Tipsy Tourney (0x21) | 4:3 held: 2D clouds and timer lines end at 4:3; widening filed | | #205 (v0.2.38) | played for a fix (v0.2.38) |
| Bombs Away (0x22) | fills | | | auto-played |
| Crane Game (0x23) | narrower: 1.6 | #320 black lines under shadows, in pipe | #109 (v0.2.45), #137 (v0.2.18); #141 gone | played for a fix (v0.2.45) |
| Coin Shower Flower (0x24) | narrower: 2.15 | | | auto-played |
| Slot Car Derby (0x25) | fills | | #147 gone | auto-played |
| Mario Bandstand (0x26) | narrower: 1.55 | #319 cyan square bottom right (fix in PR #328) | #200 (v0.2.35) | played for a fix (v0.2.38) |
| Desert Dash (0x27) | fills, 2D extended (sky) | | #120 (v0.2.37), #199 (v0.2.52) | played for a fix (v0.2.52) |
| Shy Guy Says (0x28) | fills | | #283 (v0.2.50) | played for a fix (v0.2.50) |
| Limbo Dance (0x29) | fills | | #112 (v0.2.40), #276 (v0.2.51); #111 kept | played for a fix (v0.2.51) |
| Bombsketball (0x2A) | narrower: 1.7 | | | auto-played |
| Cast Aways (0x2B) | fills, 2D extended (sky) | | #126 (v0.2.23), #127 (v0.2.20), #190 (v0.2.36), #207 (v0.2.37) | played for a fix (v0.2.37) |
| Key-pa-Way (0x2C) | fills | #281 rules preview black after ~40 min (all minigames) | #113 gone | auto-played |
| Running of the Bulb (0x2D) | fills | | #206 gone (v0.2.34) | played for a fix (v0.2.34) |
| Hot Rope Jump (0x2E) | fills | #332 ground missing, flames flicker | | auto-played |
| Handcar Havoc (0x2F) | fills | | #208 (v0.2.42) | played for a fix (v0.2.42) |
| Deep Sea Divers (0x30) | 4:3 held: the 2D sea picture ends at 4:3; widening filed | | #130 gone | auto-played |
| Piranha's Pursuit (0x31) | fills | | #105 (v0.2.19), #106 (v0.2.27), #188 (v0.2.40), #277 (v0.2.50) | played for a fix (v0.2.50) |
| Tug o' War (0x32) | fills | | #194 (v0.2.39) | played for a fix (v0.2.39) |
| Paddle Battle (0x33) | fills | | #117, #118 (v0.2.19), #198 (v0.2.30) | played for a fix (v0.2.30) |
| Bumper Ball Maze 1-3 (0x34) | fills | | sea (v0.2.41) | played for a fix (v0.2.41) |

"kept": closed as the original game's look. Not minigames: Chance Time (0x01), the title and the boot logos are held
at 4:3; Mini-Game Stadium's results cut their 3D at the console's overscan border. Overlays 0x06 and 0x08 are unused.

Open work not on GitHub:
- Face Lift: draw it to the window's edges, its four faces' views moved to the wider quarters.
- Carry the backdrops of Treasure Divers, Deep Sea Divers, Tipsy Tourney and the title past 4:3.
