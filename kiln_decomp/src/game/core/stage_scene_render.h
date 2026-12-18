/* Stage scene overlay render pass, lighting/clear setup, and slot allocation. */
#ifndef ER_CORE_STAGE_SCENE_RENDER_H
#define ER_CORE_STAGE_SCENE_RENDER_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

#define STAGE_SCENE_MAX_VISIBLE_MODELS 0x400
#define STAGE_SCENE_MODEL_SLOT_STRIDE 0x180
#define STAGE_SCENE_MODEL_SLOT_WORDS 0x60

#define STAGE_SCENE_FLAG_INACTIVE 0x0001
#define STAGE_SCENE_FLAG_FORCE_HIDE 0x0004
#define STAGE_SCENE_FLAG_ALPHA_FIX 0x0010
#define STAGE_SCENE_FLAG_HIDDEN 0x0020
#define STAGE_SCENE_FLAG2_LIT_VIEW 0x0008
#define STAGE_SCENE_FLAG2_VU0_TEXTURED 0x0020
#define STAGE_SCENE_FLAG2_OVERLAY_PASS 0x0040
#define STAGE_SCENE_RFLAG_SPECIAL_PASS 0x4000
#define STAGE_SCENE_ACTOR_HIDDEN_FLAG 0x04

#define STAGE_SCENE_VU0_TEX_PRIM_TAG 0x80076A85E1322400ULL
#define STAGE_SCENE_WIPE_PRIM_TAG 0x3025C000U
#define STAGE_SCENE_WIPE_Z 0x00FFFFFF

typedef void (*StagePostSceneCallback)(void);

typedef struct {
    u8 pad_00[0x34];        /* 0x00 */
    u16 render_layer_flags; /* 0x34 */
    u8 pad_36[0x4A];        /* 0x36 */
} StageSceneModelInfo;      /* 0x80 */

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 state_flags;  /* 0x5A */
} StageSceneActorData;

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x60];   /* 0x40 */
} StageScenePartNode;  /* 0xA0 */

typedef struct StageSceneModelSlot {
    u16 model_id;                              /* 0x000 */
    u16 flags;                                 /* 0x002 */
    u16 part_count;                            /* 0x004 */
    u16 mesh_count;                            /* 0x006 */
    u32 pad_008;                               /* 0x008 */
    StageSceneActorData *actor_data;           /* 0x00C */
    sceVu0FMATRIX view_mat;                    /* 0x010 */
    sceVu0FMATRIX world_mat;                   /* 0x050 */
    sceVu0FVECTOR pos;                         /* 0x090 */
    sceVu0FVECTOR rot;                         /* 0x0A0 */
    sceVu0FVECTOR scale;                       /* 0x0B0 */
    sceVu0FVECTOR light_extra_a;               /* 0x0C0 */
    sceVu0FVECTOR light_extra_b;               /* 0x0D0 */
    StageScenePartNode *part_nodes;            /* 0x0E0 */
    void *anim;                                /* 0x0E4 */
    u16 render_flags;                          /* 0x0E8 */
    u16 flags2;                                /* 0x0EA */
    u8 *omd_packet_end;                        /* 0x0EC */
    u8 pad_0F0[0x0C];                          /* 0x0F0 */
    StageSceneModelInfo *model_info;           /* 0x0FC */
    u8 pad_100[0x38];                          /* 0x100 */
    struct StageSceneModelSlot *linked_model;  /* 0x138 */
    u8 pad_13C[0x14];                          /* 0x13C */
    s16 alpha_fix;                             /* 0x150 */
    u8 pad_152[0x2E];                          /* 0x152 */
} StageSceneModelSlot;                         /* 0x180 */

typedef struct {
    sceVu0FVECTOR clear_color;       /* 0x00 */
    sceVu0FVECTOR color_rows[3];     /* 0x10 */
    sceVu0FVECTOR fog_vec;           /* 0x40 */
    s32 fog_rgb[4];                  /* 0x50 */
    u8 cull_enabled;                 /* 0x60 */
    u8 prim_mode;                    /* 0x61 */
    u8 has_vram_pair_chunk;          /* 0x62 */
    u8 ambient_enabled;              /* 0x63 */
    f32 ambient_color[3];            /* 0x64 */
    sceVu0FVECTOR light_dir_rows[3]; /* 0x70 */
} StageSceneEnv;                     /* 0xA0 */

typedef struct {
    u16 slot_count;    /* 0x00 */
    u16 prop_count;    /* 0x02 */
    u16 active_slots;  /* 0x04 */
    u16 extra_count;   /* 0x06 */
    u8 pad_08[0x78];   /* 0x08 */
    StageSceneEnv env; /* 0x80 */
} StageSceneControl;

typedef struct {
    u8 pad_00[0x20C];       /* 0x000 */
    u16 damage_flash_timer; /* 0x20C */
    u8 pad_20E[6];          /* 0x20E */
    s8 clock_pause_b;       /* 0x214 */
    s8 fade_mode;           /* 0x215 */
    s16 fade_alpha;         /* 0x216 */
    s8 fade_speed;          /* 0x218 */
    s8 render_layer_flag;   /* 0x219 */
    u8 pad_21A;             /* 0x21A */
    s8 cam_anchor_flag_b;   /* 0x21B */
    s8 letterbox_enabled;   /* 0x21C */
    u8 letterbox_top;       /* 0x21D */
    u8 letterbox_bottom;    /* 0x21E */
    u8 pad_21F[0x53];       /* 0x21F */
    s16 cooldown_timers[8]; /* 0x272 */
    u8 pad_282[0x12];       /* 0x282 */
    s8 overlay_queue[4];    /* 0x294 */
} StageSceneGameWork;

