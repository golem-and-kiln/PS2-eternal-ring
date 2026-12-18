/* Sentinel dash/melee combat and winged flyer orbit/swoop state machines. */
#ifndef ER_MODEL_MODEL_SENTINEL_FLYER_H
#define ER_MODEL_MODEL_SENTINEL_FLYER_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C];   /* 0x000 */
    u16 bone0_state;   /* 0x08C */
    u8 pad_8E[0x1DE];  /* 0x08E */
    u16 bone3_state;   /* 0x26C */
    u8 pad_26E[0x27E]; /* 0x26E */
    u16 wing_state;    /* 0x4EC */
    u8 pad_4EE[0x02];  /* 0x4EE */
} ModelSentinelFlyerSkeleton;

typedef struct {
    u8 pad_00[0x90];                      /* 0x000 */
    f32 pos[4];                           /* 0x090 */
    f32 rot[4];                           /* 0x0A0 */
    u8 pad_B0[0x30];                      /* 0x0B0 */
    ModelSentinelFlyerSkeleton *skeleton; /* 0x0E0 */
    u8 pad_E4[0x63];                      /* 0x0E4 */
    u8 anim_flags;                        /* 0x147 */
} ModelSentinelFlyerActor;

typedef struct {
    ModelSentinelFlyerActor *actor; /* 0x000 */
    u8 pad_04[0x04];                /* 0x004 */
    s8 hit_flag;                    /* 0x008 */
    u8 pad_09[0x05];                /* 0x009 */
    s8 turn_side;                   /* 0x00E */
    s8 sub_phase;                   /* 0x00F */
    s32 turn_steps;                 /* 0x010 */
    u8 pad_14[0x04];                /* 0x014 */
    s32 move_anim;                  /* 0x018 */
    u8 pad_1C[0x0C];                /* 0x01C */
    s32 dash_count;                 /* 0x028 */
    union {
        s32 attack_cycles;
        f32 *orbit_target;
    } phase_work;                   /* 0x02C */
    union {
        f32 saved_yaw;
        f32 dive_vel_y;
    } step_param;                   /* 0x030 */
    f32 target_delta;               /* 0x034 */
    u8 pad_38[0x10];                /* 0x038 */
    union {
        f32 turn_rate;
        s32 raw;
    } turn_work;                    /* 0x048 */
    union {
        f32 target_yaw;
        f32 move_speed;
    } motion_param;                 /* 0x04C */
    u8 pad_50[0x04];                /* 0x050 */
    f32 hover_height;               /* 0x054 */
    u8 pad_58[0x14];                /* 0x058 */
    s16 step_timer;                 /* 0x06C */
    s16 step_state;                 /* 0x06E */
    u8 pad_70[0x04];                /* 0x070 */
    s16 wait_timer;                 /* 0x074 */
    u8 pad_76[0x0A];                /* 0x076 */
    f32 aim_pos[4];                 /* 0x080 */
    f32 push_vec[4];                /* 0x090 */
    u8 pad_A0[0x14];                /* 0x0A0 */
    f32 push_scale;                 /* 0x0B4 */
    u8 pad_B8[0x08];                /* 0x0B8 */
    void *on_update;                /* 0x0C0 */
    void *on_damage_a;              /* 0x0C4 */
    void *on_damage_b;              /* 0x0C8 */
    void *on_death;                 /* 0x0CC */
    u8 pad_D0[0x10];                /* 0x0D0 */
    void *on_clear_beam;            /* 0x0E0 */
    u8 pad_E4[0x14];                /* 0x0E4 */
    void *on_alert;                 /* 0x0F8 */
    u8 pad_FC[0x34];                /* 0x0FC */
    f32 *target_pos;                /* 0x130 */
    f32 *target_rot;                /* 0x134 */
} ModelSentinelFlyerCtrl;

void model_sentinel_init(ModelSentinelFlyerCtrl *ctrl);
void model_sentinel_dash_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
void model_sentinel_melee_attack(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
void model_act_a_patrol_engage(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
void model_flyer_orbit_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
void model_flyer_swoop_attack(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);

extern f32 flyer_leap_max_speed;
extern f32 model_flyer_turn_max_deg;
extern f32 model_flyer_turn_min_deg;
extern f32 model_flyer_turn_accel_deg;
extern f32 model_flyer_turn_damping;
extern f32 model_flyer_swoop_speed_decay;
extern f32 model_flyer_swoop_lift_step;
extern f32 model_flyer_swoop_lift_max;
extern f32 model_flyer_swoop_drop_height;
extern f32 model_flyer_swoop_rise_offset;
extern f32 model_flyer_anchor_pos[4];

#endif
