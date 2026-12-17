/* Particle effect orbit and scatter step handlers (0x0015B638 - 0x0015BAA3). */
#ifndef ER_ENEMY_ENEMY_W39_A_H
#define ER_ENEMY_ENEMY_W39_A_H

#include "common.h"

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EnemyW39AParticleExtra;

typedef struct {
    u8 pad_00[2];      /* 0x00 */
    u8 active;         /* 0x02 */
    u8 flags;          /* 0x03 */
    u8 pad_04[8];      /* 0x04 */
    u32 timer;         /* 0x0C */
    f32 pos[4];        /* 0x10 */
    f32 rot[4];        /* 0x20 */
    f32 scale[4];      /* 0x30 */
    f32 color[4];      /* 0x40 */
    s32 duration;      /* 0x50 */
    s32 hold_len;      /* 0x54 */
    s32 variant;       /* 0x58 */
    s32 fade_start;    /* 0x5C */
    s32 step_count;    /* 0x60 */
    s32 pitch_idx;     /* 0x64 */
    s32 yaw_idx;       /* 0x68 */
    u8 pad_6C[3];      /* 0x6C */
    u8 mode;           /* 0x6F */
    f32 speed;         /* 0x70 */
    f32 vel[3];        /* 0x74 */
    f32 drag;          /* 0x80 */
    f32 color_step[3]; /* 0x84 */
} EnemyW39AEffect;

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern EnemyW39AParticleExtra effect_particle_extra;

extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *vel, f32 max_angle);
extern void item_particle_scatter_burst_spawn(EnemyW39AEffect *effect);
extern void item_particle_bounce_fade_step(EnemyW39AEffect *effect);

void enemy_w39_a_activate_timer_a(EnemyW39AEffect *effect);
void enemy_w39_a_steer_orbit_step(EnemyW39AEffect *effect);
void enemy_w39_a_noop_a(void);
void enemy_w39_a_noop_b(void);
void enemy_w39_a_activate_timer_b(EnemyW39AEffect *effect);
void enemy_w39_a_noop_c(void);
void enemy_w39_a_noop_d(void);
void enemy_w39_a_step_scatter(EnemyW39AEffect *effect);

#endif
