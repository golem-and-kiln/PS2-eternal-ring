/* Particle physics, aiming, model part state validation, and spark emitters. */
#ifndef ER_ITEM_ITEM_PARTICLE_FX_H
#define ER_ITEM_ITEM_PARTICLE_FX_H

#include "common.h"

typedef struct {
    f32 vec[4]; /* 0x00 */
} ItemFxVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} ItemFxParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} ItemFxParticleExtra;

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state;   /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} ItemFxModelPart;   /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];        /* 0x00 */
    u16 part_count;         /* 0x04 */
    u8 pad_06[0xDA];        /* 0x06 */
    ItemFxModelPart *parts; /* 0xE0 */
} ItemFxPartModel;

typedef struct {
    s16 active_id;          /* 0x00 */
    u8 sub_state;           /* 0x02 */
    u8 flags;               /* 0x03 */
    ItemFxPartModel *model; /* 0x04 */
    s32 type;               /* 0x08 */
    u32 timer;              /* 0x0C */
    f32 pos[4];             /* 0x10 */
    f32 rot[4];             /* 0x20 */
    f32 scale[4];           /* 0x30 */
    f32 color[4];           /* 0x40 */
    s32 duration;           /* 0x50 */
    s32 hold_len;           /* 0x54 */
    s32 variant;            /* 0x58 */
    s32 fade_start;         /* 0x5C */
    s32 step_count;         /* 0x60 */
    s32 pitch_idx;          /* 0x64 */
    s32 yaw_idx;            /* 0x68 */
    u32 sub_flags;          /* 0x6C */
    f32 speed;              /* 0x70 */
    f32 vel[3];             /* 0x74 */
    f32 drag;               /* 0x80 */
    f32 color_step[3];      /* 0x84 */
} ItemFxParticle;           /* 0x90 */

extern f32 sin_cos_table[];
extern ItemFxParticleParams effect_particle_params;
extern ItemFxParticleExtra effect_particle_extra;
extern const ItemFxVec4 enemy_particle_default_color;
extern const ItemFxVec4 mapobj_unit_vec4;

extern void Vector_Copy(void *dst, void *src);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void item_particle_vel_fade_update(ItemFxParticle *particle);
void item_calc_aim_angles(f32 *src_pos, f32 *target_pos, f32 *out_pitch, f32 *out_yaw);
void item_reset_invalid_part_states(ItemFxPartModel *model);
void item_particle_scatter_burst_spawn(ItemFxParticle *particle);
void item_particle_bounce_fade_step(ItemFxParticle *particle);
void item_spawn_dist_spark(f32 *pos_a, f32 *pos_b);
void item_particle_step_pos(ItemFxParticle *particle);
void item_particle_bounce_decay_update(ItemFxParticle *particle);

#endif
