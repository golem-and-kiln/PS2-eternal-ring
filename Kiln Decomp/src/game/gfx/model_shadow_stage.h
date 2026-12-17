/* Model shadow rendering and stage model/particle/input update helpers. */
#ifndef ER_GFX_MODEL_SHADOW_STAGE_H
#define ER_GFX_MODEL_SHADOW_STAGE_H

#include "common.h"
#include "eeregs.h"
#include "core/core_w29_a.h"
#include "core/memory.h"
#include "gfx/gs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/spr_prim_draw.h"
#include "input/pad.h"
#include "math/vu0.h"
#include <libvu0.h>

#define GFX_SHADOW_SPR_WORK ((GfxShadowSprWork *)EE_SPR_BASE)

typedef struct {
    sceVu0FMATRIX vu0_mat;         /* 0x00 */
    u8 pad_40[0x48];               /* 0x40 */
    s32 vert_count;                /* 0x88 */
    s32 norm_count;                /* 0x8C */
    GfxSprGifTag prim_tag;         /* 0x90 */
    GfxSprGifTag tex_setup_tag;    /* 0xA0 */
    GfxSprGifTag tex_clut_tag;     /* 0xB0 */
    u8 pad_C0[0x14];               /* 0xC0 */
    ModelPartDef *active_part;     /* 0xD4 */
    GfxSprStripHeader *strip;      /* 0xD8 */
    GfxSprStripVertex *strip_vert; /* 0xDC */
    u8 *pkt_cursor;                /* 0xE0 */
} GfxShadowSprWork;

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) GfxStageColorVec;

typedef struct {
    u16 model_id;       /* 0x000 */
    u16 flags;          /* 0x002 */
    u16 part_count;     /* 0x004 */
    u16 mesh_count;     /* 0x006 */
    u8 pad_008[0x88];   /* 0x008 */
    sceVu0FVECTOR pos;  /* 0x090 */
    sceVu0FVECTOR rot;  /* 0x0A0 */
    sceVu0FVECTOR scale;/* 0x0B0 */
    u8 pad_0C0[0x2A];   /* 0x0C0 */
    u16 flags2;         /* 0x0EA */
    u8 *omd_packet_end; /* 0x0EC */
    u8 pad_0F0[0x44];   /* 0x0F0 */
    u8 *alt_packet_end; /* 0x134 */
    u8 pad_138[0x48];   /* 0x138 */
} GfxStageModelSlot;    /* 0x180 */

typedef struct {
    u16 slot_count;        /* 0x000 */
    u8 pad_002[0x11F];     /* 0x002 */
    u8 has_overlay_model;  /* 0x121 */
} GfxStageControlBlock;

typedef struct {
    s32 life;      /* 0x00 */
    s32 fade;      /* 0x04 */
    s32 pad_08[5]; /* 0x08 */
    u32 ctrl;      /* 0x1C */
} GfxStageParticleCfg;

typedef struct {
    s16 pending; /* 0x00 */
    s16 item_id; /* 0x02 */
} GfxStageQueuedItem;

typedef struct {
    u8 pad_00[0x6C];        /* 0x00 */
    u16 interact_script_id; /* 0x6C */
} GfxStageTargetMeta;

typedef struct {
    u8 pad_00[0xFC];          /* 0x00 */
    GfxStageTargetMeta *meta; /* 0xFC */
} GfxStageTargetSlot;

typedef struct {
    u8 pad_000[0x214];     /* 0x000 */
    s8 clock_pause_b;      /* 0x214 */
    u8 pad_215[0x06];      /* 0x215 */
    u8 cam_anchor_flag_b;  /* 0x21B */
    u8 pad_21C[0x50];      /* 0x21C */
    s8 pad_mode_locked;    /* 0x26C */
    u8 pad_26D;            /* 0x26D */
    s16 equipped_item_id;  /* 0x26E */
} GfxStageGameCtrl;

typedef struct {
    u8 pad_000[0xF8];               /* 0x000 */
    GfxStageTargetSlot *target_slot;/* 0x0F8 */
    u8 pad_0FC[0x64];               /* 0x0FC */
    u8 slot_idx_160;                /* 0x160 */
    u8 pad_161;                     /* 0x161 */
    s8 slot_flag_162;               /* 0x162 */
} GfxStageRenderCtrl;

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} GfxStagePadBits;

typedef void (*GfxStageUpdateFunc)(void);

extern GfxStageModelSlot stage_env_overlay_model;
extern GfxStageQueuedItem menu_state_work_buf;
extern GfxStageUpdateFunc stage_update_table[];
extern const GfxStageColorVec gfx_shadow_base_color;
extern const GfxStageColorVec stage_particle_unit_scale_vec;
extern const GfxStageColorVec stage_particle_neutral_color_vec;
extern const GfxStageColorVec gfx_stage_model_tint_color;
extern f32 gfx_stage_cam_angles[];

extern GfxStageControlBlock *stage_control;
extern s32 stage_model_slots;
extern s32 stage_actor_model_slots;
extern GfxStageParticleCfg effect_particle_params;
extern s32 current_stage_id;
extern GfxStageGameCtrl game_work_state;
extern GfxStageRenderCtrl player_render_work;
extern GfxStagePadBits pad_buttons_held;
extern u32 game_frame_counter;

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void core_propagate_part_matrix(ModelPartNode *part);
extern u8 *gfx_clone_omd_packet(u8 *arena_ptr, GfxStageModelSlot *slot);
extern void core_set_omd_packet_color(GfxStageModelSlot *slot, u8 *packet_end, const GfxStageColorVec *color);
extern void core_swap_omd_packet_uv(GfxStageModelSlot *slot, u8 *packet_end);
extern void entity_use_consumable_item(s32 item_id);
extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 libdev_spawn_script_vm(s32 script_id, s32 target);

s32 gfx_find_anim_part_index(ModelInstance *model, s32 part_id);
void gfx_draw_model_shadow(ModelInstance *model);
void gfx_init_stage_elevated_models(void);
void gfx_spawn_stage_ambient_particles_a(void);
void gfx_init_stage_uv_swapped_models(void);
void gfx_spawn_stage_ambient_particles_b(void);
void gfx_enable_stage_actor_model_flags(void);
void gfx_update_stage_scene_and_input(void);

#endif
