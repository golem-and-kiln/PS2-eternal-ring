/* Area banner queue, scripted dialog box state machine, and spell targeting/hit dispatch. */
#include "common.h"
#include "eeregs.h"
#include "item/item_dialog_banner_and_spell_hit.h"
#include <math.h>
#include <stdint.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#include <string.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

#define ITEM_BANNER_SLOT_COUNT      0x20
#define ITEM_BANNER_DEFAULT_TIMER   0x80
#define ITEM_BANNER_FADE_IN_STEPS   0x10
#define ITEM_BANNER_FADE_OUT_TIMER  0x33
#define ITEM_DIALOG_PANEL_X         0x48
#define ITEM_DIALOG_PANEL_Y         0x98
#define ITEM_DIALOG_PANEL_MAX_H     0x40
#define ITEM_DIALOG_PANEL_STEP      8
#define ITEM_DIALOG_ALPHA_MAX       0x80
#define ITEM_DIALOG_ALPHA_STEP      8
#define ITEM_PAD_CONFIRM_MASK       0x4000U
#define ITEM_TARGET_YAW_FOV         0.3926991f
#define ITEM_TARGET_PITCH_FOV       0.7853982f
#define ITEM_TARGET_MAX_DIST        1e+09f
#define ITEM_PI_LIT                 3.1415927410125732f
#define ITEM_TWO_PI_LIT             6.2831854820251465f

static void item_clear_overlay_queues(void) {
    s32 i;

    script_external_state.state = 0;
    item_quick_bar_state.timer = 0;
    item_quick_bar_state.slot = 0;
    script_external_state.fade_dir = 0;
    script_external_state.count = 0;
    script_external_state.reveal_delay = 0;
    script_external_state.pause_timer = 0;
    script_external_state.box_height = 0;
    script_external_state.alpha = 0;
    item_act_f_close_quick_item_bar();

    for (i = ITEM_BANNER_SLOT_COUNT - 1; i >= 0; i--) {
        item_banner_slots[i].active = 0;
    }
}

void item_hud_push_area_banner(const char *text, s32 color_id) {
    s32 i;

    for (i = 0; i < ITEM_BANNER_SLOT_COUNT; i++) {
        if (item_banner_slots[i].active == 0) {
            break;
        }
    }

    if (i != ITEM_BANNER_SLOT_COUNT) {
        ItemDialogBannerSlot *slot = &item_banner_slots[i];

        slot->active = 1;
        slot->timer = ITEM_BANNER_DEFAULT_TIMER;
        slot->color_id = color_id;
        slot->fade_step = 0;
        slot->fade_state = 0;
        sprintf(slot->text, item_banner_prefix_fmt, text);
    }
}

void item_hud_draw_area_banner(void) {
    char draw_buf[0x100];
    s32 needs_compact = 0;
    s32 i;
    s32 j;

    for (i = 0; i < ITEM_BANNER_SLOT_COUNT; i++) {
        ItemDialogBannerSlot *slot = &item_banner_slots[i];

        if (slot->active != 0) {
            s32 next_timer;

            sprintf(draw_buf, "@%1d_%03x%s", slot->fade_step / 2, slot->color_id, slot->text);
            item_draw_font_text_add((s32)((0x280U - (u32)(strlen(slot->text) * 0xCU)) >> 1), 0xC0, draw_buf);

            if (slot->fade_step < ITEM_BANNER_FADE_IN_STEPS && slot->fade_state == 0) {
                slot->fade_step += 1;
                if (slot->fade_step == ITEM_BANNER_FADE_IN_STEPS) {
                    slot->fade_state = 1;
                }
            }

            if (slot->fade_state == 1 && slot->timer < ITEM_BANNER_FADE_OUT_TIMER) {
                slot->fade_step -= 1;
                if (slot->fade_step <= 0) {
                    slot->fade_step = 0;
                }
            }

            next_timer = slot->timer - 1;
            if (next_timer > 0) {
                slot->timer = next_timer;
            } else {
                slot->active = 0;
                slot->timer = 0;
                needs_compact = 1;
            }
            break;
        }
    }

    if (needs_compact != 0) {
        for (i = 0; i < ITEM_BANNER_SLOT_COUNT - 1; i++) {
            for (j = i + 1; j < ITEM_BANNER_SLOT_COUNT; j++) {
                if (item_banner_slots[i].active == 0 && item_banner_slots[j].active == 1) {
                    ItemDialogBannerSlot swap_slot = item_banner_slots[i];

                    item_banner_slots[i] = item_banner_slots[j];
                    item_banner_slots[j] = swap_slot;
                }
            }
        }
    }
}

