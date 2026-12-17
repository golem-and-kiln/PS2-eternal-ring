/* Stage prop ground slot assignment and sphere/wall/ray triangle collision tests. */
#ifndef ER_CORE_STAGE_TRIANGLE_COLLISION_H
#define ER_CORE_STAGE_TRIANGLE_COLLISION_H

#include "common.h"
#include <libvu0.h>

#define CORE_STAGE_TRI_SPR_RESULT_BASE 0x70000000
#define CORE_STAGE_TRI_SPR_VERTS_BASE  0x70000100
#define CORE_STAGE_TRI_SPR_RESULT      ((CoreStageTriCollisionResult *)CORE_STAGE_TRI_SPR_RESULT_BASE)
#define CORE_STAGE_TRI_SPR_VERTS       ((sceVu0FVECTOR *)CORE_STAGE_TRI_SPR_VERTS_BASE)

#define CORE_STAGE_TRI_MAX_PROPS       0x200
#define CORE_STAGE_TRI_FALL_FLOOR_Y    65536.0f
#define CORE_STAGE_TRI_DROP_OFFSET_Y   80.0f
#define CORE_STAGE_TRI_WALL_SLOPE_EPS  0.0001f
#define CORE_STAGE_TRI_EDGE_XZ_EPS     1e-6f
#define CORE_STAGE_TRI_RAY_PARALLEL_EPS 1e-5f
#define CORE_STAGE_TRI_EDGE_MAX_T      1.00001f
#define CORE_STAGE_TRI_MAX_DIST_SQ     16777216.0f

typedef struct {
    sceVu0FVECTOR point;       /* 0x00 */
    s32 hit;                   /* 0x10 */
    f32 distance;              /* 0x14 */
    u8 pad_18[0x18];           /* 0x18 */
    sceVu0FVECTOR wall_normal; /* 0x30 */
} CoreStageTriCollisionResult;

typedef struct {
    f32 *vertex_ptr; /* 0x00 */
    s32 wall_flag;   /* 0x04 */
    s32 floor_flag;  /* 0x08 */
    u8 surface_type; /* 0x0C */
    u8 pad_0d[0x03]; /* 0x0D */
} CoreStageTriMeshEntry;

typedef struct {
    u16 strip_vertex_count; /* 0x00 */
    u8 pad_02[0x1E];        /* 0x02 */
} CoreStageTriMeshGroup;

typedef struct {
    s32 group_count;               /* 0x00 */
    CoreStageTriMeshGroup *groups; /* 0x04 */
    sceVu0FVECTOR *vertices;       /* 0x08 */
    u32 vertex_count;              /* 0x0C */
    f32 bounding_radius;           /* 0x10 */
} CoreStageTriCollisionMesh;

typedef struct {
    u8 pad_00[0x34]; /* 0x00 */
    u16 zone_flags;  /* 0x34 */
} CoreStageTriModelInfo;

typedef struct {
    u16 model_id;                             /* 0x000 */
    u16 flags;                                /* 0x002 */
    u8 pad_04[0x4C];                          /* 0x004 */
    sceVu0FMATRIX matrix;                     /* 0x050 */
    sceVu0FVECTOR pos;                        /* 0x090 */
    u8 pad_a0[0x58];                          /* 0x0A0 */
    CoreStageTriCollisionMesh *collision_mesh; /* 0x0F8 */
    CoreStageTriModelInfo *model_info;        /* 0x0FC */
    u8 pad_100[0x58];                         /* 0x100 */
    s16 ground_slot_index;                    /* 0x158 */
    u8 pad_15a[0x26];                         /* 0x15A */
} CoreStageTriModelSlot;                      /* 0x180 */

typedef struct {
    u16 slot_count; /* 0x00 */
    u16 prop_count; /* 0x02 */
} CoreStageTriStageControl;

extern CoreStageTriStageControl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern sceVu0FMATRIX stage_collision_scale_matrix;
extern f32 sphere_tri_zero_threshold;
extern f32 wall_tri_zero_threshold;
extern f32 ray_tri_zero_threshold;

extern s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);

void core_assign_prop_ground_slots(void);
void core_test_sphere_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius);
void core_test_wall_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius, f32 height);
void core_test_ray_triangle_intersection(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *ray_origin, f32 *ray_dir, f32 max_dist);

#endif
