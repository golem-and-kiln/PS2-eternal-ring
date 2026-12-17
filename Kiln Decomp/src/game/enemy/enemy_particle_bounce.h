/* Enemy meteor-impact, scale-pulse, bouncing fade, and trig-velocity particle callbacks. */
#ifndef ER_ENEMY_ENEMY_PARTICLE_BOUNCE_H
#define ER_ENEMY_ENEMY_PARTICLE_BOUNCE_H

#include "common.h"
#include "math/vu0.h"

typedef struct {
    f32 vec[4];
} EnemyBounceVec4;

typedef struct {
    u8 pad_00[0xE8]; /* 0x00 */
    u16 flags;       /* 0xE8 */
    u8 pad_EA[0x02]; /* 0xEA */
} EnemyBounceModel;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EnemyBounceEmitterConfig;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EnemyBounceEmitterExtra;

typedef struct {
    s16 active_id;           /* 0x00 */
    u8 sub_state;            /* 0x02 */
    u8 flags;                /* 0x03 */
    EnemyBounceModel *model; /* 0x04 */
    s32 type;                /* 0x08 */
    u32 timer;               /* 0x0C */
    f32 pos[4];              /* 0x10 */
    f32 rot[4];              /* 0x20 */
    f32 scale[4];            /* 0x30 */
    f32 color[4];            /* 0x40 */
    s32 duration;            /* 0x50 */
    s32 hold_len;            /* 0x54 */
    s32 max_bounces;         /* 0x58 */
    s32 fade_start;          /* 0x5C */
    s32 step_count;          /* 0x60 */
    s32 pitch_idx;           /* 0x64 */
    s32 yaw_idx;             /* 0x68 */
    u32 sub_flags;           /* 0x6C */
    f32 speed;               /* 0x70 */
    f32 vel[3];              /* 0x74 */
    f32 shrink_rate;         /* 0x80 */
    f32 color_step[3];       /* 0x84 */
} EnemyBounceParticle;       /* 0x90 */

extern f32 sin_cos_table[];
extern EnemyBounceEmitterConfig effect_particle_params;
extern EnemyBounceEmitterExtra effect_particle_extra;
extern const EnemyBounceVec4 enemy_particle_default_color;
extern const EnemyBounceVec4 mapobj_unit_vec4;

extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void enemy_act_a_orient_from_vel(void *effect);

void enemy_particle_meteor_impact_update(EnemyBounceParticle *particle);
void enemy_particle_scale_pulse_update(EnemyBounceParticle *particle);
void enemy_particle_bounce_fade_update(EnemyBounceParticle *particle);
void enemy_particle_oriented_bounce_init(EnemyBounceParticle *particle);
void enemy_particle_oriented_bounce_update(EnemyBounceParticle *particle);
void enemy_particle_bounce_color_step(EnemyBounceParticle *particle);
void enemy_particle_trig_vel_init(EnemyBounceParticle *particle);

#endif
