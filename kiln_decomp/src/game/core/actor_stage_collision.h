/* Active actor stage, prop, and actor-cylinder collision resolution. */
#ifndef ER_CORE_ACTOR_STAGE_COLLISION_H
#define ER_CORE_ACTOR_STAGE_COLLISION_H

#include "common.h"
#include <libvu0.h>

#define CORE_ACTOR_COLL_SPR_RESULT_BASE 0x70000000
#define CORE_ACTOR_COLL_SPR_VERTS_BASE 0x70000100
#define CORE_ACTOR_COLL_SPR_RESULT ((CoreActorCollisionResult *)CORE_ACTOR_COLL_SPR_RESULT_BASE)
#define CORE_ACTOR_COLL_SPR_VERTS ((sceVu0FVECTOR *)CORE_ACTOR_COLL_SPR_VERTS_BASE)

#define CORE_ACTOR_COLL_MAX_ACTIVE 0x80
#define CORE_ACTOR_COLL_FALL_FLOOR_Y 65536.0f
#define CORE_ACTOR_COLL_DROP_OFFSET_Y 80.0f
#define CORE_ACTOR_COLL_HAZARD_DROP_TOLERANCE -50.0f

typedef struct {
    sceVu0FVECTOR point;       /* 0x00 */
    s32 hit;                   /* 0x10 */
    f32 distance;              /* 0x14 */
    u8 pad_18[0x18];           /* 0x18 */
    sceVu0FVECTOR wall_normal; /* 0x30 */
} CoreActorCollisionResult;

typedef struct {
    f32 *vertex_ptr; /* 0x00 */
    s32 wall_flag;   /* 0x04 */
    s32 floor_flag;  /* 0x08 */
    u8 surface_type; /* 0x0C */
    u8 pad_0d[0x03]; /* 0x0D */
} CoreActorCollisionEntry;

typedef struct {
    u16 strip_vertex_count; /* 0x00 */
    u8 pad_02[0x1E];        /* 0x02 */
} CoreActorCollisionGroup;

typedef struct {
    s32 group_count;                 /* 0x00 */
    CoreActorCollisionGroup *groups; /* 0x04 */
    sceVu0FVECTOR *vertices;         /* 0x08 */
    u32 vertex_count;                /* 0x0C */
    f32 bounding_radius;             /* 0x10 */
} CoreActorCollisionMesh;

typedef struct {
    u8 pad_00[0x34]; /* 0x00 */
    u16 zone_flags;  /* 0x34 */
} CoreActorModelInfo;

typedef struct {
    u8 pad_00[0x08];   /* 0x000 */
    u8 flags;          /* 0x008 */
    u8 pad_09[0x1DD];  /* 0x009 */
    s16 push_priority; /* 0x1E6 */
} CoreActorBehaviorInfo;

typedef struct {
    u16 pad_00;                            /* 0x000 */
    u16 flags;                             /* 0x002 */
    u8 pad_04[0x8C];                       /* 0x004 */
    sceVu0FVECTOR pos;                     /* 0x090 */
    u8 pad_a0[0x5C];                       /* 0x0A0 */
    CoreActorModelInfo *model_info;        /* 0x0FC */
    u8 pad_100[0x14];                      /* 0x100 */
    f32 radius;                            /* 0x114 */
    f32 height;                            /* 0x118 */
    CoreActorBehaviorInfo *actor_behavior; /* 0x11C */
    u8 pad_120[0x38];                      /* 0x120 */
    u16 ground_slot_index;                 /* 0x158 */
    u8 surface_type;                       /* 0x15A */
    u8 pad_15b[0x25];                      /* 0x15B */
} CoreActorCollisionObj;

typedef struct {
    CoreActorCollisionObj *actor; /* 0x000 */
    u16 player_collidable;        /* 0x004 */
    u8 pad_06[0x4E];              /* 0x006 */
    f32 target_floor_y;           /* 0x054 */
    u8 step_up_active;            /* 0x058 */
    u8 step_down_active;          /* 0x059 */
    u8 behavior_flags;            /* 0x05A */
    u8 pad_5b;                    /* 0x05B */
    u16 step_up_timer;            /* 0x05C */
    u16 step_down_timer;          /* 0x05E */
    u8 pad_60[0x04];              /* 0x060 */
    s16 health;                   /* 0x064 */
    u8 pad_66[0x12];              /* 0x066 */
    u8 collision_flags;           /* 0x078 */
    u8 pad_79[0x27];              /* 0x079 */
    sceVu0FVECTOR wall_normal;    /* 0x0A0 */
    u8 pad_b0[0xD0];              /* 0x0B0 */
} CoreActorCollisionSlot;         /* 0x180 */

typedef struct {
    u16 model_id;                           /* 0x000 */
    u16 flags;                              /* 0x002 */
    u8 pad_04[0x4C];                        /* 0x004 */
    sceVu0FMATRIX matrix;                   /* 0x050 */
    u8 pad_90[0x68];                        /* 0x090 */
    CoreActorCollisionMesh *collision_mesh; /* 0x0F8 */
    CoreActorModelInfo *model_info;         /* 0x0FC */
    u8 pad_100[0x80];                       /* 0x100 */
} CoreActorStageModelSlot;                  /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} CoreActorStageControl;

typedef struct {
    u8 hit_floor[CORE_ACTOR_COLL_MAX_ACTIVE];
    u8 out_of_bounds[CORE_ACTOR_COLL_MAX_ACTIVE];
    u8 surface_types[CORE_ACTOR_COLL_MAX_ACTIVE];
    f32 best_floor_y[CORE_ACTOR_COLL_MAX_ACTIVE];
    f32 double_radii[CORE_ACTOR_COLL_MAX_ACTIVE];
    s32 collidable_count;
    s32 active_zone;
} CoreActorCollisionBatch;

extern s8 stage_tex_alt_bank_active;
extern CoreActorCollisionSlot *collidable_actor_slot_ptrs[0x100];
extern CoreActorCollisionSlot active_actor_slots[0x40];
extern CoreActorCollisionObj player_actor_data;
extern CoreActorStageControl *stage_control;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;

extern void core_step_actor_up(CoreActorCollisionSlot *slot);
extern void core_step_actor_down(CoreActorCollisionSlot *slot);
extern void core_test_wall_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius, f32 height);
extern s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);

void core_resolve_actor_stage_collisions(void);

#endif
