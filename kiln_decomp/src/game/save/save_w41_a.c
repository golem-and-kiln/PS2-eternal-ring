/* Script VM slot dispatch and bytecode step loop. */
#include "common.h"
#include "save/save_w41_a.h"

s32 save_w41_a_update_slots(SaveW41AScriptVm *script) {
    SaveW41ACmdSlot *slot;
    s32 *active_ptr;
    s32 i;
    s32 mask;

    slot = script->slots;
    mask = 0x7FFFF;
    script_vm_active_slot_count = 0;
    active_ptr = &slot->active;
    i = 15;
    do {
        s32 opcode = *active_ptr;
        if (opcode != 0) {
            if (opcode & 0x8000) {
                s32 idx = opcode & mask;
                if (idx >= 0xC8) {
                    save_vm_slot_handlers_hi[opcode - 0xC8](slot);
                } else if (idx >= 0x64) {
                    save_vm_slot_handlers_mid[opcode - 0x64](slot);
                } else {
                    save_vm_slot_handlers_lo[opcode](slot);
                }
            }
            script_vm_active_slot_count += 1;
        }
        slot++;
        i--;
        active_ptr += sizeof(SaveW41ACmdSlot) / sizeof(s32);
    } while (i >= 0);
    return script_vm_active_slot_count;
}

s32 save_w41_a_step_vm(SaveW41AScriptVm *script) {
    s32 result = 0;
    s32 cont = 0;
    s32 running = 1;
    u32 *code = script->code;
    u32 word;
    s32 arg;
    s32 offset;

    do {
        word = *code;
        arg = word & 0xFFFF;
        switch (word >> 16) {
            case 0x191:
                running = 0;
                script->active = 0;
                break;
            case 0x194:
                cont = 1;
                code += 1;
                break;
            case 0x190:
                code += 1;
                break;
            case 0x195:
                running = 0;
                cont = 0;
                code += 1;
                break;
            case 0x192:
                offset = save_vm_eval_branch(script, code);
                code = script->code;
                if (offset != 0) {
                    code += offset;
                }
                break;
            case 0x197:
                code += 1;
                code += (s16)arg;
                break;
            case 0x196:
                code = save_vm_eval_assign(script, code);
                break;
            case 0x19D:
                running = cont;
                result = 1;
                code = save_vm_dispatch_external(code, arg);
                script->slots[libdev_alloc_vm_slot(script)].active = 4;
                break;
            default:
                running = cont;
                code = save_vm_spawn_slot_cmd(script, code);
                result = 1;
                break;
        }
    } while (running);
    script->code = code;
    return result;
}
