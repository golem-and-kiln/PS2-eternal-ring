/* Effect part-masked motion, orb charge/init, and altar gem convergence handlers. */
#ifndef ER_EFFECT_EFFECT_ORB_ALTAR_H
#define ER_EFFECT_EFFECT_ORB_ALTAR_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectOrbAltarVec4;

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x48]; /* 0x40 */
    u8 visible;     /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} EffectOrbAltarBone;

typedef struct {
    EffectOrbAltarBone bones[16]; /* 0x000 */
} EffectOrbAltarModel;

typedef struct {
    u8 pad_00[0x70];            /* 0x000 */
    f32 forward[4];             /* 0x070 */
    u8 pad_80[0x10];            /* 0x080 */
    f32 pos[4];                 /* 0x090 */
    u8 pad_A0[0x40];            /* 0x0A0 */
    EffectOrbAltarModel *model; /* 0x0E0 */
    u8 pad_E4[0x48];            /* 0x0E4 */
    f32 clip_dist;              /* 0x12C */
} EffectOrbAltarActor;

typedef struct {
    EffectOrbAltarActor *actor; /* 0x000 */
    u8 pad_04[0x04];            /* 0x004 */
    s8 hit_applied;             /* 0x008 */
    u8 pad_09[0x07];            /* 0x009 */
    s32 action_idx;             /* 0x010 */
    u8 pad_14[0x18];            /* 0x014 */
    s32 spawn_slot;             /* 0x02C */
    u8 pad_30[0x2A];            /* 0x030 */
    u8 flags;                   /* 0x05A */
    u8 pad_5B[0x11];            /* 0x05B */
    s16 step_timer;             /* 0x06C */
    s16 step_state;             /* 0x06E */
    u8 pad_70[0x04];            /* 0x070 */
    s16 wait_limit;             /* 0x074 */
    u8 pad_76[0x1A];            /* 0x076 */
    f32 velocity[4];            /* 0x090 */
    u8 pad_A0[0x1C];            /* 0x0A0 */
    void *prev_handler;         /* 0x0BC */
    void *on_update;            /* 0x0C0 */
    void *on_hit_a;             /* 0x0C4 */
    void *on_hit_b;             /* 0x0C8 */
    void *on_damage;            /* 0x0CC */
    u8 pad_D0[0x04];            /* 0x0D0 */
    void *on_hit_check;         /* 0x0D4 */
    u8 pad_D8[0x58];            /* 0x0D8 */
    f32 *target_pos;            /* 0x130 */
} EffectOrbAltarCtrl;

typedef struct {
    f32 pos[4];      /* 0x00 */
    f32 rot[4];      /* 0x10 */
    f32 scale[4];    /* 0x20 */
    s32 timer;       /* 0x30 */
    u8 gem_id;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} EffectOrbAltarGemSlot;

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 timer;       /* 0x0C */
    u8 pad_10[0x40]; /* 0x10 */
    s32 phase;       /* 0x50 */
    s32 slot_index;  /* 0x54 */
} EffectOrbAltarEmitEffect;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectOrbAltarParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectOrbAltarParticleExtra;

extern EffectOrbAltarGemSlot entity_altar_gem_slots[];
extern const EffectOrbAltarVec4 enemy_particle_default_color;
extern const EffectOrbAltarVec4 mapobj_unit_vec4;
extern const f64 effect_altar_slot_target_y_base;
extern const f64 effect_altar_flash_scale_outer;
extern const f64 effect_altar_flash_scale_inner;
extern f32 effect_orb_charge_wait_min;
extern f32 effect_orb_charge_wait_max;
extern f32 effect_orb_dash_speed;
extern f32 effect_orb_dash_accel;
extern f32 effect_orb_dash_max_speed;
extern f32 effect_orb_hit_min_speed;
extern f32 effect_orb_hover_ease_rate;
extern f32 effect_orb_hover_ease_max;
extern EffectOrbAltarParticleParams effect_particle_params;
extern EffectOrbAltarParticleExtra effect_particle_extra;
extern u8 *magic_info_table;

extern void effect_beam_play_voice(void *ctrl, s32 index, s32 param_a);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_blend_channels(void *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern void entity_free_voice(void *ctrl, s32 stop_flag);
extern void entity_init_actor_anim_pose(void *actor);
extern void effect_orb_choose_mode(EffectOrbAltarCtrl *ctrl);
extern void effect_orb_update(EffectOrbAltarCtrl *ctrl, EffectOrbAltarActor *actor);
extern s32 effect_orb_check_child_hit(EffectOrbAltarCtrl *ctrl, void *hit);
extern void effect_orb_on_hit(EffectOrbAltarCtrl *ctrl);
extern void effect_orb_on_damage(EffectOrbAltarCtrl *ctrl, EffectOrbAltarActor *actor);
// match: retail callers pass extra pos and volume args ignored by entity_alloc_voice
extern u8 entity_alloc_voice(void *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void effect_orb_steer_hover(EffectOrbAltarCtrl *ctrl, EffectOrbAltarActor *actor);
extern f32 entity_set_velocity_toward(void *ctrl, f32 *target_pos, f32 speed);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void entity_world_to_actor_local_neg_xz(f32 *out, EffectOrbAltarActor *actor, f32 *pos);
extern f32 entity_w31_d_move_local_velocity(void *ctrl, f32 *local_delta, f32 max_speed);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern s32 entity_try_apply(void *slot, s32 mode);
extern void item_spawn_dist_spark(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

s32 effect_step_part_motion(EffectOrbAltarCtrl *ctrl, s32 anim_base, s32 part_mask);
void effect_beam_idle_wait(EffectOrbAltarCtrl *ctrl);
void effect_orb_init(EffectOrbAltarCtrl *ctrl, void *actor_arg);
void effect_orb_charge_attack(EffectOrbAltarCtrl *ctrl, EffectOrbAltarActor *actor);
void effect_altar_gem_gather(EffectOrbAltarEmitEffect *effect);
void effect_altar_gem_converge(EffectOrbAltarEmitEffect *effect);

#endif
