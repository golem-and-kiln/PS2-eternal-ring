/* Ring spell orbital positioning helper. */
#ifndef ER_RING_RING_W50_G_H
#define ER_RING_RING_W50_G_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) RingW50GSpell;

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern f32 game_camera_rot[];

void ring_w50_g_update_orbit_pos(RingW50GSpell *spell, s32 step);

#endif
