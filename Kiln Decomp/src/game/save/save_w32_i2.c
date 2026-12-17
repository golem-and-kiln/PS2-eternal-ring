/* Scripted modulo random opcode. */
#include "common.h"
#include "save/save_w32_i.h"

void save_w32_i_eval_rand_mod(SaveW32ICmd *cmd) {
    save_w32_j_write_target_s32(&cmd->slots[0].target, rand() % cmd->slots[0].value.as_s32);
    cmd->active = 0;
}
