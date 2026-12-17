/* Ring cast A random bolt, height probe, target timeout, and center snap helpers. */
#ifndef ER_RING_RING_CAST_A_H
#define ER_RING_RING_CAST_A_H

#include "common.h"
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    u8 pad_00[0x19A]; /* 0x000 */
    s16 timer_val;    /* 0x19A */
} RingCastATargetStats;

typedef struct {
    u8 pad_00[0x118];            /* 0x000 */
    f32 height;                  /* 0x118 */
    RingCastATargetStats *stats; /* 0x11C */
} RingCastATargetActor;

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
    void *effect_slot;             /* 0x24 */
    u8 pad_28[0x28];               /* 0x28 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
    s32 kind;                      /* 0x70 */
    u8 pad_74[0x2C];               /* 0x74 */
} __attribute__((aligned(8))) RingCastASpell;

extern f32 sin_cos_table[];
extern s16 player_light_dark_stats[];

extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
extern void ring_helix_spawn_scaled_arc_segment(RingCastASpell *spell, f32 *src_pos, f32 *dst_pos, f32 radius);

void ring_cast_a_spawn_random_bolt(RingCastASpell *spell, f32 radius);
s32 ring_cast_a_probe_max_height(RingCastASpell *spell, f32 *out_max);
s32 ring_cast_a_check_target_timeout(RingCastASpell *spell);
s32 ring_cast_a_snap_to_target_center(RingCastASpell *spell);

#endif
