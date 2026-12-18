/* Stage-specific graphics effects updates and movie SPU2 IOP audio streaming. */
#ifndef ER_GFX_STAGE_FX_AND_MOVIE_AUDIO_H
#define ER_GFX_STAGE_FX_AND_MOVIE_AUDIO_H

#include "common.h"
#include "core/model_packet_vram.h"
#include "gfx/movie.h"
#include <libvu0.h>

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) GfxStageFxVec4;

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x39];   /* 0x40 */
    u8 hidden;         /* 0x79 */
    u8 pad_7A[0x26];   /* 0x7A */
} GfxStageFxPartNode;  /* 0xA0 */

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
} GfxStageFxModelInfo;

typedef struct {
    u16 model_id;                    /* 0x000 */
    u16 flags;                       /* 0x002 */
    u16 part_count;                  /* 0x004 */
    u16 mesh_count;                  /* 0x006 */
    u8 pad_008[0x48];                /* 0x008 */
    sceVu0FMATRIX world_mat;         /* 0x050 */
    sceVu0FVECTOR pos;               /* 0x090 */
    sceVu0FVECTOR rot;               /* 0x0A0 */
    sceVu0FVECTOR scale;             /* 0x0B0 */
    u8 pad_0C0[0x20];                /* 0x0C0 */
    GfxStageFxPartNode *part_nodes;  /* 0x0E0 */
    u8 pad_0E4[0x06];                /* 0x0E4 */
    u16 flags2;                      /* 0x0EA */
    u8 *omd_packet_end;              /* 0x0EC */
    u8 pad_0F0[0x0C];                /* 0x0F0 */
    GfxStageFxModelInfo *model_info; /* 0x0FC */
    u8 pad_100[0x80];                /* 0x100 */
} GfxStageFxModelSlot;               /* 0x180 */

typedef struct {
    u8 pad_00[0x43];      /* 0x00 */
    s8 stage1_event_flag; /* 0x43 */
    u8 pad_44;            /* 0x44 */
    u8 stage1_vis_mode;   /* 0x45 */
    u8 pad_46[0x68];      /* 0x46 */
    u8 stage2_vram_shift; /* 0xAE */
} GfxStageFxWorldFlags;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} GfxStageFxCamera;

typedef struct {
    s32 frame_phase; /* 0x00 */
} GfxStageFxAltarCtrl;

extern u8 gfx_stage_event_flags;
extern u8 gfx_stage_scroll_stopped;
extern s8 stage_tex_alt_bank_active;
extern const GfxStageFxVec4 stage_particle_unit_scale_vec;
extern const GfxStageFxVec4 gfx_stage_model_tint_color;
extern const GfxStageFxVec4 gfx_vec4_unit_forward;
extern GfxStageFxAltarCtrl entity_altar_fx_ctrl;
extern GfxStageFxWorldFlags stage_world_flags;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern u32 game_frame_counter;
extern f32 sin_cos_table[];
extern GfxStageFxCamera game_camera;
extern sceVu0FMATRIX identity_matrix;

extern void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
extern void core_wave_omd_packet_uv(void *slot, u8 *packet_end, s32 limit, f32 step);
extern void core_wave_omd_packet_normal_y(void *slot, u8 *packet_end, s32 limit, f32 step);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);

void gfx_update_stage1_models_and_vram(void);
void gfx_update_stage2_models_and_vram(void);
void gfx_update_stage3_water_and_sky(void);
void gfx_update_stage11_scrolling_models(void);
void gfx_update_stage12_glow_and_vram_anim(void);
void gfx_rotate_stage13_prop_models(void);
void gfx_spawn_stage17_ambient_particles(void);

#endif
