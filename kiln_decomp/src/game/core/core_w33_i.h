/* Bone and spell collision queries against player and actor bounds. */
#ifndef ER_CORE_CORE_W33_I_H
#define ER_CORE_CORE_W33_I_H

#include "common.h"

#define CORE_W33_I_SPR_BASE 0x70000000
#define CORE_W33_I_COLLISION ((CoreW33ICollisionResult *)CORE_W33_I_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit;      /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW33ICollisionResult;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} CoreW33ICamera;

typedef struct {
    u8 pad_00[0x90];  /* 0x000 */
    f32 pos[4];       /* 0x090 */
    u8 pad_A0[0x74];  /* 0x0A0 */
    f32 radius;       /* 0x114 */
    f32 height;       /* 0x118 */
} CoreW33IActor;

typedef struct {
    CoreW33IActor *actor; /* 0x00 */
} CoreW33IActorSlot;

typedef struct {
    u8 pad_00[0x02]; /* 0x00 */
    u8 shape_a;      /* 0x02 */
    u8 shape_b;      /* 0x03 */
    f32 radius_a;    /* 0x04 */
    f32 height_a;    /* 0x08 */
    f32 radius_b;    /* 0x0C */
    f32 height_b;    /* 0x10 */
} CoreW33ISpellMeta;

typedef struct {
    u8 pad_00[0x50];         /* 0x00 */
    f32 pos[4];              /* 0x50 */
    u8 pad_60[0x14];         /* 0x60 */
    CoreW33ISpellMeta *meta; /* 0x74 */
} CoreW33ISpell;

extern CoreW33ICamera game_camera;
extern f32 player_eye_height_offset[];

extern void gfx_find_nth_bone_marker_pos(s32 actor_ptr, s32 bone_id, f32 *out_pos, s32 mode);
extern void core_w45_d_cylinder_cylinder(f32 *actor_pos, f32 *spell_pos, f32 radius, f32 height, f32 reach, f32 reach_height);
extern void core_w45_d_point_cylinder(f32 *pos_a, f32 *pos_b, f32 radius_sq, f32 height);
extern void game_loop_b_sphere_cylinder(f32 *base, f32 *centre, f32 radius, f32 height, f32 reach);

void core_w33_i_noop(void);
s32 core_w33_i_check_bone_player_hit(s32 actor, s32 bone_id, s32 mode, f32 radius, f32 height);
s32 core_w33_i_check_spell_actor_hit(CoreW33IActorSlot *slot, CoreW33ISpell *spell, s32 mode);

#endif
