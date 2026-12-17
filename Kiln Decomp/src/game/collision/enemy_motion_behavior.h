/* Enemy flyer leap/hover, boss lunge/death, and orbit pose collision behaviors. */
#ifndef ER_COLLISION_ENEMY_MOTION_BEHAVIOR_H
#define ER_COLLISION_ENEMY_MOTION_BEHAVIOR_H

#include "common.h"

typedef struct {
    f32 matrix[4][4]; /* 0x00 */
    u8 pad_40[0x10];  /* 0x40 */
    f32 euler[4];     /* 0x50 */
    u8 pad_60[0x28];  /* 0x60 */
    s8 active_flag;   /* 0x88 */
    u8 pad_89[0x03];  /* 0x89 */
    u16 state_id;     /* 0x8C */
    u8 pad_8E[0x12];  /* 0x8E */
} CollisionMotionBone; /* 0xA0 */

typedef struct {
    CollisionMotionBone bones[25]; /* 0x000 */
} CollisionMotionModel;

typedef struct {
    u8 pad_00[0x90];             /* 0x000 */
    f32 pos[4];                  /* 0x090 */
    f32 rot[4];                  /* 0x0A0 */
    u8 pad_B0[0x30];             /* 0x0B0 */
    CollisionMotionModel *model; /* 0x0E0 */
    u8 pad_E4[0x48];             /* 0x0E4 */
    f32 turn_limit;              /* 0x12C */
    f32 range_dist;              /* 0x130 */
    u8 pad_134[0x13];            /* 0x134 */
    u8 anim_flags;               /* 0x147 */
} CollisionMotionActor;

typedef struct {
    u8 pad_00[0xA0]; /* 0x000 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0xD0]; /* 0x0B0 */
} CollisionStagePropSlot; /* 0x180 */

typedef struct {
    CollisionMotionActor *actor; /* 0x000 */
    u8 pad_04[0x09];             /* 0x004 */
    s8 voice_active;             /* 0x00D */
    s8 patrol_mode;              /* 0x00E */
    s8 track_flag;               /* 0x00F */
    u8 pad_10[0x10];             /* 0x010 */
    s32 wing_angle_a;            /* 0x020 */
    s32 wing_angle_b;            /* 0x024 */
    s32 wing_dir_a;              /* 0x028 */
    s32 wing_dir_b;              /* 0x02C */
    f32 jump_vel_y;              /* 0x030 */
    u8 pad_34[0x18];             /* 0x034 */
    f32 move_speed;              /* 0x04C */
    u8 pad_50[0x04];             /* 0x050 */
    s32 dash_flag;               /* 0x054 */
    u8 pad_58[0x02];             /* 0x058 */
    u8 flags;                    /* 0x05A */
    u8 pad_5B[0x11];             /* 0x05B */
    s16 step_timer;              /* 0x06C */
    s16 step_state;              /* 0x06E */
    u8 pad_70[0x04];             /* 0x070 */
    s16 wait_timer;              /* 0x074 */
    u8 pad_76[0x0A];             /* 0x076 */
    f32 spawn_pos[4];            /* 0x080 */
    f32 velocity[4];             /* 0x090 */
    u8 pad_A0[0x20];             /* 0x0A0 */
    void *on_update;             /* 0x0C0 */
    u8 pad_C4[0x08];             /* 0x0C4 */
    void *on_damage;             /* 0x0CC */
    u8 pad_D0[0x10];             /* 0x0D0 */
    void *on_free_voice;         /* 0x0E0 */
} CollisionFlyerCtrl;

typedef struct {
    CollisionMotionActor *actor; /* 0x000 */
    u8 pad_04[0x09];             /* 0x004 */
    s8 sub_mode;                 /* 0x00D */
    u8 pad_0E;                   /* 0x00E */
    s8 track_flag;               /* 0x00F */
    u8 pad_10[0x10];             /* 0x010 */
    s32 motion_duration;         /* 0x020 */
    u8 pad_24[0x04];             /* 0x024 */
    s32 motion_state;            /* 0x028 */
    s32 motion_timer;            /* 0x02C */
    u8 pad_30[0x18];             /* 0x030 */
    f32 turn_start_yaw;          /* 0x048 */
    f32 turn_yaw_step;           /* 0x04C */
    u8 pad_50[0x1E];             /* 0x050 */
    s16 step_state;              /* 0x06E */
    u8 pad_70[0x04];             /* 0x070 */
    s16 wait_timer;              /* 0x074 */
    u8 pad_76[0xBA];             /* 0x076 */
    f32 *target_pos;             /* 0x130 */
} CollisionBossMotionCtrl;

typedef struct {
    CollisionMotionActor *actor; /* 0x000 */
    u8 pad_04[0x24];             /* 0x004 */
    s32 motion_state;            /* 0x028 */
    s32 motion_timer;            /* 0x02C */
    u8 pad_30[0x14];             /* 0x030 */
    f32 orbit_angle;             /* 0x044 */
    f32 orbit_radius;            /* 0x048 */
    f32 orbit_period;            /* 0x04C */
    u8 pad_50[0x29];             /* 0x050 */
    u8 voice_id;                 /* 0x079 */
    u8 pad_7A[0x06];             /* 0x07A */
    f32 spawn_pos[4];            /* 0x080 */
    u8 pad_90[0x08];             /* 0x090 */
    f32 orbit_speed;             /* 0x098 */
} CollisionOrbitCtrl;

void collision_flyer_leap_attack(CollisionFlyerCtrl *ctrl, CollisionMotionActor *actor);
void collision_boss_death_sequence(CollisionBossMotionCtrl *ctrl, CollisionMotionActor *actor);
void collision_boss_dash_step(CollisionBossMotionCtrl *ctrl);
void collision_boss_lunge_step(CollisionBossMotionCtrl *ctrl, CollisionMotionActor *actor);
s32 collision_orbit_part_step(CollisionOrbitCtrl *ctrl, CollisionMotionActor *actor);
void collision_orbit_update_pose(CollisionOrbitCtrl *ctrl, CollisionMotionActor *actor);
void collision_flyer_init_hover_actor(CollisionFlyerCtrl *ctrl);
void collision_flyer_hover_patrol_step(CollisionFlyerCtrl *ctrl, CollisionMotionActor *actor);

extern s32 stage_prop_model_slots;
extern f32 flyer_leap_max_speed;
extern f32 flyer_leap_accel;
extern f32 flyer_leap_init_vel_y;
extern f32 flyer_leap_gravity;
extern f32 flyer_leap_hang_ticks;
extern f32 boss_lunge_speed;
extern f32 boss_lunge_accel;
extern f32 boss_lunge_max_speed;
extern f32 boss_dash_init_speed;
extern f32 boss_dash_accel;
extern f32 boss_dash_max_speed;
extern f32 boss_lunge_max_turn_deg;
extern f32 boss_lunge_chase_turn_rate;
extern f32 orbit_init_speed;
extern f32 orbit_accel;
extern f32 orbit_min_cruise_speed;
extern f32 orbit_speed_decay;
extern f32 orbit_spin_duration_ticks;
extern f32 orbit_prop_yaw_offset_deg;
extern f32 flyer_hover_back_dist;
extern f32 flyer_hover_peer_radius;
extern f32 flyer_hover_step_min;
extern f32 flyer_hover_step_max;
extern f32 flyer_hover_lift_bias;

#endif