void item_hud_reset_overlays_and_charge(void) {
    item_clear_overlay_queues();
    game_work_state.hud_frame_ticks = 0;
    game_work_state.spell_charge_gauge = 0;
}

void item_hud_reset_overlays(void) {
    item_clear_overlay_queues();
}

s32 item_update_dialog_script(void) {
    s32 skip_panel_draw = 0;
    s32 state = script_external_state.state;
    u8 mode_byte;
    u32 token;
    u16 token_lo;
    u32 token_op;

    if (state == 0) {
        return 0;
    }

    if (script_external_state.revealed_chars == 0 && state == 1) {
        if (script_external_state.box_height == 0) {
            script_external_state.fade_dir = 1;
            script_external_state.alpha = 0;
        }

        script_external_state.box_height += ITEM_DIALOG_PANEL_STEP;
        item_hud_draw_bar_panel(ITEM_DIALOG_PANEL_X, ITEM_DIALOG_PANEL_Y,
                                (script_external_state.sub_id & 0xFF00U) | (u16)script_external_state.box_height);
        skip_panel_draw = 1;
        if (script_external_state.box_height < ITEM_DIALOG_PANEL_MAX_H) {
            return 1;
        }
        state = script_external_state.state;
    }

    if (state == 3) {
        if (script_external_state.revealed_chars == 0 && script_external_state.count != 0) {
            script_external_state.box_height = ITEM_DIALOG_PANEL_MAX_H;
            script_external_state.state = 1;
        }
        state = script_external_state.state;
    }

    if (state == 2) {
        script_external_state.box_height -= ITEM_DIALOG_PANEL_STEP;
        item_hud_draw_bar_panel(ITEM_DIALOG_PANEL_X, ITEM_DIALOG_PANEL_Y,
                                (script_external_state.sub_id & 0xFF00U) | (u16)script_external_state.box_height);
        if (script_external_state.box_height < ITEM_DIALOG_PANEL_STEP) {
            script_external_state.state = 0;
            return 0;
        }
        return 1;
    }

    if (state == 3) {
        item_hud_draw_bar_panel(ITEM_DIALOG_PANEL_X, ITEM_DIALOG_PANEL_Y,
                                (script_external_state.sub_id & 0xFF00U) | ITEM_DIALOG_PANEL_MAX_H);
        return script_external_state.state;
    }

    mode_byte = (u8)(script_external_state.sub_id & 0xFFU);
    if (mode_byte == 0 || mode_byte == 0x10) {
        if ((pad_buttons_held.raw & ITEM_PAD_CONFIRM_MASK) != 0U && (pad_buttons_pressed & ITEM_PAD_CONFIRM_MASK) != 0) {
            if ((s32)script_external_state.revealed_chars == script_external_state.count) {
                script_external_state.count = 0;
                script_external_state.revealed_chars = 0;
                script_external_state.state = (script_external_state.sub_id & 0x10U) ? 2 : 3;
            } else {
                script_external_state.revealed_chars = (s16)script_external_state.count;
            }
        }
    } else if (mode_byte == 1 || mode_byte == 0x11) {
        if ((s32)script_external_state.revealed_chars == script_external_state.count) {
            if ((s32)script_external_state.cmd_id < script_external_state.count + 0x10 &&
                script_external_state.fade_dir == 1) {
                script_external_state.fade_dir = 2;
            }

            if ((s32)script_external_state.cmd_id < (s32)script_external_state.reveal_delay) {
                script_external_state.count = 0;
                script_external_state.reveal_delay = 0;
                script_external_state.state = (script_external_state.sub_id & 0x10U) ? 2 : 3;
            } else {
                script_external_state.reveal_delay += 1;
            }
        } else {
            script_external_state.reveal_delay = 0;
        }
    }

    if (script_external_state.fade_dir == 1) {
        script_external_state.alpha += ITEM_DIALOG_ALPHA_STEP;
        if (script_external_state.alpha >= ITEM_DIALOG_ALPHA_MAX) {
            script_external_state.alpha = ITEM_DIALOG_ALPHA_MAX;
        }
    }

    if (script_external_state.fade_dir == 2) {
        script_external_state.alpha -= ITEM_DIALOG_ALPHA_STEP;
        if (script_external_state.alpha <= 0) {
            script_external_state.alpha = 0;
        }
    }

    token = script_external_state.tokens[script_external_state.revealed_chars];
    token_lo = (u16)(token & 0xFFFFU);
    token_op = token >> 16;

    if (script_external_state.fade_timer > 0) {
        script_external_state.fade_timer -= 1;
    } else if (script_external_state.pause_timer == 0) {
        switch (token_op) {
        case 0:
            if (stage_freeze_timer == 0) {
                script_external_state.revealed_chars += 1;
            }
            script_external_state.fade_timer = (s16)script_external_state.fade_duration;
            break;

        case 1:
        case 2:
        case 4:
        case 6:
            script_external_state.revealed_chars += 1;
            break;

        case 3:
            script_external_state.pause_timer = (s16)token_lo;
            break;

        case 5:
            script_external_state.fade_duration = token_lo;
            script_external_state.revealed_chars += 1;
            break;

        default:
            break;
        }

        if ((s32)script_external_state.revealed_chars >= script_external_state.count) {
            script_external_state.revealed_chars = (s16)script_external_state.count;
        }
    } else {
        script_external_state.pause_timer -= 1;
        if (script_external_state.pause_timer <= 0) {
            script_external_state.pause_timer = 0;
            script_external_state.revealed_chars += 1;
        }
    }

    if (skip_panel_draw == 0) {
        item_hud_draw_bar_panel(ITEM_DIALOG_PANEL_X, ITEM_DIALOG_PANEL_Y,
                                (script_external_state.sub_id & 0xFF00U) | ITEM_DIALOG_PANEL_MAX_H);
    }
    item_draw_dialog_script_text((s32)script_external_state.sub_id);

    return script_external_state.state;
}

