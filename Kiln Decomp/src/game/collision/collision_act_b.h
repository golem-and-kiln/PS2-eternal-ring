/* Serpent/multi-part boss collision-action behaviors (0x0013F360 - 0x0013FCF7). */
#ifndef ER_COLLISION_COLLISION_ACT_B_H
#define ER_COLLISION_COLLISION_ACT_B_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x10]; /* 0x40 */
    f32 euler[4];   /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 visible;     /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} CollisionActBBone; /* 0xA0 */

typedef struct {
    CollisionActBBone bones[25];
} CollisionActBModel;

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_b0[0x30];           /* 0x0B0 */
    CollisionActBModel *model; /* 0x0E0 */
} CollisionActBActor;

typedef struct CollisionActBCtrl CollisionActBCtrl;

struct CollisionActBCtrl {
    CollisionActBActor *actor; /* 0x000 */
    u16 slot_type;             /* 0x004 */
    u8 pad_06;                 /* 0x006 */
    u8 parent_synced;          /* 0x007 */
    u8 pad_08[0x07];           /* 0x008 */
    s8 track_flag;             /* 0x00F */
    s32 idle_timer;            /* 0x010 */
    u8 pad_14[0x1C];           /* 0x014 */
    f32 aim_pos[3];            /* 0x030 */
    f32 aim_z_offset;          /* 0x03C */
    f32 aim_y_offset;          /* 0x040 */
    u8 pad_44[0x16];           /* 0x044 */
    u8 flags_5a;               /* 0x05A */
    u8 pad_5b[0x11];           /* 0x05B */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x20];           /* 0x070 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_a0[0x10];           /* 0x0A0 */
    f32 fall_accel;            /* 0x0B0 */
    u8 pad_b4[0x0C];           /* 0x0B4 */
    void *on_spawn;            /* 0x0C0 */
    void *on_damage;           /* 0x0C4 */
    void *on_die;              /* 0x0C8 */
    void *on_step;             /* 0x0CC */
    u8 pad_d0[0x18];           /* 0x0D0 */
    CollisionActBCtrl *parent; /* 0x0E8 */
    CollisionActBCtrl *child;  /* 0x0EC */
    u8 pad_f0[0x08];           /* 0x0F0 */
    void *on_hit;              /* 0x0F8 */
    u8 pad_fc[0x04];           /* 0x0FC */
    s16 part_vals[16];         /* 0x100 */
    u8 pad_120[0x10];          /* 0x120 */
    f32 *target_pos;           /* 0x130 */
    u8 pad_134[0x30];          /* 0x134 */
    void *on_sync;             /* 0x164 */
};

void collision_act_b_idle_nop(CollisionActBCtrl *ctrl);
void collision_act_b_on_die(CollisionActBCtrl *ctrl);
void collision_act_b_on_hit(CollisionActBCtrl *ctrl);
void collision_act_b_sync_parent_flag(CollisionActBCtrl *ctrl);
void collision_act_b_boss_idle(CollisionActBCtrl *ctrl, CollisionActBActor *actor);
void collision_act_b_boss_attack(CollisionActBCtrl *ctrl, CollisionActBActor *actor);
void collision_act_b_boss_release(CollisionActBCtrl *ctrl);
void collision_act_b_boss_sync_parts(CollisionActBCtrl *ctrl, u16 flags);
void collision_act_b_sync_part_hp(CollisionActBCtrl *dst, CollisionActBCtrl *src, s32 idx);
void collision_act_b_boss_on_die(CollisionActBCtrl *ctrl, CollisionActBActor *actor);

extern f32 serpent_neck_upper_aim_limits[];
extern f32 serpent_boss_head_aim_limits_b[];
extern f32 serpent_head_close_y_offset;
extern f32 serpent_boss_close_range;
extern f32 boss_die_init_vel_y;
extern f32 boss_death_head_vel_decay;
extern f32 serpent_attack_init_aim_offset;
extern f32 serpent_boss_aim_z_decay;
extern f32 serpent_boss_attack_aim_y_offset;
extern f32 boss_attack_aim_y_decay;
extern f32 boss_idle_attack_range;

#endif
