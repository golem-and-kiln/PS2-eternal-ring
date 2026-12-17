/* Small-model frustum culling, GS register state GIF packets, and TM2 texture/CLUT VRAM loading. */
#include "common.h"
#include "core/display.h"
#include "eeregs.h"
#include "gfx/frustum_cull_gs_state_tm2.h"
#include "gfx/gs.h"
#include "gfx/scene_draw_queue.h"
#include <eekernel.h>
#include <libdma.h>
#include <libgraph.h>
#include <stdint.h>

#define GFX_CULL_SMALL_RADIUS_LIMIT 200.0f
#define GFX_CULL_NEAR_DIST_XZ_SQ    1440000.0f
#define GFX_CULL_MID_DIST_XZ_SQ     3240000.0f
#define GFX_CULL_LOD_DIST_XZ_SQ     12960000.0f
#define GFX_CULL_MAX_PROJ_DEPTH     18000000.0f
#define GFX_CULL_FLAG_FAR_LOD       0x0080U

#define GFX_GS_AD_BEGIN(buf, nloop, pairs) \
    do { \
        u32 *packet_cursor = (buf); \
        *packet_cursor++ = (u32)(0x8000U | (u32)(nloop)); \
        *packet_cursor++ = 0x10004000U; \
        *packet_cursor++ = 0xEU; \
        *packet_cursor++ = 0U; \
        (pairs) = (GsAdPair *)packet_cursor; \
    } while (0)

#define GFX_GS_AD_SEND(buf, pairs) \
    GifDma_SendChainWithTag((u32)(uintptr_t)(buf), (u32)(((u32 *)(pairs) - (buf)) / 4))

#define GFX_WAIT_GIF_DMA_IDLE() \
    do { \
        while (((*D2_CHCR & D_CHCR_STR) != 0) || ((*GIF_STAT & GIF_STAT_APATH) != 0)) { \
        } \
    } while (0)

s32 gfx_cull_small_model_frustum(GfxSmallModelCullTarget *model) {
    f32 delta_x;
    f32 delta_z;
    f32 dist_xz_sq;
    f32 proj_depth;
    s32 proj_screen[4];

    if (model->radius >= GFX_CULL_SMALL_RADIUS_LIMIT) {
        return 0;
    }

    delta_x = game_camera.pos[0] - model->pos[0];
    delta_z = game_camera.pos[2] - model->pos[2];
    dist_xz_sq = (delta_x * delta_x) + (delta_z * delta_z);
    model->flags &= (u16)~GFX_CULL_FLAG_FAR_LOD;

    if (dist_xz_sq <= GFX_CULL_NEAR_DIST_XZ_SQ) {
        return 0;
    }

    Vu0_SetModelMatrix(model->pos, proj_screen);
    proj_depth = (f32)proj_screen[2];
    if (proj_depth > GFX_CULL_MAX_PROJ_DEPTH) {
        return 1;
    }

    if (dist_xz_sq > GFX_CULL_MID_DIST_XZ_SQ) {
        if (proj_screen[1] > 0xC000 || proj_screen[1] < 0x4000 ||
            proj_screen[0] > 0xC000 || proj_screen[0] < 0x4000 ||
            proj_depth < 0.0f) {
            return 1;
        }
        if (dist_xz_sq > GFX_CULL_LOD_DIST_XZ_SQ) {
            model->flags |= GFX_CULL_FLAG_FAR_LOD;
        }
        return 0;
    }

    if (proj_screen[1] > 0x10000 || proj_screen[1] < 0 ||
        proj_screen[0] > 0x10000 || proj_screen[0] < 0) {
        return 1;
    }
    return 0;
}

void gfx_init_gs_scene_state(void) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_scene_state_packet, 7, pairs);
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0xA;
    pairs[1].reg = GS_REG_ALPHA_1;
    pairs[2].data = 0;
    pairs[2].reg = GS_REG_PABE;
    pairs[3].data = 0x44;
    pairs[3].reg = GS_REG_ALPHA_2;
    pairs[4].data = 0x70FF5;
    pairs[4].reg = GS_REG_TEST_1;
    pairs[5].data = 0x70FF5;
    pairs[5].reg = GS_REG_TEST_2;
    pairs[6].data = (u64)(s64)stage_control->fog_red |
                    ((u64)(s64)stage_control->fog_green << 8) |
                    ((u64)(s64)stage_control->fog_blue << 16);
    pairs[6].reg = GS_REG_FOGCOL;
    pairs += 7;
    GFX_GS_AD_SEND(gfx_gs_scene_state_packet, pairs);
}

