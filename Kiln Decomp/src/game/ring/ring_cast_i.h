/* Ring cast spell target-sync, seek, and state dispatcher helpers. */
#ifndef ER_RING_RING_CAST_I_H
#define ER_RING_RING_CAST_I_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 position[4]; /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0x64]; /* 0x0B0 */
    f32 scale_base;  /* 0x114 */
    f32 scale_alt;   /* 0x118 */
} RingCastIActor;

typedef struct {
    RingCastIActor *actor; /* 0x00 */
    u8 pad_04[0x56];       /* 0x04 */
    u8 flags;              /* 0x5A */
} RingCastIOwner;

typedef struct {
    RingCastIActor *actor; /* 0x00 */
} RingCastITarget;

typedef struct {
    u8 pad_00[0x14]; /* 0x00 */
    f32 range;       /* 0x14 */
} RingCastIMeta;

typedef struct {
    u16 active;            /* 0x00 */
    u16 pad_02;            /* 0x02 */
    u32 timer;             /* 0x04 */
    RingCastIOwner *owner; /* 0x08 */
    u32 flags;             /* 0x0C */
    s32 max_timer;         /* 0x10 */
    s32 sub_timer;         /* 0x14 */
    s32 state;             /* 0x18 */
    s32 phase_timer;       /* 0x1C */
    void *target;          /* 0x20 */
    u32 saved_timer;       /* 0x24 */
    u8 pad_28[0x28];       /* 0x28 */
    f32 pos[4];            /* 0x50 */
    f32 rot[4];            /* 0x60 */
    s32 kind;              /* 0x70 */
    RingCastIMeta *meta;   /* 0x74 */
    s8 active_flag;        /* 0x78 */
    u8 pad_79[0x27];       /* 0x79 */
} __attribute__((aligned(8))) RingCastISpell;

typedef void (*RingCastIStateFunc)(RingCastISpell *spell);

extern f32 game_camera[];
extern RingCastIStateFunc ring_cast_i_spell_a_state_funcs[];
extern RingCastIStateFunc ring_pillar_wave_spell_funcs[];
extern RingCastIStateFunc ring_wave_spell_state_funcs[];

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void *item_spell_find_nearest_target(RingCastISpell *spell, f32 *pos, s32 mode, f32 *out_dist);
extern void effect_w33_c_find_spell_target(void);
extern s32 ui_orbit_spell_follow_target(void);
extern void ui_orbit_spell_emit_particles(RingCastISpell *spell);

s32 ring_cast_i_sync_target_pos(RingCastISpell *spell);
void ring_cast_i_spell_a_update(RingCastISpell *spell);
void ring_cast_i_spell_a_seek(RingCastISpell *spell);
void ring_cast_i_spell_b_update(RingCastISpell *spell);
void ring_cast_i_spell_c_update(RingCastISpell *spell);

#endif
