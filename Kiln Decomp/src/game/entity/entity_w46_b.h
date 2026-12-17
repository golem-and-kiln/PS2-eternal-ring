/* Player/unit idle effect, bone aim turn, alert scan, and combat step handlers. */
#ifndef ER_ENTITY_ENTITY_W46_B_H
#define ER_ENTITY_ENTITY_W46_B_H

#include "common.h"

typedef struct EntityW46BCtrl EntityW46BCtrl;

typedef struct {
    u8 pad_00[0xF4];   /* 0x000 */
    f32 yaw;           /* 0x0F4 */
    u8 pad_F8[0x618];  /* 0x0F8 */
    f32 effect_pos[4]; /* 0x710 */
    u8 pad_720[0x4C];  /* 0x720 */
    u16 effect_type;   /* 0x76C */
} EntityW46BModel;

typedef struct {
    u8 pad_00[0x1A2]; /* 0x000 */
    u16 init_hp;      /* 0x1A2 */
} EntityW46BActorData;

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_B0[0x30];           /* 0x0B0 */
    EntityW46BModel *model;    /* 0x0E0 */
    u8 pad_E4[0x38];           /* 0x0E4 */
    EntityW46BActorData *data; /* 0x11C */
    u8 pad_120[0x27];          /* 0x120 */
    u8 anim_flags;             /* 0x147 */
} EntityW46BActor;

struct EntityW46BCtrl {
    EntityW46BActor *actor; /* 0x000 */
    u16 slot_type;          /* 0x004 */
    u8 pad_06[0x02];        /* 0x006 */
    s8 move_flag;           /* 0x008 */
    u8 pad_09[0x05];        /* 0x009 */
    s8 phase;               /* 0x00E */
    u8 pad_0F[0x1D];        /* 0x00F */
    f32 *aim_target_pos;    /* 0x02C */
    f32 turn_start_yaw;     /* 0x030 */
    f32 turn_yaw_diff;      /* 0x034 */
    u8 pad_38[0x22];        /* 0x038 */
    u8 status_flags;        /* 0x05A */
    u8 pad_5B[0x09];        /* 0x05B */
    s16 health;             /* 0x064 */
    u8 pad_66[0x06];        /* 0x066 */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x04];        /* 0x070 */
    s16 wait_timer;         /* 0x074 */
    u8 pad_76[0x72];        /* 0x076 */
    EntityW46BCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44];        /* 0x0EC */
    f32 *target_pos;        /* 0x130 */
    u8 pad_134[0x4C];       /* 0x134 */
};

extern u8 player_combat_flag[];
extern s32 entity_act_c_blend_or_play(EntityW46BCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(EntityW46BActor *actor, s32 channel, s32 anim_id);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_step_blend_and_play(EntityW46BCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_try_play_anim(EntityW46BCtrl *ctrl, s32 channel, s32 anim_id, f32 speed, s32 loop);
extern f32 entity_act_d_abs_turn_step(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_act_e_dispatch_actor_action(EntityW46BCtrl *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern s32 entity_ctrl_get_target_band(EntityW46BCtrl *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(EntityW46BCtrl *ctrl);
// match: retail caller passes f32 yaw args before s32 timer/duration
extern s32 entity_lerp_actor_yaw(EntityW46BCtrl *ctrl, f32 start_yaw, f32 delta_yaw, s32 timer, s32 duration);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(EntityW46BCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(EntityW46BActor *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_rand_signed_range(s32 min_val, s32 max_val);
// match: retail caller passes s32 return of entity_rand_range without s16 cast
extern void entity_set_step_state(EntityW46BCtrl *ctrl, void *handler, s32 timer);
extern f32 entity_w31_a_calc_bone_aim_yaw_wrapped(EntityW46BActor *actor, s32 bone_idx, f32 *target_pos);
extern s32 entity_w31_d_queue_step_handler(EntityW46BCtrl *ctrl, void *handler);
extern void entity_w37_e_combat_advance(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
extern void entity_w37_e_recover_push(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
extern void *entity_w41_b_set_band_step_handler(EntityW46BCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 model_combat_can_attack(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
extern f32 model_combat_step_push(EntityW46BCtrl *ctrl, f32 speed);
extern void player_combat_alert_turn(EntityW46BCtrl *ctrl);
extern EntityW46BCtrl *player_find_alert_node(EntityW46BCtrl *node);
extern void player_idle_wait(EntityW46BCtrl *ctrl);

extern s32 entity_play_actor_anim(EntityW46BActor *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, EntityW46BCtrl *ctrl, f32 *pos);
extern void *entity_spawn_actor_spell(EntityW46BCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: 12 of 39 repo declarations use s32 return
extern s32 entity_play_sfx_channel_default(EntityW46BCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(EntityW46BCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void player_combat_approach(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
extern void entity_w48_i_player_alert_blend(EntityW46BCtrl *ctrl, EntityW46BActor *actor);

void entity_w46_b_idle_effect_step(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
f32 entity_w46_b_turn_bone_aim(EntityW46BCtrl *ctrl, f32 turn_rate);
s32 entity_w46_b_is_parent_alert_type(EntityW46BCtrl *ctrl);
void entity_w46_b_on_hit_reset_hp(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
void entity_w46_b_combat_wander(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
void entity_w46_b_combat_attack_step(EntityW46BCtrl *ctrl, EntityW46BActor *actor);
void entity_w46_b_combat_face_target(EntityW46BCtrl *ctrl, EntityW46BActor *actor);

#endif
