/* Unzoned actor stage collision, step-height interpolation, and bone-group hit checks. */
#ifndef ER_CORE_ACTOR_COLLISION_STEP_H
#define ER_CORE_ACTOR_COLLISION_STEP_H

#include "common.h"
#include "core/actor_stage_collision.h"
#include <libvu0.h>

#define CORE_ACTOR_STEP_UP_ACCEL        0.0625f
#define CORE_ACTOR_STEP_UP_MIN          4.0f
#define CORE_ACTOR_STEP_UP_MAX          32.0f
#define CORE_ACTOR_STEP_DOWN_ACCEL      0.125f
#define CORE_ACTOR_STEP_DOWN_BASE       1.0f
#define CORE_ACTOR_STEP_DOWN_MAX        8.0f
#define CORE_ACTOR_STEP_SNAP_EPSILON    0.0002f
#define CORE_ACTOR_BONE_HIT_ENTRY_COUNT 0x20

typedef struct {
    u8 pad_00[0x1A4];                               /* 0x000 */
    s16 bone_entries[CORE_ACTOR_BONE_HIT_ENTRY_COUNT]; /* 0x1A4 */
} CoreActorBoneHitBehavior;

typedef struct {
    u8 pad_00[0x11C];                   /* 0x000 */
    CoreActorBoneHitBehavior *behavior; /* 0x11C */
} CoreActorBoneHitTarget;

typedef struct {
    CoreActorBoneHitTarget *actor; /* 0x000 */
} CoreActorBoneHitSlot;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreActorBoneHitCamera;

typedef struct {
    u8 pad_00[0xDC];       /* 0x000 */
    f32 radius;            /* 0x0DC */
    f32 height;            /* 0x0E0 */
    f32 eye_height_offset; /* 0x0E4 */
} CoreActorBoneHitPlayerRender;

extern CoreActorBoneHitCamera game_camera;
extern CoreActorBoneHitPlayerRender player_render_work;

extern s32 gfx_count_bone_markers(void *actor, s32 bone_id);
extern void gfx_find_nth_bone_marker_pos(void *actor, s32 bone_id, f32 *out_pos, s32 point_idx);

void core_resolve_actor_stage_collisions_unzoned(void);
void core_step_actor_up(CoreActorCollisionSlot *slot);
void core_step_actor_down(CoreActorCollisionSlot *slot);
s32 core_check_actor_bone_group_player_hit(void *slot_ptr, s32 bone_group_filter);

#endif
