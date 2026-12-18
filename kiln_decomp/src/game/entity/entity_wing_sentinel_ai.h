/* Wing-boss jump/flight AI, player idle init, sentinel init, and caster summon check. */
#ifndef ER_ENTITY_ENTITY_WING_SENTINEL_AI_H
#define ER_ENTITY_ENTITY_WING_SENTINEL_AI_H

#include "common.h"

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x40]; /* 0x60 */
} EntityWingBone;    /* 0xA0 */

typedef struct {
    u8 pad_00[0x90];       /* 0x000 */
    f32 pos[4];            /* 0x090 */
    f32 rot[4];            /* 0x0A0 */
    u8 pad_B0[0x30];       /* 0x0B0 */
    EntityWingBone *bones; /* 0x0E0 */
    u8 pad_E4[0x4C];       /* 0x0E4 */
    f32 clip_dist;         /* 0x130 */
} EntityWingActor;

typedef struct {
    EntityWingActor *actor; /* 0x000 */
    u8 pad_04[4];           /* 0x004 */
    s8 hit_flag;            /* 0x008 */
    u8 pad_09[7];           /* 0x009 */
    s32 chase_count;        /* 0x010 */
    s32 phase_count;        /* 0x014 */
    s32 wait_timer;         /* 0x018 */
    s32 flight_timer;       /* 0x01C */
    s32 wing_a_angle;       /* 0x020 */
    s32 wing_a_dir;         /* 0x024 */
    s32 wing_b_angle;       /* 0x028 */
    s32 wing_b_dir;         /* 0x02C */
    f32 flight_yaw;         /* 0x030 */
    f32 start_x;            /* 0x034 */
    f32 start_y;            /* 0x038 */
    f32 start_z;            /* 0x03C */
    f32 delta_x;            /* 0x040 */
    f32 delta_y;            /* 0x044 */
    f32 delta_z;            /* 0x048 */
    u8 pad_4C[0x18];        /* 0x04C */
    s16 health;             /* 0x064 */
    u8 pad_66[6];           /* 0x066 */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x10];        /* 0x070 */
    f32 anchor_pos[4];      /* 0x080 */
    f32 velocity[4];        /* 0x090 */
    u8 pad_A0[0x10];        /* 0x0A0 */
    f32 vel_y_step;         /* 0x0B0 */
    u8 pad_B4[0x7C];        /* 0x0B4 */
    f32 *target_pos;        /* 0x130 */
} EntityWingCtrl;

typedef struct {
    u8 pad_00[0x88];    /* 0x00 */
    u8 skip_anim;       /* 0x88 */
    u8 pad_89[0x17];    /* 0x89 */
} EntityPlayerIdleBone; /* 0xA0 */

typedef struct {
    u8 pad_00[0xE0];             /* 0x000 */
    EntityPlayerIdleBone *bones; /* 0x0E0 */
} EntityPlayerIdleActor;

typedef struct {
    EntityPlayerIdleActor *actor; /* 0x000 */
    u8 pad_04[0x28];              /* 0x004 */
    void *target_actor;           /* 0x02C */
    u8 pad_30[0x2A];              /* 0x030 */
    u8 status_flags;              /* 0x05A */
    u8 pad_5B[0x65];              /* 0x05B */
    void *on_enter;               /* 0x0C0 */
    void *on_update_a;            /* 0x0C4 */
    void *on_update_b;            /* 0x0C8 */
    u8 pad_CC[0x2C];              /* 0x0CC */
    void *on_event;               /* 0x0F8 */
} EntityPlayerIdleCtrl;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} EntitySentinelActor;

typedef struct EntitySentinelCtrl EntitySentinelCtrl;

typedef void (*EntitySentinelSubActionFn)(void *ctrl, void *target);

struct EntitySentinelCtrl {
    EntitySentinelActor *actor;  /* 0x000 */
    u8 pad_04[0x0B];             /* 0x004 */
    s8 track_target;             /* 0x00F */
    u8 pad_10[0x30];             /* 0x010 */
    s32 sub_mode;                /* 0x040 */
    f32 offset_x;                /* 0x044 */
    f32 offset_y;                /* 0x048 */
    void *linked_entity;         /* 0x04C */
    u8 pad_50[0x0A];             /* 0x050 */
    u8 flags;                    /* 0x05A */
    u8 pad_5B[0x25];             /* 0x05B */
    f32 anchor_pos[4];           /* 0x080 */
    u8 pad_90[0x30];             /* 0x090 */
    void *on_update;             /* 0x0C0 */
    void *on_hit_a;              /* 0x0C4 */
    void *on_hit_b;              /* 0x0C8 */
    void *on_damage;             /* 0x0CC */
    u8 pad_D0[4];                /* 0x0D0 */
    void *on_hit_check;          /* 0x0D4 */
    u8 pad_D8[0x10];             /* 0x0D8 */
    EntitySentinelCtrl *parent;  /* 0x0E8 */
};

typedef struct {
    u16 active;   /* 0x00 */
    u8 pad_02[6]; /* 0x02 */
    void *owner;  /* 0x08 */
    u8 pad_0C[0x68]; /* 0x0C */
    u8 *data_ptr; /* 0x74 */
} EntityCasterSummon;

extern s32 current_stage_id;
extern s32 entity_sentinel_offset_idx;
extern u8 *spell_def_table;

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_act_d_has_parent_id(void *ctrl, s32 target_id);
extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);
extern void entity_act_f_launch_jump(void *ctrl);
extern void entity_act_f_select_next(void *ctrl, void *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_actor_calc_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern void entity_ai_aim_at_target(void *ctrl, void *actor, f32 turn_rate);
extern void entity_ai_set_sub_action(void *ctrl, EntitySentinelSubActionFn action_fn);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(void *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b6b0(void *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_rand_signed_range(s32 min_val, s32 max_val);
extern void entity_sentinel_advance_offset(void *ctrl);
extern s32 entity_sentinel_check_owner_hit(void *ctrl, void *hit);
extern void entity_sentinel_nop(void);
extern void entity_sentinel_on_die(void *ctrl, void *actor);
extern void entity_sentinel_on_hit(void *ctrl);
extern void entity_sentinel_spawn_wait(void *ctrl, void *target);
extern void entity_sentinel_update(void *ctrl, void *actor);
extern void entity_set_part_flag(void *actor, s32 index, s8 flag);
extern s32 entity_try_apply(void *slot, s32 mode);
extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void *entity_w31_d_pick_step_handler(void *ctrl, s32 chance, void *handler_a, void *handler_b);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern f32 entity_w36_h_clamp_y(void *ctrl, f32 target_y);
extern void entity_w42_h_select_band_action(void *ctrl);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, void *ctrl, f32 *target_pos);
extern void player_check_idle_state(void *ctrl);
extern void player_check_reset(void *ctrl);
extern void player_idle_reset(void *ctrl);
extern void player_motion_idle_blend(void *ctrl);

void entity_debug_health_step(EntityWingCtrl *ctrl);
void entity_wing_jump_attack(EntityWingCtrl *ctrl, EntityWingActor *actor);
void entity_wing_fly_update(EntityWingCtrl *ctrl, EntityWingActor *actor);
void entity_player_idle_init(EntityPlayerIdleCtrl *ctrl);
void entity_sentinel_init(EntitySentinelCtrl *ctrl);
s32 entity_caster_is_summon_active(void *ctrl, EntityCasterSummon *summon);

#endif
