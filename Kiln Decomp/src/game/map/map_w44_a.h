/* Map entity guardian, winged strafe, and flyer pitch behaviors. */
#ifndef ER_MAP_MAP_W44_A_H
#define ER_MAP_MAP_W44_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x00 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW44ABone;       /* 0xA0 */

typedef struct {
    MapW44ABone bones[16]; /* 0x000 */
} MapW44AModel;

typedef struct {
    u8 pad_00[0x50];     /* 0x000 */
    f32 forward[4];      /* 0x050 */
    u8 pad_60[0x30];     /* 0x060 */
    f32 pos[4];          /* 0x090 */
    u8 pad_A0[0x40];     /* 0x0A0 */
    MapW44AModel *model; /* 0x0E0 */
    u8 pad_E4[0x40];     /* 0x0E4 */
    f32 height_limit;    /* 0x124 */
} MapW44AActor;

typedef struct {
    u8 pad_00[0x0F];   /* 0x000 */
    s8 track_target;   /* 0x00F */
    u8 pad_10[0x014];  /* 0x010 */
    s32 work_timer;    /* 0x024 */
    s32 fx_timer_b;    /* 0x028 */
    void *action_fn;   /* 0x02C */
    u8 pad_30[0x060];  /* 0x030 */
    f32 velocity[4];   /* 0x090 */
    u8 pad_A0[0x090];  /* 0x0A0 */
    f32 *target_pos;   /* 0x130 */
} MapW44AGuardianCtrl;

typedef struct {
    u8 pad_00[0x28];   /* 0x000 */
    s32 phase_timer;   /* 0x028 */
    u8 pad_2C[0x14];   /* 0x02C */
    f32 hover_dist;    /* 0x040 */
    u8 pad_44[0x08];   /* 0x044 */
    f32 wing_pitch;    /* 0x04C */
    u8 pad_50[0x30];   /* 0x050 */
    f32 origin_pos[4]; /* 0x080 */
    u8 pad_90[0xA0];   /* 0x090 */
    f32 *target_pos;   /* 0x130 */
} MapW44AWingCtrl;

typedef struct {
    u8 pad_00[0x09]; /* 0x00 */
    s8 state_b;      /* 0x09 */
    u8 pad_0A[0x3A]; /* 0x0A */
    f32 pitch_speed; /* 0x44 */
    u8 pad_48[0x3C]; /* 0x48 */
    f32 base_y;      /* 0x84 */
} MapW44AFlyerCtrl;

typedef void (*MapW44AFlyerCb)(void *ctrl);

void map_w44_a_reset_action(MapW44AGuardianCtrl *ctrl);
void map_w44_a_reset_timers(MapW44AGuardianCtrl *ctrl);
s32 map_w44_a_guardian_chase_step(MapW44AGuardianCtrl *ctrl, MapW44AActor *actor);

void map_w44_a_wing_play_idle(MapW44AWingCtrl *ctrl);
void map_w44_a_wing_nop(void);
void map_w44_a_wing_strafe_step(MapW44AWingCtrl *ctrl, MapW44AActor *actor);
f32 map_w44_a_wing_calc_strafe_sign(MapW44AWingCtrl *ctrl, MapW44AActor *actor);

void map_w44_a_flyer_pitch_step(MapW44AFlyerCtrl *ctrl, MapW44AActor *actor);

extern f32 map_guardian_chase_accel;
extern f32 map_guardian_chase_max_speed;
extern f32 map_guardian_chase_vel_decay;
extern f32 map_wing_strafe_pitch_high_deg;
extern f32 map_wing_strafe_pitch_back_deg;
extern f32 map_wing_strafe_pitch_mid_deg;
extern f32 map_wing_strafe_fwd_max_step;
extern f32 map_wing_strafe_side_speed;
extern f32 map_flyer_turn_min_deg;
extern f32 map_flyer_max_pitch_speed_deg;
extern f32 map_flyer_pitch_step_deg;
extern f32 map_flyer_turn_damping;

#endif
