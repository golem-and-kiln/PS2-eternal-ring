/* Collision entity behavior callbacks and animation state helpers. */
#ifndef ER_COLLISION_COLLISION_W31_F_H
#define ER_COLLISION_COLLISION_W31_F_H

#include "common.h"

typedef struct {
    u8 pad_00[0x12C]; /* 0x000 */
    f32 clip_dist;    /* 0x12C */
    u8 pad_130[0x19]; /* 0x130 */
    u8 anim_channel;  /* 0x149 */
} CollisionW31FActor;

typedef struct CollisionW31FCtrl CollisionW31FCtrl;

struct CollisionW31FCtrl {
    CollisionW31FActor *actor; /* 0x00 */
    u8 pad_04[0x09];           /* 0x04 */
    s8 sub_mode;               /* 0x0D */
    u8 pad_0E;                 /* 0x0E */
    s8 track_flag;             /* 0x0F */
    s32 state_timer;           /* 0x10 */
    u8 pad_14[0x14];           /* 0x14 */
    s32 motion_timer_a;        /* 0x28 */
    s32 motion_timer_b;        /* 0x2C */
    u8 pad_30[0x14];           /* 0x30 */
    f32 min_range;             /* 0x44 */
    f32 clip_dist;             /* 0x48 */
    f32 scaled_clip_dist;      /* 0x4C */
    u8 pad_50[0x1C];           /* 0x50 */
    s16 step_timer;            /* 0x6C */
    s16 step_state;            /* 0x6E */
    u8 pad_70[0x10];           /* 0x70 */
    f32 anchor_buf[4];         /* 0x80 */
    u8 pad_90[0x30];           /* 0x90 */
    void *on_update;           /* 0xC0 */
    void *on_hit_a;            /* 0xC4 */
    void *on_hit_b;            /* 0xC8 */
    void *on_damage;           /* 0xCC */
    void *on_default_mode;     /* 0xD0 */
    u8 pad_D4[0x0C];           /* 0xD4 */
    void *on_free_voice;       /* 0xE0 */
};

void collision_w31_f_init_parts(CollisionW31FCtrl *ctrl);
void collision_w31_f_set_track_flag(CollisionW31FCtrl *ctrl, s32 track_flag);
void collision_w31_f_set_sub_mode(CollisionW31FCtrl *ctrl, s32 sub_mode);
u8 collision_w31_f_get_anim_channel(CollisionW31FCtrl *ctrl);
s32 collision_w31_f_is_channel_anim_finished(CollisionW31FCtrl *ctrl);

void collision_w31_f_init_ctrl(CollisionW31FCtrl *ctrl);

void collision_w31_f_step_update(CollisionW31FCtrl *ctrl);
void collision_w31_f_on_hit(CollisionW31FCtrl *ctrl);
void collision_w31_f_on_damage(CollisionW31FCtrl *ctrl, CollisionW31FActor *actor);
void collision_w31_f_reset_motion_timers(CollisionW31FCtrl *ctrl);

#endif
