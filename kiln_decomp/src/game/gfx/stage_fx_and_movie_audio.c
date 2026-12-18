/* Stage-specific model animation, VRAM scrolling, particle spawning, and movie IOP audio streaming. */
#include "common.h"
#include "gfx/stage_fx_and_movie_audio.h"
#include <libsdr.h>
#include <stdint.h>
#include <stdlib.h>

static void gfx_stage_fx_rebuild_slot_matrices(GfxStageFxModelSlot *slot) {
    s32 part_idx;

    ModelXform_BuildWorldMatrixScaled(slot, slot->pos, slot->rot, slot->scale);
    for (part_idx = 0; part_idx < (s32)slot->part_count; part_idx++) {
        GfxStageFxPartNode *part_node = &slot->part_nodes[part_idx];

        ModelXform_BuildPartMatrix(slot, part_node, part_node->mat);
        Matrix_Multiply(part_node->mat, slot->world_mat, part_node->mat);
    }
}

static f32 gfx_stage_fx_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    }
    if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

void gfx_update_stage1_models_and_vram(void) {
    GfxStageFxModelSlot *model_slots;
    GfxStageFxModelSlot *actor_slot;
    s32 i;

    if ((gfx_stage_event_flags & 0x80U) != 0U) {
        stage_world_flags.stage1_event_flag = 1;
    }

    model_slots = (GfxStageFxModelSlot *)(uintptr_t)stage_model_slots;
    for (i = 0; i < 0x16; i++) {
        model_slots[i].flags |= 0x03U;
    }
    model_slots[0x1A].flags |= 0x03U;

    switch (stage_world_flags.stage1_vis_mode) {
        case 1:
            for (i = 8; i < 14; i++) {
                model_slots[i].flags &= 0xFFFCU;
            }
            break;
        case 2:
            model_slots[0].flags &= 0xFFFCU;
            for (i = 3; i < 8; i++) {
                model_slots[i].flags &= 0xFFFCU;
            }
            for (i = 14; i < 22; i++) {
                model_slots[i].flags &= 0xFFFCU;
            }
            break;
        case 3:
            model_slots[2].flags &= 0xFFFCU;
            break;
        case 4:
            model_slots[0x1A].flags &= 0xFFFCU;
            model_slots[1].flags &= 0xFFFCU;
            break;
    }

    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);

    actor_slot = &((GfxStageFxModelSlot *)(uintptr_t)stage_actor_model_slots)[3];
    for (i = 0; i < (s32)actor_slot->part_count; i++) {
        actor_slot->part_nodes[i].hidden = 1;
    }

    gs_vram_shift_down(0x2040, 0x40, 0x40, 0, 1);

    for (i = 0x16; i < 0x1A; i++) {
        model_slots[i].flags |= 0x01U;
        model_slots[i].flags2 |= 0x04U;
    }
}

void gfx_update_stage2_models_and_vram(void) {
    GfxStageFxModelSlot *model_slots = (GfxStageFxModelSlot *)(uintptr_t)stage_model_slots;
    GfxStageFxModelSlot *slot;
    f32 delta_y;
    s32 i;

    slot = &model_slots[0x236];
    core_wave_omd_packet_uv(slot, slot->omd_packet_end, 0x80, 0.03f);
    core_wave_omd_packet_normal_y(slot, slot->omd_packet_end, 0x50, 0.8f);

    delta_y = sin_cos_table[(game_frame_counter & 0xFFU) << 4] * 0.02f;
    for (i = 0; i < 0x3D; i++) {
        slot[i].pos[1] += delta_y;
    }

    slot = &model_slots[0x2C9];
    core_wave_omd_packet_uv(slot, slot->omd_packet_end, 0x80, 0.03f);
    core_wave_omd_packet_normal_y(slot, slot->omd_packet_end, 0x50, 0.8f);

    if (stage_world_flags.stage2_vram_shift == 1U) {
        gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
    }
}

