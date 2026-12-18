/* BGM reset, 2D/3D SE voice slot management, ring category lookups, and menu frame/gauge drawing. */
#include "common.h"
#include "eeregs.h"
#include "item/item_audio_and_frame_ui.h"
#include <eekernel.h>
#include <libgraph.h>

static void item_draw_frame_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv,
                                 s32 left, s32 top, s32 right, s32 bottom) {
    coords[0][0] = left;
    coords[0][1] = top;
    coords[1][0] = right;
    coords[1][1] = bottom;
    item_gfx_draw_sprite_quad(rgba, coords, prim, tex_uv, 0x302B4000U, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void item_reset_bgm_driver(void) {
    s32 freed_total;
    s32 i;

    freed_total = 0;
    SoundDriver_StopSequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]);
    for (i = 3; i >= 0; i--) {
        if (bgm_driver_state->seq_ids[i] != -1) {
            freed_total += SoundDriver_FreeSequence(bgm_driver_state->seq_ids[i]);
        }
    }
    freed_total += SoundDriver_FreeVoice(bgm_driver_state->voice_ids[0]);
    bgm_driver_state->current_slot = -1;
    bgm_driver_state->volume = 0;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->voice_ids[i] = 0;
        bgm_driver_state->seq_ids[i] = -1;
        bgm_driver_state->slot_active[i] = 0;
    }
    bgm_driver_state->fade_step = 0;
    if (freed_total != 0) {
        game_work_state.bgm_reset_flag = 1;
    }
    FlushCache(0);
    sceGsSyncV(0);
}

void item_update_se_voices(void) {
    ItemAudioSeSpatial spatial;
    ItemAudioSeSlot *slot;
    s32 slot_index;
    s32 spatial_vol;
    s32 scaled_vol;
    s16 next_vol;
    s16 note_key;

    for (slot_index = 0; slot_index < 0x3F; slot_index++) {
        slot = &se_voice_slots[slot_index];
        if (slot->active == 0) {
            continue;
        }
        switch (slot->state) {
        case 0:
            if (slot->flags != 1 && slot->timer >= 11) {
                slot->active = 0;
                slot->playing = 0;
            }
            break;
        case 2:
            spatial_vol = item_calc_se_spatial_params(game_camera, slot->pos, slot->range,
                                                      slot->base_volume, &spatial);
            slot->volume = (s16)spatial_vol;
            scaled_vol = Sound_ScaleSeVolume(slot->volume);
            slot->pan = (s16)spatial.pan;
            slot->bend = (s16)spatial.bend;
            slot->volume = (s16)scaled_vol;
            if (slot->volume <= 0) {
                slot->volume = 0;
            }
            if (slot->playing != 1) {
                if (slot->volume > 0) {
                    note_key = (s16)SoundDriver_NoteOn(slot_index, slot->voice_id, 0, (s8)slot->channel,
                                                       (s8)slot->note, (s8)slot->volume, slot->bend,
                                                       (s8)slot->pan);
                    slot->note_key = note_key;
                    if (note_key >= 0) {
                        slot->playing = 1;
                    }
                }
            } else if (slot->volume != 0) {
                SoundDriver_SetNoteControl(0, slot->note_key, slot->volume);
                SoundDriver_SetNoteControl(1, slot->note_key, slot->pan);
                SoundDriver_SetNoteControl(2, slot->note_key, slot->bend);
            } else {
                SoundDriver_NoteOff(slot->note_key);
                slot->playing = 0;
            }
            break;
        case 0x64:
            next_vol = (s16)(slot->volume - 4);
            if (next_vol < 4) {
                next_vol = 0;
            }
            slot->volume = next_vol;
            SoundDriver_SetNoteControl(0, slot->note_key, slot->volume);
            if (slot->volume == 0) {
                SoundDriver_NoteOff(slot->note_key);
                slot->active = 0;
                slot->playing = 0;
            }
            break;
        default:
            break;
        }
        if (slot->active != 0) {
            slot->timer++;
        }
    }
}

