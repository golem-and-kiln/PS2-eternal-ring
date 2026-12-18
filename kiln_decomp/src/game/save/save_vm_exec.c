/* Script VM slot dispatch, condition/expression evaluation, and part/fade opcodes. */
#include "common.h"
#include "save/save_vm_exec.h"

s32 save_vm_dispatch_slots(SaveVmThreadCtx *script) {
    SaveVmCmdSlot *slot = script->slots;
    s32 active_count = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        s32 opcode = slot->active;
        if (opcode != 0) {
            if ((opcode & 0x8000) == 0) {
                if (opcode >= 0xC8) {
                    save_vm_slot_handlers_hi[opcode - 0xC8](slot);
                } else if (opcode >= 0x64) {
                    save_vm_slot_handlers_mid[opcode - 0x64](slot);
                } else {
                    save_vm_slot_handlers_lo[opcode](slot);
                }
            }
            active_count += 1;
        }
        slot += 1;
    }
    return active_count;
}

s32 save_vm_eval_branch(SaveVmThreadCtx *script, u32 *code) {
    s32 cond_results[32];
    SaveVmExprPair lhs;
    SaveVmExprPair rhs;
    u32 header = code[0];
    s32 logic_op = (s32)(header & 0xFF);
    s32 cond_count = (s32)((header >> 8) & 0xFF);
    s32 branch_offset = (s32)code[1];
    s32 combined = 0;
    s32 i;

    code += 2;
    cond_results[0] = 0;
    for (i = 0; i < cond_count; i++) {
        u32 cmp_op;

        save_vm_eval_operand(script, code, &lhs);
        code += 2;
        cmp_op = *code;
        code += 1;
        save_vm_eval_operand(script, code, &rhs);
        code += 2;

        if (lhs.type == 6 || rhs.type == 6) {
            switch (cmp_op) {
                case 0:
                    cond_results[i] = (lhs.value.as_f32 == rhs.value.as_f32) ? 1 : 0;
                    break;
                case 1:
                    cond_results[i] = (lhs.value.as_f32 != rhs.value.as_f32) ? 1 : 0;
                    break;
                case 2:
                    cond_results[i] = (lhs.value.as_f32 > rhs.value.as_f32) ? 1 : 0;
                    break;
                case 3:
                    cond_results[i] = (lhs.value.as_f32 < rhs.value.as_f32) ? 1 : 0;
                    break;
                case 4:
                    cond_results[i] = (lhs.value.as_f32 >= rhs.value.as_f32) ? 1 : 0;
                    break;
                case 5:
                    cond_results[i] = (lhs.value.as_f32 <= rhs.value.as_f32) ? 1 : 0;
                    break;
                default:
                    break;
            }
        } else {
            switch (cmp_op) {
                case 0:
                    cond_results[i] = (lhs.value.as_s32 == rhs.value.as_s32) ? 1 : 0;
                    break;
                case 1:
                    cond_results[i] = (lhs.value.as_s32 != rhs.value.as_s32) ? 1 : 0;
                    break;
                case 2:
                    cond_results[i] = (lhs.value.as_s32 > rhs.value.as_s32) ? 1 : 0;
                    break;
                case 3:
                    cond_results[i] = (lhs.value.as_s32 < rhs.value.as_s32) ? 1 : 0;
                    break;
                case 4:
                    cond_results[i] = (lhs.value.as_s32 >= rhs.value.as_s32) ? 1 : 0;
                    break;
                case 5:
                    cond_results[i] = (lhs.value.as_s32 <= rhs.value.as_s32) ? 1 : 0;
                    break;
                default:
                    break;
            }
        }
    }

    if (cond_count > 0) {
        combined = cond_results[0];
        if (cond_count > 1) {
            if (logic_op == 0) {
                for (i = 1; i < cond_count; i++) {
                    combined = (combined != 0 || cond_results[i] != 0) ? 1 : 0;
                }
            } else {
                for (i = 1; i < cond_count; i++) {
                    combined = (combined != 0 && cond_results[i] != 0) ? 1 : 0;
                }
            }
        }
    }

    script->code = code;
    return (combined == 0) ? branch_offset : 0;
}

