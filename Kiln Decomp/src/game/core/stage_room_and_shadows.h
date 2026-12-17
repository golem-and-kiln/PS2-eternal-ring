/* Stage placement binding, room visibility culling, actor shadow casting, and passive spell flags. */
#ifndef ER_CORE_STAGE_ROOM_AND_SHADOWS_H
#define ER_CORE_STAGE_ROOM_AND_SHADOWS_H

#include "common.h"
#include <libgraph.h>
#include <libvu0.h>

#define CORE_STAGE_VIS_MAX_VISIBLE_MODELS 0x400
#define CORE_STAGE_VIS_MAX_VISIBLE_ACTORS 0x100
#define CORE_STAGE_VIS_ROOM_PVS_MAX 0x20
#define CORE_STAGE_VIS_ROOM_PVS_END 0xFFU
#define CORE_STAGE_VIS_FLAG_HIDDEN 0x0020U
#define CORE_STAGE_VIS_ACTOR_NO_SHADOW 0x0080U
#define CORE_STAGE_VIS_FLAG2_LIT_LIGHTING 0x0008U
#define CORE_STAGE_VIS_RFLAG_HAS_ANIM 0x0001U
#define CORE_STAGE_VIS_SHADOW_RANGE_PAD 60.0f
#define CORE_STAGE_VIS_MIN_ACTOR_SCALE 0.1f

typedef struct {
    u8 pad_00[0x101]; /* 0x000 */
    u8 active_slot;   /* 0x101 */
    u8 pad_102[0x03]; /* 0x102 */
} CoreStageVisAnimState;

typedef struct {
    u8 pad_00[0x10];     /* 0x00 */
    f32 bounding_radius; /* 0x10 */
} CoreStageVisCollisionMesh;

typedef struct {
    u8 pad_00[0x1E8];        /* 0x000 */
    f32 min_scale_threshold; /* 0x1E8 */
} CoreStageVisEnemyDef;

typedef struct {
    sceVu0FVECTOR pos;   /* 0x00 */
    sceVu0FVECTOR rot;   /* 0x10 */
    sceVu0FVECTOR scale; /* 0x20 */
    u8 pad_30[0x08];     /* 0x30 */
    u16 flags;           /* 0x38 */
    u8 pad_3a[0x02];     /* 0x3A */
    u8 room_id;          /* 0x3C */
    u8 pad_3d[0x23];     /* 0x3D */
    s16 light_dir[4];    /* 0x60 */
    u8 light_color[4];   /* 0x68 */
    u8 pad_6c[0x14];     /* 0x6C */
} CoreStageVisPlacement; /* 0x80 */

typedef struct CoreStageVisModelSlot {
    u16 model_id;                               /* 0x000 */
    u16 flags;                                  /* 0x002 */
    u8 pad_04[0x8C];                            /* 0x004 */
    sceVu0FVECTOR pos;                          /* 0x090 */
    sceVu0FVECTOR rot;                          /* 0x0A0 */
    sceVu0FVECTOR scale;                        /* 0x0B0 */
    sceVu0FVECTOR light_extra_a;                /* 0x0C0 */
    sceVu0FVECTOR light_extra_b;                /* 0x0D0 */
    u32 pad_e0;                                 /* 0x0E0 */
    CoreStageVisAnimState *anim;                /* 0x0E4 */
    u16 render_flags;                           /* 0x0E8 */
    u16 flags2;                                 /* 0x0EA */
    u8 pad_ec[0x0C];                            /* 0x0EC */
    CoreStageVisCollisionMesh *hmd_data;        /* 0x0F8 */
    CoreStageVisPlacement *model_info;          /* 0x0FC */
    u8 pad_100[0x10];                           /* 0x100 */
    f32 saved_scale_w;                          /* 0x110 */
    u8 pad_114[0x08];                           /* 0x114 */
    CoreStageVisEnemyDef *enemy_def;            /* 0x11C */
    u8 pad_120[0x18];                           /* 0x120 */
    struct CoreStageVisModelSlot *linked_model; /* 0x138 */
    u8 pad_13c[0x14];                           /* 0x13C */
    s16 alpha_fix;                              /* 0x150 */
    u8 pad_152[0x2E];                           /* 0x152 */
} CoreStageVisModelSlot;                        /* 0x180 */

typedef struct {
    CoreStageVisModelSlot *actor; /* 0x00 */
    u8 pad_04[0x50];              /* 0x04 */
    f32 target_floor_y;           /* 0x54 */
} CoreStageVisActorSlot;

typedef struct {
    u16 slot_count;                                 /* 0x00000 */
    u8 pad_02[0x7427E];                             /* 0x00002 */
    u8 room_vis_table[256][CORE_STAGE_VIS_ROOM_PVS_MAX]; /* 0x74280 */
} CoreStageVisControl;

typedef struct {
    u8 pad_00[0x04];       /* 0x00 */
    f32 shadow_band_height;/* 0x04 */
    f32 shadow_band_offset;/* 0x08 */
    u8 pad_0c[0x14];       /* 0x0C */
} CoreStageVisMeta;        /* 0x20 */

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreStageVisCamera;

typedef struct {
    u8 pad_00[0x210];        /* 0x000 */
    s16 room_id;             /* 0x210 */
    u8 pad_212[0x50];        /* 0x212 */
    u8 equipped_spells[10];  /* 0x262 */
    u8 pad_26c[0x04];        /* 0x26C */
    s16 prev_room_id;        /* 0x270 */
    u8 pad_272[0x16];        /* 0x272 */
    u32 mode_flags;          /* 0x288 */
} CoreStageVisGameWork;

extern CoreStageVisControl *stage_control;
extern s32 stage_model_slots;
extern CoreStageVisGameWork game_work_state;
extern CoreStageVisMeta stage_meta_table[];
extern s32 current_stage_id;
extern CoreStageVisCamera game_camera;
extern s32 stage_visible_model_count;
extern s32 stage_visible_actor_count;
extern CoreStageVisModelSlot *stage_visible_model_ptrs[CORE_STAGE_VIS_MAX_VISIBLE_MODELS];
extern CoreStageVisActorSlot *stage_visible_actor_ptrs[CORE_STAGE_VIS_MAX_VISIBLE_ACTORS];
extern f32 stage_shadow_min_weight;

extern void Vector_Copy(void *dst, void *src);
extern void ModelXform_BuildWorldMatrixScaled(void *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
extern s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);
extern void gfx_draw_projected_shadow(void *ground_model, void *caster, f32 shadow_scale);

void core_bind_model_placement(void *model_ptr, void *placement_ptr);
void core_update_room_visibility(void);
void core_render_actor_stage_shadows(void);
void core_recalc_equipped_ring_flags(void);

#endif
