/* Stalker and sentry scout state handlers and helpers. */
#ifndef ER_MAP_MAP_W48_B_H
#define ER_MAP_MAP_W48_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapW48BActor;

typedef struct {
    MapW48BActor *actor; /* 0x00 */
    u8 pad_04[0x60];     /* 0x04 */
    s16 health;          /* 0x64 */
    u16 hit_count;       /* 0x66 */
    u8 pad_68[0x60];     /* 0x68 */
    void *on_alert;      /* 0xC8 */
} MapW48BMasterCtrl;

typedef struct {
    MapW48BActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 hit_flag;         /* 0x008 */
    u8 pad_09[0x63];     /* 0x009 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x20];     /* 0x070 */
    f32 velocity[4];     /* 0x090 */
    u8 pad_A0[0x10];     /* 0x0A0 */
    f32 gravity;         /* 0x0B0 */
} MapW48BStalkerCtrl;

typedef struct {
    MapW48BActor *actor;       /* 0x00 */
    u8 pad_04[0x0B];           /* 0x04 */
    s8 track_target;           /* 0x0F */
    u8 pad_10[0x1C];           /* 0x10 */
    s32 cooldown;              /* 0x2C */
    u8 pad_30[0x14];           /* 0x30 */
    void *on_defend;           /* 0x44 */
    f32 vel_x;                 /* 0x48 */
    f32 vel_z;                 /* 0x4C */
    u8 pad_50[0x1C];           /* 0x50 */
    s16 step_timer;            /* 0x6C */
    s16 step_state;            /* 0x6E */
    u8 pad_70[0x7C];           /* 0x70 */
    MapW48BMasterCtrl *master; /* 0xEC */
} MapW48BSentryCtrl;

void map_w48_b_stalker_spit_attack(MapW48BStalkerCtrl *ctrl, MapW48BActor *actor);
void map_w48_b_stalker_leap_attack(MapW48BStalkerCtrl *ctrl, MapW48BActor *actor);
void map_w48_b_sentry_track(MapW48BSentryCtrl *ctrl, MapW48BActor *actor);
void map_w48_b_sentry_on_hit(MapW48BSentryCtrl *ctrl);
s32 map_w48_b_sentry_fire_shot(MapW48BSentryCtrl *ctrl, s32 effect_id, s32 attack_idx, s32 min_cd, s32 max_cd);

extern f32 sentry_strafe_turn_accel;
extern f32 sentry_strafe_speed_step;
extern f32 sentry_track_vel_x_max;
extern f32 sentry_track_vel_z_max;
extern f32 sentry_track_z_threshold;

#endif
