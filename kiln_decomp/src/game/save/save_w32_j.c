/* Script variable target writers for s32 and f32 values. */
#include "common.h"
#include "save/save_w32_j.h"

void save_w32_j_write_target_s32(SaveW32JTarget *target, s32 value) {
    SaveW32JWriteBuf write_buf;
    s32 packed = target->packed;
    s32 param = target->param;
    s32 kind = packed & 0xFF;
    s32 shift = packed >> 8;

    write_buf.value.as_s32 = value;
    switch (kind) {
        case 17:
            save_w41_a_write_table_var(&write_buf, shift, param);
            break;
        case 18:
            save_w41_a_write_cur_local_var(&write_buf, shift, param);
            break;
        case 19:
            save_w41_a_write_global_var(&write_buf, shift, param);
            break;
        default:
            save_vm_target_type_error[0] = 1;
            break;
    }
}

void save_w32_j_write_target_f32(SaveW32JTarget *target, f32 value) {
    SaveW32JValue conv;
    SaveW32JWriteBuf write_buf;
    s32 packed;
    s32 param;
    s32 kind;
    s32 shift;

    conv.as_f32 = value;
    packed = target->packed;
    param = target->param;
    write_buf.value.as_s32 = conv.as_s32;
    kind = packed & 0xFF;
    shift = packed >> 8;
    switch (kind) {
        case 17:
            save_w41_a_write_table_var(&write_buf, shift, param);
            break;
        case 18:
            save_w41_a_write_cur_local_var(&write_buf, shift, param);
            break;
        case 19:
            save_w41_a_write_global_var(&write_buf, shift, param);
            break;
        default:
            save_vm_target_f32_type_error[0] = 1;
            break;
    }
}
