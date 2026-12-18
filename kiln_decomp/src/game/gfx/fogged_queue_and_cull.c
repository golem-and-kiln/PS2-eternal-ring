/* Fogged scene draw-queue passes, VRAM framebuffer backup/restore, and model frustum culling. */
#include "common.h"
#include "eeregs.h"
#include "gfx/fogged_queue_and_cull.h"
#include "gfx/fog_sky_strip_draw.h"
#include "gfx/gs_state.h"
#include "gfx/model_matrix.h"
#include "gfx/scene_draw_queue.h"
#include "gfx/spr_prim_draw.h"
#include "gfx/sprite_draw.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <libvu0.h>

static const GfxFrustumCullProfile gfx_stage_frustum_profile = {
    3240000.0f,
    0x4000,
    0xC000,
    0,
    0xC000,
    0,
    0x10000,
};

static const GfxFrustumCullProfile gfx_prop_frustum_profile = {
    5760000.0f,
    0x4000,
    0xC000,
    0x4000,
    0xC000,
    -0x4000,
    0x14000,
};

static void gfx_prepare_fogged_queue_model(GfxDrawQueueEntry *entry) {
    ModelInstance *model = entry->model;
    s32 part_idx;

    if (entry->billboard != 0U) {
        ModelXform_BuildBillboardViewMatrix(model, entry->pos, entry->rot, entry->scale);
    } else if ((entry->flags & GFX_QUEUE_FLAG_ZYX_ORDER) != 0U) {
        ModelXform_BuildZyxViewMatrix(model, entry->pos, entry->rot, entry->scale);
    } else {
        ModelXform_BuildXyzViewMatrix(model, entry->pos, entry->rot, entry->scale);
    }

    for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
        ModelXform_BuildPartMatrix(model, &model->part_nodes[part_idx], model->part_nodes[part_idx].mat);
    }
}

static void gfx_copy_framebuffer_tiles(s32 src_bp, s32 dst_bp) {
    s32 tile_col;
    s32 tile_row;

    for (tile_col = 0; tile_col < GFX_FB_TILE_COLS; tile_col++) {
        s32 pixel_x = tile_col * GFX_FB_TILE_W;

        for (tile_row = 0; tile_row < GFX_FB_TILE_ROWS; tile_row++) {
            s32 pixel_y = tile_row * GFX_FB_TILE_H;

            core_gs_vram_copy_reverse(src_bp, GFX_FB_BUF_WIDTH, 0, pixel_x, pixel_y,
                              GFX_FB_TILE_W, GFX_FB_TILE_H,
                              dst_bp, GFX_FB_BUF_WIDTH, 0, pixel_x, pixel_y);
        }
    }
}

static s32 gfx_is_projected_vert_culled(const GfxSprProjVertex *proj) {
    return ((u32)(proj->screen_x - 0x6C00) >= 0x2801U) ||
           (proj->screen_y < 0x7880) ||
           (proj->screen_y > 0x8780) ||
           ((s32)proj->screen_z > 0xFFFFFF);
}

static s32 gfx_cull_model_by_frustum(ModelInstance *model, const GfxFrustumCullProfile *profile) {
    f32 delta_x = game_camera.pos[0] - model->pos[0];
    f32 delta_z;
    f32 delta_y;
    f32 dist_xz_sq;
    f32 (*spr_mat)[4] = GFX_CULL_SPR_MATRIX;
    f32 eye_z;

    if (delta_x <= 0.0f) {
        delta_x = -delta_x;
    }
    if (delta_x > stage_cull_distance) {
        model->flags |= 2U;
        return 1;
    }

    delta_z = game_camera.pos[2] - model->pos[2];
    if (delta_z <= 0.0f) {
        delta_z = -delta_z;
    }
    if (delta_z > stage_cull_distance) {
        model->flags |= 2U;
        return 1;
    }

    model->flags &= 0xFFFDU;
    Matrix_Multiply(spr_mat, camera_eye_view_matrix, model->world_mat);
    eye_z = spr_mat[3][2];
    if (eye_z > GFX_CULL_EYE_Z_MAX) {
        return 1;
    }
    if (eye_z > GFX_CULL_EYE_Z_MID) {
        f32 eye_x = spr_mat[3][0];

        if (eye_x < -GFX_CULL_EYE_X_LIMIT || eye_x > GFX_CULL_EYE_X_LIMIT) {
            return 1;
        }
    }

    dist_xz_sq = (delta_x * delta_x) + (delta_z * delta_z);
    if (dist_xz_sq > GFX_CULL_DIST_XZ_SQ_MID) {
        s32 proj_screen[4];

        Vu0_SetModelMatrix(model->pos, proj_screen);
        if (dist_xz_sq < GFX_CULL_DIST_XZ_SQ_NEAR) {
            if (proj_screen[1] > 0x18000 || proj_screen[1] < -0x8000 ||
                proj_screen[0] > 0x18000 || proj_screen[0] < -0x8000) {
                return 1;
            }
        } else if (dist_xz_sq > profile->far_dist_sq) {
            if (proj_screen[1] > profile->far_max_y || proj_screen[1] < profile->far_min_y ||
                proj_screen[0] > profile->far_max_x || proj_screen[0] < profile->far_min_x) {
                return 1;
            }
        } else {
            if (proj_screen[1] > profile->mid_max || proj_screen[1] < profile->mid_min ||
                proj_screen[0] > profile->mid_max || proj_screen[0] < profile->mid_min) {
                return 1;
            }
        }
    }

    delta_y = game_camera.pos[1] - model->pos[1];
    if (dist_xz_sq + (delta_y * delta_y) >= stage_cull_distance_sq) {
        return 1;
    }
    return 0;
}

