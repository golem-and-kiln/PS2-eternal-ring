/* OMD packet vertex color/UV modifiers, HMD blend state toggles, and GS VRAM local copy helpers. */
#include "common.h"
#include "core/model_packet_vram.h"
#include "eeregs.h"
#include "gfx/gs.h"
#include "math/vu0.h"

void core_set_omd_mesh_vertex_color(ModelPacketWork *model, u8 *packet_data, s32 target_mesh, void *color) {
    u8 *cursor;
    s32 mesh_idx;
    s32 strip_count;
    s32 vert_count;
    s32 vert_idx;

    cursor = packet_data;
    if (model->mesh_count == 0) {
        return;
    }

    mesh_idx = 0;
    do {
        cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;
        if (mesh_idx == target_mesh) {
            do {
                OmdStripHeader *strip = (OmdStripHeader *)cursor;
                OmdVertexPacket *verts = (OmdVertexPacket *)(cursor + sizeof(OmdStripHeader));

                vert_count = ((s32)(strip->tag_word & OMD_STRIP_QWC_MASK) - 5) / 4;
                for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                    Vector_Copy(verts[vert_idx].color, color);
                }
                cursor = (u8 *)&verts[vert_count] + 0x10;
                strip_count--;
            } while (strip_count != 0);
        } else {
            do {
                OmdStripHeader *strip = (OmdStripHeader *)cursor;

                vert_count = ((s32)(strip->tag_word & OMD_STRIP_QWC_MASK) - 5) / 4;
                cursor += sizeof(OmdStripHeader) + (vert_count * sizeof(OmdVertexPacket)) + 0x10;
                strip_count--;
            } while (strip_count != 0);
        }
        mesh_idx++;
    } while (mesh_idx < (s32)model->mesh_count);
}

void core_scale_omd_packet_vertices(ModelPacketWork *model, u8 *packet_data, void *color_scale) {
    f32 tint_scale[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 scaled_delta[4];
    u8 *cursor;
    s32 mesh_idx;
    s32 strip_count;
    s32 vert_count;
    s32 vert_idx;

    Vector_Subtract(tint_scale, tint_scale, color_scale);
    Vector_Add(tint_scale, tint_scale, tint_scale);

    cursor = packet_data;
    if (model->mesh_count == 0) {
        return;
    }

    mesh_idx = 0;
    do {
        cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;
        do {
            OmdStripHeader *strip = (OmdStripHeader *)cursor;
            OmdVertexPacket *verts = (OmdVertexPacket *)(cursor + sizeof(OmdStripHeader));

            vert_count = ((s32)(strip->tag_word & OMD_STRIP_QWC_MASK) - 5) / 4;
            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                Vector_MultiplyComponents(scaled_delta, verts[vert_idx].base, tint_scale);
                Vector_Add(verts[vert_idx].base, verts[vert_idx].base, scaled_delta);
            }
            cursor = (u8 *)&verts[vert_count] + 0x10;
            strip_count--;
        } while (strip_count != 0);
        mesh_idx++;
    } while (mesh_idx < (s32)model->mesh_count);
}

void core_swap_omd_packet_uv(ModelPacketWork *model, u8 *packet_data) {
    u8 *cursor;
    s32 mesh_idx;
    s32 strip_count;
    s32 vert_count;
    s32 vert_idx;

    cursor = packet_data;
    if (model->mesh_count == 0) {
        return;
    }

    mesh_idx = 0;
    do {
        cursor += 0x30;
        strip_count = model->omd_slots[mesh_idx].strip_count;
        do {
            OmdStripHeader *strip = (OmdStripHeader *)cursor;
            OmdVertexPacket *verts = (OmdVertexPacket *)(cursor + sizeof(OmdStripHeader));

            vert_count = ((s32)(strip->tag_word & OMD_STRIP_QWC_MASK) - 5) / 4;
            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                f32 swap_coord = verts[vert_idx].coord_v;

                verts[vert_idx].coord_v = verts[vert_idx].coord_u;
                verts[vert_idx].coord_u = swap_coord;
            }
            cursor = (u8 *)&verts[vert_count] + 0x10;
            strip_count--;
        } while (strip_count != 0);
        mesh_idx++;
    } while (mesh_idx < (s32)model->mesh_count);
}

void core_toggle_hmd_blend_weights(ModelPacketWork *model) {
    HmdBlendPack *hmd = model->hmd_data;
    u8 *cursor = hmd->groups_ptr;
    u32 group_idx;

    for (group_idx = 0; group_idx < hmd->group_count; group_idx++) {
        HmdBlendGroup *group = (HmdBlendGroup *)cursor;
        HmdBlendItem *items = (HmdBlendItem *)(cursor + sizeof(HmdBlendGroup));
        u16 item_idx;

        for (item_idx = 0; item_idx < group->item_count; item_idx++) {
            if (items[item_idx].blend_a == HMD_BLEND_WEIGHT_ON) {
                items[item_idx].blend_a = 0;
                items[item_idx].blend_b = HMD_BLEND_WEIGHT_ON;
                items[item_idx].blend_timer = 0;
            } else if (items[item_idx].blend_b == HMD_BLEND_WEIGHT_ON) {
                items[item_idx].blend_a = HMD_BLEND_WEIGHT_ON;
                items[item_idx].blend_b = 0;
                items[item_idx].blend_timer = 0;
            }
        }
        cursor = (u8 *)&items[group->item_count];
    }
}

