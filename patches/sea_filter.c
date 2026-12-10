#include "patches.h"
#include "rt64_extended_gbi.h"

// Bombs Away's and Shy Guy Says' seas, smooth at a high resolution (n64hub/mario-party-recomp#379). A 3D part's texture
// filter is D_800C3508's, by its material (src/2C0C0.c's func_800318D0): point, average, bilerp, point. The sea's is
// average, which RT64 draws at Texture Filtering = Original with the N64's 3-point filter, so each sea texel, 20 to 50
// pixels wide at 4K, showed a diagonal ridge, row after row across the water. While either plays, an average part is
// drawn bilerp, and RT64 draws its bilerp 3D with true bilinear (G_EX_BILERP_ONLY): from each camera's scissor, as its
// models start (func_8001D7DC, widescreen.c), to the end of their pass (func_8002D614, us.toml's hook), so a point
// texture stays sharp and the HUD drawn after keeps the 3-point filter. At Nearest, RT64 points every texture anyway.
// - 0x22, Bombs Away
// - 0x28, Shy Guy Says
static const u8 sea_scenes[] = { 0x22, 0x28 };

static s32 sea_scene = FALSE;

void sea_filter_overlay(s32 overlay) {
    u32 i;

    sea_scene = FALSE;
    for (i = 0; i < sizeof(sea_scenes); i++) {
        if (sea_scenes[i] == overlay) {
            sea_scene = TRUE;
        }
    }
    D_800C3508[1] = sea_scene ? G_TF_BILERP : G_TF_AVERAGE;
}

void sea_filter_models(Gfx** gfx) {
    if (sea_scene) {
        gEXForceTrueBilerp((*gfx)++, G_EX_BILERP_ONLY);
    }
}

void sea_filter_models_drawn(void) {
    if (sea_scene) {
        gEXForceTrueBilerp(D_800F37DC++, G_EX_BILERP_NONE);
    }
}
