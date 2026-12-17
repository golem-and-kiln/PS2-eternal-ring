/* GS TEX2 setup, time-of-day world lighting/clock updates, and OMD packet vertex effects. */
#include "common.h"
#include "core/world_lighting_and_omd_fx.h"
#include "gfx/gs.h"
#include "math/vu0.h"

static void compute_hour_sun_direction(s32 hour, sceVu0FVECTOR out_dir) {
    sceVu0FMATRIX rot_mat;
    f32 raw_angle = ((f32)hour / 12.0f) * 3.1415927410125732f;
    f32 shifted_angle = raw_angle + 3.1415927410125732f;
    f32 wrapped_angle = (shifted_angle - ((f32)(s32)(shifted_angle / 6.2831854820251465f) * 6.2831854820251465f)) -
                        3.1415927410125732f;

    sceVu0RotMatrixZ(rot_mat, identity_matrix, wrapped_angle);
    out_dir[0] = 0.0f;
    out_dir[1] = 0.866f;
    out_dir[2] = 0.5f;
    out_dir[3] = 0.0f;
    Vector_ApplyMatrix(out_dir, rot_mat, out_dir);
}

void core_gs_set_tex2(s32 psm, s32 cbp, s32 cpsm, s32 csm, s32 csa, s32 cld, s32 context) {
    u32 *cursor = gs_tex2_packet;
    GsAdPair *pairs;

    *cursor++ = 0x8001;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    pairs = (GsAdPair *)cursor;
    pairs[0].data = ((u64)(u32)psm << 20) | ((u64)(u32)cbp << 37) | ((u64)(u32)cpsm << 51) |
                    ((u64)(u32)csm << 55) | ((u64)(u32)csa << 56) | ((u64)(u32)cld << 61);
    pairs[0].reg = (context == 1) ? GS_REG_TEX2_1 : GS_REG_TEX2_2;
    pairs++;
    GifDma_SendChainWithTag((u32)(u64)gs_tex2_packet, (u32)(((u32 *)pairs - gs_tex2_packet) / 4));
}

void core_advance_clock_to_time(s32 hour, s32 minute, s32 second) {
    u32 total_seconds = game_clock_state.total_seconds;
    s32 cur_hour = (s32)(((total_seconds / 3600U) + 12U) % 24U);
    s32 cur_minute = (s32)((total_seconds / 60U) % 60U);
    s32 cur_second = (s32)(total_seconds % 60U);
    s32 target_sec = ((hour + 12) * 3600) + (minute * 60) + second;
    s32 cur_sec_of_day = ((cur_hour + 12) * 3600) + (cur_minute * 60) + cur_second;
    s32 delta_seconds;

    if (cur_sec_of_day < target_sec) {
        delta_seconds = target_sec - cur_sec_of_day;
    } else {
        delta_seconds = CORE_CLOCK_SECONDS_DAY - (cur_sec_of_day - target_sec);
    }
    game_clock_state.total_seconds += (u32)delta_seconds;
}

