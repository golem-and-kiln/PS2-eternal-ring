/* Altar gem outro stepping and stage-specific render pass helpers (0x00128478 - 0x001298F3). */
#ifndef ER_ENTITY_ENTITY_STAGE_FX_H
#define ER_ENTITY_ENTITY_STAGE_FX_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad_70[0x08];     /* 0x70 */
    u8 hidden;           /* 0x78 */
    u8 pad_79[0x27];     /* 0x79 */
} EntityStageFxBone;     /* 0xA0 */

typedef struct {
    u16 model_id;                   /* 0x000 */
    u16 flags;                      /* 0x002 */
    u16 part_count;                 /* 0x004 */
    u8 pad_06[0x4A];                /* 0x006 */
    sceVu0FMATRIX world_mat;        /* 0x050 */
    sceVu0FVECTOR pos;              /* 0x090 */
    sceVu0FVECTOR rot;              /* 0x0A0 */
    sceVu0FVECTOR scale;            /* 0x0B0 */
    u8 pad_C0[0x20];                /* 0x0C0 */
    EntityStageFxBone *part_nodes;  /* 0x0E0 */
    u8 pad_E4[0x08];                /* 0x0E4 */
    u8 *omd_packet_end;             /* 0x0EC */
    u8 pad_F0[0x90];                /* 0x0F0 */
} EntityStageFxModelSlot;           /* 0x180 */

typedef struct {
    f32 pos[4];      /* 0x00 */
    f32 rot[4];      /* 0x10 */
    f32 scale[4];    /* 0x20 */
    s32 timer;       /* 0x30 */
    u8 gem_id;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} EntityStageFxGemSlot; /* 0x80 */

typedef struct {
    s8 element;      /* 0x00 */
    s8 power;        /* 0x01 */
    u8 pad_02[0x7E]; /* 0x02 */
} EntityStageFxMagicEntry; /* 0x80 */

typedef struct {
    u8 pad_00[0xD0];  /* 0x000 */
    s32 fog_red;      /* 0x0D0 */
    s32 fog_green;    /* 0x0D4 */
    s32 fog_blue;     /* 0x0D8 */
    u8 pad_DC[0x4A];  /* 0x0DC */
    s8 fog_apply_flag; /* 0x126 */
} EntityStageFxStageCtrl;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EntityStageFxParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EntityStageFxParticleExtra;

typedef struct {
    u8 pad_00[0x46];        /* 0x000 */
    u8 stage1_glow_active;  /* 0x046 */
    u8 pad_47[0x02];        /* 0x047 */
    u8 stage1_overlay_mode; /* 0x049 */
    u8 pad_4A[0x57E];       /* 0x04A */
    u8 stage23_props_off;   /* 0x5C8 */
    u8 stage23_actor_off;   /* 0x5C9 */
    u8 stage23_sky_off;     /* 0x5CA */
    u8 stage23_aura_on;     /* 0x5CB */
} EntityStageFxWorldFlags;

typedef void (*EntityStageFxRenderFunc)(void);

extern s32 current_stage_id;
extern s32 context1_buffer_half;
extern u32 game_frame_counter;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern u32 stage_world_flags[];
extern EntityStageFxStageCtrl *stage_control;
extern u8 *magic_info_table;
extern f32 sin_cos_table[];
extern sceVu0FMATRIX world_view_matrix;
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern EntityStageFxParticleCfg effect_particle_params;
extern EntityStageFxParticleExtra effect_particle_extra;
extern s16 entity_altar_craft_done;
extern EntityStageFxGemSlot entity_altar_gem_slots[];
extern s32 entity_altar_gem_se_handles[];
extern s32 entity_altar_loop_se_handle;
extern EntityStageFxRenderFunc entity_stage_fx_table[];

extern void Vector_Copy(void *dst, void *src);
extern void Vector_CopyQuadword(void *dst, void *src);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void GsState_SetFogColor(s32 red, s32 green, s32 blue);
extern void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1);
extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void game_loop_a_send_vif1_light_packet(void *call_addr, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat);
extern void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
extern void gfx_bind_omd_part_matrices(void *inst);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void gfx_set_gs_test(s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm, s32 zte, s32 ztst, s32 pabe);
extern void core_set_omd_packet_color(void *slot, u8 *packet_end, f32 *color);
extern void core_draw_tex_quad_rgba(s32 *rgba, s32 (*coords)[4], u64 tex0, f32 *tex_uv, u32 prim);
extern void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot);
extern void core_render_op2_model(void *slot, s32 mode);
extern void core_render_actor_stage_shadows(void);
extern void entity_spawn_altar_gem_trail(s32 timer, f32 *src_pos, f32 *dst_pos);

void entity_step_altar_gem_outro(EntityStageFxGemSlot *gem, s32 gem_idx);
void entity_dispatch_stage_fx(void);
void entity_render_stage1_fx(void);
void entity_render_stage23_fx(void);

#endif
