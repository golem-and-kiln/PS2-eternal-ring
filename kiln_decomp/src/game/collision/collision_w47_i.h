/* Boss entity initialization and part idle behavior (0x0013C510 - 0x0013C657, 0x0013D688 - 0x0013D7A3). */
#ifndef ER_COLLISION_COLLISION_W47_I_H
#define ER_COLLISION_COLLISION_W47_I_H

#include "common.h"

typedef struct {
    u8 pad_00[0x36]; /* 0x00 */
    u8 flags_36;     /* 0x36 */
} CollisionW47IModel;

typedef struct {
    u8 pad_00[0x308]; /* 0x000 */
    u8 boss_parts_active; /* 0x308 */
} CollisionW47IActorSub;

typedef struct {
    u8 pad_00[0xB0];               /* 0x00 */
    f32 scale[4];                  /* 0xB0 */
    u8 pad_C0[0x20];               /* 0xC0 */
    CollisionW47IActorSub *sub_e0; /* 0xE0 */
    u8 pad_E4[0x18];               /* 0xE4 */
    CollisionW47IModel *model;     /* 0xFC */
} CollisionW47IActor;

typedef struct CollisionW47ICtrl CollisionW47ICtrl;

struct CollisionW47ICtrl {
    CollisionW47IActor *actor; /* 0x000 */
    u8 pad_04[0x08];           /* 0x004 */
    s8 attack_active;          /* 0x00C */
    u8 pad_0D[0x03];           /* 0x00D */
    s32 state_timer;           /* 0x010 */
    u8 pad_14[0x56];           /* 0x014 */
    u16 group_flags;           /* 0x06A */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x10];           /* 0x070 */
    f32 anchor_buf[4];         /* 0x080 */
    u8 pad_90[0x30];           /* 0x090 */
    void *on_update;           /* 0x0C0 */
    void *on_hit_a;            /* 0x0C4 */
    void *on_hit_b;            /* 0x0C8 */
    void *on_die;              /* 0x0CC */
    void *on_default_mode;     /* 0x0D0 */
    void *on_check_guard;      /* 0x0D4 */
    void *on_alert;            /* 0x0D8 */
    u8 pad_DC[0x08];           /* 0x0DC */
    f32 sight_range;           /* 0x0E4 */
    CollisionW47ICtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x0C];           /* 0x0EC */
    void *on_damage;           /* 0x0F8 */
    u8 pad_FC[0x40];           /* 0x0FC */
    f32 aim_yaw_limit;         /* 0x13C */
};

void collision_w47_i_boss_init(CollisionW47ICtrl *ctrl);
void collision_w47_i_part_idle(CollisionW47ICtrl *ctrl, void *actor);

#endif
