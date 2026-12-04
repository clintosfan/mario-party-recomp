#include "patches.h"

f32 mp_aspect_ratio(void);

// Piranha's Pursuit (overlay 0x31) draws its 64 rain streaks via a dynamically generated display list
// (func_800FC9C4_PiranhasPursuit) backed by a shared vertex buffer (0x80101120) with 0x80 bytes per raindrop:
// +0x00..+0x1F holds the drop's float state, and +0x20/+0x40/+0x60 hold ring-buffered 2-vertex streaks per frame.
//
// The game's list fails in RT64 for two reasons:
// 1. Each G_VTX writes a raw KSEG0 address (0x80xxxxxx) instead of physical RDRAM (& 0x1FFFFFFF), which RT64 reads as
//    unmapped segment 0x08.
// 2. It draws each streak with L3DEX2 opcode 0x08000200 (G_LINE3D), which standard F3DEX2 does not render.
//
// Here we read each 2-vertex streak without modifying 0x80101120, expand it into a 4-vertex quad in a dedicated
// ring-buffered BSS array, and emit G_VTX (with physical RDRAM address) + G_TRI2 so RT64 renders and interpolates
// the rain streaks natively. We also widen the ambient raindrop X-spawn range (centered at 100.0f) proportionally
// to mp_aspect_ratio() so rain covers edge-to-edge in widescreen while staying unchanged at 4:3.

#define RAIN_DROPS 64
#define RAIN_BUFFERS 4
#define RAIN_HALF_WIDTH 2
#define RAIN_SPAWN_CENTER_X 100.0f

static Vtx rain_quads[RAIN_BUFFERS][RAIN_DROPS][4];

static u32 virt_to_phys(void* ptr) {
    return (u32)ptr & 0x1FFFFFFF;
}

f32 piranhas_rain_widen_x(f32 x) {
    f32 scale = mp_aspect_ratio() * (3.0f / 4.0f);
    if (scale <= 1.0f) {
        return x;
    }
    return RAIN_SPAWN_CENTER_X + (x - RAIN_SPAWN_CENTER_X) * scale;
}

void piranhas_build_rain_dl(u32* dl, u8* vtx_base, u16 frame_idx) {
    u32 buf_idx = (u32)(frame_idx & 0xFFFF) % RAIN_BUFFERS;
    u32 offset = ((u32)(frame_idx & 0xFFFF) << 5) + 0x20;
    s32 i;

    // Preserve the game's two setup display list calls (0x80100358 and 0x80100398), then disable backface culling
    // so thin rain quads are never culled regardless of camera angle.
    *dl++ = 0xDE000000;
    *dl++ = virt_to_phys((void*)0x80100358);
    *dl++ = 0xDE000000;
    *dl++ = virt_to_phys((void*)0x80100398);
    *dl++ = 0xD9FFFFFF;
    *dl++ = 0x00000000;

    for (i = 0; i < RAIN_DROPS; i++) {
        const Vtx* src = (const Vtx*)(vtx_base + offset);
        Vtx* quad = rain_quads[buf_idx][i];
        Vtx head = src[0];
        Vtx tail = src[1];
        s16 x0 = head.v.ob[0];
        s16 y0 = head.v.ob[1];
        s16 z0 = head.v.ob[2];
        s16 x1 = tail.v.ob[0];
        s16 y1 = tail.v.ob[1];
        s16 z1 = tail.v.ob[2];

        quad[0] = head;
        quad[0].v.ob[0] = x0 - RAIN_HALF_WIDTH;
        quad[0].v.ob[1] = y0;
        quad[0].v.ob[2] = z0;

        quad[1] = head;
        quad[1].v.ob[0] = x0 + RAIN_HALF_WIDTH;
        quad[1].v.ob[1] = y0;
        quad[1].v.ob[2] = z0;

        quad[2] = tail;
        quad[2].v.ob[0] = x1 + RAIN_HALF_WIDTH;
        quad[2].v.ob[1] = y1;
        quad[2].v.ob[2] = z1;

        quad[3] = tail;
        quad[3].v.ob[0] = x1 - RAIN_HALF_WIDTH;
        quad[3].v.ob[1] = y1;
        quad[3].v.ob[2] = z1;

        // G_VTX: load 4 vertices (4 * 0x10 = 0x40 bytes) into vertex buffer index 0 (4 * 2 = 8).
        *dl++ = 0x01004008;
        *dl++ = virt_to_phys(quad);

        // G_TRI2: draw triangles (0, 1, 2) and (0, 2, 3) with F3DEX2 doubled vertex indices.
        *dl++ = 0x06000204;
        *dl++ = 0x00000406;

        vtx_base += 0x80;
    }

    *dl++ = 0xE7000000;
    *dl++ = 0x00000000;
    *dl++ = 0xDF000000;
    *dl++ = 0x00000000;
}