s32 item_play_se_voice(void) {
    ItemAudioSeSpatial spatial;
    ItemAudioSeSlot *slot;
    ItemAudioSeSlot *scratch;
    s32 resolved_se_id;
    s32 slot_index;
    s32 spatial_vol;
    s16 note_key;
    s32 i;

    if (stage_control != NULL) {
        resolved_se_id = stage_control->se_remap_table[se_voice_scratch_ptr->se_id];
        if (resolved_se_id == -1) {
            return 0x50;
        }
    } else {
        resolved_se_id = se_voice_scratch_ptr->se_id - 1;
    }

    slot_index = -1;
    slot = NULL;
    for (i = 0; i < 0x3F; i++) {
        if (se_voice_slots[i].active == 0) {
            slot_index = i;
            slot = &se_voice_slots[i];
            break;
        }
    }
    if (slot_index == -1) {
        return 0x51;
    }

    scratch = se_voice_scratch_ptr;
    slot->reserved_02 = 0;
    slot->env_params[3] = 0;
    slot->env_params[2] = 0;
    slot->env_params[1] = 0;
    slot->env_params[0] = 0;
    slot->timer = 0;
    slot->note = scratch->note;
    slot->flags = scratch->flags;
    slot->base_volume = scratch->base_volume;
    if ((resolved_se_id / 10000) == 0) {
        slot->voice_id = (s16)bgm_driver_state_alt->extra_voice_a;
    } else {
        slot->voice_id = (s16)bgm_driver_state_alt->extra_voice_b;
    }
    slot->channel = (s16)(resolved_se_id % 10000);
    slot->state = scratch->state;

    switch (slot->state) {
    case 0:
        slot->volume = (s16)Sound_ScaleSeVolume(scratch->base_volume);
        note_key = (s16)SoundDriver_NoteOn(slot_index, slot->voice_id, 0, (s8)slot->channel,
                                           (s8)slot->note, (s8)slot->volume, 0, 0x3F);
        slot->note_key = note_key;
        if (note_key < 0) {
            return 0x52;
        }
        slot->playing = 1;
        slot->active = 1;
        return slot_index;
    case 1:
        if (scratch->pos == NULL) {
            slot->pos = slot->local_pos;
            slot->local_pos[0] = scratch->local_pos[0];
            slot->local_pos[1] = scratch->local_pos[1];
            slot->local_pos[2] = scratch->local_pos[2];
        } else {
            slot->pos = scratch->pos;
        }
        spatial_vol = item_calc_se_spatial_params(game_camera, slot->pos, scratch->range,
                                                  slot->base_volume, &spatial);
        slot->volume = (s16)Sound_ScaleSeVolume(spatial_vol);
        slot->pan = (s16)spatial.pan;
        slot->bend = (s16)spatial.bend;
        if (slot->volume == 0) {
            return 0x54;
        }
        slot->state = 0;
        note_key = (s16)SoundDriver_NoteOn(slot_index, slot->voice_id, 0, (s8)slot->channel,
                                           (s8)slot->note, (s8)slot->volume, slot->bend,
                                           (s8)slot->pan);
        slot->note_key = note_key;
        if (note_key < 0) {
            return 0x52;
        }
        slot->playing = 1;
        slot->active = 1;
        return slot_index;
    case 2:
        if (scratch->pos == NULL) {
            slot->pos = slot->local_pos;
            slot->local_pos[0] = scratch->local_pos[0];
            slot->local_pos[1] = scratch->local_pos[1];
            slot->local_pos[2] = scratch->local_pos[2];
        } else {
            slot->pos = scratch->pos;
        }
        slot->range = scratch->range;
        spatial_vol = item_calc_se_spatial_params(game_camera, slot->pos, slot->range,
                                                  slot->base_volume, &spatial);
        slot->volume = (s16)Sound_ScaleSeVolume(spatial_vol);
        slot->pan = (s16)spatial.pan;
        slot->bend = (s16)spatial.bend;
        note_key = (s16)SoundDriver_NoteOn(slot_index, slot->voice_id, 0, (s8)slot->channel,
                                           (s8)slot->note, (s8)slot->volume, slot->bend,
                                           (s8)slot->pan);
        slot->note_key = note_key;
        if (note_key < 0) {
            return 0x52;
        }
        slot->playing = 1;
        slot->active = 1;
        return slot_index;
    default:
        return slot_index;
    }
}

