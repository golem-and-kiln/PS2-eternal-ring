/* Entity target angle easing, debug parameter tuners, slot SFX playback, and bone aiming. */
#include "common.h"
#include "entity/entity_tuner_sfx_aim.h"

/*
 * Check once per frame whether Select toggled this tuner, and report if it is active.
 */
static s32 entity_tuner_begin_frame(u32 *last_frame, s32 *active) {
    if (*last_frame == game_frame_counter) {
        return 0;
    }
    *last_frame = game_frame_counter;
    if ((pad_buttons_held.raw & (u32)pad_buttons_pressed) & PAD_SELECT) {
        *active = (*active == 0);
    }
    return *active != 0;
}

void entity_ease_angles_toward_target(f32 *angles, f32 rate) {
    f32 target_angles[4];
    s32 i;

    entity_get_target_vec(target_angles);
    for (i = 0; i < 3; i++) {
        entity_act_h_ease_angle_toward(&angles[i], target_angles[i], rate);
    }
}

void entity_debug_tune_s16(EntityTunerS16Field *entries, s32 count, void *unused, s32 wrap) {
    EntityTunerS16Field *entry;
    s32 i;

    (void)unused;
    if (entity_tuner_begin_frame(&entity_tuner_s16_frame, &entity_tuner_s16_active) == 0) {
        return;
    }
    while (debug_adjust_s32((u16)(pad_debug_buttons_pressed & pad_debug_buttons_held),
                            PAD_DOWN, PAD_UP, &entity_tuner_s16_index, 1, 0, count - 1, 1) != 0 &&
           entries[entity_tuner_s16_index].target == NULL) {
    }
    entry = &entries[entity_tuner_s16_index];
    entity_w46_h_step_s16_range((u16)pad_debug_buttons_held, PAD_RIGHT, PAD_LEFT,
                                entry->target, entry->step, entry->min_val, entry->max_val, wrap);
    for (i = 0; i < count; i++) {
    }
}

void entity_debug_tune_s32(EntityTunerS32Field *entries, s32 count, void *unused, s32 wrap) {
    EntityTunerS32Field *entry;
    s32 i;

    (void)unused;
    if (entity_tuner_begin_frame(&entity_tuner_s32_frame, &entity_tuner_s32_active) == 0) {
        return;
    }
    while (debug_adjust_s32((u16)(pad_debug_buttons_pressed & pad_debug_buttons_held),
                            PAD_DOWN, PAD_UP, &entity_tuner_s32_index, 1, 0, count - 1, 1) != 0 &&
           entries[entity_tuner_s32_index].target == NULL) {
    }
    entry = &entries[entity_tuner_s32_index];
    debug_adjust_s32((u16)pad_debug_buttons_held, PAD_RIGHT, PAD_LEFT,
                     entry->target, entry->step, entry->min_val, entry->max_val, wrap);
    for (i = 0; i < count; i++) {
    }
}

void entity_debug_tune_f32(TunerF32Field *entries, s32 count, void *unused, s32 wrap) {
    TunerF32Field *entry;
    s32 i;

    (void)unused;
    if (entity_tuner_begin_frame(&entity_tuner_f32_frame, &entity_tuner_f32_active) == 0) {
        return;
    }
    while (debug_adjust_s32((u16)(pad_debug_buttons_pressed & pad_debug_buttons_held),
                            PAD_DOWN, PAD_UP, &entity_tuner_f32_index, 1, 0, count - 1, 1) != 0 &&
           entries[entity_tuner_f32_index].target == NULL) {
    }
    entry = &entries[entity_tuner_f32_index];
    debug_adjust_f32((u16)pad_debug_buttons_held, PAD_RIGHT, PAD_LEFT,
                     entry->target, wrap, entry->step, entry->min_val, entry->max_val);
    for (i = 0; i < count; i++) {
    }
}

s32 entity_play_sfx_channel_default(EntitySlot *slot, s32 channel) {
    return entity_play_sfx_channel(slot, channel, 2500.0f);
}

s32 entity_play_sfx_channel(EntitySlot *slot, s32 channel, f32 volume) {
    EntityActor *actor = slot->actor;

    return sound_ops_a_play_se_3d(actor->data->sfx_ids[channel + 0x10],
                                  (slot->sfx_params[channel][1] << 16) | slot->sfx_params[channel][0],
                                  actor->position, volume);
}

s32 entity_try_apply_in_bone_state_range(EntityW30ECtrl *ctrl, s32 tag_kind, s32 min_state, s32 max_state) {
    if (entity_w30_e_has_bone_state_in_range(ctrl->actor, (u32)tag_kind, min_state, max_state) == 0) {
        return 0;
    }
    if (core_check_actor_bone_group_player_hit((EntitySlot *)ctrl, tag_kind) == 0) {
        return 0;
    }
    entity_apply_actor_spell_damage((EntitySlot *)ctrl, tag_kind);
    return 1;
}

void entity_aim_bone_at_target_y_offset(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, EntityTurnRates *rates, f32 y_offset) {
    f32 target_pos[4];

    Vector_Copy(target_pos, actor->ctrl->target_pos);
    target_pos[1] += y_offset;
    entity_aim_bone_euler(actor, bone_idx, parent_idx, target_pos, rates);
}
