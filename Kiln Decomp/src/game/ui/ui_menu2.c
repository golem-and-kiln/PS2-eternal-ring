/* Ring spell target flag, probe, radial offset, and sibling helpers (part 2: 0x001B8BC0 - 0x001B8F58). */
#include "common.h"
#include "ui/ui_menu.h"

f32 ui_menu_effect_sin_acos_a(f32 value) {
    f32 angle;

    if (value < -1.0f || value > 1.0f) {
        return 0.0f;
    }
    angle = acosf(value);
    return sin_cos_table[(s32)((angle * 4096.0f) / TWO_PI) & 0xFFF];
}

s32 ui_menu_effect_probe_max_a(void *probe_pos, f32 *out_max) {
    f32 pair[2];

    if (effect_w29_b_get_target_bounds(probe_pos, &pair[0], &pair[1], 0.06f) != 0) {
        return -1;
    }
    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];
    return 0;
}

s32 ui_menu_effect_check_target_flag40(UiMenuSpell *spell) {
    UiMenuTargetSlot *target;

    target = spell->target;
    if (target == NULL) {
        return 1;
    }
    if (target->actor->info->flags.bits & 0x40) {
        return 1;
    }
    return 0;
}

f32 ui_menu_effect_sin_acos_b(f32 value) {
    f32 angle;

    if (value < -1.0f || value > 1.0f) {
        return 0.0f;
    }
    angle = acosf(value);
    return sin_cos_table[(s32)((angle * 4096.0f) / TWO_PI) & 0xFFF];
}

s32 ui_menu_effect_probe_max_b(void *probe_pos, f32 *out_max) {
    f32 pair[2];

    if (effect_w29_b_get_target_bounds(probe_pos, &pair[0], &pair[1], 0.06f) != 0) {
        return -1;
    }
    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];
    return 0;
}

s32 ui_menu_effect_check_target_flag20(UiMenuSpell *spell) {
    UiMenuTargetSlot *target;

    target = spell->target;
    if (target == NULL) {
        return 1;
    }
    if (target->actor->info->flags.bits & 0x20) {
        return 1;
    }
    return 0;
}

void ui_menu_effect_calc_radial_offset(s32 slot_index, s32 step, f32 *out_vec) {
    s32 row;
    s32 col;
    f32 pitch_step;
    f32 yaw_step;
    f32 radius;
    s32 pitch_idx;
    s32 yaw_idx;

    row = slot_index / 4;
    col = slot_index % 4;
    pitch_step = ((((f32)row * HALF_PI) + (-0.7853982f)) * 4096.0f) / TWO_PI;
    yaw_step = ((((f32)col * HALF_PI) + (-2.3561945f)) * 4096.0f) / TWO_PI;
    radius = -((f32)step * 0.2f * (f32)(step + 1) * 0.5f);
    pitch_idx = (s32)pitch_step & 0xFFF;
    yaw_idx = (s32)yaw_step & 0xFFF;
    out_vec[0] = radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    out_vec[1] = radius * sin_cos_table[pitch_idx];
    out_vec[2] = radius * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
}

s32 ui_menu_effect_probe_bounds(void *probe_pos, UiMenuProbeBounds *bounds) {
    if (effect_w29_b_get_target_bounds(probe_pos, &bounds->min_height, &bounds->probe_y, 0.04f) == 0) {
        bounds->out_height = bounds->min_height;
        return 0;
    }
    return -1;
}

s32 ui_menu_effect_has_active_sibling(UiMenuSpell *spell) {
    UiMenuTargetSlot *target;
    UiMenuSpell *entry;
    s32 i;

    target = spell->target;
    entry = menu_spell_slots;
    for (i = 0; i < 0x200; i++, entry++) {
        if (entry->active != 0 && spell != entry && entry->kind_id == spell->kind_id &&
            entry->target == target && entry->effect.stage >= 2) {
            return 1;
        }
    }
    return 0;
}
