#include "patches.h"

// The minigames whose near plane cuts what falls toward the camera, by their overlay: as the overlay sets its camera's
// projection (func_8001D494, src/1DE40.c), its near plane is moved closer, the field of view and the far plane kept.
// - 0x14, Coin Block Blitz: the camera is 3510 from the field's middle (func_800F6D08_CoinBlockBlitz) and its near
//   plane 2500 out (func_800F65E0_CoinBlockBlitz), so a ? block falling into the field's back half from high up, nearer
//   the camera than that, was drawn cut along the plane, a slant through it, with the cube's inside showing through
//   the cut until it fell past it. At 500, every block is drawn whole all the way down.
typedef struct {
    u8 overlay;
    f32 near;
    f32 far;
    f32 nearer;
} NearPlane;

static const NearPlane near_planes[] = {
    { 0x14, 2500.0f, 6000.0f, 500.0f },
};

static s32 near_plane_scene = -1;

void near_plane_overlay(s32 overlay) {
    near_plane_scene = overlay;
}

RECOMP_PATCH void func_8001D494(s16 index, f32 arg1, f32 arg2, f32 arg3) {
    unk_Struct00* temp_v0;
    u32 i;

    // @recomp The overlay's own near and far, its near plane moved closer (above).
    for (i = 0; i < sizeof(near_planes) / sizeof(near_planes[0]); i++) {
        if (near_planes[i].overlay == near_plane_scene && near_planes[i].near == arg2 && near_planes[i].far == arg3) {
            arg2 = near_planes[i].nearer;
        }
    }

    temp_v0 = &D_800C3110[index];
    temp_v0->unk_40 = arg1;
    temp_v0->unk_44 = arg2;
    temp_v0->unk_48 = arg3;
    temp_v0->unk4C = 1;
}
