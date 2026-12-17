/* Script VM variable read and write accessors. */
#include "common.h"
#include "save/save_w41_a.h"

void save_w41_a_read_table_var(SaveW41AValuePair *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = script_var_table_ptrs[packed & 0xFF] + offset;

    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_read_global_var(SaveW41AValuePair *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script_vm_global_vars[offset];

    if (offset >= 0x3FD) {
        save_vm_global_var_overflow[0] = 1;
    }
    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_read_local_var(SaveW41AValuePair *out, SaveW41AScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        script_vm_local_var_overflow[0] = 1;
    }
    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_write_table_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = script_var_table_ptrs[packed & 0xFF] + offset;

    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_global_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script_vm_global_vars[offset];

    if (offset >= 0x3FD) {
        save_vm_global_var_overflow[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_cur_local_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u8 *addr = &current_script_vm->local_vars[offset];
    u32 type = (packed >> 8) & 0xFFFF;

    if (offset >= 0x1FD) {
        script_vm_local_var_overflow[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_local_var(SaveW41AValuePair *src, SaveW41AScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        script_vm_local_var_overflow[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}
