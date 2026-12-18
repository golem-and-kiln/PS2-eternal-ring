#include "common.h"
#include "libdev/libdev_ops.h"

s32 craft_roll_variant(s32 mode, s32 tier) {
    u32 idx;
    s32 result;

    for (idx = 0; idx < (game_frame_counter & 0x7F); idx++) {
        rand();
    }
    result = 0;
    if (mode == 3) {
        if (tier == 0) {
            result = (rand() % 12) == 8;
        }
        if (tier == 1) {
            result = (rand() % 6) == 4;
        }
        if (tier == 2) {
            result = (rand() % 4) == 2;
        }
    }
    return result;
}

void player_add_hp(s32 amount) {
    PlayerBattleStats *stats = (PlayerBattleStats *)&game_work_state;

    stats->cur_hp += amount;
    if (stats->cur_hp > stats->max_hp) {
        stats->cur_hp = stats->max_hp;
    }
}

void player_add_mp(s32 amount) {
    PlayerBattleStats *stats = (PlayerBattleStats *)&game_work_state;

    stats->cur_mp += amount;
    if (stats->cur_mp > stats->max_mp) {
        stats->cur_mp = stats->max_mp;
    }
}
