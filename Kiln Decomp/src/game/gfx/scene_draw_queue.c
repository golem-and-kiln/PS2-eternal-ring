/* Scene draw-queue passes, OMD part matrix binding, point/flash lighting, and screen overlays. */
#include "common.h"
#include "core/game.h"
#include "gfx/gs_state.h"
#include "gfx/model_matrix.h"
#include "gfx/scene_draw_queue.h"
#include "gfx/spr_prim_draw.h"
#include "gfx/sprite_draw.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <libvu0.h>
#include <math.h>

extern void core_draw_flat_screen_prim(s32 *color, SpriteVertex *verts, u32 prim);

static s32 gfx_resolve_omd_part_slot(const ModelInstance *model, s32 part_idx, u16 *out_slot) {
    if ((model->render_flags & 1U) != 0U) {
        ModelAnimState *anim = model->anim;
        u16 mapped = anim->tracks[anim->active_slot][part_idx].part_index;

        if (mapped == 0xFFFFU) {
            return 0;
        }
        *out_slot = mapped;
        return 1;
    }
    *out_slot = (u16)part_idx;
    return 1;
}

static void gfx_prepare_queue_entry_model(GfxDrawQueueEntry *entry) {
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

void gfx_bind_linked_omd_part_matrices(ModelInstance *model) {
    ModelInstance *linked = model->linked_model;
    s32 part_count = (s32)model->part_count;
    u8 *packet_base = linked->omd_packet_end - ((s32)linked->mesh_count * 0x60 + 0x10);
    s32 i;

    for (i = 0; i < part_count; i++) {
        u16 slot_idx;
        void **slot_ptr;

        if (gfx_resolve_omd_part_slot(model, i, &slot_idx) == 0) {
            continue;
        }
        slot_ptr = (void **)(packet_base + linked->omd_slots[slot_idx].offset);
        *slot_ptr = &model->part_nodes[i];
    }
}

void gfx_bind_sub_omd_part_matrices(ModelInstance *model) {
    s32 part_count = (s32)model->part_count;
    u8 *packet_base = model->sub_packet_end - ((s32)model->mesh_count * 0x60 + 0x10);
    s32 i;

    for (i = 0; i < part_count; i++) {
        u16 slot_idx;
        ModelPartNode *part_node;
        void **slot_ptr;

        if (gfx_resolve_omd_part_slot(model, i, &slot_idx) == 0) {
            continue;
        }
        part_node = &model->part_nodes[i];
        slot_ptr = (void **)(packet_base + model->sub_omd_slots[slot_idx].offset);
        *slot_ptr = (part_node->hidden != 0U) ? (void *)&gfx_zero_matrix : (void *)part_node;
    }
}

void gfx_bind_alt_omd_part_matrices(ModelInstance *model) {
    s32 part_count = (s32)model->part_count;
    u8 *packet_base = model->alt_packet_end - ((s32)model->mesh_count * 0x60 + 0x10);
    s32 i;

    for (i = 0; i < part_count; i++) {
        u16 slot_idx;
        void **slot_ptr;

        if (gfx_resolve_omd_part_slot(model, i, &slot_idx) == 0) {
            continue;
        }
        slot_ptr = (void **)(packet_base + model->omd_slots[slot_idx].offset);
        *slot_ptr = &model->part_nodes[i];
    }
}

void gfx_build_model_light_matrices(ModelInstance *model, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color) {
    s32 axis;

    if ((model->flags & 0x8U) != 0U) {
        sceVu0FVECTOR delta;
        sceVu0FMATRIX light_mat;
        f32 dist;
        f32 attenuation;
        f32 weight;

        Vector_Subtract(delta, model->point_light->pos, model->pos);
        dist = sqrtf((delta[0] * delta[0]) + (delta[1] * delta[1]) + (delta[2] * delta[2]));
        for (axis = 0; axis < 3; axis++) {
            delta[axis] = (delta[axis] < gfx_neg_zero) ? (-delta[axis] * delta[axis]) : (delta[axis] * delta[axis]);
        }
        Vector_Normalize(delta, delta);
        sceVu0CopyMatrix(light_mat, model_light_dir_matrix);

        attenuation = dist / model->point_light->pos[3];
        if (attenuation > 1.0f) {
            attenuation = 1.0f;
        }
        weight = 1.0f - attenuation;
        Vector_Scale(delta, delta, weight);

        for (axis = 0; axis < 3; axis++) {
            light_mat[axis][0] += delta[axis];
            light_mat[axis][1] += delta[axis];
            light_mat[axis][2] += delta[axis];
        }

        sceVu0RotMatrixX(out_light, identity_matrix, WRAP_ANGLE(model->rot[0]));
        sceVu0RotMatrixY(out_light, out_light, WRAP_ANGLE(model->rot[1]));
        sceVu0RotMatrixZ(out_light, out_light, WRAP_ANGLE(model->rot[2]));
        Matrix_Multiply(out_light, light_mat, out_light);

        for (axis = 0; axis < 3; axis++) {
            Vector_Scale(out_light[axis], out_light[axis], 1.0f / model->scale[axis]);
        }

        Vector_Scale(delta, model->point_light->color, weight);
        sceVu0CopyMatrix(out_color, entity_color_matrix);
        for (axis = 0; axis < 3; axis++) {
            Vector_Add(out_color[axis], out_color[axis], delta);
        }
        return;
    }

    if (model->flash_timer != 0) {
        f32 flash_blend = (f32)model->flash_timer * 0.03125f;
        f32 inv_blend = 1.0f - flash_blend;

        sceVu0CopyMatrix(out_light, model_light_dir_matrix);
        for (axis = 0; axis < 3; axis++) {
            Vector_Scale(out_light[axis], out_light[axis], 1.0f / model->scale[axis]);
        }
        for (axis = 0; axis < 3; axis++) {
            out_color[axis][0] = (entity_color_matrix[axis][0] * inv_blend) + flash_blend;
            out_color[axis][1] = entity_color_matrix[axis][1] * inv_blend;
            out_color[axis][2] = entity_color_matrix[axis][2] * inv_blend;
            out_color[axis][3] = entity_color_matrix[axis][3];
        }
        Vector_Copy(out_color[3], entity_color_matrix[3]);
        return;
    }

    sceVu0CopyMatrix(out_light, model_light_dir_matrix);
    for (axis = 0; axis < 3; axis++) {
        sceVu0DivVectorXYZ(out_light[axis], out_light[axis], model->scale[axis]);
    }
    sceVu0CopyMatrix(out_color, entity_color_matrix);
}

void gfx_draw_interlaced_screen_quad(void) {
    s32 color[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];
    u64 tex0;

    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x40;

    tex0 = ((game_frame_counter & 1U) != 0U) ? 0x8007FF86280288C0ULL : 0x8007FF8628028000ULL;

    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x78FC;
    verts[0].pos_z = 0x10;
    verts[0].pad = 0;

    verts[1].pos_x = 0x93F0;
    verts[1].pos_y = 0x86FC;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.625f;
    tex_uv[3] = 0.875f;

    gfx_draw_textured_sprite(color, verts, tex0, tex_uv, 0x302B4000U);
    sceGsSyncPath(0, 0);
}

void gfx_draw_letterbox_bars(s32 top_height, s32 bottom_height) {
    s32 color[4];
    SpriteVertex verts[2];

    color[0] = 0;
    color[1] = 0;
    color[2] = 0;
    color[3] = 0;

    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x7900;
    verts[0].pos_z = 0xFFFFFF;
    verts[0].pad = 0;

    verts[1].pos_x = 0x9400;
    verts[1].pos_y = (top_height + 0x790) * 16;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;

    core_draw_flat_screen_prim(color, verts, 0x20034000U);

    verts[0].pos_y = (0x870 - bottom_height) * 16;
    verts[1].pos_y = 0x8700;

    core_draw_flat_screen_prim(color, verts, 0x20034000U);
}

void gfx_render_scene_draw_queue(void) {
    GfxDrawQueueEntry *queue_entry;
    s32 i;
    s32 part_idx;

    GsState_SetFogColor(0, 0, 0);
    gfx_draw_queue_count = 0;
    queue_entry = memory_work_buf_primary;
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

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) != 0U || (entry->flags & GFX_QUEUE_FLAG_PASS1) == 0U) {
            continue;
        }
        gfx_prepare_queue_entry_model(entry);
        model = entry->model;
        if ((model->render_flags & 1U) != 0U) {
            for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
                core_propagate_part_matrix(&model->part_nodes[part_idx]);
            }
            for (part_idx = 0; part_idx < (s32)model->part_count; part_idx++) {
                Matrix_Multiply(model->part_nodes[part_idx].mat, model->world_mat, model->part_nodes[part_idx].mat);
            }
            core_render_vu0_model_ctx2(model, 0);
        } else {
            gfx_draw_model_strips_opaque(model, entry->color);
        }
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }

    gfx_set_gs_test(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);

    for (i = 0; i < gfx_draw_queue_count; i++) {
        GfxDrawQueueEntry *entry = gfx_draw_queue_ptrs[i];

        if ((entry->flags & GFX_QUEUE_FLAG_SPRITE) != 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS4) != 0U ||
            (entry->flags & GFX_QUEUE_FLAG_PASS1) != 0U) {
            continue;
        }
        gfx_prepare_queue_entry_model(entry);
        gfx_draw_model_strips(entry->model, entry->color);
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
        Vector_ToInt(sprite_color, entry->color);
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
        gfx_prepare_queue_entry_model(entry);
        gfx_draw_model_strips(entry->model, entry->color);
        if (entry->persist == 0) {
            entry->active = 0;
        }
    }
}
