/* Boss part status sync, colossus init/turn, hover guard charge/steering/trail FX, and sentinel beacon init. */
#ifndef ER_COLLISION_COLOSSUS_SENTINEL_BEHAVIOR_H
#define ER_COLLISION_COLOSSUS_SENTINEL_BEHAVIOR_H

#include "common.h"

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u16 slot_type;   /* 0x04 */
    u8 pad_06[0x74]; /* 0x06 */
    u16 status_mark; /* 0x7A */
    u8 pad_7C[0x02]; /* 0x7C */
    s16 status_rank; /* 0x7E */
} CollisionBossPartSlot;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} CollisionColossusActor;

typedef struct {
    CollisionColossusActor *actor; /* 0x000 */
    u8 pad_04[0x20];               /* 0x004 */
    s32 work_timer;                /* 0x024 */
    s32 fx_timer_b;                /* 0x028 */
    s32 fx_timer_a;                /* 0x02C */
    f32 aim_yaw;                   /* 0x030 */
    u8 pad_34[0x14];               /* 0x034 */
    f32 vel_x;                     /* 0x048 */
    f32 vel_z;                     /* 0x04C */
    u8 pad_50[0x1C];               /* 0x050 */
    s16 step_timer;                /* 0x06C */
    s16 step_state;                /* 0x06E */
    u8 pad_70[0x50];               /* 0x070 */
    void *on_update;               /* 0x0C0 */
    void *on_push_a;               /* 0x0C4 */
    void *on_push_b;               /* 0x0C8 */
    void *on_death;                /* 0x0CC */
    u8 pad_D0[0x10];               /* 0x0D0 */
    void *on_die_fx;               /* 0x0E0 */
    u8 pad_E4[0x14];               /* 0x0E4 */
    void *on_wake;                 /* 0x0F8 */
    u8 pad_FC[0x34];               /* 0x0FC */
    f32 *target_pos;               /* 0x130 */
} CollisionColossusCtrl;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 pos[4];      /* 0x50 */
} CollisionTrailFxHandle;

typedef struct {
    u8 pad_00[0x90];  /* 0x000 */
    f32 pos[4];       /* 0x090 */
    f32 rot[4];       /* 0x0A0 */
    u8 pad_B0[0x7C];  /* 0x0B0 */
    f32 turn_limit;   /* 0x12C */
    f32 engage_range; /* 0x130 */
} CollisionHoverGuardActor;

typedef struct CollisionHoverGuardCtrl CollisionHoverGuardCtrl;

struct CollisionHoverGuardCtrl {
    CollisionHoverGuardActor *actor; /* 0x000 */
    u8 pad_04[0x03];                 /* 0x004 */
    u8 active;                       /* 0x007 */
    s8 hit_flag;                     /* 0x008 */
    u8 pad_09[0x23];                 /* 0x009 */
    CollisionTrailFxHandle *trail_fx;/* 0x02C */
    f32 aim_yaw;                     /* 0x030 */
    u8 pad_34[0x0C];                 /* 0x034 */
    f32 pitch;                       /* 0x040 */
    f32 roll;                        /* 0x044 */
    f32 turn_vel;                    /* 0x048 */
    f32 move_speed;                  /* 0x04C */
    u8 pad_50[0x0A];                 /* 0x050 */
    u8 status_flags;                 /* 0x05A */
    u8 pad_5B[0x11];                 /* 0x05B */
    s16 step_timer;                  /* 0x06C */
    s16 step_state;                  /* 0x06E */
    u64 flags_ext;                   /* 0x070 */
    u8 pad_78[0x08];                 /* 0x078 */
    f32 spawn_pos[4];                /* 0x080 */
    u8 pad_90[0x30];                 /* 0x090 */
    void *on_update;                 /* 0x0C0 */
    void *on_damage;                 /* 0x0C4 */
    void *on_hit;                    /* 0x0C8 */
    void *on_death;                  /* 0x0CC */
    u8 pad_D0[0x10];                 /* 0x0D0 */
    void *on_free_voice;             /* 0x0E0 */
    u8 pad_E4[0x04];                 /* 0x0E4 */
    CollisionHoverGuardCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44];                 /* 0x0EC */
    f32 *target_pos;                 /* 0x130 */
};

typedef struct {
    CollisionHoverGuardActor *actor; /* 0x000 */
    u8 pad_04[0xBC];                 /* 0x004 */
    void *on_update;                 /* 0x0C0 */
    void *on_push_a;                 /* 0x0C4 */
    void *on_push_b;                 /* 0x0C8 */
    void *on_death;                  /* 0x0CC */
    u8 pad_D0[0x1C];                 /* 0x0D0 */
    CollisionHoverGuardCtrl *linked; /* 0x0EC */
} CollisionSentinelBeaconCtrl;

void collision_boss_sync_part_status(CollisionBossPartSlot *part_a, CollisionBossPartSlot *part_b);
void collision_colossus_init(CollisionColossusCtrl *ctrl);
void collision_colossus_turn_alert_step(CollisionColossusCtrl *ctrl, CollisionColossusActor *actor);
void collision_hover_guard_init(CollisionHoverGuardCtrl *ctrl);
void collision_hover_charge_attack(CollisionHoverGuardCtrl *ctrl, CollisionHoverGuardActor *actor);
void collision_hover_update_turn_vel(CollisionHoverGuardCtrl *ctrl, f32 *target_pos, f32 turn_accel, f32 max_turn_speed);
void collision_hover_sync_trail_fx(CollisionHoverGuardCtrl *ctrl, CollisionHoverGuardActor *actor);
void collision_sentinel_beacon_init(CollisionSentinelBeaconCtrl *ctrl);

extern f32 hover_turn_accel_deg;
extern f32 hover_turn_max_deg;
extern f32 hover_speed_decay;
extern f32 hover_charge_speed;
extern f32 hover_charge_ticks;
extern f32 sentinel_beacon_default_range;

#endif
