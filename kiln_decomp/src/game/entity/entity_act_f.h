/* Entity wing-boss action states, movement, jump attacks, and callbacks. */
#ifndef ER_ENTITY_ENTITY_ACT_F_H
#define ER_ENTITY_ENTITY_ACT_F_H

#include "common.h"
#include <math.h>
#include <stdlib.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4];/* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 hidden;       /* 0x88 */
    u8 pad_89[3];    /* 0x89 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EntityActFBone;    /* 0xA0 */

typedef struct {
    u8 pad_00[0x90];       /* 0x000 */
    f32 pos[4];            /* 0x090 */
    f32 rot[4];            /* 0x0A0 */
    u8 pad_B0[0x30];       /* 0x0B0 */
    EntityActFBone *bones; /* 0x0E0 */
    u8 pad_E4[0x4C];       /* 0x0E4 */
    f32 clip_dist;         /* 0x130 */
    u8 pad_134[0x13];      /* 0x134 */
    u8 anim_flags;         /* 0x147 */
} EntityActFActor;

typedef struct {
    EntityActFActor *actor; /* 0x000 */
    u8 pad_04[4];           /* 0x004 */
    s8 hit_flag;            /* 0x008 */
    u8 pad_09[7];           /* 0x009 */
    s32 state_timer;        /* 0x010 */
    s32 sub_counter;        /* 0x014 */
    s32 wait_timer;         /* 0x018 */
    s32 lerp_timer;         /* 0x01C */
    s32 wing_a_angle;       /* 0x020 */
    s32 wing_a_dir;         /* 0x024 */
    s32 wing_b_angle;       /* 0x028 */
    s32 wing_b_dir;         /* 0x02C */
    f32 work_30;            /* 0x030 */
    f32 work_34;            /* 0x034 */
    f32 work_38;            /* 0x038 */
    f32 work_3C;            /* 0x03C */
    f32 delta_x;            /* 0x040 */
    f32 delta_y;            /* 0x044 */
    f32 delta_z;            /* 0x048 */
    u8 pad_4C[4];           /* 0x04C */
    f32 rise_accum;         /* 0x050 */
    f32 max_rise;           /* 0x054 */
    u16 pad_58;             /* 0x058 */
    u8 flags;               /* 0x05A */
    u8 pad_5B;              /* 0x05B */
    s16 reset_flag;         /* 0x05C */
    u8 pad_5E[6];           /* 0x05E */
    s16 health;             /* 0x064 */
    u8 pad_66[6];           /* 0x066 */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x10];        /* 0x070 */
    f32 anchor_pos[4];      /* 0x080 */
    f32 velocity[4];        /* 0x090 */
    u8 pad_A0[0x10];        /* 0x0A0 */
    f32 vel_y_step;         /* 0x0B0 */
    f32 motion_rate;        /* 0x0B4 */
    u8 pad_B8[4];           /* 0x0B8 */
    void *prev_step_fn;     /* 0x0BC */
    void *on_hit_a;         /* 0x0C0 */
    void *on_hit_b;         /* 0x0C4 */
    void *on_hit_c;         /* 0x0C8 */
    void *on_damage;        /* 0x0CC */
    u8 pad_D0[0x10];        /* 0x0D0 */
    void *on_alt;           /* 0x0E0 */
    u8 pad_E4[0x4C];        /* 0x0E4 */
    f32 *target_pos;        /* 0x130 */
} EntityActFCtrl;

typedef struct {
    f32 offset[4]; /* 0x00 */
    f32 vel_y;     /* 0x10 */
    u8 anim_rise;  /* 0x14 */
    u8 anim_end;   /* 0x15 */
    u16 pad_16;    /* 0x16 */
    f32 dist;      /* 0x18 */
} EntityActFAttackParam;

extern f32 entity_idle_turn_forward_speed;
extern f32 wing_boss_idle_move_accel;
extern f32 wing_boss_idle_turn_max_speed;
extern f32 entity_act_f_jump_gravity;
extern f32 wing_boss_jump_vel_y_step;

