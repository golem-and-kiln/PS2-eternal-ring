/* Ring cast target placement, ground snap, probe, and rear offset helpers. */
#ifndef ER_RING_RING_CAST_F_H
#define ER_RING_RING_CAST_F_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vec_math.h"
#include "math/vu0.h"

typedef struct {
    u16 active;                    /* 0x00 */
    u16 pad_02;                    /* 0x02 */
    u32 timer;                     /* 0x04 */
    void *owner;                   /* 0x08 */
    u32 flags;                     /* 0x0C */
    s32 max_timer;                 /* 0x10 */
    s32 sub_timer;                 /* 0x14 */
    s32 state;                     /* 0x18 */
    s32 phase_timer;               /* 0x1C */
    ActiveActorSlot *target_actor; /* 0x20 */
    u8 pad_24[0x2C];               /* 0x24 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
    u8 pad_70[0x30];               /* 0x70 */
} __attribute__((aligned(8))) RingCastFSpell;

extern f32 sin_cos_table[];
extern sceVu0FMATRIX identity_matrix;
extern f32 game_camera[];
extern f32 player_eye_height_offset[];

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
extern void ring_cast_e_snap_ground_pos(RingCastFSpell *spell, f32 *out_pos);

s32 ring_cast_f_probe_max_height(void *probe_pos, f32 *out_max);
void ring_cast_f_place_target_a(RingCastFSpell *spell, f32 *out_pos, f32 dist);
void ring_cast_f_snap_to_ground_a(RingCastFSpell *spell, f32 *out_pos);
void ring_cast_f_calc_rear_offset(RingCastFSpell *spell, f32 *out_pos);
void ring_cast_f_place_target_b(RingCastFSpell *spell, f32 *out_pos, f32 dist);

#endif
