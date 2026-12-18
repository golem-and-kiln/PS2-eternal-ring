/* Enemy flare beam, camera orbit, velocity fade, and chain burst particle callbacks. */
#ifndef ER_ENEMY_ENEMY_PARTICLE_TRAIL_H
#define ER_ENEMY_ENEMY_PARTICLE_TRAIL_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    f32 vec[4];
} EnemyTrailVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EnemyTrailParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EnemyTrailParticleExtra;

typedef struct {
    s16 active_id;      /* 0x00 */
    u8 sub_state;       /* 0x02 */
    u8 flags;           /* 0x03 */
    void *model;        /* 0x04 */
    s32 type;           /* 0x08 */
    u32 timer;          /* 0x0C */
    f32 pos[4];         /* 0x10 */
    f32 rot[4];         /* 0x20 */
    f32 scale[4];       /* 0x30 */
    f32 color[4];       /* 0x40 */
    s32 duration;       /* 0x50 */
    s32 hold_len;       /* 0x54 */
    s32 variant;        /* 0x58 */
    s32 fade_start;     /* 0x5C */
    s32 step_count;     /* 0x60 */
    s32 pitch_idx;      /* 0x64 */
    s32 yaw_idx;        /* 0x68 */
    u32 sub_flags;      /* 0x6C */
    union {
        struct {
            f32 scale_step;    /* 0x70 */
            f32 saved_pitch;   /* 0x74 */
            f32 unused_a[2];   /* 0x78 */
            f32 cur_scale;     /* 0x80 */
            f32 color_step[3]; /* 0x84 */
        } flare_beam;
        struct {
            f32 radius;        /* 0x70 */
            f32 angular_vel;   /* 0x74 */
            f32 angular_accel; /* 0x78 */
            f32 angle;         /* 0x7C */
            f32 unused_a[4];   /* 0x80 */
        } camera_orbit;
        struct {
            f32 speed;         /* 0x70 */
            f32 vel[3];        /* 0x74 */
            f32 unused_a;      /* 0x80 */
            f32 color_step[3]; /* 0x84 */
        } vel_fade;
        struct {
            f32 ref_pitch;     /* 0x70 */
            f32 ref_yaw;       /* 0x74 */
            f32 step_dist;     /* 0x78 */
            f32 unused_a;      /* 0x7C */
            f32 base_pitch;    /* 0x80 */
            f32 jitter_range;  /* 0x84 */
            f32 min_cone;      /* 0x88 */
            f32 max_cone;      /* 0x8C */
        } chain_burst;
    } work;             /* 0x70 */
} EnemyTrailParticle;   /* 0x90 */

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern f32 game_camera_rot[];
extern EnemyTrailParticleParams effect_particle_params;
extern EnemyTrailParticleExtra effect_particle_extra;
extern const EnemyTrailVec4 enemy_particle_default_color;
extern const EnemyTrailVec4 mapobj_unit_vec4;
extern const EnemyTrailVec4 enemy_particle_bright_color;

extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_w44_c_copy_block64(void *src, void *dst);

void enemy_particle_flare_beam_init(EnemyTrailParticle *particle);
void enemy_particle_flare_beam_update(EnemyTrailParticle *particle);
void enemy_particle_camera_orbit_update(EnemyTrailParticle *particle);
void enemy_particle_vel_fade_init(EnemyTrailParticle *particle);
void enemy_particle_chain_burst_init(EnemyTrailParticle *particle);
void enemy_particle_chain_burst_update(EnemyTrailParticle *particle);
void enemy_particle_sample_burst_angles(EnemyTrailParticle *particle, f32 *out_angles);
void enemy_particle_planar_vel_init(EnemyTrailParticle *particle);

#endif
