/* Flyer chase/dodge, winged serpent hover, and serpent boss collapse/neck IK behaviors. */
#ifndef ER_COLLISION_FLYER_SERPENT_BEHAVIOR_H
#define ER_COLLISION_FLYER_SERPENT_BEHAVIOR_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    f32 local_pos[4];  /* 0x40 */
    f32 euler[4];      /* 0x50 */
    u8 pad_60[0x28];   /* 0x60 */
    s8 visible;        /* 0x88 */
    u8 pad_89[0x17];   /* 0x89 */
} CollisionFlyerSerpentBone; /* 0xA0 */

typedef struct {
    CollisionFlyerSerpentBone bones[25]; /* 0x000 */
} CollisionFlyerSerpentModel;

typedef struct {
    u8 pad_00[0x90];                   /* 0x000 */
    f32 pos[4];                        /* 0x090 */
    u8 pad_A0[0x40];                   /* 0x0A0 */
    CollisionFlyerSerpentModel *model; /* 0x0E0 */
    u8 pad_E4[0x63];                   /* 0x0E4 */
    u8 anim_flags;                     /* 0x147 */
} CollisionFlyerSerpentActor;

typedef struct CollisionFlyerSerpentCtrl CollisionFlyerSerpentCtrl;

struct CollisionFlyerSerpentCtrl {
    CollisionFlyerSerpentActor *actor; /* 0x000 */
    u8 pad_04[0x03];                   /* 0x004 */
    s8 init_flag;                      /* 0x007 */
    s8 anim_id;                        /* 0x008 */
    u8 pad_09[0x05];                   /* 0x009 */
    s8 patrol_mode;                    /* 0x00E */
    s8 track_flag;                     /* 0x00F */
    s32 chase_timer;                   /* 0x010 */
    s32 chase_limit;                   /* 0x014 */
    u8 pad_18[0x08];                   /* 0x018 */
    s32 wing_angle_a;                  /* 0x020 */
    s32 wing_angle_b;                  /* 0x024 */
    s32 wing_dir_a;                    /* 0x028 */
    s32 wing_dir_b;                    /* 0x02C */
    f32 drop_vel_y;                    /* 0x030 */
    f32 drop_pos[3];                   /* 0x034 */
    u8 pad_40[0x1A];                   /* 0x040 */
    u8 flags;                          /* 0x05A */
    u8 pad_5B[0x11];                   /* 0x05B */
    s16 step_timer;                    /* 0x06C */
    s16 step_state;                    /* 0x06E */
    u8 pad_70[0x20];                   /* 0x070 */
    f32 velocity[4];                   /* 0x090 */
    u8 pad_A0[0x20];                   /* 0x0A0 */
    void *on_update;                   /* 0x0C0 */
    void *on_damage;                   /* 0x0C4 */
    void *on_die;                      /* 0x0C8 */
    void *on_step;                     /* 0x0CC */
    u8 pad_D0[0x10];                   /* 0x0D0 */
    void *on_free_voice;               /* 0x0E0 */
    u8 pad_E4[0x08];                   /* 0x0E4 */
    CollisionFlyerSerpentCtrl *child;  /* 0x0EC */
    u8 pad_F0[0x40];                   /* 0x0F0 */
    f32 *target_pos;                   /* 0x130 */
    u8 pad_134[0x30];                  /* 0x134 */
    void *on_sync;                     /* 0x164 */
};

void collision_flyer_chase_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor);
f32 collision_flyer_calc_lateral_dodge(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor, f32 step_scale);
void collision_winged_serpent_init(CollisionFlyerSerpentCtrl *ctrl);
void collision_winged_serpent_hover_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor);
void collision_serpent_boss_init(CollisionFlyerSerpentCtrl *ctrl);
void collision_serpent_boss_collapse_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor);
void collision_serpent_solve_neck_ik(CollisionFlyerSerpentActor *actor, f32 *target_pos);

extern u8 player_combat_flag[];
extern f32 serpent_neck_max_pitch_deg;
extern f32 serpent_neck_max_yaw_deg;
extern f32 serpent_neck_roll_scale;
extern f32 boss_death_drop_init_vel;
extern f32 boss_death_drop_vel_decay;

#endif
