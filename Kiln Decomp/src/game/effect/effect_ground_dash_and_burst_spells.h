/* Radial shockwave burst, dual-burst stream, and ground-dash trail spell handlers. */
#ifndef ER_EFFECT_EFFECT_GROUND_DASH_AND_BURST_SPELLS_H
#define ER_EFFECT_EFFECT_GROUND_DASH_AND_BURST_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectGroundDashVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} EffectGroundDashParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectGroundDashParticleExtra;

typedef struct {
    u8 pad_00[0x54]; /* 0x00 */
    f32 start_time;  /* 0x54 */
} EffectGroundDashLifeSource;

typedef struct {
    u8 pad_00[0xE0];                         /* 0x00 */
    EffectGroundDashLifeSource *life_source; /* 0xE0 */
} EffectGroundDashParticleOwner;

typedef struct {
    u8 pad_00[0x04];                      /* 0x00 */
    EffectGroundDashParticleOwner *owner; /* 0x04 */
} EffectGroundDashParticleNode;

typedef struct {
    u16 active;                             /* 0x00 */
    u16 spell_id;                           /* 0x02 */
    u32 timer;                              /* 0x04 */
    void *owner;                            /* 0x08 */
    u32 flags;                              /* 0x0C */
    s32 max_timer;                          /* 0x10 */
    s32 sub_timer;                          /* 0x14 */
    s32 state;                              /* 0x18 */
    u8 pad_1C[0x04];                        /* 0x1C */
    void *target;                           /* 0x20 */
    EffectGroundDashParticleNode *particle; /* 0x24 */
    u8 pad_28[0x24];                        /* 0x28 */
    f32 orbit_angle_y;                      /* 0x4C */
    f32 pos[4];                             /* 0x50 */
    f32 rot[4];                             /* 0x60 */
    s32 kind;                               /* 0x70 */
    void *meta;                             /* 0x74 */
    s8 active_flag;                         /* 0x78 */
    u8 pad_79[0x02];                        /* 0x79 */
    s8 se_slot;                             /* 0x7B */
    u8 pad_7C[0x24];                        /* 0x7C */
} __attribute__((aligned(8))) EffectGroundDashSpell;

typedef void (*EffectGroundDashStateFunc)(EffectGroundDashSpell *spell);
typedef u32 (*EffectGroundDashMoveFn)(EffectGroundDashSpell *spell);

extern EffectGroundDashParticleParams effect_particle_params;
extern EffectGroundDashParticleExtra effect_particle_extra;
extern const EffectGroundDashVec4 effect_scale_one_vec4;
extern const EffectGroundDashVec4 effect_color_128_vec4;
extern EffectGroundDashStateFunc effect_spell_state_funcs[];
extern EffectGroundDashMoveFn effect_spell_move_ground_fn;
extern f32 effect_last_spawn_pos[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void effect_w29_b_max_actor_mark(void *target, s32 value);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w45_a_offset_pos_by_rot(EffectGroundDashSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectGroundDashSpell *spell);
extern EffectGroundDashParticleNode *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectGroundDashSpell *spell, s32 param, f32 scale);
extern void menu_spell_clear_extra(EffectGroundDashSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void player_w50_d_emit_dual_burst(EffectGroundDashSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_radial_shockwave_burst_emit(EffectGroundDashSpell *spell);
void effect_bound_dash_spell_init(EffectGroundDashSpell *spell);
void effect_dual_burst_charge_update(EffectGroundDashSpell *spell);
void effect_dual_burst_stream_update(EffectGroundDashSpell *spell);
void effect_ground_dash_charge_update(EffectGroundDashSpell *spell);
void effect_ground_dash_trail_update(EffectGroundDashSpell *spell);

#endif
