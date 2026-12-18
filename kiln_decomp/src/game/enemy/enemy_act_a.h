/* Enemy/particle action callbacks (0x0015C510 - 0x0015CE5B). */
#ifndef ER_ENEMY_ENEMY_ACT_A_H
#define ER_ENEMY_ENEMY_ACT_A_H

#include "common.h"

typedef struct {
    u8 pad_00[2];      /* 0x00 */
    u8 active;         /* 0x02 */
    u8 pad_03[9];      /* 0x03 */
    u32 timer;         /* 0x0C */
    f32 pos[4];        /* 0x10 */
    f32 rot[4];        /* 0x20 */
    f32 scale[4];      /* 0x30 */
    f32 color[4];      /* 0x40 */
    s32 duration;      /* 0x50 */
    u8 pad_54[8];      /* 0x54 */
    s32 fade_start;    /* 0x5C */
    s32 step_count;    /* 0x60 */
    s32 pitch_idx;     /* 0x64 */
    s32 yaw_idx;       /* 0x68 */
    u32 sub_flags;     /* 0x6C */
    f32 speed;         /* 0x70 */
    f32 vel[3];        /* 0x74 */
    u8 pad_80[0x10];   /* 0x80 */
} EnemyActAEffect;

extern f32 sin_cos_table[];

void enemy_act_a_init_fall_fade(EnemyActAEffect *effect);
void enemy_act_a_update_fall_fade(EnemyActAEffect *effect);
void enemy_act_a_init_scale_pulse(EnemyActAEffect *effect);
void enemy_act_a_init_bounce_fade(EnemyActAEffect *effect);
void enemy_act_a_orient_from_vel(EnemyActAEffect *effect);

#endif
