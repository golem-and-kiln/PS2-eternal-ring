/* Scripted math, camera anchor, and clock pause opcodes. */
#ifndef ER_SAVE_SAVE_W32_I_H
#define ER_SAVE_SAVE_W32_I_H

#include "common.h"
#include <stdlib.h>

typedef union {
    s32 as_s32;
    f32 as_f32;
    u8 as_u8;
} SaveW32IValue;

typedef struct {
    SaveW32IValue value; /* 0x00 */
    s32 target;          /* 0x04 */
} SaveW32ISlot;

typedef struct {
    s32 active;            /* 0x00 */
    s32 pad_04;            /* 0x04 */
    SaveW32ISlot slots[7]; /* 0x08 */
} SaveW32ICmd;

typedef struct {
    u8 pad_00[0x21A];     /* 0x000 */
    u8 cam_anchor_flag_a; /* 0x21A */
    u8 cam_anchor_flag_b; /* 0x21B */
} SaveW32IGameWork;

typedef struct {
    f32 vec0[4];     /* 0x00 */
    f32 vec1[4];     /* 0x10 */
    s32 active_flag; /* 0x20 */
    u8 mode_flag;    /* 0x24 */
    u8 pad_25[0x1B]; /* 0x25 */
} SaveW32ICameraAnchor;

extern u32 game_clock_state[];
extern SaveW32IGameWork game_work_state;
extern u8 script_clock_pause_flag[];
extern SaveW32ICameraAnchor save_camera_anchor;

extern f32 atan2f(f32 y, f32 x);
extern void Vu0_SetModelMatrix(void *matrix, void *vec);
extern void save_w32_j_write_target_s32(s32 *target, s32 value);
extern void save_w32_j_write_target_f32(s32 *dst, f64 value);

void save_w32_i_clear_active(SaveW32ICmd *cmd);
void save_w32_i_eval_atan2(SaveW32ICmd *cmd);
void save_w32_i_project_screen(SaveW32ICmd *cmd);
void save_w32_i_set_camera_anchor(SaveW32ICmd *cmd);
void save_w32_i_eval_rand_mod(SaveW32ICmd *cmd);
void save_w32_i_set_clock_pause(SaveW32ICmd *cmd);

#endif