void core_set_hmd_blend_primary(ModelPacketWork *model) {
    HmdBlendPack *hmd = model->hmd_data;
    u8 *cursor = hmd->groups_ptr;
    u32 group_idx;

    for (group_idx = 0; group_idx < hmd->group_count; group_idx++) {
        HmdBlendGroup *group = (HmdBlendGroup *)cursor;
        HmdBlendItem *items = (HmdBlendItem *)(cursor + sizeof(HmdBlendGroup));
        u16 item_idx;

        for (item_idx = 0; item_idx < group->item_count; item_idx++) {
            items[item_idx].blend_a = HMD_BLEND_WEIGHT_ON;
            items[item_idx].blend_b = 0;
            items[item_idx].blend_timer = 0;
        }
        cursor = (u8 *)&items[group->item_count];
    }
}

void core_set_hmd_blend_secondary(ModelPacketWork *model) {
    HmdBlendPack *hmd = model->hmd_data;
    u8 *cursor = hmd->groups_ptr;
    u32 group_idx;

    for (group_idx = 0; group_idx < hmd->group_count; group_idx++) {
        HmdBlendGroup *group = (HmdBlendGroup *)cursor;
        HmdBlendItem *items = (HmdBlendItem *)(cursor + sizeof(HmdBlendGroup));
        u16 item_idx;

        for (item_idx = 0; item_idx < group->item_count; item_idx++) {
            items[item_idx].blend_a = 0;
            items[item_idx].blend_b = HMD_BLEND_WEIGHT_ON;
            items[item_idx].blend_timer = 0;
        }
        cursor = (u8 *)&items[group->item_count];
    }
}

void core_gs_vram_copy_reverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y,
                               s32 width, s32 height, s32 dbp, s32 dbw, s32 dpsm,
                               s32 dst_x, s32 dst_y) {
    u32 *cursor = gs_vram_copy_reverse_packet;
    GsAdPair *pairs;

    *cursor++ = 0x8004;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    pairs = (GsAdPair *)cursor;
    pairs[0].data = (u64)(u32)sbp | ((u64)(u32)sbw << 16) | ((u64)(u32)spsm << 24) |
                    ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)dpsm << 56);
    pairs[0].reg = GS_REG_BITBLTBUF;
    pairs[1].data = (u64)(u32)src_x | ((u64)(u32)src_y << 16) | ((u64)(u32)dst_x << 32) |
                    ((u64)(u32)dst_y << 48) | (GS_VRAM_COPY_TRXPOS_DIR_REVERSE << GS_VRAM_COPY_TRXPOS_DIR_SHIFT);
    pairs[1].reg = GS_REG_TRXPOS;
    pairs[2].data = (u64)(u32)width | ((u64)(u32)height << 32);
    pairs[2].reg = GS_REG_TRXREG;
    pairs[3].data = GS_VRAM_COPY_TRXDIR_LOCAL;
    pairs[3].reg = GS_REG_TRXDIR;
    pairs += 4;
    GifDma_SendChainWithTag((u32)(u64)gs_vram_copy_reverse_packet,
                            (u32)(((u32 *)pairs - gs_vram_copy_reverse_packet) / 4));
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void core_gs_vram_copy_forward(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y,
                               s32 width, s32 height, s32 dbp, s32 dbw, s32 dpsm,
                               s32 dst_x, s32 dst_y) {
    u32 *cursor = gs_vram_copy_forward_packet;
    GsAdPair *pairs;

    *cursor++ = 0x8004;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    pairs = (GsAdPair *)cursor;
    pairs[0].data = (u64)(u32)sbp | ((u64)(u32)sbw << 16) | ((u64)(u32)spsm << 24) |
                    ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)dpsm << 56);
    pairs[0].reg = GS_REG_BITBLTBUF;
    pairs[1].data = (u64)(u32)src_x | ((u64)(u32)src_y << 16) | ((u64)(u32)dst_x << 32) |
                    ((u64)(u32)dst_y << 48);
    pairs[1].reg = GS_REG_TRXPOS;
    pairs[2].data = (u64)(u32)width | ((u64)(u32)height << 32);
    pairs[2].reg = GS_REG_TRXREG;
    pairs[3].data = GS_VRAM_COPY_TRXDIR_LOCAL;
    pairs[3].reg = GS_REG_TRXDIR;
    pairs += 4;
    GifDma_SendChainWithTag((u32)(u64)gs_vram_copy_forward_packet,
                            (u32)(((u32 *)pairs - gs_vram_copy_forward_packet) / 4));
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}
