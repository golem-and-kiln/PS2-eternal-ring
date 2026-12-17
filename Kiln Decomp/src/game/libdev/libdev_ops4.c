#include "common.h"
#include "libdev/libdev_ops.h"

void player_award_enemy_exp(FieldActorRecord *actor) {
    PlayerBattleStats *stats;
    s32 reward;
    s32 diff_bonus;
    s32 gained_exp;

    player_add_mp(actor->hit_points);
    stats = (PlayerBattleStats *)&game_work_state;
    reward = actor->exp_reward;
    diff_bonus = (reward - stats->level) * 4;
    if (diff_bonus < 0) {
        diff_bonus = 0;
    }
    gained_exp = (reward * 4 + diff_bonus) * (stats->level + 1) / stats->level;
    if (reward == 10000 && stats->level != 99) {
        gained_exp = stats->next_exp;
    }
    libdev_add_player_exp(gained_exp, 1);
}
