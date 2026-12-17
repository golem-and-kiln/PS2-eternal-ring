/* Player camera collision resolution and world-view matrix update. */
#ifndef ER_CORE_PLAYER_STAGE_COLLISION_H
#define ER_CORE_PLAYER_STAGE_COLLISION_H

#include "common.h"
#include <libvu0.h>

#define CORE_COLLISION_SPR_RESULT_BASE 0x70000000
#define CORE_COLLISION_SPR_VERTS_BASE 0x70000100
#define CORE_COLLISION_SPR_RESULT ((CoreStageCollisionResult *)CORE_COLLISION_SPR_RESULT_BASE)
#define CORE_COLLISION_SPR_VERTS ((sceVu0FVECTOR *)CORE_COLLISION_SPR_VERTS_BASE)

typedef struct {
    s8 zone_collision_enabled; /* 0x00 */
    u8 pad_01[0x1F];           /* 0x01 */
} CoreStageConfigEntry;        /* 0x20 */

typedef struct {
    sceVu0FVECTOR point; /* 0x00 */
    s32 hit;             /* 0x10 */
    f32 distance;        /* 0x14 */
} CoreStageCollisionResult;

typedef struct {
    f32 *vertex_ptr; /* 0x00 */
    s32 wall_flag;   /* 0x04 */
    s32 floor_flag;  /* 0x08 */
    u8 surface_type; /* 0x0C */
    u8 pad_0d[0x03]; /* 0x0D */
} CoreStageCollisionEntry;

typedef struct {
    u16 strip_vertex_count; /* 0x00 */
    u8 pad_02[0x1E];        /* 0x02 */
} CoreStageCollisionGroup;

typedef struct {
    s32 group_count;                 /* 0x00 */
    CoreStageCollisionGroup *groups; /* 0x04 */
    sceVu0FVECTOR *vertices;         /* 0x08 */
    u32 vertex_count;                /* 0x0C */
    f32 bounding_radius;             /* 0x10 */
} CoreStageCollisionMesh;

typedef struct {
    u8 pad_00[0x5A]; /* 0x00 */
    u8 flags;        /* 0x5A */
} CoreStageModelHeader;

typedef struct {
    u8 pad_00[0x34]; /* 0x00 */
    u16 zone_flags;  /* 0x34 */
    u8 pad_36[0x06]; /* 0x36 */
    u8 room_id;      /* 0x3C */
} CoreStageModelInfo;

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    u8 flags;        /* 0x08 */
} CoreStageActorBehavior;

typedef struct {
    u16 model_id;                           /* 0x000 */
    u16 flags;                              /* 0x002 */
    u8 pad_04[0x08];                        /* 0x004 */
    CoreStageModelHeader *model_header;     /* 0x00C */
    u8 pad_10[0x40];                        /* 0x010 */
    sceVu0FMATRIX matrix;                   /* 0x050 */
    sceVu0FVECTOR pos;                      /* 0x090 */
    sceVu0FVECTOR rot;                      /* 0x0A0 */
    u8 pad_b0[0x48];                        /* 0x0B0 */
    CoreStageCollisionMesh *collision_mesh; /* 0x0F8 */
    CoreStageModelInfo *model_info;         /* 0x0FC */
    u8 pad_100[0x14];                       /* 0x100 */
    f32 radius;                             /* 0x114 */
    f32 height;                             /* 0x118 */
    CoreStageActorBehavior *actor_behavior; /* 0x11C */
    u8 pad_120[0x60];                       /* 0x120 */
} CoreStageModelSlot;                       /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} CoreStageCollisionControl;

typedef struct {
    f32 best_floor_y;
    f32 best_actor_y;
    CoreStageModelSlot *best_slot;
    s32 hit_floor;
    s32 best_surface_type;
    f32 player_y;
    f32 player_radius;
    f32 player_height;
} CorePlayerCollisionAccum;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CorePlayerCollisionCamera;

typedef struct {
    sceVu0FMATRIX camera_matrix;        /* 0x000 */
    sceVu0FVECTOR anchor_pos;           /* 0x040 */
    sceVu0FVECTOR anchor_rot;           /* 0x050 */
    u8 pad_60[0x10];                    /* 0x060 */
    f32 fog_scroll_delta[3];            /* 0x070 */
    u8 pad_7c[0x47];                    /* 0x07C */
    s8 on_platform;                     /* 0x0C3 */
    u8 pad_c4;                          /* 0x0C4 */
    u8 step_up_active;                  /* 0x0C5 */
    u8 step_down_active;                /* 0x0C6 */
    u8 collision_disabled;              /* 0x0C7 */
    u8 pad_c8[0x04];                    /* 0x0C8 */
    s16 step_up_timer;                  /* 0x0CC */
    s16 step_down_timer;                /* 0x0CE */
    u8 pad_d0[0x08];                    /* 0x0D0 */
    CoreStageModelSlot *platform_actor; /* 0x0D8 */
    f32 radius;                         /* 0x0DC */
    f32 height;                         /* 0x0E0 */
    f32 eye_height_offset;              /* 0x0E4 */
    f32 eye_drop_offset;                /* 0x0E8 */
    f32 target_floor_y;                 /* 0x0EC */
    u8 pad_f0[0x73];                    /* 0x0F0 */
    s8 surface_type;                    /* 0x163 */
    s16 surface_hazard_timer;           /* 0x164 */
    s16 ground_slot_index;              /* 0x166 */
} CorePlayerCollisionRenderWork;

typedef struct {
    u8 pad_00[0x06];     /* 0x000 */
    u16 player_hp;       /* 0x006 */
    u8 pad_08[0x208];    /* 0x008 */
    u16 room_id;         /* 0x210 */
    u8 pad_212[0x07];    /* 0x212 */
    s8 active_zone;      /* 0x219 */
    u8 pad_21a[0x56];    /* 0x21A */
    u16 prev_room_id;    /* 0x270 */
    u8 pad_272[0x10];    /* 0x272 */
    u16 hazard_saved_hp; /* 0x282 */
} CorePlayerCollisionGameWork;

extern CoreStageConfigEntry stage_meta_table[];
extern sceVu0FMATRIX screen_view_matrix;
extern sceVu0FMATRIX view_proj_matrix_a;
extern sceVu0FMATRIX camera_eye_view_matrix;
extern s16 stage_collision_reset_flag;
extern s32 current_stage_id;
extern CorePlayerCollisionCamera game_camera;
extern sceVu0FMATRIX identity_matrix;
extern CorePlayerCollisionRenderWork player_render_work;
extern sceVu0FMATRIX world_view_matrix;
extern CorePlayerCollisionGameWork game_work_state;
extern CoreStageCollisionControl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;

extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Vu0_LoadMatrix(void *matrix);
extern void core_w45_d_cylinder_cylinder(f32 *base, f32 *other_base, f32 radius, f32 height, f32 other_radius, f32 other_height);
extern void core_w45_d_drop_onto_triangle(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point);
extern void core_step_player_up(void);
extern void core_step_player_down(void);
extern void core_test_wall_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius, f32 height);
extern s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);

void core_update_player_camera_collision(void);
void core_resolve_player_stage_collision(void);
void core_resolve_player_stage_collision_zoned(void);

#endif