void gfx_render_fogged_scene_draw_queue(void) {
    GfxDrawQueueEntry *queue_entry = memory_work_buf_primary;
    s32 i;
    s32 part_idx;

    gfx_draw_queue_count = 0;
    for (i = 0; i < GFX_DRAW_QUEUE_CAPACITY; i++) {
        if (queue_entry->active != 0) {
            gfx_draw_queue_ptrs[gfx_draw_queue_count] = queue_entry;
            gfx_draw_queue_count += 1;
        }
        queue_entry += 1;
    }

    gfx_set_gs_test(1, 2, 0xFF, 0, 0, 0, 1, 3, 2);
    gfx_spr_cached_tex0 = 0ULL;

    for (i = 0; i < gfx_draw_queue_count; i++) {
        GfxDrawQueueEntry *entry = gfx_draw_queue_ptrs[i];
        ModelInstance *model;
        s32 submitted_omd = FALSE;

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) != 0U || (entry->flags & GFX_QUEUE_FLAG_PASS1) == 0U) {
            continue;
        }
        gfx_prepare_fogged_queue_model(entry);
        model = entry->model;
        if ((model->render_flags & 1U) != 0U) {
            for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
                core_propagate_part_matrix(&model->part_nodes[part_idx]);
            }
            if ((model->render_flags & 1U) != 0U) {
                for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
                    Matrix_Multiply(model->part_nodes[part_idx].mat, model->world_mat,
                                    model->part_nodes[part_idx].mat);
                }
                core_render_vu0_model_ctx2(model, 0);
                submitted_omd = TRUE;
            }
        }
        if (!submitted_omd) {
            gfx_draw_fogged_model_strips_opaque(model, entry->color);
        }
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }

    GsState_SetFogColor(0, 0, 0);
    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);

    for (i = 0; i < gfx_draw_queue_count; i++) {
        GfxDrawQueueEntry *entry = gfx_draw_queue_ptrs[i];

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) != 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS4) != 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS1) != 0U) {
            continue;
        }
        gfx_prepare_fogged_queue_model(entry);
        gfx_draw_fogged_model_strips(entry->model, entry->color);
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }

    for (i = 0; i < gfx_draw_queue_count; i++) {
        GfxDrawQueueEntry *entry = gfx_draw_queue_ptrs[i];
        s32 sprite_color[4];
        SpriteVertex sprite_verts[2];

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) == 0U) {
            continue;
        }
        Vector_ToInt(sprite_color, entry->color);
        Vector_ToInt(&sprite_verts[0], entry->pos);
        Vector_ToInt(&sprite_verts[1], entry->rot);
        core_draw_tex_sprite_ctx2(sprite_color, sprite_verts, entry->tex0, entry->tex_uv, 0x312B4000U);
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }

    gfx_set_gs_alpha(2, 0, 0, 1, 0, 2);

    for (i = 0; i < gfx_draw_queue_count; i++) {
        GfxDrawQueueEntry *entry = gfx_draw_queue_ptrs[i];

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) != 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS4) == 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS1) != 0U) {
            continue;
        }
        gfx_prepare_fogged_queue_model(entry);
        gfx_draw_fogged_model_strips(entry->model, entry->color);
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }
}

void gfx_backup_framebuffer_vram(void) {
    s32 src_bp = (context1_buffer_half != 0) ? GFX_FB_SECONDARY_VRAM_ADDR : GFX_FB_PRIMARY_VRAM_ADDR;

    sceGsSyncPath(0, 0);
    gfx_copy_framebuffer_tiles(src_bp, GFX_FB_BACKUP_VRAM_ADDR);
    sceGsSyncPath(0, 0);
}

void gfx_restore_framebuffer_vram(void) {
    s32 dst_bp = (context1_buffer_half != 0) ? GFX_FB_SECONDARY_VRAM_ADDR : GFX_FB_PRIMARY_VRAM_ADDR;

    sceGsSyncPath(0, 0);
    gfx_copy_framebuffer_tiles(GFX_FB_BACKUP_VRAM_ADDR, dst_bp);
    sceGsSyncPath(0, 0);
}

s32 gfx_cull_model_vmd_bounds(ModelInstance *model) {
    GfxSprProjVertex *spr_proj = GFX_CULL_SPR_PROJ_VERTS;
    sceVu0FVECTOR *verts = (sceVu0FVECTOR *)model->vmd_data;
    u32 vmd_count = model->vmd_count;
    u32 triple_count = vmd_count / 3U;
    u32 rem_count = vmd_count % 3U;
    s32 clipped_count = 0;
    u32 idx;

    Vu0_LoadMatrix(model->view_mat);

    for (idx = 0U; idx < triple_count; idx++) {
        Vu0_ProjectToScreen3(&spr_proj[0], &spr_proj[1], &spr_proj[2],
                             &verts[0], &verts[1], &verts[2]);
        clipped_count += gfx_is_projected_vert_culled(&spr_proj[0]);
        clipped_count += gfx_is_projected_vert_culled(&spr_proj[1]);
        clipped_count += gfx_is_projected_vert_culled(&spr_proj[2]);
        verts += 3;
    }

    for (idx = 0U; idx < rem_count; idx++) {
        Vu0_ProjectToScreen(&spr_proj[0], verts);
        clipped_count += gfx_is_projected_vert_culled(&spr_proj[0]);
        verts += 1;
    }

    return clipped_count == (s32)vmd_count;
}

s32 gfx_cull_stage_model_frustum(ModelInstance *model) {
    return gfx_cull_model_by_frustum(model, &gfx_stage_frustum_profile);
}

s32 gfx_cull_prop_model_frustum(ModelInstance *model) {
    return gfx_cull_model_by_frustum(model, &gfx_prop_frustum_profile);
}