s32 item_get_ring_category(s32 ring_id) {
    if (ring_id >= 1 && ring_id <= 20) {
        return 0;
    }
    if (ring_id >= 21 && ring_id <= 40) {
        return 3;
    }
    if (ring_id >= 41 && ring_id <= 60) {
        return 2;
    }
    if (ring_id >= 61 && ring_id <= 80) {
        return 1;
    }
    if (ring_id >= 81 && ring_id <= 90) {
        return 4;
    }
    if (ring_id >= 91 && ring_id <= 100) {
        return 5;
    }
    return 6;
}

s32 item_get_special_ring_index(s32 ring_id) {
    switch (ring_id) {
    case 0x12:
        return 0;
    case 0x13:
        return 1;
    case 0x14:
        return 2;
    case 0x26:
        return 3;
    case 0x27:
        return 4;
    case 0x28:
        return 5;
    case 0x3A:
        return 6;
    case 0x3B:
        return 7;
    case 0x3C:
        return 8;
    case 0x4E:
        return 9;
    case 0x4F:
        return 10;
    case 0x50:
        return 11;
    case 0x5A:
        return 12;
    case 0x64:
        return 13;
    default:
        return 100;
    }
}

void item_draw_menu_screen_frame(void) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x30;

    ring_upload_menu_texture(0, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    item_draw_frame_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x6C00, 0x7900, 0x7400, 0x7D00);
    item_draw_frame_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x9400, 0x7900, 0x8C00, 0x7D00);
    item_draw_frame_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x9400, 0x8700, 0x8C00, 0x8300);
    item_draw_frame_quad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x6C00, 0x8700, 0x7400, 0x8300);

    ring_upload_menu_texture(1, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        s32 top_y = (i == 0) ? 0x7980 : 0x8680;
        s32 bottom_y = (i == 0) ? 0x7A80 : 0x8580;

        item_draw_frame_quad(rgba, coords, 0x400788055530A640ULL, tex_uv, 0x7400, top_y, 0x8C00, bottom_y);
    }

    ring_upload_menu_texture(2, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        s32 left_x = (i == 0) ? 0x6C80 : 0x9380;
        s32 right_x = (i == 0) ? 0x6E70 : 0x9180;

        item_draw_frame_quad(rgba, coords, 0x400788055530A640ULL, tex_uv, left_x, 0x7D00, right_x, 0x8300);
    }
}

void item_draw_ring_level_gauge(s32 level, s32 pos_x, s32 pos_y, s32 alpha) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;

    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = alpha;

    ring_upload_menu_texture(0x3B, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    item_draw_frame_quad(rgba, coords, 0x4007880561312640ULL, tex_uv,
                         (pos_x + 0x6C0) * 16, (pos_y + 0x790) * 16,
                         (pos_x + 0x7C0) * 16, (pos_y + 0x7A0) * 16);

    ring_upload_menu_texture(0x3A, 0, 0);
    for (i = 0; i < level + 1; i++) {
        s32 pip_offset = i * 8 + 0x6DA;
        f32 u_start = (f32)i * 0.0625f;

        tex_uv[0] = u_start;
        tex_uv[1] = 0.0f;
        tex_uv[2] = u_start + 0.06249f;
        tex_uv[3] = 0.999f;
        item_draw_frame_quad(rgba, coords, 0x400788051D30A640ULL, tex_uv,
                             (pos_x + pip_offset) * 16, (pos_y + 0x794) * 16,
                             (pos_x + pip_offset + 8) * 16, (pos_y + 0x79C) * 16);
    }
}
