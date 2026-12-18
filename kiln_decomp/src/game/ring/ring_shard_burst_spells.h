/* Ring burst trail and shard burst spell state handlers. */
#ifndef ER_RING_RING_SHARD_BURST_SPELLS_H
#define ER_RING_RING_SHARD_BURST_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingShardBurstVec4;

typedef struct {
    f32 min_height; /* 0x00 */
    f32 probe_y;    /* 0x04 */
    f32 out_height; /* 0x08 */
    f32 pad_0C;     /* 0x0C */
} RingShardBurstProbeBounds;

typedef union {
    RingShardBurstVec4 vec4;
    RingShardBurstProbeBounds bounds;
} RingShardBurstScaleWork;

typedef struct {
    s32 types[8]; /* 0x00 */
} RingShardBurstParticleTypes;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 20;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 11;
    } bits;
} RingShardBurstParticleCtrl;

typedef struct {
    s32 life;                        /* 0x00 */
    s32 fade;                        /* 0x04 */
    s32 param_08;                    /* 0x08 */
    s32 param_0C;                    /* 0x0C */
    s32 param_10;                    /* 0x10 */
    s32 param_14;                    /* 0x14 */
    s32 param_18;                    /* 0x18 */
    RingShardBurstParticleCtrl ctrl; /* 0x1C */
} RingShardBurstParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingShardBurstParticleExtra;

typedef struct {
    u8 pad_00[0x114]; /* 0x000 */
    f32 radius;       /* 0x114 */
} RingShardBurstTargetActor;

typedef struct {
    RingShardBurstTargetActor *actor; /* 0x00 */
} RingShardBurstTargetSlot;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 pad_02;                       /* 0x02 */
    u32 timer;                        /* 0x04 */
    void *owner;                      /* 0x08 */
    u32 flags;                        /* 0x0C */
    s32 max_timer;                    /* 0x10 */
    s32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    s32 phase_timer;                  /* 0x1C */
    RingShardBurstTargetSlot *target; /* 0x20 */
    u8 pad_24[0x2C];                  /* 0x24 */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
    s32 kind;                         /* 0x70 */
    s32 damage;                       /* 0x74 */
    s8 active_flag;                   /* 0x78 */
    u8 pad_79[2];                     /* 0x79 */
    s8 se_slot;                       /* 0x7B */
    u8 pad_7C[0x24];                  /* 0x7C */
} __attribute__((aligned(8))) RingShardBurstSpell;

typedef void (*RingShardBurstStateFunc)(RingShardBurstSpell *spell);

extern f32 sin_cos_table[];
extern f32 effect_last_spawn_pos[];
extern RingShardBurstParticleParams effect_particle_params;
extern RingShardBurstParticleExtra effect_particle_extra;
extern RingShardBurstStateFunc effect_spell_state_funcs[];
extern const RingShardBurstVec4 wind_spell_unit_vec;
extern const RingShardBurstVec4 wind_spell_gray_color;
extern const RingShardBurstParticleTypes ring_shard_particle_types;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_Copy(void *dst, void *src);
extern s32 effect_check_spell_hit(RingShardBurstSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern RingShardBurstSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern s32 effect_w33_c_follow_target_center(RingShardBurstSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern void ui_menu_effect_calc_radial_offset(s32 slot_index, s32 step, f32 *out_vec);
extern u64 ui_menu_effect_check_target_flag80(RingShardBurstSpell *spell);
extern s32 ui_menu_effect_has_active_sibling(RingShardBurstSpell *spell);
extern s32 ui_menu_effect_probe_bounds(void *probe_pos, RingShardBurstProbeBounds *bounds);

void ring_burst_trail_update(RingShardBurstSpell *spell);
void ring_shard_burst_charge_state(RingShardBurstSpell *spell);
void ring_shard_burst_fly_state(RingShardBurstSpell *spell);
void ring_shard_burst_detonate_state(RingShardBurstSpell *spell);
void ring_shard_burst_shatter_state(RingShardBurstSpell *spell);

#endif
