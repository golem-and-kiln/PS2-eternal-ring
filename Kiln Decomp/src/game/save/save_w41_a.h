/* Script VM slot dispatch and variable accessors. */
#ifndef ER_SAVE_SAVE_W41_A_H
#define ER_SAVE_SAVE_W41_A_H

#include "common.h"

typedef union {
    s32 as_s32;
    u32 as_u32;
    f32 as_f32;
} SaveW41AValue;

typedef struct {
    u32 type;            /* 0x00 */
    SaveW41AValue value; /* 0x04 */
} SaveW41AValuePair;

typedef struct {
    s32 active;     /* 0x00 */
    u8 pad_04[0xA0]; /* 0x04 */
} SaveW41ACmdSlot;

typedef struct {
    s16 active;                /* 0x00 */
    u8 pad_02[2];              /* 0x02 */
    u32 *code;                 /* 0x04 */
    s32 target;                /* 0x08 */
    SaveW41ACmdSlot slots[16]; /* 0x0C */
    u8 local_vars[0x200];      /* 0xA4C */
} SaveW41AScriptVm;

typedef void (*SaveW41ASlotHandler)(SaveW41ACmdSlot *slot);

extern s8 save_vm_global_var_overflow[];
extern s8 script_vm_local_var_overflow[];
extern SaveW41ASlotHandler save_vm_slot_handlers_lo[];
extern u8 *script_var_table_ptrs[];
extern SaveW41ASlotHandler save_vm_slot_handlers_mid[];
extern SaveW41ASlotHandler save_vm_slot_handlers_hi[];
extern SaveW41AScriptVm *current_script_vm;
extern s32 script_vm_active_slot_count;
extern u8 script_vm_global_vars[];

extern s32 libdev_alloc_vm_slot(SaveW41AScriptVm *script);
extern s32 save_vm_eval_branch(SaveW41AScriptVm *script, u32 *code);
extern u32 *save_vm_eval_assign(SaveW41AScriptVm *script, u32 *code);
extern u32 *save_vm_spawn_slot_cmd(SaveW41AScriptVm *script, u32 *code);
extern u32 *save_vm_dispatch_external(u32 *code, s32 param);

s32 save_w41_a_update_slots(SaveW41AScriptVm *script);
s32 save_w41_a_step_vm(SaveW41AScriptVm *script);
void save_w41_a_read_table_var(SaveW41AValuePair *out, u32 packed, s32 offset);
void save_w41_a_read_global_var(SaveW41AValuePair *out, u32 packed, s32 offset);
void save_w41_a_read_local_var(SaveW41AValuePair *out, SaveW41AScriptVm *script, u32 packed, s32 offset);
void save_w41_a_write_table_var(SaveW41AValuePair *src, u32 packed, s32 offset);
void save_w41_a_write_global_var(SaveW41AValuePair *src, u32 packed, s32 offset);
void save_w41_a_write_cur_local_var(SaveW41AValuePair *src, u32 packed, s32 offset);
void save_w41_a_write_local_var(SaveW41AValuePair *src, SaveW41AScriptVm *script, u32 packed, s32 offset);

#endif
