/* Player status ailment queue, EXP/level-up progression, and ring/magic gem crafting. */
#include "common.h"
#include "libdev/player_growth_craft.h"
#include <stdlib.h>

static void accumulate_gem_weights(CraftGemSlot **gem_slots, s32 start_idx, s32 count,
                                   s32 *weights, s32 *elem_counts, s32 *group_total,
                                   u32 *total_power) {
    const CraftGemInfo *info_table = (const CraftGemInfo *)magic_info_table;
    s32 i;

    for (i = 0; i < count; i++) {
        u8 gem_id = gem_slots[start_idx + i]->gem_id;

        if (gem_id != 0) {
            const CraftGemInfo *info = &info_table[gem_id];
            s32 elem = info->element;
            s32 power = info->power;

            weights[elem] += power;
            if (elem_counts != NULL) {
                elem_counts[elem] += 1;
            }
            if (group_total != NULL) {
                *group_total += power;
            }
            *total_power += (u32)power;
        }
    }
}

static s32 pick_weighted_element(const s32 *weights, s32 total_weight) {
    s32 roll = rand() % (total_weight << 7);
    s32 low_bound = 0;
    s32 high_bound = 0;
    s32 selected = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        s32 span = weights[i] << 7;

        high_bound += span;
        if (roll >= low_bound && roll < high_bound) {
            selected = i;
            break;
        }
        low_bound += span;
    }
    return selected;
}

static s32 remap_craft_element(s32 elem) {
    if (elem == 1) {
        return 3;
    }
    if (elem == 3) {
        return 1;
    }
    return elem;
}

static s32 roll_two_band_tier(u32 total_power, u32 mid_min, s32 base_tier) {
    if (total_power < mid_min) {
        return craft_roll_variant(3, (s32)total_power - ((s32)mid_min - 3)) + base_tier;
    }
    if ((u32)(total_power - mid_min) < 6U) {
        return craft_roll_variant(3, (s32)total_power - ((s32)mid_min + 3)) + base_tier + 1;
    }
    return base_tier + 2;
}

static s32 combine_low_elements(s32 elem_a, s32 elem_b) {
    switch ((elem_a << 4) | elem_b) {
    case 0x01:
        return 0x11;
    case 0x02:
        return 0x0E;
    case 0x03:
        return 0x0F;
    case 0x10:
        return 0x25;
    case 0x12:
        return 0x22;
    case 0x13:
        return 0x23;
    case 0x20:
        return 0x36;
    case 0x21:
        return 0x37;
    case 0x23:
        return 0x39;
    case 0x30:
        return 0x4A;
    case 0x31:
        return 0x4B;
    case 0x32:
        return 0x4D;
    default:
        return 0x7F;
    }
}

void player_apply_status_ailment(s32 status_id) {
    u8 prev_queue[8];
    s32 i;
    s32 mismatch_count;
    s32 write_idx;
    s8 tagged_id;

    for (i = 0; i < 8; i++) {
        prev_queue[i] = 0;
    }
    tagged_id = (s8)(status_id + 1);
    if (game_work_state.status_queue[0] == 0) {
        game_work_state.status_queue[0] = tagged_id;
        return;
    }

    mismatch_count = 0;
    for (i = 0; i < 4; i++) {
        if (game_work_state.status_queue[i] != tagged_id) {
            mismatch_count += 1;
        }
    }
    if (mismatch_count == 4) {
        for (i = 3; i >= 1; i--) {
            game_work_state.status_queue[i] = game_work_state.status_queue[i - 1];
        }
        game_work_state.status_queue[0] = tagged_id;
        return;
    }

    for (i = 0; i < 4; i++) {
        prev_queue[i] = (u8)player_status_queue[i];
    }
    game_work_state.status_queue[0] = tagged_id;
    write_idx = 1;
    for (i = 0; i < 4; i++) {
        if ((s8)prev_queue[i] != tagged_id) {
            game_work_state.status_queue[write_idx] = (s8)prev_queue[i];
            write_idx += 1;
        }
    }
}

void libdev_add_player_exp(s32 exp_gain, s32 notify) {
    s32 remaining_exp = exp_gain;
    s32 shown_notice = 0;
    s32 i;

    if ((game_work_state.mode_flags & 0x400U) != 0U) {
        game_work_state.exp += (remaining_exp * 12) / 10;
    } else {
        game_work_state.exp += remaining_exp;
    }

    while (remaining_exp >= game_work_state.next_exp) {
        s32 cur_level = game_work_state.level;

        remaining_exp -= game_work_state.next_exp;
        game_work_state.next_exp = level_exp_thresholds[cur_level];
        if (cur_level < 99) {
            s16 new_level = (s16)(game_work_state.level + 1);

            game_work_state.level = new_level;
            if (new_level == 2) {
                game_work_state.max_hp += 4;
                game_work_state.max_mp += 0x24;
                for (i = 0; i < 7; i++) {
                    game_work_state.base_elem_levels[i] += 2;
                }
            } else if (new_level >= 91) {
                for (i = 0; i < 7; i++) {
                    game_work_state.base_elem_levels[i] += 2;
                }
                if (game_work_state.max_hp + 1 < 999) {
                    game_work_state.max_hp += 1;
                } else {
                    game_work_state.max_hp = 999;
                }
            } else {
                s32 hp_gain = (new_level % 5) + (new_level / 2);
                s32 mp_gain = (new_level % 6) + ((new_level * 2) / 3);

                if (new_level >= 41) {
                    hp_gain = (hp_gain * (99 - new_level)) / 112;
                    mp_gain = (mp_gain * (99 - new_level)) / 180;
                }
                if (game_work_state.max_hp + hp_gain < 999) {
                    game_work_state.max_hp += (s16)hp_gain;
                } else {
                    game_work_state.max_hp = 999;
                }
                if (game_work_state.max_mp + mp_gain < 999) {
                    game_work_state.max_mp += (s16)mp_gain;
                } else {
                    game_work_state.max_mp = 999;
                }
                for (i = 0; i < 7; i++) {
                    if ((game_work_state.level % 2) == (i & 1)) {
                        game_work_state.base_elem_levels[i] += 1;
                    }
                }
            }

            libdev_recalc_player_elem_stats();
            if (notify != 0 && shown_notice == 0) {
                shown_notice = 1;
                item_hud_push_banner_message("Level up!", 0x883);
            }
        }
    }

    game_work_state.next_exp -= remaining_exp;
}

