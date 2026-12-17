/* Winged/serpent collision-action helpers and wing bone motion (0x0013F068 - 0x0013F35F). */
#ifndef ER_COLLISION_COLLISION_W37_A_H
#define ER_COLLISION_COLLISION_W37_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x40]; /* 0x00 */
    f32 rot[4];      /* 0x40 */
} CollisionW37AKeyframe;

typedef struct {
    u8 pad_00[0x30];                  /* 0x00 */
    CollisionW37AKeyframe *keyframes; /* 0x30 */
} CollisionW37ABoneTrack;

typedef struct {
    u8 pad_00[0x80];                    /* 0x000 */
    CollisionW37ABoneTrack *tracks[32]; /* 0x080 */
} CollisionW37AAnimBank;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 skip_anim;    /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} CollisionW37ABone; /* 0xA0 */

typedef struct {
    CollisionW37ABone bones[36];
} CollisionW37AModel;

typedef struct {
    u8 pad_00[0x90];                  /* 0x000 */
    f32 pos[4];                       /* 0x090 */
    f32 rot[4];                       /* 0x0A0 */
    u8 pad_B0[0x30];                  /* 0x0B0 */
    CollisionW37AModel *model;        /* 0x0E0 */
    CollisionW37AAnimBank *anim_bank; /* 0x0E4 */
} CollisionW37AActor;

typedef struct {
    CollisionW37AActor *actor; /* 0x000 */
    u8 pad_04[0x0B];           /* 0x004 */
    s8 track_flag;             /* 0x00F */
    u8 pad_10[0x10];           /* 0x010 */
    s32 wing_angle_a;          /* 0x020 */
    s32 wing_angle_b;          /* 0x024 */
    s32 wing_dir_a;            /* 0x028 */
    s32 wing_dir_b;            /* 0x02C */
    u8 pad_30[0x2A];           /* 0x030 */
    u8 flags_5a;               /* 0x05A */
    u8 pad_5B;                 /* 0x05B */
    s16 step_substate;         /* 0x05C */
    u8 pad_5E[0x0E];           /* 0x05E */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x20];           /* 0x070 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_A0[0x10];           /* 0x0A0 */
    f32 fall_accel;            /* 0x0B0 */
    u8 pad_B4[0x10];           /* 0x0B4 */
    void *on_damage;           /* 0x0C4 */
    void *on_die;              /* 0x0C8 */
    void *on_step;             /* 0x0CC */
    u8 pad_D0[0x28];           /* 0x0D0 */
    void *on_hit;              /* 0x0F8 */
} CollisionW37ACtrl;

void collision_w37_a_fall_step(CollisionW37ACtrl *ctrl, CollisionW37AActor *actor);
void collision_w37_a_wing_flap_update(CollisionW37ACtrl *ctrl, CollisionW37AActor *actor);
void collision_w37_a_free_voice(CollisionW37ACtrl *ctrl);
void collision_w37_a_alloc_voice(CollisionW37ACtrl *ctrl);
void collision_w37_a_stop_voice(CollisionW37ACtrl *ctrl, s32 stop_flag);
void collision_w37_a_ease_wing_rot(CollisionW37AActor *actor, s32 bone_idx, f32 rate);
void collision_w37_a_set_wings_active(CollisionW37ACtrl *ctrl, s32 active);
void collision_w37_a_init_serpent(CollisionW37ACtrl *ctrl);

#endif
