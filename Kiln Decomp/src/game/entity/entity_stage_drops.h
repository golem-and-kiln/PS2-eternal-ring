/* Stage event render passes, lighting presets, gem trails, and prop drop physics (0x00129900 - 0x0012A8C3). */
#ifndef ER_ENTITY_ENTITY_STAGE_DROPS_H
#define ER_ENTITY_ENTITY_STAGE_DROPS_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad_70[0x30];     /* 0x70 */
} EntityStageDropBone;   /* 0xA0 */

typedef struct {
    u8 pad_00[0x36];   /* 0x00 */
    u8 drop_kind;      /* 0x36 */
    u8 pad_37[0x38];   /* 0x37 */
    u8 placement_idx;  /* 0x6F */
    s16 prop_slot_idx; /* 0x70 */
} EntityStageDropModelInfo;

typedef struct {
    u16 model_id;                         /* 0x000 */
    u16 flags;                            /* 0x002 */
    u16 part_count;                       /* 0x004 */
    u8 pad_06[0x4A];                      /* 0x006 */
    sceVu0FMATRIX world_mat;              /* 0x050 */
    sceVu0FVECTOR pos;                    /* 0x090 */
    sceVu0FVECTOR rot;                    /* 0x0A0 */
    sceVu0FVECTOR scale;                  /* 0x0B0 */
    u8 pad_C0[0x20];                      /* 0x0C0 */
    EntityStageDropBone *part_nodes;      /* 0x0E0 */
    u8 pad_E4[0x08];                      /* 0x0E4 */
    u8 *omd_packet_end;                   /* 0x0EC */
    u8 pad_F0[0x0C];                      /* 0x0F0 */
    EntityStageDropModelInfo *model_info; /* 0x0FC */
    u8 pad_100[0x34];                     /* 0x100 */
    u8 *alt_packet_end;                   /* 0x134 */
    u8 pad_138[0x48];                     /* 0x138 */
} EntityStageDropModelSlot;               /* 0x180 */

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EntityStageDropCamera;

typedef struct {
    u8 pad_00[0x20]; /* 0x00 */
    s32 state_flag;  /* 0x20 */
    u8 pad_24[0x2C]; /* 0x24 */
} EntityStageDropPlacement; /* 0x50 */

typedef struct {
    u8 pad_00[0x06];      /* 0x00 */
    u16 extra_slot_count; /* 0x06 */
    u8 pad_08[0xB8];      /* 0x08 */
    f32 fog_vec[2];       /* 0xC0 */
    f32 fog_near;         /* 0xC8 */
    f32 fog_far;          /* 0xCC */
} EntityStageDropStageCtrl;

typedef struct {
    u8 pad_00[0x215];  /* 0x000 */
    s8 fade_mode;      /* 0x215 */
    u16 fade_alpha;    /* 0x216 */
    u8 fade_speed;     /* 0x218 */
} EntityStageDropGameCtrl;

typedef struct {
    u8 pad_00[0x11CA];   /* 0x0000 */
    u8 event_overlay_on; /* 0x11CA */
} EntityStageDropWorldFlags;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EntityStageDropParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EntityStageDropParticleExtra;

typedef struct {
    s32 state;       /* 0x00 */
    s32 timer;       /* 0x04 */
    u8 pad_08[0x78]; /* 0x08 */
} EntityStageEventFxCtrl; /* 0x80 */

typedef struct {
    f32 scale_offset; /* 0x00 */
    f32 pos_offset_x; /* 0x04 */
    u8 pad_08[0x198]; /* 0x08 */
} EntityStageEventFxXform; /* 0x1A0 */

typedef struct {
    EntityStageDropModelSlot *model_slot; /* 0x00 */
    s32 timer;                            /* 0x04 */
    u16 active_id;                        /* 0x08 */
    u8 mode;                              /* 0x0A */
    u8 pad_0B[5];                         /* 0x0B */
    s32 bounce_count;                     /* 0x10 */
    s32 bounce_pad[3];                    /* 0x14 */
    f32 floor_y;                          /* 0x20 */
    f32 vel_y;                            /* 0x24 */
    f32 vel_x;                            /* 0x28 */
    f32 vel_z;                            /* 0x2C */
} EntityPropDropSlot;                     /* 0x30 */

extern f32 stage_default_fog_vec[];
extern EntityStageDropCamera game_camera;
extern EntityStageDropGameCtrl game_work_state;
extern EntityStageDropStageCtrl *stage_control;
extern s32 current_stage_id;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern s32 script_extra_model_slots;
extern u32 stage_world_flags[];
extern u32 stage_field_state_b[];
extern EntityStageDropPlacement stage_prop_placements[];
extern sceVu0FMATRIX world_view_matrix;
extern sceVu0FMATRIX entity_color_matrix;
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern EntityStageDropParticleCfg effect_particle_params;
extern EntityStageDropParticleExtra effect_particle_extra;
extern s32 entity_stage_actor_fx_active;
extern EntityPropDropSlot entity_prop_drop_slots[0x80];
extern EntityStageDropModelSlot entity_prop_drop_models[0x80];
extern EntityStageEventFxCtrl entity_altar_fx_ctrl;
extern EntityStageEventFxXform entity_stage_event_fx_xform;

extern void Vector_Copy(void *dst, void *src);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void ModelXform_BuildInstanceMatrix(void *inst);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void game_loop_a_send_vif1_light_packet(void *packet, sceVu0FMATRIX *view_mat, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void item_act_c_upload_slot_icon(void);
extern void core_propagate_part_matrix(void *part);
extern void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot);
extern void gfx_bind_omd_part_matrices(void *inst);
extern void gfx_bind_alt_omd_part_matrices(void *slot);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void gfx_set_gs_test(s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm, s32 zte, s32 ztst, s32 pabe);
extern void gfx_update_model_anim(void *model);
extern s32 core_find_stage_floor_y(f32 *pos, f32 *out_y);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void entity_render_stage_event_fx(void);
void entity_render_stage_outro_fx(void);
void entity_set_stage_light_preset(s32 preset);
void entity_spawn_altar_gem_trail(s32 timer, f32 *src_pos, f32 *dst_pos);
void entity_init_stage_prop_drops(s32 stage_id);
void entity_spawn_prop_drop(s32 model_id, s32 drop_mode, f32 *pos, f32 *rot);
void entity_update_prop_drops(void);

#endif