typedef struct {
    u8 pad_00[0x170];       /* 0x000 */
    u16 death_fade_trigger; /* 0x170 */
} StageScenePlayerRenderWork;

typedef struct {
    StageSceneControl *stage_ctrl;            /* 0x00 */
    u8 pad_04[0x14];                          /* 0x04 */
    char *tex_table_ptr;                      /* 0x18 */
    char *tex_end_ptr;                        /* 0x1C */
    u8 pad_20[0x10];                          /* 0x20 */
    StageSceneModelSlot *stage_models;        /* 0x30 */
    StageSceneModelSlot *prop_models;         /* 0x34 */
    StageSceneModelSlot *actor_models;        /* 0x38 */
    StageSceneModelSlot *extra_models;        /* 0x3C */
    StageSceneModelSlot *linked_stage_models; /* 0x40 */
    u8 *pad_44;                               /* 0x44 */
    StageSceneModelSlot *linked_actor_models; /* 0x48 */
} StageSceneMemoryArena;

extern sceVu0FMATRIX model_light_dir_matrix;
extern sceVu0FMATRIX stage_saved_light_dir_matrix;
extern sceVu0FMATRIX stage_saved_color_matrix;
extern sceVu0FMATRIX entity_color_matrix;
extern sceVu0FMATRIX world_view_matrix;
extern f32 stage_default_clear_color[];
extern f32 stage_default_fog_vec[];
extern s32 stage_default_fog_rgb[];
extern s8 stage_tex_alt_bank_active;
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern StageSceneModelSlot *stage_visible_model_ptrs[STAGE_SCENE_MAX_VISIBLE_MODELS];
extern s32 stage_visible_model_count;
extern StagePostSceneCallback stage_post_scene_callbacks[];
extern s32 current_stage_id;
extern StageSceneGameWork game_work_state;
extern StageScenePlayerRenderWork player_render_work;
extern StageSceneControl *stage_control;
extern StageSceneMemoryArena *memory_arena;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;

extern void LightMatrix_BuildScaled(StageSceneModelSlot *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void ModelXform_BuildInstanceMatrix(StageSceneModelSlot *inst);
extern void ModelXform_BuildPartMatrix(void *unused, StageScenePartNode *part, sceVu0FMATRIX out_mat);
extern void ModelXform_BuildWorldMatrixScaled(StageSceneModelSlot *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                              sceVu0FVECTOR scale);
extern void Sprite_DrawFullscreenQuad(s32 red, s32 green, s32 blue, s32 alpha);
extern void Texture_UploadTableAll(char *base);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_CopyQuadword(void *dst, void *src);

extern s32 gfx_cull_stage_model_frustum(StageSceneModelSlot *slot);
extern s32 gfx_cull_prop_model_frustum(StageSceneModelSlot *slot);
extern s32 gfx_cull_small_model_frustum(StageSceneModelSlot *slot);
extern void core_propagate_part_matrix(void *part);
extern void core_send_vif1_lit_model_packet(u8 *packet_end, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat,
                                           sceVu0FMATRIX color_mat, f32 *extra_a, f32 *extra_b,
                                           StageSceneModelSlot *slot);
extern void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot);
extern void gfx_draw_textured_tri_spr(s32 *rgba, s32 *coords, u64 tex0, s32 *tex_uv, u32 prim_tag);
extern void gfx_build_model_light_matrices(StageSceneModelSlot *slot, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void core_render_op2_model(StageSceneModelSlot *slot, s32 use_fog);
extern void core_render_vu0_model_lit_envmap(StageSceneModelSlot *slot, s32 use_fog, u64 gs_tag);
extern void gfx_draw_letterbox_bars(u8 top_height, u8 bottom_height);
extern void gfx_render_scene_draw_queue(StageSceneEnv *stage_env);
extern void gfx_render_fogged_scene_draw_queue(StageSceneEnv *stage_env);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_fix, s32 context);
extern void gfx_set_gs_test(s32 alpha_test_en, s32 alpha_test_func, s32 alpha_ref, s32 alpha_fail,
                                  s32 dest_alpha_en, s32 dest_alpha_mode, s32 z_test_en, s32 z_test_func,
                                  s32 context);
extern void stage_shift_overlay_queue(void);
extern void tex_ops_a_store_vram_pair(s32 use_alt);
extern s32 tex_ops_b_check_depth_cull(StageSceneModelSlot *inst);
extern void ui_draw_damage_flash_and_shake(void);
extern void ui_update_poison_overlay_and_drain(s32 enabled);
extern void ui_w28_j_draw_pulse_yellow(s32 enabled);
extern void ui_w28_j_draw_pulse_magenta(s32 enabled);
extern void ui_draw_status_pulse_gray(s32 enabled);

void core_render_stage_scene(s32 stage_id);
u8 *core_init_stage_lighting_env(u8 *arena_tail);
u8 *core_alloc_stage_model_slots(u8 *arena_tail);
void core_switch_stage_tex_bank(s32 bank_mode);

#endif