s32 item_steer_spell_to_target(ItemSpellSlot *spell) {
    f32 target_pos[4];
    u32 target_mode;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;

    target_mode = (spell->flags.raw & 0x300U) >> 8;
    if (target_mode == 1U && spell->target == NULL) {
        return 1;
    }

    if (spell->timer < spell->max_timer) {
        if (target_mode != 2U) {
            Vector_Copy(target_pos, spell->target->actor->pos);
            target_pos[1] -= spell->target->actor->height * 0.5f;
        } else {
            Vector_Copy(target_pos, &game_camera);
        }

        effect_aim_rot_toward(spell->pos, spell->rot, target_pos, ITEM_PI_LIT / (f32)spell->meta->turn_rate);
        spell->sub_timer |= 0x40;
    }

    return 0;
}

ItemSpellActorSlot *effect_find_nearest_target(f32 *out_dist) {
    f32 target_pos[4];
    f32 aim_yaw;
    f32 aim_pitch;
    f32 best_dist = ITEM_TARGET_MAX_DIST;
    s32 best_idx = -1;
    s32 i;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;

    for (i = 0; i < effect_targetable_actor_count; i++) {
        ItemSpellActorSlot *actor_slot = effect_targetable_actor_slots[i];
        f32 yaw_diff;
        f32 pitch_diff;

        Vector_Copy(target_pos, actor_slot->actor->pos);
        target_pos[1] -= actor_slot->actor->height * 0.5f;
        item_calc_aim_angles(game_camera.pos, target_pos, &aim_yaw, &aim_pitch);

        yaw_diff = fabsf(aim_yaw - game_camera.rot[0]);
        if (yaw_diff > ITEM_PI_LIT) {
            yaw_diff = ITEM_TWO_PI_LIT - yaw_diff;
        }

        pitch_diff = fabsf(aim_pitch - game_camera.rot[1]);
        if (pitch_diff > ITEM_PI_LIT) {
            pitch_diff = ITEM_TWO_PI_LIT - pitch_diff;
        }

        if (yaw_diff <= ITEM_TARGET_YAW_FOV && pitch_diff <= ITEM_TARGET_PITCH_FOV) {
            f32 dist = Vec_Distance3D(game_camera.pos, actor_slot->actor->pos) - actor_slot->actor->radius;

            if (dist < best_dist) {
                best_dist = dist;
                best_idx = i;
            }
        }
    }

    if (out_dist != NULL) {
        *out_dist = best_dist;
    }

    if (best_idx == -1) {
        return NULL;
    }

    return effect_targetable_actor_slots[best_idx];
}

