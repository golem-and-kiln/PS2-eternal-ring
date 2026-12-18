/* OMD packet vertex modifiers, HMD blend state toggles, and GS VRAM local copy helpers. */
#ifndef ER_CORE_MODEL_PACKET_VRAM_H
#define ER_CORE_MODEL_PACKET_VRAM_H

#include "common.h"

#define GS_VRAM_COPY_TRXPOS_DIR_REVERSE 0x3ULL
#define GS_VRAM_COPY_TRXPOS_DIR_SHIFT   59
#define GS_VRAM_COPY_TRXDIR_LOCAL       2
#define OMD_STRIP_QWC_MASK              0xEFFFFFFF
#define HMD_BLEND_WEIGHT_ON             0xFF

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u16 strip_count; /* 0x0A */
    u32 pad_0C;      /* 0x0C */
} OmdMeshSlot;       /* 0x10 */

typedef struct {
    s32 tag_word;    /* 0x00 */
    u8 pad_04[0x7C]; /* 0x04 */
} OmdStripHeader;    /* 0x80 */

typedef struct {
    f32 base[4];     /* 0x00 */
    u8 pad_10[0x10]; /* 0x10 */
    f32 coord_u;     /* 0x20 */
    f32 coord_v;     /* 0x24 */
    u8 pad_28[0x08]; /* 0x28 */
    f32 color[4];    /* 0x30 */
} OmdVertexPacket;   /* 0x40 */

typedef struct {
    u32 spr_offset;  /* 0x00 */
    s32 blend_a;     /* 0x04 */
    s32 blend_b;     /* 0x08 */
    s32 blend_timer; /* 0x0C */
} HmdBlendItem;      /* 0x10 */

typedef struct {
    u16 item_count;  /* 0x00 */
    u8 pad_02[0x1E]; /* 0x02 */
} HmdBlendGroup;     /* 0x20 */

typedef struct {
    u32 group_count; /* 0x00 */
    u8 *groups_ptr;  /* 0x04 */
    u8 *tail_ptr;    /* 0x08 */
    u32 tail_count;  /* 0x0C */
} HmdBlendPack;

typedef struct {
    u8 pad_00[0x06];        /* 0x00 */
    u16 mesh_count;         /* 0x06 */
    u8 pad_08[0xE8];        /* 0x08 */
    OmdMeshSlot *omd_slots; /* 0xF0 */
    u32 pad_F4;             /* 0xF4 */
    HmdBlendPack *hmd_data; /* 0xF8 */
} ModelPacketWork;

extern u32 gs_vram_copy_reverse_packet[];
extern u32 gs_vram_copy_forward_packet[];

extern void GifDma_SendChainWithTag(u32 addr, u32 qwc);

void core_set_omd_mesh_vertex_color(ModelPacketWork *model, u8 *packet_data, s32 target_mesh, void *color);
void core_scale_omd_packet_vertices(ModelPacketWork *model, u8 *packet_data, void *color_scale);
void core_swap_omd_packet_uv(ModelPacketWork *model, u8 *packet_data);
void core_toggle_hmd_blend_weights(ModelPacketWork *model);
void core_set_hmd_blend_primary(ModelPacketWork *model);
void core_set_hmd_blend_secondary(ModelPacketWork *model);
void core_gs_vram_copy_reverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y,
                               s32 width, s32 height, s32 dbp, s32 dbw, s32 dpsm,
                               s32 dst_x, s32 dst_y);
void core_gs_vram_copy_forward(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y,
                               s32 width, s32 height, s32 dbp, s32 dbw, s32 dpsm,
                               s32 dst_x, s32 dst_y);

#endif
