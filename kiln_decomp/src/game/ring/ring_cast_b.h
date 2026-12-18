/* Ring spell cast charge, target sync, and ground snap helpers. */
#ifndef ER_RING_RING_CAST_B_H
#define ER_RING_RING_CAST_B_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingCastBVec4;

typedef struct {
    u16 active;                    /* 0x00 */
    u16 pad_02;                    /* 0x02 */
    u32 timer;                     /* 0x04 */
    u8 pad_08[0x18];               /* 0x08 */
    ActiveActorSlot *target_actor; /* 0x20 */
    u8 pad_24[0x2C];               /* 0x24 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
    u8 pad_70[0x30];               /* 0x70 */
} __attribute__((aligned(8))) RingCastBSpell;

extern f32 player_eye_height_offset[];
extern const RingCastBVec4 effect_scale_one_vec4;
extern const RingCastBVec4 effect_color_128_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);

void ring_cast_b_emit_charge_ring(RingCastBSpell *spell);
s32 ring_cast_b_sync_target_pos(RingCastBSpell *spell);
void ring_cast_b_snap_pos_to_ground(f32 *pos);

#endif
