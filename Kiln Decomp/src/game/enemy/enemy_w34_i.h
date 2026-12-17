/* Particle burst, rise, orbit, spray, and matrix-fade callbacks (0x00159188 - 0x00159C70). */
#ifndef ER_ENEMY_ENEMY_W34_I_H
#define ER_ENEMY_ENEMY_W34_I_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EnemyW34IColorVec;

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
    s32 fade_start;    /* 0x54 */
    u8 pad_58[0x10];   /* 0x58 */
    s32 angle_idx;     /* 0x68 */
    u8 pad_6C[3];      /* 0x6C */
    u8 scale_lock;     /* 0x6F */
    union {
        struct {
            f32 speed;     /* 0x70 */
            f32 accel;     /* 0x74 */
            f32 rot_speed; /* 0x78 */
            f32 cos_pitch; /* 0x7C */
            f32 sin_pitch; /* 0x80 */
            f32 cos_yaw;   /* 0x84 */
            f32 sin_yaw;   /* 0x88 */
            f32 unused;    /* 0x8C */
        } motion;
        struct {
            f32 base_scale;    /* 0x70 */
            f32 peak_scale;    /* 0x74 */
            f32 vel[3];        /* 0x78 */
            f32 color_step[3]; /* 0x84 */
        } fade;
    } work;            /* 0x70 */
} EnemyW34IParticle; /* 0x90 */

extern f32 sin_cos_table[];
extern sceVu0FMATRIX view_proj_matrix_a;
extern const EnemyW34IColorVec enemy_particle_default_color;

void enemy_w34_i_burst_init_b(EnemyW34IParticle *particle);
void enemy_w34_i_noop_a(void);
void enemy_w34_i_rise_init(EnemyW34IParticle *particle);
void enemy_w34_i_rise_update(EnemyW34IParticle *particle);
void enemy_w34_i_orbit_init(EnemyW34IParticle *particle);
void enemy_w34_i_orbit_update(EnemyW34IParticle *particle);
void enemy_w34_i_spray_init_b(EnemyW34IParticle *particle);
void enemy_w34_i_noop_b(void);
void enemy_w34_i_noop_c(void);
void enemy_w34_i_neg_rot_init(EnemyW34IParticle *particle);
void enemy_w34_i_noop_d(void);
void enemy_w34_i_matrix_fade_init(EnemyW34IParticle *particle);

#endif
