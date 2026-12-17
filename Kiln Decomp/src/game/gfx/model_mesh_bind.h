/* Model TP2/OMD/OP2/HMD mesh stream binding, VRAM texture bank sync, and SPR triangle draw. */
#ifndef ER_GFX_MODEL_MESH_BIND_H
#define ER_GFX_MODEL_MESH_BIND_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_load.h"
#include "gfx/sprite_draw.h"

#define GFX_HMD_SPR_PTR_BASE (EE_SPR_BASE + 0x100)
#define GFX_SPR_WORK ((GfxSprWork *)EE_SPR_BASE)

typedef struct {
    u8 pad00[8];    /* 0x00 */
    u16 part_count; /* 0x08 */
    u8 pad0A[6];    /* 0x0A */
} GfxModelPackHeader;

typedef struct {
    u16 entry_count; /* 0x00 */
    u8 pad02[0x1E];  /* 0x02 */
} GfxHmdGroupHeader;

typedef struct {
    u32 spr_addr; /* 0x00 */
    u32 pad04[3]; /* 0x04 */
} GfxHmdGroupEntry;

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} GfxSprGifTag;

typedef struct {
    u8 pad00[0x90];            /* 0x00 */
    GfxSprGifTag prim_tag;     /* 0x90 */
    GfxSprGifTag tex_setup_tag;/* 0xA0 */
    GfxSprGifTag tex_clut_tag; /* 0xB0 */
    u8 padC0[0x14];            /* 0xC0 */
    ModelPartDef *active_part; /* 0xD4 */
    u8 padD8[0x0C];            /* 0xD8 */
    u8 *pkt_cursor;            /* 0xE4 */
} GfxSprWork;

typedef struct {
    f32 st_s;   /* 0x00 */
    f32 st_t;   /* 0x04 */
    f32 st_q;   /* 0x08 */
    u32 st_pad; /* 0x0C */
    s32 rgba_r; /* 0x10 */
    s32 rgba_g; /* 0x14 */
    s32 rgba_b; /* 0x18 */
    s32 rgba_a; /* 0x1C */
    s32 xyz_x;  /* 0x20 */
    s32 xyz_y;  /* 0x24 */
    s32 xyz_z;  /* 0x28 */
    s32 xyz_f;  /* 0x2C */
} GfxSprTriVertex;

extern s32 display_context_state;
extern s32 gfx_tex_vram_alt_bank;
extern u8 *spr_dma_buffers[];

u8 *gfx_bind_tp2_model(u8 *data, ModelInstance *model, s32 skip_alloc);
u8 *gfx_bind_tp2_model_with_arena(u8 *data, ModelInstance *model, u8 **arena_ptr);
u8 *gfx_bind_omd_model(u8 *data, ModelInstance *model, s32 skip_alloc);
u8 *gfx_bind_omd_model_shared_parts(u8 *data, ModelInstance *model, s32 skip_alloc);
u8 *gfx_bind_op2_model(u8 *data, ModelInstance *model);
u8 *gfx_bind_hmd_model(u8 *data, ModelInstance *model);
void gfx_sync_model_tex_vram_bank(ModelInstance *model);
void gfx_draw_textured_tri_spr(s32 *colors, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);

#endif
