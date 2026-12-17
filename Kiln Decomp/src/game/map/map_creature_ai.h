/* Creature AI movement, steering, leap attack, and jump cycle handlers. */
#ifndef ER_MAP_MAP_CREATURE_AI_H
#define ER_MAP_MAP_CREATURE_AI_H

#include "common.h"

typedef struct {
    f32 mat[4][4];     /* 0x00 */
    f32 local_pos[4];  /* 0x40 */
    f32 rot[4];        /* 0x50 */
    u8 pad_60[0x2C];   /* 0x60 */
    u16 state_id;      /* 0x8C */
    u8 pad_8E[0x12];   /* 0x8E */
} MapCreatureBone;     /* 0xA0 */

typedef struct {
    MapCreatureBone bones[3]; /* 0x000 */
    u8 pad_1E0[0x588];        /* 0x1E0 */
    s8 aim_active;            /* 0x768 */
} MapCreatureModel;

typedef struct {
    u8 pad_00[0x90];         /* 0x000 */
    f32 pos[4];              /* 0x090 */
    f32 rot[4];              /* 0x0A0 */
    u8 pad_B0[0x30];         /* 0x0B0 */
    MapCreatureModel *model; /* 0x0E0 */
    u8 pad_E4[0x4C];         /* 0x0E4 */
    f32 engage_range;        /* 0x130 */
} MapCreatureBody;

typedef struct {
    u8 pad_00[0x30];  /* 0x000 */
    f32 turn_vel;     /* 0x030 */
    u8 pad_34[0x08];  /* 0x034 */
    f32 move_speed;   /* 0x03C */
    f32 speed_decay;  /* 0x040 */
    u8 pad_44[0x28];  /* 0x044 */
    s16 step_timer;   /* 0x06C */
    s16 step_state;   /* 0x06E */
    u8 pad_70[0x20];  /* 0x070 */
    f32 vel[4];       /* 0x090 */
    u8 pad_A0[0x90];  /* 0x0A0 */
    f32 *target_pos;  /* 0x130 */
} MapStalkerCtrl;

typedef struct {
    u8 pad_00[0x10];       /* 0x00 */
    s32 action_timer;      /* 0x10 */
    s32 shot_burst_count;  /* 0x14 */
    u8 pad_18[0x28];       /* 0x18 */
    void *on_attack;       /* 0x40 */
    void *on_defend;       /* 0x44 */
    f32 vel_x;             /* 0x48 */
    f32 vel_z;             /* 0x4C */
    u8 pad_50[0x1C];       /* 0x50 */
    s16 step_timer;        /* 0x6C */
    s16 step_state;        /* 0x6E */
} MapSentryCtrl;

typedef struct {
    u8 pad_00[0x44];   /* 0x000 */
    f32 roll;          /* 0x044 */
    f32 turn_vel;      /* 0x048 */
    u8 pad_4C[0x34];   /* 0x04C */
    f32 spawn_pos[4];  /* 0x080 */
    u8 pad_90[0xA0];   /* 0x090 */
    f32 *target_pos;   /* 0x130 */
} MapHoverGuardCtrl;

typedef struct {
    u8 pad_00[0x08];  /* 0x000 */
    s8 hit_flag;      /* 0x008 */
    u8 pad_09[0x04];  /* 0x009 */
    s8 active_flag;   /* 0x00D */
    u8 pad_0E[0x01];  /* 0x00E */
    s8 target_flag;   /* 0x00F */
    u8 pad_10[0x20];  /* 0x010 */
    f32 aim_yaw;      /* 0x030 */
    f32 turn_speed;   /* 0x034 */
    u8 pad_38[0x34];  /* 0x038 */
    s16 step_timer;   /* 0x06C */
    s16 step_state;   /* 0x06E */
    u8 pad_70[0x20];  /* 0x070 */
    f32 vel[4];       /* 0x090 */
    u8 pad_A0[0x10];  /* 0x0A0 */
    f32 gravity;      /* 0x0B0 */
    u8 pad_B4[0x7C];  /* 0x0B4 */
    f32 *target_pos;  /* 0x130 */
} MapGuardianCtrl;

typedef struct {
    u8 pad_00[0x20];  /* 0x000 */
    s32 anim_a;       /* 0x020 */
    s32 anim_b;       /* 0x024 */
    s32 mode;         /* 0x028 */
    s32 mode_timer;   /* 0x02C */
    u8 pad_30[0x18];  /* 0x030 */
    f32 min_dist;     /* 0x048 */
    f32 move_speed;   /* 0x04C */
    u8 pad_50[0x30];  /* 0x050 */
    f32 home_pos[4];  /* 0x080 */
    f32 vel[4];       /* 0x090 */
    u8 pad_A0[0x10];  /* 0x0A0 */
    f32 gravity;      /* 0x0B0 */
    u8 pad_B4[0x7C];  /* 0x0B4 */
    f32 *target_pos;  /* 0x130 */
} MapZoneJumperCtrl;

void map_stalker_chase_step(MapStalkerCtrl *ctrl, MapCreatureBody *body);
void map_accel_clamped_turn_rate(f32 *turn_rate, f32 accel_deg, f32 max_deg);
void map_decay_clamped_turn_rate(f32 *turn_rate, f32 decay_scale, f32 min_deg);
void map_sentry_strafe_fire_step(MapSentryCtrl *ctrl, MapCreatureBody *body);
void map_hover_guard_orbit_step(MapHoverGuardCtrl *ctrl, MapCreatureBody *body);
void map_guardian_leap_step(MapGuardianCtrl *ctrl, MapCreatureBody *body);
void map_guardian_update_step(MapGuardianCtrl *ctrl, MapCreatureBody *body);
s32 map_zone_b_jump_cycle(MapZoneJumperCtrl *ctrl, MapCreatureBody *body);

extern f32 stalker_chase_lunge_speed;
extern f32 stalker_chase_lunge_decay;
extern f32 stalker_chase_coast_decay;
extern f32 stalker_chase_turn_accel_deg;
extern f32 stalker_chase_init_turn_deg;
extern f32 stalker_chase_turn_decay;
extern f32 stalker_chase_turn_min_deg;
extern f32 stalker_chase_turn_max_deg;
extern f32 stalker_leap_trigger_dist;

extern f32 sentry_strafe_turn_accel;
extern f32 sentry_strafe_speed_step;
extern f32 sentry_strafe_turn_max;
extern f32 sentry_strafe_speed_max;

extern f32 hover_turn_accel_deg;
extern f32 hover_turn_max_deg;

extern f32 zone_b_jump_windup_speed_scale;
extern f32 zone_b_jump_forward_speed;
extern f32 zone_b_jump_strafe_speed;
extern f32 zone_b_jump_init_vel_y;
extern f32 zone_b_jump_air_drag;
extern f32 zone_b_jump_land_drag;

extern f32 guardian_leap_blend_frames;
extern f32 guardian_leap_yaw_offset_deg;
extern f32 guardian_leap_init_vel_y;
extern f32 guardian_leap_gravity;
extern f32 guardian_leap_spin_init_speed;
extern f32 guardian_leap_spin_accel;
extern f32 guardian_leap_spin_max_deg;
extern f32 guardian_leap_spin_decay;
extern f32 guardian_leap_spin_stop_thresh;

extern f32 zone_b_jump_gravity;

#endif
