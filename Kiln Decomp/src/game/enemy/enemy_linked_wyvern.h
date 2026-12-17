/* Linked enemy combat movement steps and Wyvern boss setup/close-attack handlers. */
#ifndef ER_ENEMY_ENEMY_LINKED_WYVERN_H
#define ER_ENEMY_ENEMY_LINKED_WYVERN_H

#include "common.h"

typedef struct {
    u8 pad_00[0x40];  /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    u8 pad_50[0x38];  /* 0x50 */
    u8 visible;       /* 0x88 */
    u8 pad_89[0x03];  /* 0x89 */
    u16 state_id;     /* 0x8C */
    u8 pad_8E[0x12];  /* 0x8E */
} EnemyLinkedBone;    /* 0xA0 */

typedef struct {
    EnemyLinkedBone bones[25]; /* 0x000 */
} EnemyLinkedModel;

typedef struct {
    u8 pad_00[0x90];         /* 0x000 */
    f32 pos[4];              /* 0x090 */
    f32 rot[4];              /* 0x0A0 */
    u8 pad_B0[0x30];         /* 0x0B0 */
    EnemyLinkedModel *model; /* 0x0E0 */
    u8 pad_E4[0x63];         /* 0x0E4 */
    u8 anim_flags;           /* 0x147 */
} EnemyLinkedActor;

typedef struct EnemyLinkedCtrl EnemyLinkedCtrl;

struct EnemyLinkedCtrl {
    EnemyLinkedActor *actor; /* 0x000 */
    u8 pad_04[0x04];         /* 0x004 */
    s8 hit_applied;          /* 0x008 */
    s8 anim_sub_b;           /* 0x009 */
    u8 pad_0A;               /* 0x00A */
    s8 anim_id;              /* 0x00B */
    s8 hit_flag;             /* 0x00C */
    s8 move_step;            /* 0x00D */
    u8 pad_0E;               /* 0x00E */
    s8 track_target;         /* 0x00F */
    s32 action_timer;        /* 0x010 */
    u8 pad_14[0x0C];         /* 0x014 */
    s32 life_timer;          /* 0x020 */
    s32 move_timer;          /* 0x024 */
    u8 pad_28[0x08];         /* 0x028 */
    f32 start_yaw;           /* 0x030 */
    f32 delta_yaw;           /* 0x034 */
    u8 pad_38[0x08];         /* 0x038 */
    s32 turn_count;          /* 0x040 */
    f32 speed_scale;         /* 0x044 */
    f32 aim_yaw_rate;        /* 0x048 */
    u8 pad_4C[0x08];         /* 0x04C */
    f32 swim_param;          /* 0x054 */
    u8 pad_58[0x14];         /* 0x058 */
    s16 step_timer;          /* 0x06C */
    s16 step_state;          /* 0x06E */
    u8 pad_70[0x04];         /* 0x070 */
    s16 wait_limit;          /* 0x074 */
    u8 pad_76[0x0A];         /* 0x076 */
    f32 anchor_pos[4];       /* 0x080 */
    f32 velocity[4];         /* 0x090 */
    u8 pad_A0[0x20];         /* 0x0A0 */
    void *on_update;         /* 0x0C0 */
    void *on_damage;         /* 0x0C4 */
    void *on_die;            /* 0x0C8 */
    void *on_step;           /* 0x0CC */
    void *on_hit_range;      /* 0x0D0 */
    void *on_hit;            /* 0x0D4 */
    void *on_collide;        /* 0x0D8 */
    u8 pad_DC[0x08];         /* 0x0DC */
    f32 max_hit_dist;        /* 0x0E4 */
    u8 pad_E8[0x48];         /* 0x0E8 */
    f32 *target_pos;         /* 0x130 */
};

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern s32 enemy_act_c_check_linked_los(void *ctrl);
extern void *enemy_act_c_get_linked_handler(void *ctrl);
extern void enemy_act_c_hover_wait(void *ctrl);
extern void enemy_act_c_init(void *ctrl);
extern void enemy_act_c_lunge(void *ctrl, void *actor);
extern f32 enemy_w30_a_linked_dist_xz(void *ctrl);
extern void enemy_w37_j_wyvern_sweep_step(void *ctrl, void *actor);
extern void enemy_w41_e_wyvern_combo_step(void *ctrl, void *actor);
extern void enemy_w46_d_wyvern_takeoff_step(void *ctrl, void *actor);
extern void enemy_wyvern_action_idle(void *ctrl);
extern s32 enemy_wyvern_check_hit_range(void *ctrl, f32 *target_pos);
extern void enemy_wyvern_nop(void);
extern void enemy_wyvern_on_collide(void *ctrl, void *hit);
extern s32 enemy_wyvern_on_hit(void *ctrl);
extern void enemy_wyvern_reset_swim(void *ctrl);
extern void enemy_wyvern_set_action(void *ctrl, void *action_fn);
extern s32 enemy_wyvern_step_swim(void *ctrl, s32 unused, s32 sync_sub);
extern void enemy_wyvern_update_death(void *ctrl);
extern void enemy_wyvern_update_frame(void *ctrl, void *actor);
extern s32 entity_act_c_blend_channels(void *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop,
                                       f32 blend_speed);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 start_bone, s32 end_bone, s32 mask);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern void entity_actor_move_forward(void *actor, f32 speed);
extern void entity_world_to_actor_local_neg_xz(f32 *out_delta, void *actor, f32 *world_pos);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_yaw_diff_to_target(void *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(void *ctrl);
extern void entity_init_actor_anim_pose(void *actor);
extern s32 entity_lerp_actor_yaw(void *ctrl, s32 timer, s32 duration, f32 start_yaw, f32 delta_yaw);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void entity_set_part_flag(void *slot, s32 index, s8 flag);
extern s32 entity_try_apply(void *slot, s32 mode);
extern s32 entity_w30_e_is_target_visible(void *ctrl);
extern f32 entity_w31_d_abs_turn_toward_pos(void *ctrl, f32 *target_pos, f32 turn_rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern void entity_w44_e_set_strafe_velocity(void *ctrl, f32 vel_x, f32 vel_z);
extern EnemyLinkedCtrl *entity_w49_c_find_nearest_peer(void *ctrl, f32 max_dist);

extern f32 enemy_linked_strafe_speed;
extern f32 enemy_linked_strafe_damping;
extern f32 enemy_linked_idle_damping;
extern f32 enemy_linked_turn_rate;
extern f32 enemy_linked_wait_timeout;
extern f32 enemy_wyvern_wing_blend_speed;
extern f32 enemy_wyvern_wing_blend_frames;
extern f32 enemy_wyvern_close_yaw_deg;
extern f32 enemy_wyvern_bone_lengths[];

void enemy_linked_strafe_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor);
void enemy_linked_align_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor);
void enemy_linked_patrol_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor);
void enemy_wyvern_init_setup(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor);
void enemy_wyvern_close_attack_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor);

#endif
