/* Enemy particle fade, ring-pulse, trail-snap, spherical motion, part-tracking, and spin callbacks. */
#ifndef ER_ENEMY_ENEMY_PARTICLE_FADE_H
#define ER_ENEMY_ENEMY_PARTICLE_FADE_H

#include "common.h"
#include "core/game.h"

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state;   /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} EnemyFxPart;       /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];    /* 0x00 */
    u16 part_count;     /* 0x04 */
    u8 pad_06[0xDA];    /* 0x06 */
    EnemyFxPart *parts; /* 0xE0 */
} EnemyFxModel;

typedef union {
    u32 flags;
    struct {
        u8 pad[3];
        u8 mode;
    } bytes;
} EnemyFxSubMode;

typedef struct {
    s16 active_id;       /* 0x00 */
    u8 sub_state;        /* 0x02 */
    u8 flags;            /* 0x03 */
    EnemyFxModel *model; /* 0x04 */
    s32 type;            /* 0x08 */
    u32 timer;           /* 0x0C */
    f32 pos[4];          /* 0x10 */
    f32 rot[4];          /* 0x20 */
    f32 scale[4];        /* 0x30 */
    f32 color[4];        /* 0x40 */
    s32 duration;        /* 0x50 */
    s32 hold_len;        /* 0x54 */
    s32 variant;         /* 0x58 */
    s32 fade_start;      /* 0x5C */
    s32 step_count;      /* 0x60 */
    s32 pitch_idx;       /* 0x64 */
    s32 yaw_idx;         /* 0x68 */
    EnemyFxSubMode sub;  /* 0x6C */
    f32 speed;           /* 0x70 */
    f32 vel[3];          /* 0x74 */
    f32 drag;            /* 0x80 */
    f32 color_step[3];   /* 0x84 */
} EnemyFxParticle;       /* 0x90 */

extern f32 sin_cos_table[];

extern void effect_fx_snap_behind_player(EnemyFxParticle *particle);
extern s32 item_w44_c_find_active_part(EnemyFxModel *model);

void enemy_particle_fade_init(EnemyFxParticle *particle);
void enemy_particle_ring_pulse_update(EnemyFxParticle *particle);
void enemy_particle_trail_snap_update(EnemyFxParticle *particle);
void enemy_particle_spherical_fade_init(EnemyFxParticle *particle);
void enemy_particle_spherical_fade_update(EnemyFxParticle *particle);
void enemy_particle_part_track_update(EnemyFxParticle *particle);
void enemy_particle_spin_update(EnemyFxParticle *particle);
void enemy_particle_scale_fade_init(EnemyFxParticle *particle);

#endif
