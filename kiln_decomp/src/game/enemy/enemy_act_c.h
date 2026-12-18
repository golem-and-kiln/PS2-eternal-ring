/* Enemy linked action callbacks and state helpers (0x00154B38 - 0x00155B9F). */
#ifndef ER_ENEMY_ENEMY_ACT_C_H
#define ER_ENEMY_ENEMY_ACT_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x00 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EnemyActCBone;     /* 0xA0 */

typedef struct {
    EnemyActCBone bones[16]; /* 0x000 */
} EnemyActCModel;

typedef struct {
    u8 pad_00[0x90];       /* 0x00 */
    f32 pos[4];            /* 0x90 */
    f32 rot[4];            /* 0xA0 */
    u8 pad_B0[0x30];       /* 0xB0 */
    EnemyActCModel *model; /* 0xE0 */
} EnemyActCActor;

typedef struct EnemyActCCtrl EnemyActCCtrl;

struct EnemyActCCtrl {
    EnemyActCActor *actor;      /* 0x000 */
    u8 pad_04[4];               /* 0x004 */
    s8 anim_sub;                /* 0x008 */
    u8 pad_09[6];               /* 0x009 */
    s8 track_target;            /* 0x00F */
    s32 action_timer;           /* 0x010 */
    u8 pad_14[0x1C];            /* 0x014 */
    f32 start_yaw;              /* 0x030 */
    f32 delta_yaw;              /* 0x034 */
    u8 pad_38[0x14];            /* 0x038 */
    EnemyActCCtrl *linked_ctrl; /* 0x04C */
    u8 pad_50[0x0A];            /* 0x050 */
    u8 flags;                   /* 0x05A */
    u8 pad_5B[0x11];            /* 0x05B */
    s16 step_timer;             /* 0x06C */
    s16 step_state;             /* 0x06E */
    u8 pad_70[4];               /* 0x070 */
    s16 wait_limit;             /* 0x074 */
    u8 pad_76[0x0A];            /* 0x076 */
    f32 anchor_pos[4];          /* 0x080 */
    f32 velocity[4];            /* 0x090 */
    u8 pad_A0[0x90];            /* 0x0A0 */
    f32 *target_pos;            /* 0x130 */
};

extern void entity_act_c_step_ctrl_masked(EnemyActCCtrl *ctrl, s32 slot);
extern s32 entity_act_c_blend_channels(EnemyActCCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s32 blend, s32 loop, f32 speed);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, EnemyActCCtrl *ctrl, f32 *pos);
extern void entity_w31_a_update_actor_matrices(EnemyActCActor *actor);
extern void entity_aim_bone_clamped_rad(EnemyActCActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(EnemyActCCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(EnemyActCCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void entity_w31_d_turn_toward_target(EnemyActCCtrl *ctrl, f32 speed);
extern void entity_w31_d_queue_step_handler(EnemyActCCtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(EnemyActCCtrl *ctrl);
extern s32 entity_w41_b_set_band_step_handler(EnemyActCCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern s32 entity_motion_op_ba30(EnemyActCActor *actor, s32 anim_id);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_lerp_actor_yaw(EnemyActCCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern void entity_set_step_state(EnemyActCCtrl *ctrl, void *handler, s16 wait_limit);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_ctrl_get_target_band(EnemyActCCtrl *ctrl);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern s32 effect_push_and_step_motion(EnemyActCCtrl *ctrl, s32 anim_base, s32 part_mask);
extern void enemy_linked_strafe_step(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
extern void enemy_linked_patrol_step(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
extern s32 enemy_w30_a_dispatch_by_band(EnemyActCCtrl *ctrl, void *handler, s32 mode);

extern u8 enemy_linked_head_aim_limits[];
extern f32 enemy_act_c_head_aim_rate;

void enemy_act_c_init(EnemyActCCtrl *ctrl);
void enemy_act_c_wait_step(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
void enemy_act_c_idle_turn(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
void enemy_act_c_hover_wait(EnemyActCCtrl *ctrl);
void enemy_act_c_lunge(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
void enemy_act_c_on_hit(EnemyActCCtrl *ctrl);
void enemy_act_c_on_state_change(EnemyActCCtrl *ctrl);
void enemy_act_c_update_linked(EnemyActCCtrl *ctrl, void *actor);
void enemy_act_c_aim_head(EnemyActCCtrl *ctrl, EnemyActCActor *actor);
s32 enemy_act_c_check_linked_los(EnemyActCCtrl *ctrl);
s32 enemy_act_c_has_linked_track(EnemyActCCtrl *ctrl);
void *enemy_act_c_get_linked_handler(EnemyActCCtrl *ctrl);

#endif
