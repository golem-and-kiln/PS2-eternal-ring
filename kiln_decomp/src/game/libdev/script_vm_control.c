/* Script VM thread initialization, entry-point seeking, slot allocation, and execution passes. */
#include "common.h"
#include "libdev/script_vm_control.h"

static s32 run_script_vm_pass(s32 (*slot_pass)(ScriptVmThread *)) {
    s32 i;

    script_vm_active_slot_count = 0;
    for (i = 0; i < 24; i++) {
        ScriptVmThread *vm_thread = &script_vm_contexts[i];

        if (vm_thread->script_id == 0) {
            continue;
        }
        current_script_vm = vm_thread;
        while (slot_pass(vm_thread) == 0) {
            if (save_w41_a_step_vm(vm_thread) == 0) {
                break;
            }
        }
    }
    return script_vm_active_slot_count;
}

void libdev_fill_words(void *dst, s32 word_count, s32 fill_value) {
    s32 *cursor = dst;
    s32 remaining = word_count;

    while (remaining != 0) {
        *cursor = fill_value;
        cursor += 1;
        remaining -= 1;
    }
}

void libdev_init_script_vm(u32 *script_base) {
    s32 i;

    script_vm_bytecode_base = script_base;
    script_vm_active_slot_count = 0;
    for (i = 0; i < 24; i++) {
        ScriptVmThread *vm_thread = &script_vm_contexts[i];

        vm_thread->code = script_vm_bytecode_base;
        libdev_fill_words(vm_thread->slots, 0x29, 0);
        vm_thread->script_id = 0;
    }
    script_sync_var_table_ptrs();
}

s32 libdev_spawn_script_vm(s32 script_id, s32 target) {
    ScriptVmThread *vm_thread = NULL;
    s32 vm_index;
    u32 opcode_word;
    s32 i;

    for (vm_index = 0; vm_index < 24; vm_index++) {
        if (script_vm_contexts[vm_index].script_id == 0) {
            vm_thread = &script_vm_contexts[vm_index];
            break;
        }
    }
    if (vm_thread == NULL) {
        script_vm_thread_overflow = 1;
        return 0;
    }

    vm_thread->target = target;
    vm_thread->script_id = (u16)script_id;
    vm_thread->code = script_vm_bytecode_base;

    opcode_word = *vm_thread->code;
    while ((opcode_word >> 16) != 0x190 || (opcode_word & 0xFFFF) != (u16)script_id) {
        vm_thread->code = script_vm_skip_op(vm_thread->code);
        opcode_word = *vm_thread->code;
    }

    for (i = 0; i < 16; i++) {
        vm_thread->slots[i].active = 0;
    }
    return vm_index;
}

s32 libdev_alloc_vm_slot(ScriptVmThread *script) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (script->slots[i].active == 0) {
            return i;
        }
    }
    script_vm_slot_overflow = 1;
    return 0;
}

s32 libdev_tick_script_vm_slots(void) {
    return run_script_vm_pass(save_vm_dispatch_slots);
}

s32 libdev_tick_script_vm_sync(void) {
    return run_script_vm_pass(save_w41_a_update_slots);
}