void core_step_world_lighting(void) {
    u32 total_seconds = game_clock_state.total_seconds;
    u32 sec_in_hour = total_seconds % 3600U;
    f32 hour_frac;
    f32 inv_hour_frac;
    sceVu0FVECTOR blended_color;
    sceVu0FVECTOR cur_hour_color;
    sceVu0FVECTOR sun_dir;
    sceVu0FVECTOR next_sun_dir;
    sceVu0FMATRIX work_mat;
    f32 saved_weight;
    s32 fog_rgb_i[4] = {0, 0, 0, 0};
    s32 next_hour;
    s32 row;
    s32 col;
    u64 clear_rgbaq;

    game_clock_state.second = (u8)(total_seconds % 60U);
    game_clock_state.minute = (u8)((total_seconds / 60U) % 60U);
    game_clock_state.hour = (u8)(((total_seconds / 3600U) + 12U) % 24U);
    game_clock_state.day = (s16)((total_seconds + CORE_CLOCK_NOON_OFFSET) / (u32)CORE_CLOCK_SECONDS_DAY);

    if (stage_control->sky_lighting_enabled == 0) {
        return;
    }

    hour_frac = (f32)sec_in_hour / 3600.0f;
    inv_hour_frac = 1.0f - hour_frac;
    next_hour = (s32)(game_clock_state.hour + 1) % CORE_SKY_HOURS_PER_DAY;

    Vector_Scale(blended_color, sky_hour_color_table[next_hour], hour_frac);
    Vector_Scale(cur_hour_color, sky_hour_color_table[game_clock_state.hour], inv_hour_frac);
    Vector_Add(blended_color, blended_color, cur_hour_color);

    Vector_MultiplyComponents(entity_color_matrix[3], stage_saved_color_matrix[3], blended_color);
    Vector_MultiplyComponents(entity_color_matrix[0], stage_saved_color_matrix[0], blended_color);
    Vector_MultiplyComponents(entity_color_matrix[1], stage_saved_color_matrix[1], blended_color);
    Vector_MultiplyComponents(entity_color_matrix[2], stage_saved_color_matrix[2], blended_color);

    compute_hour_sun_direction((s32)game_clock_state.hour, sun_dir);
    compute_hour_sun_direction(next_hour, next_sun_dir);

    Vector_Scale(sun_dir, sun_dir, inv_hour_frac);
    Vector_Scale(next_sun_dir, next_sun_dir, hour_frac);
    Vector_Add(sun_dir, sun_dir, next_sun_dir);
    Vector_Scale(sun_dir, sun_dir, 3.0f);

    saved_weight = 1.0f - (2.0f * blended_color[1]);
    Vector_Scale(sun_dir, sun_dir, 1.0f - saved_weight);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            work_mat[row][col] = (stage_saved_light_dir_matrix[row][col] * saved_weight) + sun_dir[row];
        }
    }
    Vector_Copy(work_mat[3], stage_saved_light_dir_matrix[3]);
    Vector_Scale(work_mat[0], work_mat[0], 0.25f);
    Vector_Scale(work_mat[1], work_mat[1], 0.25f);
    Vector_Scale(work_mat[2], work_mat[2], 0.25f);
    sceVu0CopyMatrix(model_light_dir_matrix, work_mat);

    stage_control->env.fog_vec[2] = stage_default_fog_vec[2] * (((0.5f - blended_color[0]) * 5.0f) + 1.0f);
    fog_rgb_i[0] = (s32)(blended_color[0] * (f32)stage_default_fog_rgb[0]);
    fog_rgb_i[1] = (s32)(blended_color[1] * (f32)stage_default_fog_rgb[1]);
    fog_rgb_i[2] = (s32)(blended_color[2] * (f32)stage_default_fog_rgb[2]);
    Vector_CopyQuadword(stage_control->env.fog_rgb, fog_rgb_i);

    clear_rgbaq = (u64)(f32)fog_rgb_i[0] | ((u64)(f32)fog_rgb_i[1] << 8) | ((u64)(f32)fog_rgb_i[2] << 16) |
                  ((u64)0x8000 << 16) | ((u64)0x8000 << 17);
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
}

void core_apply_omd_point_light(CoreOmdEffectModel *model, u8 *packet_data, f32 *light_pos, f32 *light_color) {
    sceVu0FVECTOR local_light_pos;
    sceVu0FVECTOR vert_delta;
    sceVu0FVECTOR scaled_color;
    sceVu0FMATRIX inv_mat;
    f32 radius = light_pos[3];
    f32 radius_sq = radius * radius;
    f32 inv_radius_sq;
    u8 *packet_cursor = packet_data;
    u8 *base_cursor = model->alt_packet_data;
    s32 mesh_idx;

    light_pos[3] = 1.0f;
    inv_radius_sq = 1.0f / radius_sq;
    if (model->mesh_count == 0) {
        return;
    }

    for (mesh_idx = 0; mesh_idx < (s32)model->mesh_count; mesh_idx++) {
        u16 strip_count;

        packet_cursor += 0x30;
        base_cursor += 0x30;
        sceVu0InversMatrix(inv_mat, model->part_nodes[mesh_idx].mat);
        Vector_ApplyMatrix(local_light_pos, inv_mat, light_pos);
        strip_count = model->omd_slots[mesh_idx].strip_count;

        do {
            CoreOmdStripHeader *strip = (CoreOmdStripHeader *)packet_cursor;
            CoreOmdVertexPacket *verts = (CoreOmdVertexPacket *)(packet_cursor + sizeof(CoreOmdStripHeader));
            CoreOmdVertexPacket *base_verts = (CoreOmdVertexPacket *)(base_cursor + sizeof(CoreOmdStripHeader));
            s32 vert_count = ((s32)(strip->tag_word & CORE_OMD_STRIP_QWC_MASK) - 5) / 4;
            s32 vert_idx;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                f32 dist_sq;

                Vector_Subtract(vert_delta, verts[vert_idx].pos, local_light_pos);
                dist_sq = (vert_delta[0] * vert_delta[0]) + (vert_delta[1] * vert_delta[1]) +
                          (vert_delta[2] * vert_delta[2]);
                if (radius_sq < dist_sq) {
                    Vector_Copy(verts[vert_idx].color, base_verts[vert_idx].color);
                } else {
                    Vector_Scale(scaled_color, light_color, 1.0f - (dist_sq * inv_radius_sq));
                    Vector_Add(verts[vert_idx].color, base_verts[vert_idx].color, scaled_color);
                }
            }

            packet_cursor = (u8 *)&verts[vert_count] + 0x10;
            base_cursor = (u8 *)&base_verts[vert_count] + 0x10;
            strip_count--;
        } while (strip_count != 0);
    }
}

