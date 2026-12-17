/* Script variable target writers for s32 and f32 values. */
#ifndef ER_SAVE_SAVE_W32_J_H
#define ER_SAVE_SAVE_W32_J_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveW32JValue;

typedef struct {
    s32 packed; /* 0x00 */
    s32 param;  /* 0x04 */
} SaveW32JTarget;

typedef struct {
    s32 pad_00;          /* 0x00 */
    SaveW32JValue value; /* 0x04 */
} SaveW32JWriteBuf;

extern s8 save_vm_target_type_error[];
extern s8 save_vm_target_f32_type_error[];

extern void save_w41_a_write_table_var(SaveW32JWriteBuf *write_buf, s32 shift, s32 param);
extern void save_w41_a_write_global_var(SaveW32JWriteBuf *write_buf, s32 shift, s32 param);
extern void save_w41_a_write_cur_local_var(SaveW32JWriteBuf *write_buf, s32 shift, s32 param);

void save_w32_j_write_target_s32(SaveW32JTarget *target, s32 value);
void save_w32_j_write_target_f32(SaveW32JTarget *target, f32 value);

#endif
