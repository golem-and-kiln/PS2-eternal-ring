/* Scripted projection matrix FOV scale setter. */
#ifndef ER_SAVE_SAVE_W45_F_H
#define ER_SAVE_SAVE_W45_F_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveW45FSlotValue;

typedef struct {
    SaveW45FSlotValue value; /* 0x00 */
    s32 target;              /* 0x04 */
} SaveW45FCmdSlot;

typedef struct {
    s32 active;                /* 0x00 */
    s32 pad_04;                /* 0x04 */
    SaveW45FCmdSlot slots[15]; /* 0x08 */
} SaveW45FCmd;

extern f32 screen_view_matrix[];

void save_w45_f_set_fov_scale(SaveW45FCmd *cmd);

#endif
