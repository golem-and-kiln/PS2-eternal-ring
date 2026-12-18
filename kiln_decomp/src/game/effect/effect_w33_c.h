/* Effect camera flash, target search, actor hit masks, and target tracking helpers. */
#ifndef ER_EFFECT_EFFECT_W33_C_H
#define ER_EFFECT_EFFECT_W33_C_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectW33CVec4;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EffectW33CCamera;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectW33CParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectW33CParticleExtra;

typedef struct {
    u8 pad_00[0x90];  /* 0x000 */
    f32 pos[4];       /* 0x090 */
    u8 pad_A0[0x78];  /* 0x0A0 */
    f32 height;       /* 0x118 */
} EffectW33CActorData;

typedef struct {
    EffectW33CActorData *actor; /* 0x00 */
    u16 active;                 /* 0x04 */
    u8 bit_index;               /* 0x06 */
    u8 slot_active;             /* 0x07 */
    u8 pad_08[0x178];           /* 0x08 */
} EffectW33CActorSlot;

typedef struct {
    u8 pad_00[0x14]; /* 0x00 */
    f32 range;       /* 0x14 */
} EffectW33CSpellMeta;

typedef struct {
    u16 active;                  /* 0x00 */
    u16 spell_id;                /* 0x02 */
    u32 timer;                   /* 0x04 */
    void *owner;                 /* 0x08 */
    u32 flags;                   /* 0x0C */
    u32 max_timer;               /* 0x10 */
    s32 sub_timer;               /* 0x14 */
    s32 state;                   /* 0x18 */
    u8 pad_1C[0x04];             /* 0x1C */
    EffectW33CActorSlot *target; /* 0x20 */
    u8 pad_24[0x2C];             /* 0x24 */
    f32 pos[4];                  /* 0x50 */
    f32 rot[4];                  /* 0x60 */
    s32 kind;                    /* 0x70 */
    EffectW33CSpellMeta *meta;   /* 0x74 */
    s8 active_flag;              /* 0x78 */
    u8 pad_79[0x07];             /* 0x79 */
    u8 hit_bits[0x20];           /* 0x80 */
} __attribute__((aligned(8))) EffectW33CSpell;

extern f32 sin_cos_table[];
extern EffectW33CCamera game_camera;
extern f32 player_eye_height_offset[];
extern EffectW33CParticleParams effect_particle_params;
extern EffectW33CParticleExtra effect_particle_extra;
extern f32 effect_camera_spawn_pos[4];
extern const EffectW33CVec4 effect_camera_flash_scale_vec4;

extern EffectW33CActorSlot *math_find_nearest_actor(f32 *pos, f32 *out_pos, f32 range);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha);
void effect_w33_c_copy_camera_ground_pos(void);
void effect_w33_c_find_spell_target(EffectW33CSpell *spell);
s32 effect_w33_c_is_actor_hit(EffectW33CSpell *spell, EffectW33CActorSlot *actor_slot);
void effect_w33_c_mark_actor_hit(EffectW33CSpell *spell, EffectW33CActorSlot *actor_slot);
u64 effect_w33_c_is_player_hit(EffectW33CSpell *spell);
void effect_w33_c_mark_player_hit(EffectW33CSpell *spell);
s32 effect_w33_c_follow_target_center(EffectW33CSpell *spell);

#endif
