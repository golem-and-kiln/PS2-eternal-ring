/* Enemy particle spin/tumble scale-fade, cylinder fall, part tracking, and accel-trail callbacks. */
#ifndef ER_ENEMY_ENEMY_PARTICLE_MOTION_H
#define ER_ENEMY_ENEMY_PARTICLE_MOTION_H

#include "common.h"

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state;   /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} EnemyParticleMotionPart; /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];                /* 0x00 */
    u16 part_count;                 /* 0x04 */
    u8 pad_06[0xDA];                /* 0x06 */
    EnemyParticleMotionPart *parts; /* 0xE0 */
    u8 pad_E4[0x04];                /* 0xE4 */
    u16 flags;                      /* 0xE8 */
    u8 pad_EA[0x02];                /* 0xEA */
} EnemyParticleMotionModel;

typedef union {
    u32 flags;
    struct {
        u8 pad[3];
        u8 mode;
    } bytes;
} EnemyParticleMotionSubCtrl;

typedef struct {
    s16 active_id;                  /* 0x00 */
    u8 sub_state;                   /* 0x02 */
    u8 flags;                       /* 0x03 */
    EnemyParticleMotionModel *model; /* 0x04 */
    s32 type;                       /* 0x08 */
    u32 timer;                      /* 0x0C */
    f32 pos[4];                     /* 0x10 */
    f32 rot[4];                     /* 0x20 */
    f32 scale[4];                   /* 0x30 */
    f32 color[4];                   /* 0x40 */
    s32 duration;                   /* 0x50 */
    s32 hold_len;                   /* 0x54 */
    s32 active_part_idx;            /* 0x58 */
    s32 fade_start;                 /* 0x5C */
    s32 min_height;                 /* 0x60 */
    s32 pitch_idx;                  /* 0x64 */
    s32 yaw_idx;                    /* 0x68 */
    EnemyParticleMotionSubCtrl sub; /* 0x6C */
    union {
        struct {
            f32 scale_step;         /* 0x70 */
            f32 rot_speed[3];       /* 0x74 */
            f32 z_rot_speed;        /* 0x80 */
            f32 color_step[3];      /* 0x84 */
        } spin_fade;
        struct {
            f32 fall_speed;         /* 0x70 */
            f32 gravity;            /* 0x74 */
            f32 origin_x;           /* 0x78 */
            f32 origin_z;           /* 0x7C */
            f32 spread_radius;      /* 0x80 */
            f32 shrink_step;        /* 0x84 */
            f32 unused[2];          /* 0x88 */
        } cylinder_fall;
        struct {
            f32 speed;              /* 0x70 */
            f32 accel;              /* 0x74 */
            f32 z_rot_speed;        /* 0x78 */
            f32 scale_step;         /* 0x7C */
            f32 unused;             /* 0x80 */
            f32 color_step[3];      /* 0x84 */
        } accel_trail;
    } work;                         /* 0x70 */
} EnemyParticleMotionFx;            /* 0x90 */

extern f32 sin_cos_table[];

extern void effect_fx_snap_behind_player(EnemyParticleMotionFx *particle);

void enemy_particle_spin_scale_fade_update(EnemyParticleMotionFx *particle);
void enemy_particle_part_track_init(EnemyParticleMotionFx *particle);
void enemy_particle_spin_scale_fade_init(EnemyParticleMotionFx *particle);
void enemy_particle_tumble_scale_fade_update(EnemyParticleMotionFx *particle);
void enemy_particle_cylinder_fall_update(EnemyParticleMotionFx *particle);
void enemy_particle_accel_trail_init(EnemyParticleMotionFx *particle);
void enemy_particle_accel_trail_update(EnemyParticleMotionFx *particle);
void enemy_particle_accel_trail_flipped_init(EnemyParticleMotionFx *particle);

#endif
