/* GS VRAM page backup/restore, animation guard wrappers, and Hermite vector blending helpers. */
#ifndef ER_GFX_TEX_OPS_A_H
#define ER_GFX_TEX_OPS_A_H

#include "common.h"
#include <stdio.h>
#include <libgraph.h>

#define TEX_OPS_A_GIF_MODE ((volatile s32 *)0x10003010)

typedef struct {
    u32 pad_00[8];  /* 0x00 */
    u8 *vram_buf_a; /* 0x20 */
    u8 *vram_buf_b; /* 0x24 */
} TexOpsAMemoryArena;

typedef struct {
    u8 pad_00[0x101]; /* 0x000 */
    u8 active_slot;   /* 0x101 */
    u16 frame_timer;  /* 0x102 */
} TexOpsAAnimState;

typedef struct {
    u8 pad_00[0x7C]; /* 0x00 */
    s32 reset_flag;  /* 0x7C */
    u8 pad_80[0x20]; /* 0x80 */
} TexOpsAPartNode;   /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];             /* 0x00 */
    u16 part_count;              /* 0x04 */
    u8 pad_06[0xDA];             /* 0x06 */
    TexOpsAPartNode *part_nodes; /* 0xE0 */
    TexOpsAAnimState *anim;      /* 0xE4 */
} TexOpsAModelInstance;

extern u8 gfx_tex_slot_pixel_cache[];
extern u8 gfx_tex_slot_clut_cache[];
extern const s8 str_cannot_read_mi2_file[];
extern const s8 str_cannot_read_mix_file[];
extern TexOpsAMemoryArena *memory_arena;
extern s32 gfx_tex_vram_alt_bank;
extern sceGsLoadImage tex_gs_load_image;

extern void FlushCache(s32 mode);
extern s32 System_GuardCheckStubA(s32 guard_flag, u8 *target);
extern void Vector_WeightedSum4(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 *weights);
extern u8 *gfx_bind_anim_clip(u8 *data, TexOpsAModelInstance *model, s32 relocate);
extern u8 *gfx_bind_anim_pack(u8 *data, TexOpsAModelInstance *model, s32 relocate);

void tex_ops_a_load_vram_pair(s32 use_alt);
void tex_ops_a_store_vram_pair(s32 use_alt);
void tex_ops_a_load_vram_half(s32 slot);
void tex_ops_a_load_slot_buffers(s32 slot);
u8 *tex_ops_a_bind_anim_guarded(s32 guard_flag, u8 *data, TexOpsAModelInstance *model, s32 relocate);
u8 *tex_ops_a_bind_anim_pack_guarded(s32 guard_flag, u8 *data, TexOpsAModelInstance *model, s32 relocate);
void tex_ops_a_hermite_blend(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 blend_t);
void tex_ops_a_select_anim_slot(s32 entity, s32 slot);

#endif
