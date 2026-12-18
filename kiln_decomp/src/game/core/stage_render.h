/* Stage model culling, transform/lighting matrix setup, and VIF1/VU0 render passes. */
#ifndef ER_CORE_STAGE_RENDER_H
#define ER_CORE_STAGE_RENDER_H

#include "common.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <libvu0.h>

#define STAGE_RENDER_MAX_VISIBLE_MODELS 0x400
#define STAGE_RENDER_MAX_VISIBLE_ACTORS 0x100
#define STAGE_RENDER_PROP_DROP_COUNT 0x80
#define STAGE_RENDER_CULL_STEP_SCALE 300.0f
#define STAGE_RENDER_FLAG_INACTIVE 0x0001
#define STAGE_RENDER_FLAG_FORCE_HIDE 0x0004
#define STAGE_RENDER_FLAG_HIDDEN 0x0020
#define STAGE_RENDER_FLAG2_LIT_VIEW 0x0008
#define STAGE_RENDER_FLAG2_VU0_TEXTURED 0x0020
#define STAGE_RENDER_FLAG2_DISABLED 0x0040
#define STAGE_RENDER_RFLAG_SPECIAL_PASS 0x4000
#define STAGE_RENDER_ACTOR_HIDDEN_FLAG 0x04
#define STAGE_RENDER_MODE_EXTRA_VISIBLE 0x1000
#define STAGE_RENDER_VU0_TEX_PRIM_TAG 0x80076A85E1322400ULL

typedef struct {
    u8 pad_00[0x34];        /* 0x00 */
    u16 render_layer_flags; /* 0x34 */
    u8 pad_36[0x07];        /* 0x36 */
    u8 require_mode_flag;   /* 0x3D */
    u8 pad_3E[0x42];        /* 0x3E */
} StageRenderModelInfo;     /* 0x80 */

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 state_flags;  /* 0x5A */
} StageRenderActorData;

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x60];   /* 0x40 */
} StageRenderPartNode; /* 0xA0 */

typedef struct {
    u16 model_id;                     /* 0x000 */
    u16 flags;                        /* 0x002 */
    u16 part_count;                   /* 0x004 */
    u16 mesh_count;                   /* 0x006 */
    u32 pad_008;                      /* 0x008 */
    StageRenderActorData *actor_data; /* 0x00C */
    sceVu0FMATRIX view_mat;           /* 0x010 */
    sceVu0FMATRIX world_mat;          /* 0x050 */
    sceVu0FVECTOR pos;                /* 0x090 */
    sceVu0FVECTOR rot;                /* 0x0A0 */
    sceVu0FVECTOR scale;              /* 0x0B0 */
    sceVu0FVECTOR light_extra_a;      /* 0x0C0 */
    sceVu0FVECTOR light_extra_b;      /* 0x0D0 */
    StageRenderPartNode *part_nodes;  /* 0x0E0 */
    void *anim;                       /* 0x0E4 */
    u16 render_flags;                 /* 0x0E8 */
    u16 flags2;                       /* 0x0EA */
    u8 *omd_packet_end;               /* 0x0EC */
    u8 pad_0F0[0x0C];                 /* 0x0F0 */
    StageRenderModelInfo *model_info; /* 0x0FC */
    u8 pad_100[0x80];                 /* 0x100 */
} StageRenderModelSlot;               /* 0x180 */

typedef struct {
    u16 slot_count;          /* 0x000 */
    u16 prop_count;          /* 0x002 */
    u16 active_slots;        /* 0x004 */
    u16 extra_count;         /* 0x006 */
    u8 pad_008[0xB8];        /* 0x008 */
    sceVu0FVECTOR fog_vec;   /* 0x0C0 */
    u8 pad_0D0[0x10];        /* 0x0D0 */
    u8 cull_enabled;         /* 0x0E0 */
    u8 pad_0E1;              /* 0x0E1 */
    u8 has_vram_pair_chunk;  /* 0x0E2 */
    u8 pad_0E3[0x3E];        /* 0x0E3 */
    u8 has_overlay_model;    /* 0x121 */
    u8 cull_distance_steps;  /* 0x122 */
} StageRenderControl;

typedef struct {
    u8 pad_000[0x219];    /* 0x000 */
    s8 render_layer_flag; /* 0x219 */
    u8 pad_21A[0x6E];     /* 0x21A */
    u32 mode_flags;       /* 0x288 */
} StageRenderGameWork;

typedef struct {
    StageRenderModelSlot *model_slot; /* 0x00 */
    s32 timer;                        /* 0x04 */
    u16 active_id;                    /* 0x08 */
    u8 pad_0A[0x26];                  /* 0x0A */
} StageRenderPropDropSlot;            /* 0x30 */

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} StageRenderOverlayWork;

extern sceVu0FVECTOR stage_default_fog_terms;
extern StageRenderModelSlot *stage_visible_model_ptrs[STAGE_RENDER_MAX_VISIBLE_MODELS];
extern StageRenderActorData *stage_visible_actor_ptrs[STAGE_RENDER_MAX_VISIBLE_ACTORS];
extern StageRenderOverlayWork stage_env_overlay_model;
extern StageRenderPropDropSlot entity_prop_drop_slots[STAGE_RENDER_PROP_DROP_COUNT];
extern f32 stage_cull_distance;
extern f32 stage_cull_distance_sq;
extern s32 stage_visible_model_count;
extern s32 stage_visible_actor_count;
extern StageRenderGameWork game_work_state;
extern StageRenderControl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern s32 script_extra_model_slots;
extern sceVu0FMATRIX world_view_matrix;

extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void tex_ops_a_load_vram_half(s32 slot);
extern s32 tex_ops_b_check_depth_cull(void *inst);
extern void gfx_init_gs_scene_state(void);
extern s32 gfx_cull_stage_model_frustum(StageRenderModelSlot *slot);
extern s32 gfx_cull_prop_model_frustum(StageRenderModelSlot *slot);
extern s32 gfx_cull_small_model_frustum(StageRenderModelSlot *slot);
extern void core_propagate_part_matrix(void *part);
extern void core_send_vif1_lit_model_packet(u8 *packet_end, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat,
                                           sceVu0FMATRIX color_mat, f32 *extra_a, f32 *extra_b,
                                           StageRenderModelSlot *slot);
extern void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot);
extern void gfx_build_model_light_matrices(StageRenderModelSlot *slot, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void core_render_op2_model(StageRenderModelSlot *slot, s32 use_fog);
extern void core_render_vu0_model_lit_envmap(StageRenderModelSlot *slot, s32 use_fog, u64 gs_tag);
extern void gfx_draw_sky_dome_model(StageRenderOverlayWork *overlay_work, s32 build_billboard);

void core_render_stage_models(void);

#endif
