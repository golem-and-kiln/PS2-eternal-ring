/* Stage model scroll phase updates and alternate pass rendering. */
#include "common.h"
#include "core/game_sys.h"

void stage_model_step_scroll_phase(StageModelInstance *model) {
    u32 phase;

    phase = game_frame_counter % 80U;
    if (phase == 0x0F) {
        model->color_a[3] += 8.0f;
    } else if (phase == 0x11) {
        model->color_a[3] -= 22.0f;
    } else if (phase == 0x18) {
        model->color_a[3] += 16.0f;
    } else if (phase == 0x1A) {
        model->color_a[3] -= 16.0f;
    } else if (phase == 0x28) {
        model->color_a[3] += 22.0f;
    } else if (phase == 0x2A) {
        model->color_a[3] -= 8.0f;
    } else if (phase == 0x2C) {
        model->color_a[3] += 16.0f;
    } else if (phase == 0x2E) {
        model->color_a[3] -= 16.0f;
    } else if (phase == 0x37) {
        model->color_a[3] += 8.0f;
    } else if (phase == 0x39) {
        model->color_a[3] -= 22.0f;
    } else if (phase == 0x3C) {
        model->color_a[3] += 22.0f;
    } else if (phase == 0x3E) {
        model->color_a[3] -= 8.0f;
    } else if (phase == 0x40) {
        model->color_a[3] += 16.0f;
    } else if (phase == 0x42) {
        model->color_a[3] -= 16.0f;
    } else if (phase == 0x46) {
        model->color_a[3] += 36.0f;
    } else if (phase == 0x48) {
        model->color_a[3] -= 36.0f;
    } else if (phase == 0x4A) {
        model->color_a[3] += 24.0f;
    } else if (phase == 0x4C) {
        model->color_a[3] -= 24.0f;
    }
}

void stage_model_wave_scroll_phase(StageModelInstance *model) {
    model->color_a[3] += sin_cos_table[(game_frame_counter & 0x3F) << 6] * 4.0f;
}

void stage_model_draw_alt_pass(StageModelInstance *model) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    sceVu0FMATRIX view_mat;

    sceVu0CopyMatrix(view_mat, world_view_matrix);
    view_mat[3][2] += 5000.0f;
    LightMatrix_BuildScaled(model, light_mat, color_mat);
    gfx_bind_alt_omd_part_matrices(model);
    sceGsSyncPath(0, 0);
    game_loop_a_send_vif1_light_packet(model->alt_packet_end, &view_mat, light_mat, color_mat);
}
