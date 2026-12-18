/* Map zone C guardian aiming, initialization, attack A, and splash FX helpers. */
#ifndef ER_MAP_MAP_W47_A_H
#define ER_MAP_MAP_W47_A_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x48]; /* 0x40 */
    u8 skip_anim;    /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} MapW47ABone;       /* 0xA0 */

typedef struct {
    u8 pad_00[0x90];    /* 0x00 */
    f32 pos[4];         /* 0x90 */
    f32 rot[4];         /* 0xA0 */
    u8 pad_B0[0x30];    /* 0xB0 */
    MapW47ABone *bones; /* 0xE0 */
} MapW47AActor;

typedef struct {
    MapW47AActor *actor; /* 0x000 */
    u8 pad_04[0x09];     /* 0x004 */
    s8 active_flag;      /* 0x00D */
    s8 anim_mode;        /* 0x00E */
    s8 track_target;     /* 0x00F */
    u8 pad_10[0x14];     /* 0x010 */
    s32 attack_cooldown; /* 0x024 */
    s32 mode;            /* 0x028 */
    s32 mode_timer;      /* 0x02C */
    u8 pad_30[0x10];     /* 0x030 */
    f32 origin_x;        /* 0x040 */
    f32 origin_y;        /* 0x044 */
    f32 aim_pitch;       /* 0x048 */
    f32 move_speed;      /* 0x04C */
    u8 pad_50[0x0A];     /* 0x050 */
    u8 state_flags;      /* 0x05A */
    u8 pad_5B[0x11];     /* 0x05B */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x50];     /* 0x070 */
    void *on_update;     /* 0x0C0 */
    void *on_hit_a;      /* 0x0C4 */
    void *on_hit_b;      /* 0x0C8 */
    u8 pad_CC[0x64];     /* 0x0CC */
    f32 *target_pos;     /* 0x130 */
} MapW47ACtrl;

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min;   /* 0x08 */
    f32 yaw_max;   /* 0x0C */
} MapW47AAimLimits;

void map_w47_a_guardian_aim_update(MapW47ACtrl *ctrl, MapW47AActor *actor);
void map_w47_a_guardian_init(MapW47ACtrl *ctrl);
void map_w47_a_guardian_attack_a(MapW47ACtrl *ctrl, MapW47AActor *actor);
s32 map_w47_a_is_target_in_aim_cone(MapW47ACtrl *ctrl);
void map_w47_a_spawn_splash_fx(MapW47ACtrl *ctrl, MapW47AActor *actor);

extern MapW47AAimLimits map_w47_a_guardian_aim_limits[];
extern f32 map_guardian_bone_aim_rates[];
extern f32 map_w47_a_guardian_aim_pitch_deg;
extern f32 map_zone_c_guardian_aim_cone_deg;
extern f32 map_splash_fx_scale_a;
extern f32 map_guardian_splash_wave_radius;
extern f32 map_zone_c_splash_fx_param;

#endif
