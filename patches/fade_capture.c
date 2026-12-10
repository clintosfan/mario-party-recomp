#include "patches.h"

// The game's screen captures, 320x240 16-bit pictures of the screen the RDP draws as a scene fades out or a screen
// freezes behind a window, drawn into static buffers here rather than into the heap block the game allocates for each.
// - func_80072B5C (src/72D90.c), the freeze fade (types 253 and 254): it allocates 153664 bytes of the heap
//   (HuMemDirectMalloc), draws the screen into the block rounded up to 64 (D_800F545C), draws that picture faded over
//   the next frames and frees the block once the fade in ends (func_800729C8, or the pause's func_8007B4AC when the
//   pause took it over, func_8007B47C).
// - func_8007B210, a freeze behind a window: the same from func_80023668's heap, its picture in D_800E4344, freed by
//   func_8007B3E8.
// The game then decodes models and pictures into that memory. Without render to RAM, RT64 keeps the framebuffer it drew
// there, and a texture later loaded from those bytes was drawn from the old screen, not from what the CPU wrote: parts
// of a board's characters and props were drawn as the old picture or not at all (Boo's body on DK's Jungle Adventure
// with only his face left, parts of Bowser), a rules screen's preview black. RT64_DROP_CPU_WRITTEN_FRAMEBUFFERS
// (CMakeLists.txt) drops such a framebuffer only once the CPU has rewritten a quarter of it, and a model decoded into
// less of it was still drawn from the picture. Here the heap blocks are still allocated and freed as the game does, so
// the heap holds what it does on a console, and the RDP draws into and reads from buffers nothing else uses.
// The freeze fade alternates between two: the pause can keep the last one's picture (func_8007B47C) while another
// fade captures.

extern void* D_800C6104;
extern Gfx D_800C6108[];
extern Gfx* D_800E4340;
extern s32 D_800E4344;
extern s8 D_800E4348;
extern Gfx* D_800E434C;
extern s16 D_800E4350;
extern f32 D_800F5024;
extern u8 D_800F50B8;
extern s32 D_800F545C;

void func_80072C34(Gfx** arg0, s32 arg1);
void func_80072E5C(Gfx** arg0, s32 arg1);
void func_8007B420(Gfx** arg0);
s16 func_8002451C(s32, void*, s32);

static u16 fade_captures[2][SCREEN_WIDTH * SCREEN_HEIGHT] __attribute__((aligned(64)));
static u16 window_capture[SCREEN_WIDTH * SCREEN_HEIGHT] __attribute__((aligned(64)));

RECOMP_PATCH s32 func_80072B5C(Gfx** arg0) {
    gSPDisplayList((*arg0)++, D_800C6108);

    if (D_800F5024 == 0.0f) {
        D_800C6104 = HuMemDirectMalloc(153664);
        // @recomp The picture in a static buffer, not the one the pause keeps (above).
        D_800F545C = (D_800F50B8 != 0 && D_800E4344 == (s32) fade_captures[0]) ? (s32) fade_captures[1]
                                                                                 : (s32) fade_captures[0];
        func_80072C34(arg0, D_800F545C);
        return 1;
    }

    func_80072E5C(arg0, D_800F545C);

    if (D_800F5024 > 1.0f) {
        return 0;
    }

    return 1;
}

RECOMP_PATCH void func_8007B210(void) {
    Gfx* sp10;

    D_800E4340 = func_80023668(153664);
    sp10 = D_800E434C = func_80023668(6400);

    // @recomp The picture in a static buffer (above).
    D_800E4344 = (s32) window_capture;
    D_800E4350 = func_8002451C(0, &func_8007B420, 6);

    gSPDisplayList(sp10++, D_800C6108);
    func_80072C34(&sp10, D_800E4344);
    gSPEndDisplayList(sp10);

    D_800E4348 = 0;
}