s32 effect_check_spell_hit(ItemSpellSlot *spell, s32 hit_mask, f32 power_scale) {
    ItemSpellHitScratch *scratch = ITEM_SPELL_HIT_SCRATCH;
    s32 hit_result = 0;
    s32 check_mode = (hit_mask == 0x80) ? 0 : (hit_mask >> 2);
    u32 owner_slot = spell->flags.raw & 0xFFU;
    u32 target_mode = (spell->flags.raw & 0x300U) >> 8;
    s32 i;

    if (target_mode == 0U) {
        return 0;
    }

    for (i = 0; i < effect_targetable_actor_count; i++) {
        ItemSpellActorSlot *actor_slot = effect_targetable_actor_slots[i];
        s32 hit_detected;

        if (effect_w33_c_is_actor_hit(spell, actor_slot) != 0) {
            continue;
        }

        hit_detected = spell_hit_check_funcs[check_mode](spell, actor_slot);
        if (actor_slot->on_proximity != NULL && scratch->extra.ray.distance <= actor_slot->proximity_range) {
            actor_slot->on_proximity(actor_slot, spell, scratch);
        }

        if (hit_detected == 0) {
            continue;
        }

        if (target_mode == 1U || (target_mode == 2U && owner_slot != (u32)actor_slot->bit_index)) {
            s32 confirm_hit = 1;

            if (actor_slot->on_hit != NULL) {
                Vector_Copy(scratch->hit_pos, spell->pos);
                Vector_Copy(scratch->extra.prev_pos, effect_last_spawn_pos);
                scratch->spell_id = spell->spell_id;
                confirm_hit = actor_slot->on_hit(actor_slot, spell, scratch);
                if (confirm_hit == 0) {
                    continue;
                }
            }

            if (hit_mask == 2) {
                spell->target = actor_slot;
            }

            if (confirm_hit != 1 || actor_slot->damage_clear_timer > 0) {
                hit_result |= 0x100;
            } else {
                effect_w33_c_mark_actor_hit(spell, actor_slot);
                hit_result |= 0x200;
                if (menu_spell_apply_actor_damage(spell, actor_slot, power_scale) != 0) {
                    actor_slot->hit_mask_flags |= (u8)hit_mask;
                    actor_slot->hit_spell_id = (u8)spell->spell_id;
                }
            }

            if (hit_mask == 2) {
                break;
            }
        }
    }

    if (!(target_mode == 1U && hit_mask == 2)) {
        if (effect_w33_c_is_player_hit(spell) == 0) {
            player_actor_slot.slot_active = 1;
            if (spell_hit_check_funcs[check_mode](spell, &player_actor_slot) != 0) {
                effect_w33_c_mark_player_hit(spell);
                if (menu_spell_apply_player_damage(spell, (s32)(uintptr_t)spell->owner, power_scale) != 0) {
                    player_render_work.spell_hit_mask |= (u8)hit_mask;
                }
                if (hit_mask == 2) {
                    spell->target = &player_actor_slot;
                }
                hit_result |= 1;
            }
        }
    }

    return hit_result;
}
