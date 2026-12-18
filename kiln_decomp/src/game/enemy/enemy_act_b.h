/* Particle and effect action callbacks (0x0015A0F8 - 0x0015AB3C). */
#ifndef ER_ENEMY_ENEMY_ACT_B_H
#define ER_ENEMY_ENEMY_ACT_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state;   /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} EnemyActBPart;     /* 0xA0 */

typedef struct {
    u8 pad_00[4];         /* 0x00 */
    u16 part_count;       /* 0x04 */
    u8 pad_06[0xDA];      /* 0x06 */
    EnemyActBPart *parts; /* 0xE0 */
} EnemyActBModel;

typedef struct {
    s16 active_id;          /* 0x00 */
    u8 sub_state;           /* 0x02 */
    u8 flags;               /* 0x03 */
    EnemyActBModel *model;  /* 0x04 */
    u8 pad_08[4];           /* 0x08 */
    u32 timer;              /* 0x0C */
    f32 pos[4];             /* 0x10 */
    f32 rot[4];             /* 0x20 */
    f32 scale[4];           /* 0x30 */
    f32 color[4];           /* 0x40 */
    s32 duration;           /* 0x50 */
    s32 hold_len;           /* 0x54 */
    s32 variant;            /* 0x58 */
    s32 fade_start;         /* 0x5C */
    s32 min_y;              /* 0x60 */
    s32 pitch_idx;          /* 0x64 */
    s32 yaw_idx;            /* 0x68 */
    union {
        u32 flags;
        struct {
            u8 pad[3];
            u8 interval;
        } bytes;
    } sub;                  /* 0x6C */
    f32 speed;              /* 0x70 */
    f32 vel[3];             /* 0x74 */
    f32 drag;               /* 0x80 */
    f32 color_step[3];      /* 0x84 */
} EnemyActBEffect;          /* 0x90 */

extern s32 item_w44_c_find_active_part(EnemyActBModel *model);
extern void item_reset_invalid_part_states(EnemyActBModel *model);

void enemy_act_b_part_track_init(EnemyActBEffect *effect);
void enemy_act_b_spin_init(EnemyActBEffect *effect);
void enemy_act_b_noop(void);
void enemy_act_b_ember_start(EnemyActBEffect *effect);

#endif