void gfx_update_stage3_water_and_sky(void) {
    GfxStageFxModelSlot *model_slots = (GfxStageFxModelSlot *)(uintptr_t)stage_model_slots;

    model_slots[1].pos[0] = game_camera.pos[0] + 1.0f;
    model_slots[1].rot[1] += 0.001f;
    model_slots[1].pos[2] = game_camera.pos[2];

    model_slots[0].pos[0] = game_camera.pos[0] + 1.0f;
    model_slots[0].pos[2] = game_camera.pos[2];

    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);

    if (game_camera.pos[2] < 8800.0f) {
        model_slots[0].flags &= 0xFFFCU;
        model_slots[1].flags &= 0xFFFCU;
    } else {
        model_slots[0].flags |= 0x03U;
        model_slots[1].flags |= 0x03U;
    }
}

void gfx_update_stage11_scrolling_models(void) {
    GfxStageFxModelSlot *slots = &((GfxStageFxModelSlot *)(uintptr_t)stage_model_slots)[0x145];
    s32 i;

    if (gfx_stage_scroll_stopped == 0U) {
        gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 9);

        for (i = 0; i < 16; i++) {
            f32 pos_z = slots[i].pos[2];

            slots[i].flags |= 0x01U;
            if (pos_z < -1400.0f) {
                slots[i].rot[0] += 0.02617994f;
            } else {
                slots[i].rot[0] = 0.0f;
            }

            pos_z -= 8.0f;
            slots[i].pos[2] = pos_z;
            if (pos_z < -1700.0f) {
                slots[i].pos[2] = 3000.0f;
            }

            gfx_stage_fx_rebuild_slot_matrices(&slots[i]);
        }
        return;
    }

    for (i = 0; i < 16; i++) {
        slots[i].rot[0] = 0.0f;
        slots[i].flags |= 0x01U;
        slots[i].pos[2] = slots[i].model_info->pos[2];
        gfx_stage_fx_rebuild_slot_matrices(&slots[i]);
    }
}

void gfx_update_stage12_glow_and_vram_anim(void) {
    GfxStageFxModelSlot *model_slots = (GfxStageFxModelSlot *)(uintptr_t)stage_model_slots;
    GfxStageFxModelSlot *prop_slot;
    GfxStageFxModelSlot *slot;
    f32 color[4];
    s32 phase;
    s32 rg_level;
    s32 blue_level;

    slot = &model_slots[0x182];
    core_wave_omd_packet_uv(slot, slot->omd_packet_end, 0x100, 0.03f);
    core_wave_omd_packet_normal_y(slot, slot->omd_packet_end, 0x80, 0.1f);

    slot = &model_slots[0x184];
    core_wave_omd_packet_uv(slot, slot->omd_packet_end, 0x100, 0.03f);
    core_wave_omd_packet_normal_y(slot, slot->omd_packet_end, 0x80, 0.1f);

    prop_slot = (GfxStageFxModelSlot *)(uintptr_t)stage_prop_model_slots;
    phase = (s32)(game_frame_counter & 0x7FU);
    if (phase >= 0x41) {
        phase = 0x80 - phase;
    }
    if (phase > 0x40) {
        phase = 0x40;
    }
    rg_level = (phase + 0x20) * 2;
    blue_level = (rg_level * 3) / 2;
    if (blue_level >= 0x100) {
        blue_level = 0xFF;
    }

    color[0] = (f32)rg_level;
    color[1] = (f32)rg_level;
    color[2] = (f32)blue_level;
    color[3] = 180.0f;

    core_set_omd_mesh_vertex_color((ModelPacketWork *)prop_slot, prop_slot->omd_packet_end, 1, color);
    core_set_omd_mesh_vertex_color((ModelPacketWork *)prop_slot, prop_slot->omd_packet_end, 2, color);

    if (stage_tex_alt_bank_active == 0) {
        u32 frame = game_frame_counter & 0xFU;

        entity_altar_fx_ctrl.frame_phase = (s32)frame;
        core_gs_vram_copy_reverse(0x2A40, 1, 0x13, (s32)(frame << 6), 0, 0x40, 0x40,
                                  0x2A40, 1, 0x13, 0, 0);
    }
}

