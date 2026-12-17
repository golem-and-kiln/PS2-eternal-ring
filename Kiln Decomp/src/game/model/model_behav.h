/* Model stalker and sentinel behavior states, dodge checks, and beam helpers. */
#ifndef ER_MODEL_MODEL_BEHAV_H
#define ER_MODEL_MODEL_BEHAV_H

#include "common.h"

typedef struct {
    u8 pad00[0x8C]; /* 0x000 */
    u16 bone0_state; /* 0x08C */
    u8 pad8E[0x1DE]; /* 0x08E */
    u16 bone3_state; /* 0x26C */
    u8 pad26E[0x9A]; /* 0x26E */
    u8 eye_flag; /* 0x308 */
} ModelBehavSkeleton;

typedef struct {
    u8 pad00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 padB0[0x30]; /* 0x0B0 */
    ModelBehavSkeleton *skeleton; /* 0x0E0 */
    u8 padE4[0x63]; /* 0x0E4 */
    u8 actor_flags; /* 0x147 */
} ModelBehavActor;

typedef struct {
    u8 pad00[0x10]; /* 0x00 */
    f32 step_height; /* 0x10 */
    u8 anim_a; /* 0x14 */
    u8 anim_b; /* 0x15 */
} ModelBehavDodgeCfg;

typedef struct {
    u8 pad00[0x4C]; /* 0x00 */
    f32 alpha; /* 0x4C */
    f32 pos[4]; /* 0x50 */
    f32 pad60; /* 0x60 */
    f32 yaw; /* 0x64 */
} ModelBehavBeam;

typedef struct {
    ModelBehavActor *actor; /* 0x000 */
    u16 state_flags; /* 0x004 */
    u8 pad06[0x02]; /* 0x006 */
    s8 hit_flag; /* 0x008 */
    u8 pad09[0x05]; /* 0x009 */
    s8 turn_side; /* 0x00E */
    s8 sub_phase; /* 0x00F */
    s32 turn_steps; /* 0x010 */
    s32 idle_frames; /* 0x014 */
    s32 move_anim; /* 0x018 */
    u8 pad1C[0x0C]; /* 0x01C */
    s32 dash_count; /* 0x028 */
    s32 attack_cycles; /* 0x02C */
    f32 saved_vec[4]; /* 0x030 */
    u8 pad40[0x08]; /* 0x040 */
    union {
        f32 move_speed;
        ModelBehavBeam *beam;
        s32 raw;
    } work48; /* 0x048 */
    union {
        f32 target_yaw;
        s32 raw;
    } work4C; /* 0x04C */
    u8 pad50[0x0A]; /* 0x050 */
    u8 ctrl_flags; /* 0x05A */
    u8 pad5B; /* 0x05B */
    s16 reset_5c; /* 0x05C */
    u8 pad5E[0x0E]; /* 0x05E */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[0x04]; /* 0x070 */
    s16 wait_timer; /* 0x074 */
    u8 pad76[0x0A]; /* 0x076 */
    f32 aim_pos[4]; /* 0x080 */
    f32 push_vec[4]; /* 0x090 */
    u8 padA0[0x10]; /* 0x0A0 */
    f32 step_height; /* 0x0B0 */
    f32 push_scale; /* 0x0B4 */
    u8 padB8[0x08]; /* 0x0B8 */
    void *on_update; /* 0x0C0 */
    void *on_damage_a; /* 0x0C4 */
    void *on_damage_b; /* 0x0C8 */
    void *on_death; /* 0x0CC */
    u8 padD0[0x10]; /* 0x0D0 */
    void *on_evade; /* 0x0E0 */
    u8 padE4[0x14]; /* 0x0E4 */
    void *on_alert; /* 0x0F8 */
    u8 padFC[0x34]; /* 0x0FC */
    f32 *target_pos; /* 0x130 */
    u8 pad134[0x14]; /* 0x134 */
    f32 range_min; /* 0x148 */
    f32 range_max; /* 0x14C */
} ModelBehavCtrl;

void model_behav_arena_effect(ModelBehavCtrl *ctrl, f32 *pos);
s32 model_behav_try_dodge(ModelBehavCtrl *ctrl);
s32 model_behav_can_dodge_dir(ModelBehavCtrl *ctrl, f32 dir_x, f32 dir_z);
void model_behav_stalk_approach(ModelBehavCtrl *ctrl);
void model_behav_stalk_wait(ModelBehavCtrl *ctrl);
void model_behav_stalk_retreat(ModelBehavCtrl *ctrl);
void model_behav_stalk_attack(ModelBehavCtrl *ctrl, ModelBehavActor *target);
void model_behav_stalk_on_damage(ModelBehavCtrl *ctrl);
void model_behav_stalk_update(ModelBehavCtrl *ctrl, ModelBehavActor *target);
void model_behav_sentinel_idle(ModelBehavCtrl *ctrl, ModelBehavActor *target);
void model_behav_sentinel_update(ModelBehavCtrl *ctrl, ModelBehavActor *target);
void model_behav_sentinel_clear_beam(ModelBehavCtrl *ctrl);
void model_behav_sentinel_on_damage(ModelBehavCtrl *ctrl);
void model_behav_sentinel_on_death(ModelBehavCtrl *ctrl, ModelBehavActor *target);
void model_behav_calc_beam_origin(f32 *out_pos, ModelBehavActor *actor);
void model_behav_update_beam_pos(ModelBehavCtrl *ctrl);
f32 model_behav_get_beam_alpha(ModelBehavCtrl *ctrl);
s32 model_behav_step_wing_flap(ModelBehavCtrl *ctrl);

extern f32 arena_center_pos[];
extern f32 model_behav_arena_fx_zero_rot[];
extern f32 model_sentinel_head_aim_limits[];
#endif