extern EntityActFAttackParam wing_boss_jump_attack_param;
extern f32 wing_boss_jump_arc_dist[];
extern u8 player_combat_flag[];
extern void effect_free_voice_cb(void *ctrl);

extern void Vector_Copy(f32 *dst, f32 *src);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);

extern void entity_actor_move_forward(EntityActFActor *actor, f32 speed);
extern void entity_actor_move_strafe(EntityActFActor *actor, f32 strafe_speed, f32 forward_speed);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_get_target_band(EntityActFCtrl *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(EntityActFCtrl *ctrl);
extern s32 entity_motion_op_b540(EntityActFActor *actor, s32 anim_id, s32 flags);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b6b0(EntityActFCtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(EntityActFCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b930(EntityActFCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(EntityActFActor *actor, s32 anim_id);
extern s32 entity_rand_signed_range(s32 min_val, s32 max_val);
extern f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(EntityActFCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_try_apply(EntityActFCtrl *ctrl, s32 mode);
extern s32 effect_push_step_primary(EntityActFCtrl *ctrl, s32 anim_base);

extern void entity_act_c_step_ctrl(EntityActFCtrl *ctrl, EntityActFActor *actor);
extern f32 entity_w36_h_clamp_y(EntityActFCtrl *ctrl, f32 target_y);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, EntityActFCtrl *ctrl, f32 *pos);
extern f32 entity_w31_a_calc_target_yaw_diff(EntityActFCtrl *ctrl, f32 *pos);
extern s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);
extern void entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(EntityActFCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void entity_w44_e_set_forward_velocity(EntityActFCtrl *ctrl, f32 speed);
extern void entity_w31_d_move_forward_xz_velocity(EntityActFCtrl *ctrl, f32 min_dist, f32 max_dist);
extern void entity_w31_d_turn_toward_target(EntityActFCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_abs_turn_toward_target(EntityActFCtrl *ctrl, f32 speed);
extern void entity_w31_d_queue_step_handler(EntityActFCtrl *ctrl, void *handler);
extern s32 entity_w31_d_pick_step_handler(EntityActFCtrl *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *entity_w31_d_get_step_handler(EntityActFCtrl *ctrl);
extern s32 entity_w41_b_set_band_step_handler(EntityActFCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);

extern void entity_w42_h_select_band_action(EntityActFCtrl *ctrl, EntityActFActor *actor);
extern void entity_wing_jump_attack(EntityActFCtrl *ctrl, EntityActFActor *actor);
extern void entity_wing_fly_update(EntityActFCtrl *ctrl, EntityActFActor *actor);
extern void entity_w44_e_death_fall(EntityActFCtrl *ctrl, EntityActFActor *actor);

void entity_act_f_setup_callbacks(EntityActFCtrl *ctrl);
void entity_act_f_idle_turn(EntityActFCtrl *ctrl, EntityActFActor *actor);
void entity_act_f_select_next(EntityActFCtrl *ctrl, EntityActFActor *actor);
void entity_act_f_strafe_circle(EntityActFCtrl *ctrl, EntityActFActor *actor);
void entity_act_f_dash_attack(EntityActFCtrl *ctrl, EntityActFActor *actor);
void entity_act_f_launch_jump(EntityActFCtrl *ctrl);
void entity_act_f_on_hit_a(EntityActFCtrl *ctrl, EntityActFActor *actor);
void entity_act_f_on_hit_bc(EntityActFCtrl *ctrl);
void entity_act_f_retreat(EntityActFCtrl *ctrl, EntityActFActor *actor);
s32 entity_act_f_jump_arc(EntityActFCtrl *ctrl, EntityActFActor *actor, EntityActFAttackParam *param);
void entity_act_f_init_wings(EntityActFCtrl *ctrl);

#endif
