/* Effect-driven creature behavior state machines, kinematics, and orb helpers. */
#ifndef ER_EFFECT_EFFECT_BEHAV_H
#define ER_EFFECT_EFFECT_BEHAV_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];
    f32 local_pos[4];
    f32 wing_rot[4];
    u8 pad_60[0x18];
    u8 sub_flag;
    u8 pad_79[0x0F];
    u8 visible;
    u8 anim_phase;
    u8 pad_8A[2];
    u16 state_id;
    u8 pad_8E[0x12];
} EffectBehavBone;

typedef struct {
    EffectBehavBone bones[52];
} EffectBehavModel;

typedef struct {
    u8 pad_00[0x1A4];
    s16 sfx_ids[32];
} EffectBehavActorData;

typedef struct {
    u8 pad_00[0x70];
    f32 forward[4];
    u8 pad_80[0x10];
    f32 pos[4];
    f32 rot[4];
    u8 pad_B0[0x30];
    EffectBehavModel *model;
    u8 pad_E4[0x38];
    EffectBehavActorData *data;
    u8 pad_120[0x0C];
    f32 clip_dist;
    u8 pad_130[0x17];
    u8 anim_flags;
} EffectBehavActor;

typedef struct {
    u8 pad_00[0x4C];
    f32 scale;
    u8 pad_50[0x14];
    f32 param_64;
} EffectBehavLinked;

typedef struct EffectBehavCtrl EffectBehavCtrl;

typedef struct {
    u8 pad_00[8];
    EffectBehavCtrl *owner;
} EffectBehavHitInfo;

typedef void (*EffectBehavUpdateFn)(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
typedef void (*EffectBehavHitFn)(EffectBehavCtrl *ctrl);
typedef void (*EffectBehavDamageFn)(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
typedef s32 (*EffectBehavHitCheckFn)(EffectBehavCtrl *ctrl, EffectBehavHitInfo *hit);

struct EffectBehavCtrl {
    EffectBehavActor *actor;
    u8 pad_04[4];
    s8 hit_applied;
    u8 pad_09[5];
    s8 phase;
    s8 track_target;
    s32 action_timer;
    u8 pad_14[0x18];
    union {
        s32 spawn_slot;
        EffectBehavLinked *linked;
    } sub;
    f32 orbit_angle;
    u8 pad_34[0x14];
    f32 offset_x;
    f32 offset_y;
    u8 pad_50[0x0A];
    u8 flags;
    u8 pad_5B[9];
    s16 health;
    u8 pad_66[6];
    s16 step_timer;
    s16 step_state;
    u8 pad_70[4];
    s16 wait_limit;
    u8 pad_76[3];
    u8 voice_id;
    u8 pad_7A[0x16];
    f32 velocity[4];
    u8 pad_A0[0x10];
    f32 accel_y;
    f32 param_b4;
    u8 pad_B8[8];
    EffectBehavUpdateFn on_update;
    EffectBehavHitFn on_hit_a;
    EffectBehavHitFn on_hit_b;
    EffectBehavDamageFn on_damage;
    u8 pad_D0[4];
    EffectBehavHitCheckFn on_hit_check;
    u8 pad_D8[0x14];
    EffectBehavCtrl *child;
    EffectBehavCtrl *sibling;
    u8 pad_F4[0x3C];
    f32 *target_pos;
};

void effect_behav_emerge_step(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_raise_head(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_hover_cycle(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_dive_finish(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_primary_update(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_retract_step(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
s32 effect_behav_rand_slot(void);
void effect_behav_init_slot(EffectBehavCtrl *ctrl, EffectBehavActor *actor, s32 slot_idx);
void effect_behav_copy_spawn_pos(f32 *out_pos, EffectBehavCtrl *ctrl, s32 slot_idx);
void effect_behav_set_neck_visible(EffectBehavActor *actor, s32 visible);
void effect_behav_aim_neck_bones(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_behav_aim_wing_bones(EffectBehavActor *actor, f32 tilt);
f32 effect_behav_calc_flap_wave(EffectBehavCtrl *ctrl);
void effect_orb_enter(EffectBehavCtrl *ctrl);
void effect_orb_idle_wait(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_orb_update(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
s32 effect_orb_check_child_hit(EffectBehavCtrl *ctrl, EffectBehavHitInfo *hit);
void effect_orb_on_hit(EffectBehavCtrl *ctrl);
void effect_orb_on_damage(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_orb_steer_hover(EffectBehavCtrl *ctrl, EffectBehavActor *actor);
void effect_orb_choose_mode(EffectBehavCtrl *ctrl);
void effect_orb_set_linked_param(EffectBehavCtrl *ctrl, f32 value);
void effect_orb_update_child_rings(EffectBehavCtrl *ctrl);

extern f32 effect_behav_emerge_splash_frame;
extern f32 map_winged_flap_sfx_range;
extern f32 effect_behav_emerge_blend_frames_2;
extern f32 effect_emerge_anim_speed;
extern f32 effect_behav_emerge_blend_frames;
extern f32 effect_emerge_anim_blend_speed;
extern f32 effect_behav_hover_init_vel_y;
extern f32 effect_behav_hover_flap_lift;
extern f32 effect_flap_accel_y;
extern f32 effect_behav_hover_ceiling_y;
extern f32 effect_behav_emerge_turn_rate;
extern f32 player_tilt_angle[];
extern f32 effect_behav_dive_fx_delay_ticks;
extern f32 effect_behav_dive_fx_scale_a;
extern f32 effect_dive_fx_scale_b;
extern f32 effect_behav_dive_wave_ticks;
extern f32 effect_dive_pitch_ease_rate;
extern f32 effect_dive_gravity;
extern f32 effect_behav_retract_accel_y;
extern f32 effect_dive_voice_and_height_limit;
extern sceVu0FMATRIX identity_matrix;
extern u8 effect_behav_neck_tip_aim_limits[];
extern u8 effect_behav_neck_mid_aim_limits[];
extern u8 effect_behav_neck_base_aim_limits[];
extern f32 effect_slot_spawn_positions[][4];
extern f32 effect_behav_neck_upper_aim_rate;
extern f32 effect_behav_neck_mid_aim_rate;
extern f32 effect_neck_base_aim_rate;
extern u8 effect_orb_bone_aim_limits_rad[];
extern f32 effect_orb_bone_aim_rate;
extern f32 effect_orb_hover_max_dist;
extern f32 effect_orb_hover_strafe_scale;
extern f32 effect_orb_hover_vel_y_step_2;
extern f32 effect_orb_hover_z_accel;
extern f32 effect_orb_hover_accel_x;
extern f32 effect_orb_hover_vel_y_step;
extern f32 effect_orb_hover_forward_limit;
extern f32 effect_orb_hover_ease_rate;
extern f32 effect_orb_hover_ease_max;
extern f32 effect_orb_strafe_decay;
extern f32 effect_orb_child_ring_params[];
extern f32 effect_orb_child_voice_scale;

#endif