u32 *save_vm_eval_assign(SaveVmThreadCtx *script, u32 *code) {
    SaveVmExprPair dst_pair;
    SaveVmExprPair operand;
    u32 target_packed = code[1];
    s32 target_offset = (s32)code[2];
    s32 is_float;
    u32 op_code = 0xFF;
    s32 expect_op = 0;
    s32 keep_running = 1;
    s32 int_accum = 0;
    f32 float_accum = 0.0f;

    save_vm_eval_operand(script, code + 1, &dst_pair);
    code += 3;
    is_float = (dst_pair.type == 6);

    do {
        if (expect_op != 0) {
            u32 token = *code;
            u32 tag = token & 0xFF;

            if (tag == 4) {
                op_code = token >> 8;
                code += 1;
            } else if (tag == 0xFF) {
                code += 1;
                keep_running = 0;
            }
        } else {
            save_vm_eval_operand(script, code, &operand);
            code += 2;
            if (is_float) {
                switch (op_code) {
                    case 0:
                        float_accum += operand.value.as_f32;
                        break;
                    case 1:
                        float_accum -= operand.value.as_f32;
                        break;
                    case 2:
                        float_accum *= operand.value.as_f32;
                        break;
                    case 3:
                        float_accum /= operand.value.as_f32;
                        break;
                    case 0xFF:
                        float_accum = operand.value.as_f32;
                        break;
                    default:
                        break;
                }
            } else {
                switch (op_code) {
                    case 0:
                        int_accum += operand.value.as_s32;
                        break;
                    case 1:
                        int_accum -= operand.value.as_s32;
                        break;
                    case 2:
                        int_accum *= operand.value.as_s32;
                        break;
                    case 3:
                        int_accum /= operand.value.as_s32;
                        break;
                    case 4:
                        int_accum %= operand.value.as_s32;
                        break;
                    case 5:
                        int_accum <<= operand.value.as_s32;
                        break;
                    case 6:
                        int_accum >>= operand.value.as_s32;
                        break;
                    case 7:
                        int_accum &= operand.value.as_s32;
                        break;
                    case 8:
                        int_accum |= operand.value.as_s32;
                        break;
                    case 0xFF:
                        int_accum = operand.value.as_s32;
                        break;
                    default:
                        break;
                }
            }
            op_code = 0xFF;
        }
        expect_op ^= 1;
    } while (keep_running != 0);

    if (is_float) {
        dst_pair.value.as_f32 = float_accum;
    } else {
        dst_pair.value.as_s32 = int_accum;
    }

    switch (target_packed & 0xFF) {
        case 1:
            save_w41_a_write_table_var(&dst_pair, target_packed >> 8, target_offset);
            break;
        case 2:
            save_w41_a_write_local_var(&dst_pair, script, target_packed >> 8, target_offset);
            break;
        case 3:
            save_w41_a_write_global_var(&dst_pair, target_packed >> 8, target_offset);
            break;
        default:
            break;
    }
    return code;
}

void save_vm_eval_operand(SaveVmThreadCtx *script, const u32 *expr, SaveVmExprPair *out) {
    u32 packed = expr[0];
    s32 offset = (s32)expr[1];
    u32 kind = packed & 0xFF;

    switch (kind) {
        case 0:
            out->value.as_s32 = offset;
            out->type = packed >> 16;
            break;
        case 1:
            save_w41_a_read_table_var(out, packed >> 8, offset);
            break;
        case 2:
            save_w41_a_read_local_var(out, script, packed >> 8, offset);
            break;
        case 3:
            save_w41_a_read_global_var(out, packed >> 8, offset);
            break;
        case 0x11:
        case 0x12:
        case 0x13:
            out->value.as_s32 = offset;
            out->type = packed;
            break;
        default:
            save_vm_operand_type_error = 1;
            break;
    }
}

u32 *save_vm_spawn_slot_cmd(SaveVmThreadCtx *script, u32 *code) {
    u32 header = *code;
    s32 arg_count = (s32)(header & 0xFFFF);
    s32 slot_idx = libdev_alloc_vm_slot(script);
    SaveVmCmdSlot *slot = &script->slots[slot_idx];
    s32 i;

    code += 1;
    slot->active = (s32)(header >> 16);
    for (i = 0; i < arg_count; i++) {
        save_vm_eval_operand(script, code, &slot->args[i]);
        code += 2;
    }
    libdev_fill_words(&slot->step, 8, 0);
    return code;
}

u32 *save_vm_dispatch_external(u32 *code) {
    u16 count = (u16)(code[0] & 0xFFFF);
    u32 packed = code[1];
    u16 i;

    script_external_state.count = count;
    script_external_state.state = (script_external_state.state == 3) ? 3 : 1;
    script_external_state.sub_id = (u16)(packed >> 16);
    script_external_state.cmd_id = (u16)(packed & 0xFFFF);
    code += 2;
    for (i = 0; i < count; i++) {
        script_external_state.params[i] = *code;
        code += 1;
    }
    return code;
}

void save_vm_op_oscillate_part(SaveVmCmdSlot *cmd) {
    SaveVmEntityModel *entity = script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    s32 part_idx = gfx_find_anim_part_index(entity, cmd->args[2].value.as_s32);
    SaveVmEntityPart *part = &entity->parts[part_idx];
    s32 duration;
    f32 step_delta;

    part->skip_anim = 1;
    if (cmd->step == 0) {
        cmd->saved_f32 = part->rot[0];
    }
    duration = cmd->args[4].value.as_s32;
    step_delta = 2.0f * (cmd->args[3].value.as_f32 / (f32)duration);
    if (cmd->step < (duration / 2)) {
        part->rot[0] -= step_delta;
    } else {
        part->rot[0] += step_delta;
    }
    cmd->step += 1;
    if (cmd->step >= duration) {
        part->skip_anim = 0;
        part->rot[0] = cmd->saved_f32;
        cmd->active = 0;
    }
}

void save_vm_op_fade_color_out(SaveVmCmdSlot *cmd) {
    s32 duration;

    if (cmd->saved_a == 0) {
        cmd->saved_a = game_work_state.fade_color_a;
        cmd->saved_b = game_work_state.fade_color_b;
    }
    duration = cmd->args[0].value.as_s32;
    cmd->step += 1;
    game_work_state.fade_color_a = (u8)((cmd->saved_a * (duration - cmd->step)) / duration);
    game_work_state.fade_color_b = (u8)((cmd->saved_b * (duration - cmd->step)) / duration);
    if (cmd->step >= duration) {
        game_work_state.fade_color_active = 0;
        cmd->active = 0;
    }
}