void core_wave_omd_packet_uv(CoreOmdEffectModel *model, u8 *packet_data, s32 period, f32 amplitude) {
    s32 phase_step = (s32)(game_frame_counter % (u32)period) * (0x1000 / period);
    s32 phase_base = phase_step % 0x1000;
    u8 *packet_cursor = packet_data;
    u8 *base_cursor = model->alt_packet_data;
    s32 mesh_idx;

    if (model->mesh_count == 0) {
        return;
    }

    for (mesh_idx = 0; mesh_idx < (s32)model->mesh_count; mesh_idx++) {
        u16 strip_count;

        packet_cursor += 0x30;
        base_cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;

        do {
            CoreOmdStripHeader *strip = (CoreOmdStripHeader *)packet_cursor;
            CoreOmdVertexPacket *verts = (CoreOmdVertexPacket *)(packet_cursor + sizeof(CoreOmdStripHeader));
            CoreOmdVertexPacket *base_verts = (CoreOmdVertexPacket *)(base_cursor + sizeof(CoreOmdStripHeader));
            s32 vert_count = ((s32)(strip->tag_word & CORE_OMD_STRIP_QWC_MASK) - 5) / 4;
            s32 rem_verts = vert_count;

            do {
                s32 table_idx = phase_base + ((rem_verts % 3) << 9);

                verts->stq[2] = base_verts->stq[2] + (sin_cos_table[table_idx] * amplitude);
                base_verts++;
                verts++;
                rem_verts--;
            } while (rem_verts != 0);

            packet_cursor = (u8 *)verts + 0x10;
            base_cursor = (u8 *)base_verts + 0x10;
            strip_count--;
        } while (strip_count != 0);
    }
}

void core_wave_omd_packet_normal_y(CoreOmdEffectModel *model, u8 *packet_data, s32 period, f32 amplitude) {
    s32 phase_step = (s32)(game_frame_counter % (u32)period) * (0x800 / period);
    s32 phase_base = phase_step % 0x800;
    u8 *packet_cursor = packet_data;
    u8 *base_cursor = model->alt_packet_data;
    s32 mesh_idx;

    if (model->mesh_count == 0) {
        return;
    }

    for (mesh_idx = 0; mesh_idx < (s32)model->mesh_count; mesh_idx++) {
        u16 strip_count;

        packet_cursor += 0x30;
        base_cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;

        do {
            CoreOmdStripHeader *strip = (CoreOmdStripHeader *)packet_cursor;
            CoreOmdVertexPacket *verts = (CoreOmdVertexPacket *)(packet_cursor + sizeof(CoreOmdStripHeader));
            CoreOmdVertexPacket *base_verts = (CoreOmdVertexPacket *)(base_cursor + sizeof(CoreOmdStripHeader));
            s32 vert_count = ((s32)(strip->tag_word & CORE_OMD_STRIP_QWC_MASK) - 5) / 4;
            s32 vert_idx;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                sceVu0FVECTOR sq_pos;
                s32 wave_offset;

                Vector_MultiplyComponents(sq_pos, &verts[vert_idx], &verts[vert_idx]);
                wave_offset = (s32)(((sq_pos[0] + sq_pos[2]) / 180000.0f) * 2048.0f);
                verts[vert_idx].normal[1] =
                    base_verts[vert_idx].normal[1] * (sin_cos_table[phase_base + wave_offset] * amplitude);
            }

            packet_cursor = (u8 *)&verts[vert_count] + 0x10;
            base_cursor = (u8 *)&base_verts[vert_count] + 0x10;
            strip_count--;
        } while (strip_count != 0);
    }
}

void core_set_omd_packet_color(CoreOmdEffectModel *model, u8 *packet_data, void *color) {
    u8 *packet_cursor = packet_data;
    s32 mesh_idx;

    if (model->mesh_count == 0) {
        return;
    }

    for (mesh_idx = 0; mesh_idx < (s32)model->mesh_count; mesh_idx++) {
        u16 strip_count;

        packet_cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;

        do {
            CoreOmdStripHeader *strip = (CoreOmdStripHeader *)packet_cursor;
            CoreOmdVertexPacket *verts = (CoreOmdVertexPacket *)(packet_cursor + sizeof(CoreOmdStripHeader));
            s32 vert_count = ((s32)(strip->tag_word & CORE_OMD_STRIP_QWC_MASK) - 5) / 4;
            s32 vert_idx;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                Vector_Copy(verts[vert_idx].color, color);
            }

            packet_cursor = (u8 *)&verts[vert_count] + 0x10;
            strip_count--;
        } while (strip_count != 0);
    }
}
