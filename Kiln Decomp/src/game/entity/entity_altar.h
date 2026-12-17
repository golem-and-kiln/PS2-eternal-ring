/* Altar ring rotation, portal vortex effects, and gem crafting helpers (0x001270E0 - 0x00128477). */
#ifndef ER_ENTITY_ENTITY_ALTAR_H
#define ER_ENTITY_ENTITY_ALTAR_H

#include "common.h"
#include "gfx/texture.h"
#include <libgraph.h>
#include <libvu0.h>

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad_70[0x08];     /* 0x70 */
    u8 hidden;           /* 0x78 */
    u8 pad_79[0x0F];     /* 0x79 */
    u8 aim_flag;         /* 0x88 */
    u8 pad_89[0x17];     /* 0x89 */
} EntityAltarBone;       /* 0xA0 */

typedef struct {
    u16 model_id;                /* 0x000 */
    u16 flags;                   /* 0x002 */
    u16 part_count;              /* 0x004 */
    u8 pad_06[0x4A];             /* 0x006 */
    sceVu0FMATRIX world_mat;     /* 0x050 */
    sceVu0FVECTOR pos;           /* 0x090 */
    sceVu0FVECTOR rot;           /* 0x0A0 */
    sceVu0FVECTOR scale;         /* 0x0B0 */
    u8 pad_C0[0x20];             /* 0x0C0 */
    EntityAltarBone *part_nodes; /* 0x0E0 */
    u8 pad_E4[0x08];             /* 0x0E4 */
    u8 *omd_packet_end;          /* 0x0EC */
    u8 pad_F0[0x90];             /* 0x0F0 */
} EntityAltarModelSlot;          /* 0x180 */

typedef struct {
    f32 pos[4];      /* 0x00 */
    f32 rot[4];      /* 0x10 */
    f32 scale[4];    /* 0x20 */
    s32 timer;       /* 0x30 */
    u8 gem_id;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} EntityAltarGemSlot; /* 0x80 */

typedef struct {
    s8 element;      /* 0x00 */
    s8 power;        /* 0x01 */
    u8 pad_02[0x7E]; /* 0x02 */
} EntityAltarMagicEntry; /* 0x80 */

typedef struct {
    u8 pad_00[0x48]; /* 0x00 */
    f32 fog_near;    /* 0x48 */
    f32 fog_far;     /* 0x4C */
    s32 fog_red;     /* 0x50 */
    s32 fog_green;   /* 0x54 */
    s32 fog_blue;    /* 0x58 */
    u8 pad_5C[0x48]; /* 0x5C */
} EntityAltarStageFog;

typedef struct {
    u16 slot_count;       /* 0x00 */
    u16 prop_count;       /* 0x02 */
    u16 active_slots;     /* 0x04 */
    u16 extra_slot_count; /* 0x06 */
    u8 pad_08[0x78];      /* 0x08 */
    EntityAltarStageFog fog; /* 0x80 */
} EntityAltarStageCtrl;

typedef struct {
    u8 pad_00[0x1C]; /* 0x00 */
    u8 *tex_table;   /* 0x1C */
} EntityAltarArena;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EntityAltarCamera;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EntityAltarParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EntityAltarParticleExtra;

typedef struct {
    s32 active;      /* 0x00 */
    s32 timer;       /* 0x04 */
    s32 prev_mode;   /* 0x08 */
    u8 pad_0C[0x74]; /* 0x0C */
} EntityAltarCraftFxCtrl;

extern f32 game_camera_pos_y;
extern EntityAltarCamera game_camera;
extern EntityAltarStageCtrl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern s32 script_extra_model_slots;
extern EntityAltarArena *memory_arena;
extern u8 *magic_info_table;
extern EntityAltarParticleCfg effect_particle_params;
extern EntityAltarParticleExtra effect_particle_extra;
extern f32 sin_cos_table[];
extern sceVu0FMATRIX world_view_matrix;
extern u32 game_frame_counter;
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern s32 entity_altar_craft_mode;
extern s16 entity_altar_craft_done;
extern EntityAltarGemSlot entity_altar_gem_slots[];
extern EntityAltarCraftFxCtrl entity_altar_fx_ctrl;
extern s32 entity_altar_gem_se_handles[];
extern s32 entity_altar_loop_se_handle;

extern void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern void entity_aim_bone_clamped_rad(void *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void gfx_bind_omd_part_matrices(void *inst);
extern void game_loop_a_send_vif1_light_packet(void *packet, sceVu0FMATRIX *view_mat, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param);
extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void entity_step_altar_gem_outro(EntityAltarGemSlot *gem, s32 gem_idx);

static inline void entity_altar_step_angle(f32 *angle, f32 delta) {
    f32 next = *angle + delta;

    if (next > PI) {
        next -= TWO_PI;
    }
    if (next < -PI) {
        next += TWO_PI;
    }
    *angle = next;
}

void entity_cull_stage_props_by_cam_y(void);
void entity_update_altar_rings_and_sentinel(void);
void entity_shift_vram_and_sentinel_flags(void);
void entity_spawn_altar_portal_vortexes(void);
void entity_load_altar_gem_tex(s32 tex_index);
void entity_update_altar_gem_ring(void);
void entity_step_altar_gem_intro(EntityAltarGemSlot *gem, s32 gem_idx);

#endif