s32 libdev_craft_ring(CraftGemSlot **gem_slots) {
    s32 group_a_weights[6];
    s32 group_b_weights[6];
    s32 elem_counts[6];
    s32 group_a_total = 0;
    s32 group_b_total = 0;
    u32 total_power = 0;
    s32 primary_elem;
    s32 secondary_elem;
    s32 is_odd_secondary;
    s32 ring_id = 0x7F;
    s32 i;

    for (i = 0; i < 6; i++) {
        group_a_weights[i] = 0;
        group_b_weights[i] = 0;
        elem_counts[i] = 0;
    }

    accumulate_gem_weights(gem_slots, 0, 3, group_a_weights, elem_counts, &group_a_total, &total_power);
    accumulate_gem_weights(gem_slots, 3, 3, group_b_weights, elem_counts, &group_b_total, &total_power);

    if (total_power == 24U) {
        if (elem_counts[0] == 6) {
            return 9;
        }
        if (elem_counts[1] == 6) {
            return 0x45;
        }
        if (elem_counts[2] == 6) {
            return 0x31;
        }
        if (elem_counts[3] == 6) {
            return 0x1D;
        }
    }
    if (total_power == 30U) {
        if ((u32)(group_a_weights[0] + group_b_weights[0]) == total_power) {
            return 0x0A;
        }
        if ((u32)(group_a_weights[1] + group_b_weights[1]) == total_power) {
            return 0x46;
        }
        if ((u32)(group_a_weights[2] + group_b_weights[2]) == total_power) {
            return 0x32;
        }
        if ((u32)(group_a_weights[3] + group_b_weights[3]) == total_power) {
            return 0x1E;
        }
        if ((u32)(group_a_weights[4] + group_b_weights[4]) == total_power) {
            return 0x56;
        }
        if ((u32)(group_a_weights[5] + group_b_weights[5]) == total_power) {
            return 0x60;
        }
    }

    primary_elem = remap_craft_element(pick_weighted_element(group_a_weights, group_a_total));
    secondary_elem = pick_weighted_element(group_b_weights, group_b_total);
    is_odd_secondary = (secondary_elem != 0 && secondary_elem != 2 && secondary_elem != 4);

    if (primary_elem < 4) {
        s32 tier = 0;

        if (total_power < 8U) {
            tier = craft_roll_variant(3, (s32)total_power - 5) + 1;
        } else if ((u32)(total_power - 8U) < 6U) {
            tier = craft_roll_variant(3, (s32)total_power - 11) + 2;
        } else if ((u32)(total_power - 14U) < 6U) {
            tier = craft_roll_variant(3, (s32)total_power - 17) + 3;
        } else {
            tier = 4;
        }
        if (is_odd_secondary != 0) {
            tier += 4;
        }
        ring_id = tier + primary_elem * 20;
    } else if (primary_elem < 6) {
        s32 tier;

        if (is_odd_secondary == 0) {
            tier = roll_two_band_tier(total_power, 14U, 1);
        } else if (total_power < 20U) {
            tier = craft_roll_variant(3, (s32)total_power - 17) + 4;
        } else {
            tier = 5;
        }
        ring_id = tier + 40 + primary_elem * 10;
    }

    return (ring_id < 101) ? ring_id : 0x7F;
}

s32 libdev_craft_magic(CraftGemSlot **gem_slots) {
    s32 elem_weights[6];
    u32 total_power = 0;
    s32 elem_a;
    s32 elem_b;
    s32 result_id = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        elem_weights[i] = 0;
    }

    accumulate_gem_weights(gem_slots, 0, 6, elem_weights, NULL, NULL, &total_power);

    elem_a = remap_craft_element(pick_weighted_element(elem_weights, (s32)total_power));
    elem_b = remap_craft_element(pick_weighted_element(elem_weights, (s32)total_power));

    if (elem_a == elem_b) {
        if (elem_a < 4) {
            result_id = roll_two_band_tier(total_power, 9U, 11) + elem_b * 20;
        } else {
            result_id = roll_two_band_tier(total_power, 9U, 7) + 40 + elem_b * 10;
        }
    } else if (elem_a < 4) {
        if (elem_b < 4) {
            result_id = combine_low_elements(elem_a, elem_b);
        } else {
            result_id = elem_a * 20 + 16;
        }
    } else if (elem_b < 4) {
        result_id = elem_b * 20 + 16;
    } else {
        result_id = roll_two_band_tier(total_power, 9U, 7) + 40 + elem_a * 10;
    }

    return (result_id < 101) ? result_id : 0x7F;
}
