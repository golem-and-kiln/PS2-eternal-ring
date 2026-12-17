/* Target-lock ray seeker/burst, ground surge, and delayed chain-spawn spell handlers. */
#ifndef ER_EFFECT_EFFECT_TARGET_RAY_AND_SURGE_SPELLS_H
#define ER_EFFECT_EFFECT_TARGET_RAY_AND_SURGE_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectTargetRayVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} EffectTargetRayParticleConfig;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectTargetRayParticleExtra;

typedef struct {
    u16 active;              /* 0x00 */
    u16 spell_id;            /* 0x02 */
    u32 timer;               /* 0x04 */
    void *owner;             /* 0x08 */
    u32 flags;               /* 0x0C */
    s32 max_timer;           /* 0x10 */
    s32 sub_timer;           /* 0x14 */
    s32 state;               /* 0x18 */
    u8 pad_1C[0x04];         /* 0x1C */
    ActiveActorSlot *target; /* 0x20 */
    u8 pad_24[0x2C];         /* 0x24 */
    f32 pos[4];              /* 0x50 */
    f32 rot[4];              /* 0x60 */
    s32 kind;                /* 0x70 */
    void *meta;              /* 0x74 */
    s8 active_flag;          /* 0x78 */
    u8 pad_79[0x27];         /* 0x79 */
} __attribute__((aligned(8))) EffectTargetRaySpell;

typedef u32 (*EffectTargetRayMoveFn)(EffectTargetRaySpell *spell);

extern EffectTargetRayParticleConfig effect_particle_params;
extern EffectTargetRayParticleExtra effect_particle_extra;
extern const EffectTargetRayVec4 effect_scale_one_vec4;
extern const EffectTargetRayVec4 effect_color_128_vec4;
extern EffectTargetRayMoveFn effect_spell_move_ground_fn;
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern s32 effect_check_spell_hit(EffectTargetRaySpell *spell, s32 param, f32 scale);
extern s32 effect_w29_b_copy_target_pos(EffectTargetRaySpell *spell);
extern EffectTargetRaySpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_find_spell_target(EffectTargetRaySpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_cast_f_place_target_b(EffectTargetRaySpell *spell, f32 *out_pos, f32 dist);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_target_ray_seek_update(EffectTargetRaySpell *spell);
void effect_target_ray_burst_update(EffectTargetRaySpell *spell);
void effect_ground_surge_spell_update(EffectTargetRaySpell *spell);
void effect_delayed_chain_spawn_update(EffectTargetRaySpell *spell);

#endif
