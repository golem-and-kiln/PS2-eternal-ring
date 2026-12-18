/* Map zone C guardian death, animation channel, eye visibility, and beam helpers (0x00151200 - 0x0015132C, 0x00151640 - 0x0015166C, 0x001516E8 - 0x001517FC). */
#ifndef ER_MAP_MAP_W35_I_H
#define ER_MAP_MAP_W35_I_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x38]; /* 0x40 */
    u8 hidden;       /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} MapW35IBone;       /* 0xA0 */

typedef struct {
    MapW35IBone bones[32]; /* 0x000 */
} MapW35IModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x00 */
    f32 pos[4];          /* 0x90 */
    f32 rot[4];          /* 0xA0 */
    u8 pad_B0[0x30];     /* 0xB0 */
    MapW35IModel *model; /* 0xE0 */
} MapW35IActor;

typedef struct {
    MapW35IActor *actor; /* 0x000 */
    u8 pad_04[0x09];     /* 0x004 */
    s8 active_flag;      /* 0x00D */
    s8 anim_mode;        /* 0x00E */
    s8 track_target;     /* 0x00F */
    u8 pad_10[0x18];     /* 0x010 */
    s32 mode;            /* 0x028 */
    s32 mode_timer;      /* 0x02C */
    u8 pad_30[0x2A];     /* 0x030 */
    u8 state_flags;      /* 0x05A */
    u8 pad_5B[0x13];     /* 0x05B */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x20];     /* 0x070 */
    f32 vel[4];          /* 0x090 */
    u8 pad_A0[0x10];     /* 0x0A0 */
    f32 rise_accel;      /* 0x0B0 */
    u8 pad_B4[0x7C];     /* 0x0B4 */
    f32 *target_pos;     /* 0x130 */
} MapW35ICtrl;

void map_w35_i_guardian_die(MapW35ICtrl *ctrl, MapW35IActor *actor);
s32 map_w35_i_set_anim_mode(MapW35ICtrl *ctrl, s8 anim_mode, s32 blend, f32 blend_speed);
s32 map_w35_i_set_track_mode(MapW35ICtrl *ctrl, s8 track_mode);
void map_w35_i_set_eye_visible(MapW35ICtrl *ctrl, s32 visible);
s32 map_w35_i_is_eye_visible(MapW35ICtrl *ctrl);
void map_w35_i_fire_beam(MapW35ICtrl *ctrl, s32 anim_id, u16 effect_id, s32 attack_idx);

#endif
