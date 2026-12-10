#include "patches.h"

// The banner over the minigame roulette after each turn ("4 PLAYER GAME" and the like): Lakitu
// holding up a sign, the sign's words over it. Once it has slid in, func_8004720C bobs it every game frame, its y
// 74 - 5 sin(a), a turning 8 degrees a frame (45 frames to a bob), and places the words' sprite group at that y and
// the figure's group (Lakitu and the sign) 35 above it, each at the whole pixel (trunc). So it moved by whole pixels
// at uneven times and held still for up to 8 frames at the top: on the console's 240 lines a pixel, in a window of
// 1200 lines a step of 5, which read as a jitter.
//
// This is the game's function with one thing more: it asks the engine to draw each sprite of both groups the part of
// a pixel below its y further down, in quarter pixels (recomp_hud_sprite_lower), so the banner bobs a quarter pixel at
// a time on its sine. RT64 draws a texture rectangle at its quarter-pixel edges as the game is built
// (RT64_SUBPIXEL_TEXRECTS, CMakeLists.txt).

void recomp_hud_sprite_lower(void* sprite, s32 quarters);

extern s16 D_800D64F8;
extern s16 D_800D6502;
extern s16 D_800D64A4[];
extern u8* D_800EE330[];

// A sprite group's count of sprites (a u16) and its sprites' addresses.
#define GROUP_COUNT 0x0A
#define GROUP_SPRITES 0x0C

static void roulette_banner_lower(s16 index, s32 quarters) {
    u8* group = (index < 0) ? NULL : D_800EE330[index];
    u16 count;
    u16 i;

    if (group == NULL) {
        return;
    }
    count = *(u16*) (group + GROUP_COUNT);
    for (i = 0; i < count; i++) {
        recomp_hud_sprite_lower(((void**) (group + GROUP_SPRITES))[i], quarters);
    }
}

RECOMP_PATCH void func_8004720C(omObjData* arg0) {
    s32 quarters;

    arg0->trans.y = 74.0f - (sinf((f32) ((f64) arg0->rot.y * (M_PI / 180))) * 5.0f);
    arg0->rot.y += 8.0f;

    if (arg0->rot.y >= 360.0f) {
        arg0->rot.y -= 360.0f;
    }

    func_80066DC4(D_800D64A4[D_800D64F8], 0, (arg0->trans.x + arg0->rot.x), arg0->trans.y);
    func_80066DC4(D_800D6502, 0, (s32) arg0->trans.x + 0x54, (s32) arg0->trans.y - 0x23);

    // trans.y is between 69 and 79, so trunc is the whole pixel below it.
    quarters = (s32) ((arg0->trans.y - (f32) (s32) arg0->trans.y) * 4.0f + 0.5f);
    roulette_banner_lower((D_800D64F8 < 0) ? -1 : D_800D64A4[D_800D64F8], quarters);
    roulette_banner_lower(D_800D6502, quarters);
}
