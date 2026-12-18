/* Bounds/cylinder hit tests and camera-targeted item pickup collection. */
#ifndef ER_CORE_ITEM_PICKUP_TARGETING_H
#define ER_CORE_ITEM_PICKUP_TARGETING_H

#include "common.h"
#include <libvu0.h>

#define CORE_PICKUP_SPR_RESULT_BASE 0x70000000
#define CORE_PICKUP_SPR_VERTS_BASE  0x70000100
#define CORE_PICKUP_SPR_RESULT      ((CorePickupSprResult *)CORE_PICKUP_SPR_RESULT_BASE)
#define CORE_PICKUP_SPR_VERTS       ((sceVu0FVECTOR *)CORE_PICKUP_SPR_VERTS_BASE)

#define CORE_PICKUP_PI              3.1415927410125732f
#define CORE_PICKUP_TWO_PI          6.2831854820251465f
#define CORE_PICKUP_DROP_SLOTS_CAP  0x80
#define CORE_PICKUP_MAX_STACK       0x63
#define CORE_PICKUP_RAY_PARALLEL_EPS 1e-6f
#define CORE_PICKUP_YAW_SNAP_EPS    0.01f

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} CorePickupSplitWord;

typedef struct {
    sceVu0FVECTOR point; /* 0x00 */
    s32 hit;             /* 0x10 */
    f32 distance;        /* 0x14 */
} CorePickupSprResult;

typedef struct {
    f32 *vertex_ptr; /* 0x00 */
    u8 pad_04[0x0C]; /* 0x04 */
} CorePickupMeshEntry;

typedef struct {
    u16 strip_vertex_count; /* 0x00 */
    u8 pad_02[0x1E];        /* 0x02 */
} CorePickupMeshGroup;

typedef struct {
    s32 group_count;             /* 0x00 */
    CorePickupMeshGroup *groups; /* 0x04 */
    sceVu0FVECTOR *vertices;     /* 0x08 */
    u32 vertex_count;            /* 0x0C */
    f32 bounding_radius;         /* 0x10 */
} CorePickupCollisionMesh;

typedef struct {
    u8 pad_00[0x30];    /* 0x00 */
    s32 pickup_item_id; /* 0x30 */
    u16 zone_flags;     /* 0x34 */
    u8 pad_36[0x07];    /* 0x36 */
    u8 hidden_flag;     /* 0x3D */
    u8 pad_3E[0x2E];    /* 0x3E */
    u16 pickup_enabled; /* 0x6C */
    u8 pad_6E[0x02];    /* 0x6E */
} CorePickupModelInfo;

typedef struct {
    u16 model_id;                            /* 0x000 */
    u16 flags;                               /* 0x002 */
    u8 pad_04[0x4C];                         /* 0x004 */
    sceVu0FMATRIX matrix;                    /* 0x050 */
    sceVu0FVECTOR pos;                       /* 0x090 */
    sceVu0FVECTOR rot;                       /* 0x0A0 */
    u8 pad_B0[0x48];                         /* 0x0B0 */
    CorePickupCollisionMesh *collision_mesh; /* 0x0F8 */
    CorePickupModelInfo *model_info;         /* 0x0FC */
    u8 pad_100[0x14];                        /* 0x100 */
    f32 radius;                              /* 0x114 */
    f32 height;                              /* 0x118 */
    u8 pad_11C[0x64];                        /* 0x11C */
} CorePickupModelSlot;                       /* 0x180 */

typedef struct {
    CorePickupModelSlot *model_slot; /* 0x00 */
    s32 timer;                       /* 0x04 */
    u16 active_id;                   /* 0x08 */
    u8 pad_0A[0x26];                 /* 0x0A */
} CorePickupPropDropSlot;            /* 0x30 */

typedef struct {
    u16 slot_count;       /* 0x00 */
    u16 prop_count;       /* 0x02 */
    u16 active_slots;     /* 0x04 */
    u16 extra_slot_count; /* 0x06 */
} CorePickupStageControl;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CorePickupCamera;

typedef struct {
    u8 pad_00[0xE0];                 /* 0x000 */
    f32 height;                      /* 0x0E0 */
    f32 eye_height_offset;           /* 0x0E4 */
    u8 pad_E8[0x0C];                 /* 0x0E8 */
    f32 pickup_range;                /* 0x0F4 */
    CorePickupModelSlot *target_slot; /* 0x0F8 */
    u8 pad_FC[0x64];                 /* 0x0FC */
    u8 target_index;                 /* 0x160 */
    u8 target_mode;                  /* 0x161 */
    u8 pickup_step;                  /* 0x162 */
} CorePickupRenderWork;

typedef struct {
    u8 pad_00[0x288]; /* 0x000 */
    u32 mode_flags;   /* 0x288 */
} CorePickupGameWork;

extern s8 stage_tex_alt_bank_active;
extern CorePickupPropDropSlot entity_prop_drop_slots[CORE_PICKUP_DROP_SLOTS_CAP];
extern sceVu0FVECTOR core_camera_forward_axis;
extern s32 script_extra_model_slots;
extern f32 swept_cyl_zero_threshold;

extern CorePickupStageControl *stage_control;
extern s32 stage_actor_model_slots;
extern s32 stage_prop_model_slots;
extern s32 current_stage_id;
extern sceVu0FMATRIX identity_matrix;
extern CorePickupCamera game_camera;
extern CorePickupRenderWork player_render_work;
extern CorePickupGameWork game_work_state;
extern CorePickupSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern u8 *item_info_table;
extern u8 *ring_info_table;
extern u8 *spell_entry_table;
extern u8 *magic_info_table;
extern s8 item_icon_flags[];
extern s8 ring_icon_flags[];
extern s8 ring_owned_counts[];
extern s8 magic_level_table[];
extern u32 stage_field_state_b[];

extern f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void core_test_ray_triangle_intersection(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *ray_origin, f32 *ray_dir, f32 max_dist);
extern void item_hud_push_area_banner(void *name_ptr, s32 category_tag, void *model_info);

s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);
void core_test_swept_cylinder_hit(f32 *cylinder_pos, f32 *ray_origin, f32 *ray_dir, f32 radius, f32 height, f32 ray_len);
void core_find_targeted_pickup(void);
s32 core_update_pickup_pull_and_collect(void);

#endif
