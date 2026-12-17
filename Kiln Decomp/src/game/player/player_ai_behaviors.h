/* Player/unit alert scan, debug move, combat approach, flyer evasion, and stalker init helpers. */
#ifndef ER_PLAYER_PLAYER_AI_BEHAVIORS_H
#define ER_PLAYER_PLAYER_AI_BEHAVIORS_H

#include "common.h"
#include "core/game.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4];/* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x2C]; /* 0x60 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} PlayerUnitBone; /* 0xA0 */

typedef struct {
    PlayerUnitBone bones[22]; /* 0x000 */
} PlayerUnitModel;

typedef struct {
    u8 pad_00[0x50];        /* 0x000 */
    f32 world_mat[4][4];    /* 0x050 */
    f32 pos[4];             /* 0x090 */
    f32 rot[4];             /* 0x0A0 */
    u8 pad_B0[0x30];        /* 0x0B0 */
    PlayerUnitModel *model; /* 0x0E0 */
} PlayerUnitActor;

typedef struct {
    f32 curr[4]; /* 0x00 */
    f32 prev[4]; /* 0x10 */
} PlayerUnitHitSegment;

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u16 active_slots; /* 0x04 */
} PlayerUnitStageConfig;

typedef struct PlayerUnitCtrl PlayerUnitCtrl;

struct PlayerUnitCtrl {
    PlayerUnitActor *actor; /* 0x000 */
    u16 slot_type;          /* 0x004 */
    u8 pad_06[0x02];        /* 0x006 */
    s8 move_flag;           /* 0x008 */
    u8 pad_09[0x05];        /* 0x009 */
    s8 phase;               /* 0x00E */
    s8 sub_phase;           /* 0x00F */
    u8 pad_10[0x1C];        /* 0x010 */
    s32 step_delta;         /* 0x02C */
    f32 start_yaw;          /* 0x030 */
    u8 pad_34[0x0C];        /* 0x034 */
    f32 forward_speed;      /* 0x040 */
    f32 strafe_speed;       /* 0x044 */
    union {
        f32 hover_height;
        void *orb_fx;
    } aux;                  /* 0x048 */
    void *orb_pos;          /* 0x04C */
    u8 pad_50[0x0A];        /* 0x050 */
    u8 status_flags;        /* 0x05A */
    u8 pad_5B[0x11];        /* 0x05B */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u64 action_flags;       /* 0x070 */
    u8 flyer_flags;         /* 0x078 */
    u8 pad_79[0x07];        /* 0x079 */
    f32 anchor_pos[4];      /* 0x080 */
    f32 velocity[4];        /* 0x090 */
    f32 fly_dir[4];         /* 0x0A0 */
    u8 pad_B0[0x10];        /* 0x0B0 */
    void *on_enter;         /* 0x0C0 */
    void *on_update_a;      /* 0x0C4 */
    void *on_update_b;      /* 0x0C8 */
    void *on_die;           /* 0x0CC */
    u8 pad_D0[0x08];        /* 0x0D0 */
    void *on_evade;         /* 0x0D8 */
    u8 pad_DC[0x04];        /* 0x0DC */
    void *on_die_fx;        /* 0x0E0 */
    f32 sight_range;        /* 0x0E4 */
    PlayerUnitCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x0C];        /* 0x0EC */
    void *on_event;         /* 0x0F8 */
    u8 pad_FC[0x34];        /* 0x0FC */
    f32 *target_pos;        /* 0x130 */
};

extern PlayerUnitStageConfig *stage_control;
extern u8 player_combat_flag[];
extern f32 player_flyer_takeoff_speed;
extern f32 player_flyer_flap_drop_min;
extern f32 player_flyer_flap_drop_max;
extern f32 player_flyer_flap_lift_accel;
extern f32 player_flyer_flap_vel_min;
extern f32 player_flyer_flap_vel_max;
extern f32 player_flyer_flap_rise_speed;
extern f32 player_flyer_flap_fall_speed;

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void entity_act_c_advance_ctrl(void *ctrl, s32 step_delta);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void entity_act_e_deactivate(void *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern void entity_actor_move_local(void *actor, f32 *local_delta);
extern void entity_actor_world_to_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern f32 entity_ctrl_abs_height_diff_ref(void *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_lerp_actor_yaw(void *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern f32 entity_rand_range_f32(f32 min_val, f32 max_val);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void *entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, void *ctrl, f32 *target_pos);
extern void map_w31_j_stalker_update_orb(void *ctrl, void *actor);
extern void player_alert_parent(void *ctrl, void *target);

extern void entity_world_to_actor_local_neg_xz(f32 *out_local, void *actor, f32 *world_pos);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);

extern void collision_w46_c_flyer_chase(void *ctrl, void *actor);
extern void collision_w46_c_flyer_turn_back(void *ctrl, void *actor);
extern void entity_w37_e_combat_advance(void *ctrl, void *actor);
extern void entity_w46_b_combat_face_target(void *ctrl, void *actor);
extern void entity_w48_i_player_alert_blend(void *ctrl, void *target);
extern void map_w31_j_stalker_nop(void);
extern void map_w31_j_stalker_update(void *ctrl, void *actor);
extern void player_combat_alert_turn(void *ctrl);
extern void player_flyer_dispatch(void *ctrl);
extern void player_flyer_perch_wait(void *ctrl, void *target);
extern void player_flyer_return_anchor(void *ctrl, void *target);
extern void player_stalker_idle(void *ctrl);
extern void player_stalker_on_die(void *ctrl, void *target);
extern void player_stalker_on_die_fx(void *ctrl);
extern void player_stalker_on_event(void *ctrl, void *target);
extern void player_stalker_on_hit(void *ctrl, void *target);

void player_alert_nearby_units(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor);
void player_debug_move_step(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor);
void player_combat_approach(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor);
void player_boss_part_deactivate(PlayerUnitCtrl *ctrl);
void player_flyer_takeoff(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor);
void player_flyer_evade_hit(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor, PlayerUnitHitSegment *hit_seg);
void player_flyer_update_flight(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor);
void player_stalker_init(PlayerUnitCtrl *ctrl);

#endif
