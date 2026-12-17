/* Stalker orb helpers and sentry scout initialization (0x00142718 - 0x00142788, 0x00142860 - 0x00142A68). */
#ifndef ER_MAP_MAP_W31_J_H
#define ER_MAP_MAP_W31_J_H

#include "common.h"

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    s32 fade;        /* 0x04 */
    u8 pad_08[0x18]; /* 0x08 */
} MapW31JParticleParams;

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x60]; /* 0x40 */
} MapW31JStalkerBone; /* 0xA0 */

typedef struct {
    MapW31JStalkerBone bones[16]; /* 0x000 */
} MapW31JStalkerModel;

typedef struct {
    u8 pad_00[0xE0];            /* 0x00 */
    MapW31JStalkerModel *model; /* 0xE0 */
} MapW31JStalkerActor;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
} MapW31JOrbSub;

typedef struct {
    u8 pad_00[0x10];    /* 0x00 */
    s32 stop_flag;      /* 0x10 */
    u8 pad_14[0x04];    /* 0x14 */
    MapW31JOrbSub *sub; /* 0x18 */
} MapW31JOrbEffect;

typedef struct {
    u8 pad_00[0x48];          /* 0x00 */
    MapW31JOrbEffect *orb_fx; /* 0x48 */
    f32 *orb_pos;             /* 0x4C */
    u8 pad_50[0x7C];          /* 0x50 */
    void *on_death;           /* 0xCC */
} MapW31JStalkerCtrl;

typedef struct MapW31JSentryCtrl MapW31JSentryCtrl;
typedef void (*MapW31JSentryFn)(MapW31JSentryCtrl *ctrl);
typedef void (*MapW31JSentryActorFn)(MapW31JSentryCtrl *ctrl, void *target);

struct MapW31JSentryCtrl {
    u8 pad_00[0x0F];                /* 0x00 */
    s8 track_target;                /* 0x0F */
    u8 pad_10[0x1C];                /* 0x10 */
    s32 cooldown;                   /* 0x2C */
    u8 pad_30[0x10];                /* 0x30 */
    MapW31JSentryFn on_attack;      /* 0x40 */
    MapW31JSentryFn on_defend;      /* 0x44 */
    s32 vel_x;                      /* 0x48 */
    s32 vel_z;                      /* 0x4C */
    u8 pad_50[0x0A];                /* 0x50 */
    u8 state_flags;                 /* 0x5A */
    u8 pad_5B[0x11];                /* 0x5B */
    s16 step_timer;                 /* 0x6C */
    u8 pad_6E[0x52];                /* 0x6E */
    MapW31JSentryActorFn on_update; /* 0xC0 */
    MapW31JSentryFn on_hit_a;       /* 0xC4 */
    MapW31JSentryFn on_hit_b;       /* 0xC8 */
    MapW31JSentryActorFn on_death;  /* 0xCC */
    u8 pad_D0[0x1C];                /* 0xD0 */
    void *master;                   /* 0xEC */
};

void map_w31_j_stalker_update(MapW31JStalkerCtrl *ctrl, MapW31JStalkerActor *actor);
void map_w31_j_stalker_nop(void);
void *map_w31_j_stalker_get_chase_fn(void);
void map_w31_j_stalker_update_orb(MapW31JStalkerCtrl *ctrl, MapW31JStalkerActor *actor);
void map_w31_j_stalker_clear_orb(MapW31JStalkerCtrl *ctrl);
void map_w31_j_sentry_init(MapW31JSentryCtrl *ctrl);
void map_w31_j_sentry_action(MapW31JSentryCtrl *ctrl);

extern MapW31JParticleParams effect_particle_params;
extern f32 map_stalker_orb_bone_offset[4];

#endif
