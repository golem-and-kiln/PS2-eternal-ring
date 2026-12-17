/* Small-model frustum culling, GS register state packets, and TM2 VRAM upload helpers. */
#ifndef ER_GFX_FRUSTUM_CULL_GS_STATE_TM2_H
#define ER_GFX_FRUSTUM_CULL_GS_STATE_TM2_H

#include "common.h"
#include "gfx/texture.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} GfxFrustumCameraState;

typedef struct {
    u16 model_type;    /* 0x000 */
    u16 flags;         /* 0x002 */
    u8 pad04[0x8C];    /* 0x004 */
    sceVu0FVECTOR pos; /* 0x090 */
    u8 padA0[0x74];    /* 0x0A0 */
    f32 radius;        /* 0x114 */
} GfxSmallModelCullTarget;

extern GfxFrustumCameraState game_camera;
extern u32 gfx_gs_scene_state_packet[];
extern u32 gfx_gs_additive_state_packet[];
extern u32 gfx_gs_alpha_packet[];
extern u32 gfx_gs_test_packet[];
extern u32 gfx_gs_zbuf_packet[];
extern u32 gfx_gs_tex1_packet[];

extern void Vu0_SetModelMatrix(void *matrix, void *vec);

s32 gfx_cull_small_model_frustum(GfxSmallModelCullTarget *model);
void gfx_init_gs_scene_state(void);
void gfx_init_gs_additive_state(void);
void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_fix, s32 context);
void gfx_set_gs_test(s32 alpha_test_en, s32 alpha_test_func, s32 alpha_ref, s32 alpha_fail,
                     s32 dest_alpha_en, s32 dest_alpha_mode, s32 z_test_en, s32 z_test_func,
                     s32 context);
void gfx_set_gs_zbuf(s32 zbp, s32 psm, s32 zmsk, s32 context);
void gfx_set_gs_tex1(s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k,
                     s32 context);

#endif