void gfx_init_gs_additive_state(void) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_additive_state_packet, 7, pairs);
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0x48;
    pairs[1].reg = GS_REG_ALPHA_1;
    pairs[2].data = 0;
    pairs[2].reg = GS_REG_PABE;
    pairs[3].data = 0x48;
    pairs[3].reg = GS_REG_ALPHA_2;
    pairs[4].data = 0x70FF5;
    pairs[4].reg = GS_REG_TEST_1;
    pairs[5].data = 0x71FF1;
    pairs[5].reg = GS_REG_TEST_2;
    pairs[6].data = 0;
    pairs[6].reg = GS_REG_FOGCOL;
    pairs += 7;
    GFX_GS_AD_SEND(gfx_gs_additive_state_packet, pairs);
}

void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_fix, s32 context) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_alpha_packet, 2, pairs);
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = (u64)(s64)blend_a |
                    ((u64)(s64)blend_b << 2) |
                    ((u64)(s64)blend_c << 4) |
                    ((u64)(s64)blend_d << 6) |
                    ((u64)(s64)blend_fix << 32);
    pairs[1].reg = (context == 1) ? GS_REG_ALPHA_1 : GS_REG_ALPHA_2;
    pairs += 2;
    GFX_GS_AD_SEND(gfx_gs_alpha_packet, pairs);
}

void gfx_set_gs_test(s32 alpha_test_en, s32 alpha_test_func, s32 alpha_ref, s32 alpha_fail,
                     s32 dest_alpha_en, s32 dest_alpha_mode, s32 z_test_en, s32 z_test_func,
                     s32 context) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_test_packet, 1, pairs);
    pairs[0].data = (u64)(s64)alpha_test_en |
                    ((u64)(s64)alpha_test_func << 1) |
                    ((u64)(s64)alpha_ref << 4) |
                    ((u64)(s64)alpha_fail << 12) |
                    ((u64)(s64)dest_alpha_en << 14) |
                    ((u64)(s64)dest_alpha_mode << 15) |
                    ((u64)(s64)z_test_en << 16) |
                    ((u64)(s64)z_test_func << 17);
    pairs[0].reg = (context == 1) ? GS_REG_TEST_1 : GS_REG_TEST_2;
    pairs += 1;
    GFX_GS_AD_SEND(gfx_gs_test_packet, pairs);
}

void gfx_set_gs_zbuf(s32 zbp, s32 psm, s32 zmsk, s32 context) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_zbuf_packet, 1, pairs);
    pairs[0].data = (u64)(s64)zbp |
                    ((u64)(s64)psm << 24) |
                    ((u64)(s64)zmsk << 32);
    pairs[0].reg = (context == 1) ? GS_REG_ZBUF_1 : GS_REG_ZBUF_2;
    pairs += 1;
    GFX_GS_AD_SEND(gfx_gs_zbuf_packet, pairs);
}

void gfx_set_gs_tex1(s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k,
                     s32 context) {
    GsAdPair *pairs;

    GFX_GS_AD_BEGIN(gfx_gs_tex1_packet, 1, pairs);
    pairs[0].data = (u64)(s64)lcm |
                    ((u64)(s64)mxl << 2) |
                    ((u64)(s64)mmag << 5) |
                    ((u64)(s64)mmin << 6) |
                    ((u64)(s64)mtba << 9) |
                    ((u64)(s64)mip_l << 19) |
                    ((u64)(s64)mip_k << 32);
    pairs[0].reg = (context == 1) ? GS_REG_TEX1_1 : GS_REG_TEX1_2;
    pairs += 1;
    GFX_GS_AD_SEND(gfx_gs_tex1_packet, pairs);
}

void Texture_LoadTm2(TextureHeader *header) {
    sceGsLoadImage load_image;
    u64 tex0;
    s32 pixel_mode;

    sceDmaGetChan(2);
    tex0 = header->tex0;
    pixel_mode = (s32)((tex0 >> 20) & 0x3FU);
    sceGsSetDefLoadImage(
        &load_image,
        (s16)(tex0 & 0x3FFFU),
        (s16)((tex0 >> 14) & 0x3FU),
        (s16)pixel_mode,
        0,
        0,
        (s16)(1 << ((tex0 >> 26) & 0xFU)),
        (s16)(1 << ((tex0 >> 30) & 0xFU)));
    FlushCache(0);
    sceGsExecLoadImage(&load_image, header->image);
    GFX_WAIT_GIF_DMA_IDLE();

    tex0 = header->tex0;
    pixel_mode = (s32)((tex0 >> 20) & 0x3FU);
    if (pixel_mode == GS_PSM_T8 || pixel_mode == GS_PSM_T4) {
        s16 clut_width = (pixel_mode == GS_PSM_T8) ? 16 : 8;
        s16 clut_height = (pixel_mode == GS_PSM_T8) ? 16 : 2;

        sceGsSetDefLoadImage(
            &load_image,
            (s16)((tex0 >> 37) & 0x3FFFU),
            1,
            (s16)((tex0 >> 51) & 0xFU),
            0,
            0,
            clut_width,
            clut_height);
        FlushCache(0);
        sceGsExecLoadImage(&load_image, header->image + header->image_size);
        GFX_WAIT_GIF_DMA_IDLE();
    }
}
