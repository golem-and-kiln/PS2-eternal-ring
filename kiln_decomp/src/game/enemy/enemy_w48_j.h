/* Particle scatter position init callback (0x00158DF8 - 0x00158F13). */
#ifndef ER_ENEMY_ENEMY_W48_J_H
#define ER_ENEMY_ENEMY_W48_J_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EnemyW48JColorVec;

typedef struct {
    s16 active_id;     /* 0x00 */
    u8 active;         /* 0x02 */
    u8 flags;          /* 0x03 */
    void *model;       /* 0x04 */
    s32 type;          /* 0x08 */
    s32 timer;         /* 0x0C */
    f32 pos[4];        /* 0x10 */
    f32 rot[4];        /* 0x20 */
    f32 scale[4];      /* 0x30 */
    f32 color[4];      /* 0x40 */
    u8 pad_50[0x20];   /* 0x50 */
    union {
        f32 origin[3]; /* 0x70 */
    } work;            /* 0x70 */
    u8 pad_7C[0x14];   /* 0x7C */
} EnemyW48JParticle;   /* 0x90 */

extern const EnemyW48JColorVec enemy_particle_default_color;

void enemy_w48_j_scatter_init(EnemyW48JParticle *particle);

#endif
