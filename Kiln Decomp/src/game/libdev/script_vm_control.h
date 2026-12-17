/* Script VM thread allocation, initialization, and execution pass control. */
#ifndef ER_LIBDEV_SCRIPT_VM_CONTROL_H
#define ER_LIBDEV_SCRIPT_VM_CONTROL_H

#include "common.h"

typedef struct {
    s32 active;     /* 0x00 */
    u8 pad_04[0xA0]; /* 0x04 */
} ScriptVmSlot;

typedef struct {
    u16 script_id;          /* 0x000 */
    u8 pad_02[2];           /* 0x002 */
    u32 *code;              /* 0x004 */
    s32 target;             /* 0x008 */
    ScriptVmSlot slots[16]; /* 0x00C */
    u8 local_vars[0x200];   /* 0xA4C */
} ScriptVmThread;

extern s8 script_vm_thread_overflow;
extern s8 script_vm_slot_overflow;
extern ScriptVmThread *current_script_vm;
extern s32 script_vm_active_slot_count;
extern u32 *script_vm_bytecode_base;
extern ScriptVmThread script_vm_contexts[24];

extern u32 *script_vm_skip_op(u32 *code_ptr);
extern s32 save_w41_a_step_vm(ScriptVmThread *script);
extern s32 save_w41_a_update_slots(ScriptVmThread *script);
extern s32 save_vm_dispatch_slots(ScriptVmThread *script);
extern void script_sync_var_table_ptrs(void);

void libdev_fill_words(void *dst, s32 word_count, s32 fill_value);
void libdev_init_script_vm(u32 *script_base);
s32 libdev_spawn_script_vm(s32 script_id, s32 target);
s32 libdev_alloc_vm_slot(ScriptVmThread *script);
s32 libdev_tick_script_vm_slots(void);
s32 libdev_tick_script_vm_sync(void);

#endif
