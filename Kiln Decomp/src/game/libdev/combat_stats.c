/* Actor range callback dispatch, player elemental stat sync, and spell damage calculation. */
#include "common.h"
#include "libdev/combat_stats.h"
#include <math.h>
#include <stdlib.h>

static void copy_half_element_bonuses(const u8 *table, s32 entry_id, s32 entry_offset, s16 *out_bonuses) {
    const s16 *src_values;
    s32 i;

    for (i = 6; i >= 0; i--) {
        out_bonuses[i] = 0;
    }
    src_values = (const s16 *)(table + (entry_id << 8) + entry_offset);
    for (i = 0; i < 7; i++) {
        out_bonuses[i] = src_values[i] / 2;
    }
}

static s32 get_time_of_day_boost_element(void) {
    u8 hour = game_clock_hour;

    if (hour >= 2 && hour <= 5) {
        return 3;
    }
    if (hour >= 6 && hour <= 9) {
        return 2;
    }
    if (hour >= 10 && hour <= 13) {
        return 4;
    }
    if (hour >= 14 && hour <= 17) {
        return 0;
    }
    if (hour >= 18 && hour <= 21) {
        return 1;
    }
    return 5;
}

static void build_time_adjusted_elements(s32 boosted_elem, s32 *out_atk_elems, s32 *out_def_elems) {
    const s16 *atk_src = spell_damage_attacker_buf.resist_table;
    const s16 *def_src = spell_damage_defender_buf.resist_table;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 elem_dist = boosted_elem - i;
        s32 atk_elem = atk_src[i];
        s32 def_elem = def_src[i];

        if (elem_dist < 0) {
            elem_dist = -elem_dist;
        }
        if (i == boosted_elem) {
            atk_elem = (atk_elem * 106) / 100;
            def_elem = (def_elem * 106) / 100;
        }
        if (elem_dist == 3) {
            atk_elem = (atk_elem * 97) / 100;
            def_elem = (def_elem * 97) / 100;
        }
        out_atk_elems[i] = atk_elem;
        out_def_elems[i] = def_elem;
    }
}

static s32 compute_weighted_element_power(s16 power, s32 elem) {
    s32 is_negative = 0;
    s32 scale = 0x1000;
    s32 abs_power = power;
    s32 prod;
    s32 weighted;

    if (abs_power == 0) {
        return 0;
    }
    if (abs_power < 0) {
        is_negative = 1;
        abs_power = -abs_power;
    }
    if (elem >= 0) {
        prod = elem * 0x1000;
    } else {
        scale = elem * 8 + 0x1000;
        prod = (-elem) * scale;
    }
    weighted = abs_power * (((prod * 9) / 500) + scale);
    if (is_negative != 0) {
        weighted = (-weighted) / 4;
    }
    return weighted;
}

static s32 compute_resist_fourth_root(s32 elem, s32 shift) {
    s32 is_negative = 0;
    s32 abs_elem = elem;
    f32 elem_fixed;
    s32 scaled;

    if (abs_elem < 0) {
        is_negative = 1;
        abs_elem = -abs_elem;
    }
    elem_fixed = (f32)(abs_elem << 12);
    scaled = (s32)sqrtf(elem_fixed * sqrtf(elem_fixed)) << shift;
    return (is_negative != 0) ? -scaled : scaled;
}

static s32 sum_elemental_damage(const s32 *atk_scaled, const s32 *def_scaled) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < 7; i++) {
        s32 atk_term = atk_scaled[i];
        s32 diff = (atk_term - def_scaled[i]) / 2;

        if (diff > 0 && atk_term != 0) {
            total += diff;
        }
    }
    return total;
}

void libdev_update_all_actor_ranges(void) {
    CombatActorSlot *slot = active_actor_slots;
    u16 remaining = stage_control->active_slots;

    while (remaining != 0) {
        if (actor_update_range_flag(slot) == 0) {
            if (slot->on_in_range != NULL) {
                slot->on_in_range(slot);
            }
        } else {
            if (slot->on_out_of_range != NULL) {
                slot->on_out_of_range(slot);
            }
        }
        remaining -= 1;
        slot += 1;
    }
}

void libdev_init_player_stats(void) {
    s32 i;

    game_work_state.level = 1;
    game_work_state.next_exp = level_exp_thresholds[0];
    game_work_state.max_hp = 0x40;
    game_work_state.stat_rank_a = 0x1B;
    game_work_state.stat_rank_b = 0x20;
    game_work_state.brightness_level = 8;
    game_work_state.sound_mode = 1;
    game_work_state.exp = 0;
    game_work_state.cur_hp = 0x40;
    game_work_state.cur_mp = 0;
    game_work_state.max_mp = 0;
    game_work_state.stat_rank_c = 0;
    game_work_state.camera_invert_flag = 0;
    game_work_state.rumble_enabled = 1;
    game_work_state.pressure_mode = 0;
    game_work_state.auto_target_mode = 0;
    for (i = 15; i >= 0; i--) {
        game_work_state.extra_elem_data[i] = 0;
    }
    for (i = 6; i >= 0; i--) {
        game_work_state.base_elem_levels[i] = 0;
    }
    libdev_recalc_player_elem_stats();
    item_act_h_reset_font_state();
}

