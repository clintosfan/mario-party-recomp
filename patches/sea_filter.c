#include "patches.h"
#include "rt64_extended_gbi.h"

// Bombs Away's and Shy Guy Says' seas, smooth at a high resolution (n64hub/mario-party-recomp#379). Each sea is a
// sprite, a picture as wide as the screen behind the 3D, whose texture the game draws with its average filter
// (G_TF_AVERAGE, from the sprite's own data; no code of the game's sets it). RT64 draws that at Texture Filtering =
// Original with the N64's 3-point filter, so each sea texel, 20 to 50 pixels wide at 4K, showed a diagonal ridge, row
// after row across the water. While either plays, a sprite as wide as the screen is drawn with true bilinear
// (G_EX_BILERP_ALL, since RT64's G_EX_BILERP_ONLY takes only a bilerp texture), from the start of func_80068410, which
// draws one sprite, to its end (us.toml's hooks on it), and nothing else is: the 3D, the HUD's sprites and any other
// scene keep the filter they had. At Nearest, RT64 points every texture anyway.
// - 0x22, Bombs Away
// - 0x28, Shy Guy Says
static const u8 sea_scenes[] = { 0x22, 0x28 };

static s32 sea_scene = FALSE;
static s32 sea_sprite = FALSE;

void sea_filter_overlay(s32 overlay) {
    u32 i;

    sea_scene = FALSE;
    for (i = 0; i < sizeof(sea_scenes); i++) {
        if (sea_scenes[i] == overlay) {
            sea_scene = TRUE;
        }
    }
}

// func_80068410(gfx, sprite)'s start: a sprite's frames at 0x4C (their first word, 12 bytes each), the one shown an
// s16 at 0x52, its width a u16 at 4 of it, times the sprite's x scale, a float at 0x14.
void sea_filter_sprite(Gfx** gfx, u8* sprite) {
    u8* frames;
    u8* frame;

    sea_sprite = FALSE;
    if (!sea_scene) {
        return;
    }
    frames = *(u8**)(sprite + 0x4C);
    if (frames == NULL) {
        return;
    }
    frame = *(u8**)frames + *(s16*)(sprite + 0x52) * 12;
    if (*(u16*)(frame + 4) * *(f32*)(sprite + 0x14) >= 320.0f) {
        sea_sprite = TRUE;
        gEXEnable((*gfx)++);
        gEXForceTrueBilerp((*gfx)++, G_EX_BILERP_ALL);
    }
}

// Its end, the same list.
void sea_filter_sprite_drawn(Gfx** gfx) {
    if (sea_sprite) {
        sea_sprite = FALSE;
        gEXForceTrueBilerp((*gfx)++, G_EX_BILERP_NONE);
    }
}
