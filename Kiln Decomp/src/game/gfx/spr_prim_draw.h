/* Scratchpad GIF primitive, world line, textured sprite, and model strip drawers. */
#ifndef ER_GFX_SPR_PRIM_DRAW_H
#define ER_GFX_SPR_PRIM_DRAW_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/sprite_draw.h"
#include <libvu0.h>

#define GFX_SPR_DRAW_WORK ((GfxSprDrawWork *)EE_SPR_BASE)

#define GFX_GS_REG_TEX0_2  0x07
#define GFX_GS_REG_CLAMP_2 0x09
#define GFX_GS_REG_TEXCLUT 0x1C

typedef struct {
    s32 screen_x;   /* 0x00 */
    s32 screen_y;   /* 0x04 */
    u32 screen_z;   /* 0x08 */
    u32 clip_flags; /* 0x0C */
} GfxSprProjVertex; /* 0x10 */

typedef struct {
    s32 rgba_r; /* 0x00 */
    s32 rgba_g; /* 0x04 */
    s32 rgba_b; /* 0x08 */
    s32 rgba_a; /* 0x0C */
    s32 xyz_x;  /* 0x10 */
    s32 xyz_y;  /* 0x14 */
    s32 xyz_z;  /* 0x18 */
    s32 xyz_f;  /* 0x1C */
} GfxSprFlatVertex; /* 0x20 */

typedef struct {
    u16 vert_count; /* 0x00 */
    u16 pad02[2];   /* 0x02 */
    u16 prim_flags; /* 0x06 */
    u64 tex0;       /* 0x08 */
    u64 pad10;      /* 0x10 */
    u64 tex1;       /* 0x18 */
} GfxSprStripHeader; /* 0x20 */

typedef struct {
    u16 vert_index; /* 0x00 */
    u16 pad02[3];   /* 0x02 */
    f32 tex_u;      /* 0x08 */
    f32 tex_v;      /* 0x0C */
    u8 pad10[0x10]; /* 0x10 */
} GfxSprStripVertex; /* 0x20 */

typedef struct {
    sceVu0FMATRIX vu0_mat;     /* 0x00 */
    u8 pad40[0x48];            /* 0x40 */
    s32 vert_count;            /* 0x88 */
    s32 norm_count;            /* 0x8C */
    GfxSprGifTag prim_tag;     /* 0x90 */
    GfxSprGifTag tex_setup_tag;/* 0xA0 */
    GfxSprGifTag tex_clut_tag; /* 0xB0 */
    u8 padC0[0x14];            /* 0xC0 */
    ModelPartDef *active_part; /* 0xD4 */
    u8 padD8[0x08];            /* 0xD8 */
    u8 *line_pkt_cursor;       /* 0xE0 */
    u8 *pkt_cursor;            /* 0xE4 */
} GfxSprDrawWork;

extern GfxSprProjVertex model_proj_vert_buf[];
extern u64 gfx_spr_cached_tex0;

void gfx_draw_flat_screen_prim(s32 *color, SpriteVertex *verts, u32 prim);
void gfx_draw_world_line(void *point0, void *point1, s32 *color0, s32 *color1, s32 z_bias);
void gfx_draw_textured_sprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void gfx_draw_model_strips(ModelInstance *model, void *color);
void gfx_draw_model_strips_opaque(ModelInstance *model, void *color);

#endif