void libdev_recalc_player_elem_stats(void) {
    s16 bonuses[7];
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        game_work_state.total_elem_levels[i] = game_work_state.base_elem_levels[i];
    }
    for (i = 0; i < 10; i++) {
        u8 spell_id = equipped_spell_slots[i];

        if (spell_id != 0) {
            libdev_get_spell_elem_bonuses(spell_id, bonuses);
            for (j = 0; j < 7; j++) {
                game_work_state.total_elem_levels[j] += bonuses[j];
            }
        }
    }
    if (player_render_work.equipped_ring_id == 0) {
        return;
    }
    libdev_get_ring_elem_bonuses(player_render_work.equipped_ring_id, bonuses);
    for (j = 0; j < 7; j++) {
        game_work_state.total_elem_levels[j] += bonuses[j];
    }
    for (i = 0; i < 8; i++) {
        game_work_state.synced_elem_levels[i] = game_work_state.total_elem_levels[i];
    }
    for (i = 0; i < 0x80; i++) {
        if (ring_owned_counts[i] != 0) {
            ring_owned_bitmask[i >> 5] |= 1U << (i & 31);
        }
    }
}

void libdev_get_spell_elem_bonuses(s32 spell_id, s16 *out_bonuses) {
    copy_half_element_bonuses(spell_entry_table, spell_id, 0x10, out_bonuses);
}

void libdev_get_ring_elem_bonuses(s32 ring_id, s16 *out_bonuses) {
    copy_half_element_bonuses(ring_info_table, ring_id, 0x0C, out_bonuses);
}

void libdev_calc_actor_spell_damage(void) {
    s32 atk_scaled[8];
    s32 def_scaled[8];
    s32 atk_elems[8];
    s32 def_elems[8];
    s32 boosted_elem;
    s32 total_dmg;
    s32 i;
    CombatSpellPowerData *power_data;
    s16 *status_timers;

    craft_clear_preview();
    boosted_elem = get_time_of_day_boost_element();
    build_time_adjusted_elements(boosted_elem, atk_elems, def_elems);

    power_data = spell_damage_attacker_buf.power_data;
    for (i = 0; i < 8; i++) {
        atk_scaled[i] = compute_weighted_element_power(power_data->elem_power[i], atk_elems[i]);
    }
    for (i = 0; i < 8; i++) {
        def_scaled[i] = compute_resist_fourth_root(def_elems[i], 3);
    }

    total_dmg = sum_elemental_damage(atk_scaled, def_scaled) / 0x1000;
    craft_preview_result.damage = (s16)((total_dmg >= 0) ? total_dmg : 0);

    status_timers = spell_damage_defender_buf.status_timers;
    if (status_timers[7] == 0) {
        for (i = 0; i < 8; i++) {
            s16 chance;

            if (((spell_damage_defender_buf.status_immunity_mask >> i) & 1) != 0) {
                continue;
            }
            chance = spell_damage_attacker_buf.power_data->status_effects[i].chance;
            if (chance != 0 && (rand() % 256) < chance) {
                craft_preview_result.event_flags |= (u16)(1U << i);
                spell_damage_defender_buf.status_timers[i] =
                    (s16)spell_damage_attacker_buf.power_data->status_effects[i].duration;
            }
        }
    }
}

void libdev_calc_player_spell_damage(void) {
    s32 atk_scaled[8];
    s32 def_scaled[8];
    s32 atk_elems[8];
    s32 def_elems[8];
    s32 boosted_elem;
    s32 total_dmg;
    s32 i;
    CombatSpellPowerData *power_data;

    craft_clear_preview();
    if (player_render_work.aura_timer_a > 0) {
        return;
    }

    boosted_elem = get_time_of_day_boost_element();
    build_time_adjusted_elements(boosted_elem, atk_elems, def_elems);

    power_data = spell_damage_attacker_buf.power_data;
    for (i = 0; i < 8; i++) {
        if (player_magic_barrier_timers[0] > 0 && i == 6) {
            atk_scaled[i] = 0;
        } else {
            atk_scaled[i] = compute_weighted_element_power(power_data->elem_power[i], atk_elems[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        def_scaled[i] = compute_resist_fourth_root(def_elems[i], 4);
    }

    total_dmg = sum_elemental_damage(atk_scaled, def_scaled) / 0x1000;
    craft_preview_result.damage = (s16)((total_dmg > 0) ? total_dmg : 1);

    if (player_render_work.aura_timer_c > 0 || player_render_work.aura_timer_a > 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        s16 chance = spell_damage_attacker_buf.power_data->status_effects[i].chance;

        if (chance != 0 && (rand() % 256) < chance) {
            craft_preview_result.event_flags |= (u16)(1U << i);
            spell_damage_defender_buf.status_timers[i] =
                (s16)spell_damage_attacker_buf.power_data->status_effects[i].duration;
            player_apply_status_ailment(i);
        }
    }
}

s32 libdev_calc_base_element_damage(const s16 *defender_elems, const s16 *attacker_powers) {
    s32 atk_scaled[8];
    s32 total = 0;
    s32 total_dmg;
    s32 i;

    craft_clear_preview();
    for (i = 0; i < 8; i++) {
        atk_scaled[i] = compute_weighted_element_power(attacker_powers[i], defender_elems[i]);
    }
    for (i = 0; i < 7; i++) {
        s32 atk_term = atk_scaled[i];
        s32 half_term = atk_term / 2;

        if (half_term > 0 && atk_term != 0) {
            total += half_term;
        }
    }
    total_dmg = total / 0x1000;
    return (total_dmg >= 0) ? total_dmg : 0;
}
