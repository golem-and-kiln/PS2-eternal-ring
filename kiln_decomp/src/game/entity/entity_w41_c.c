/* Player HP, MP, and elemental level recovery helpers (0x0012B020 - 0x0012B0D0). */
#include "common.h"
#include "entity/entity_w41_c.h"

void entity_w41_c_add_hp(s32 amount) {
    game_work_state.cur_hp += amount;
    if (game_work_state.cur_hp > game_work_state.max_hp) {
        game_work_state.cur_hp = game_work_state.max_hp;
    }
}

void entity_w41_c_add_mp(s32 amount) {
    game_work_state.cur_mp += amount;
    if (game_work_state.cur_mp > game_work_state.max_mp) {
        game_work_state.cur_mp = game_work_state.max_mp;
    }
}

void entity_w41_c_add_element_exp(s32 elem_idx, s32 amount) {
    game_work_state.elem_levels[elem_idx] += amount;
    if (game_work_state.elem_levels[elem_idx] >= 0x100) {
        game_work_state.elem_levels[elem_idx] = 0xFF;
    }
    libdev_recalc_player_elem_stats(&game_work_state.elem_levels[elem_idx]);
}