void gfx_rotate_stage13_prop_models(void) {
    GfxStageFxModelSlot *prop_slots = &((GfxStageFxModelSlot *)(uintptr_t)stage_prop_model_slots)[0x35];
    s32 i;

    for (i = 0; i < 16; i++) {
        prop_slots[i].rot[1] = gfx_stage_fx_wrap_angle(prop_slots[i].rot[1] + 0.005f);
    }
}

void gfx_spawn_stage17_ambient_particles(void) {
    sceVu0FVECTOR cam_pos;
    sceVu0FVECTOR spawn_pos;
    sceVu0FVECTOR vel = { 0.0f, 0.0f, 0.0f, 0.0f };
    GfxStageFxVec4 forward_dir = gfx_vec4_unit_forward;
    GfxStageFxVec4 particle_color = gfx_stage_model_tint_color;
    GfxStageFxVec4 particle_scale = stage_particle_unit_scale_vec;
    sceVu0FMATRIX rot_mat;
    f32 yaw;

    yaw = gfx_stage_fx_wrap_angle(3.1415927410125732f - game_camera.rot[1]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, 1.0f);
    sceVu0RotMatrixY(rot_mat, rot_mat, -yaw);
    Vector_Copy(cam_pos, game_camera.pos);
    Vector_ApplyMatrix(forward_dir.vec, rot_mat, forward_dir.vec);
    Vector_Scale(spawn_pos, forward_dir.vec, (f32)(rand() % 800));
    Vector_Add(spawn_pos, spawn_pos, cam_pos);

    spawn_pos[0] += (f32)(rand() % 2400) - 1200.0f;
    spawn_pos[2] += (f32)(rand() % 2400) - 1200.0f;
    effect_spawn_particle(0x5D, 0x3B, spawn_pos, vel, particle_scale.vec, particle_color.vec);
}

int MovieAudio_SendToIop(MovieAudio *audio) {
    s32 first_dest = 0;
    s32 first_dest_size = 0;
    s32 second_dest = 0;
    s32 second_dest_size = 0;
    s32 sent = 0;
    s32 read_pos;
    s32 ready_bytes;
    s32 contig_src;
    s32 first_src_size;
    s32 second_src_size;

    switch (audio->state) {
        case MOVIE_AUDIO_STATE_INIT:
            return 0;
        case MOVIE_AUDIO_STATE_PRESET:
            first_dest = audio->iop_buffer + (audio->total_bytes_sent % audio->iop_buffer_size);
            first_dest_size = audio->iop_buffer_size - audio->total_bytes_sent;
            second_dest = 0;
            second_dest_size = 0;
            break;
        case MOVIE_AUDIO_STATE_PLAY:
            MovieAudio_GetIopSpace(&first_dest, &first_dest_size, &second_dest, &second_dest_size, audio,
                                   (sceSdRemote(1, 0x8100, 0, 0) & 0xFFFFFF) - audio->iop_buffer);
            break;
    }

    read_pos = ((audio->put - audio->count) + audio->size) % audio->size;
    ready_bytes = (audio->count / 512) * 512;
    contig_src = audio->size - read_pos;
    first_src_size = (ready_bytes < contig_src) ? ready_bytes : contig_src;
    second_src_size = ready_bytes - first_src_size;

    if (((first_dest_size + second_dest_size) >= 0x200) && ((first_src_size + second_src_size) >= 0x200)) {
        sent = MovieAudio_SendTwoAreas((u8 *)(uintptr_t)first_dest, first_dest_size,
                                       (u8 *)(uintptr_t)second_dest, second_dest_size,
                                       audio->data + read_pos, first_src_size,
                                       audio->data, second_src_size);
    }

    audio->count -= sent;
    audio->total_bytes_sent += sent;
    audio->iop_last_pos = (audio->iop_last_pos + sent) % audio->iop_buffer_size;
    return sent;
}
