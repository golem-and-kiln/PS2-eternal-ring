/* Blast, beam, target-orb, and ground-trail emitter spell handlers. */
#ifndef ER_EFFECT_EFFECT_BEAM_AND_TARGET_EMITTERS_H
#define ER_EFFECT_EFFECT_BEAM_AND_TARGET_EMITTERS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectBeamTargetVec4;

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
} EffectBeamTargetParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectBeamTargetParticleExtra;

typedef struct {
    u8 pad_00[0x2C]; /* 0x00 */
    f32 *target_pos; /* 0x2C */
    u8 pad_30[0x2A]; /* 0x30 */
    u8 status_flags; /* 0x5A */
} EffectBeamTargetOwnerSlot;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 spell_id;                     /* 0x02 */
    u32 timer;                        /* 0x04 */
    EffectBeamTargetOwnerSlot *owner; /* 0x08 */
    u32 flags;                        /* 0x0C */
    u32 max_timer;                    /* 0x10 */
    u32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    u8 pad_1C[0x04];                  /* 0x1C */
    ActiveActorSlot *target;          /* 0x20 */
    u8 pad_24[0x0C];                  /* 0x24 */
    f32 spread;                       /* 0x30 */
    u8 pad_34[0x1C];                  /* 0x34 */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
    s32 kind;                         /* 0x70 */
    void *meta;                       /* 0x74 */
    s8 active_flag;                   /* 0x78 */
    u8 pad_79[0x27];                  /* 0x79 */
} __attribute__((aligned(8))) EffectBeamTargetSpell;

extern EffectBeamTargetParticleParams effect_particle_params;
extern EffectBeamTargetParticleExtra effect_particle_extra;
extern const EffectBeamTargetVec4 effect_scale_one_vec4;
extern const EffectBeamTargetVec4 effect_color_128_vec4;
extern const EffectBeamTargetVec4 effect_vec4_0_1_1_1;
extern const EffectBeamTargetVec4 effect_color_gold_128_vec4;
extern f32 effect_last_spawn_pos[];
extern f32 wind_spell_jitter_table[];

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern s32 effect_check_spell_hit(EffectBeamTargetSpell *spell, s32 param, f32 scale);
extern s32 effect_w29_b_copy_target_pos(EffectBeamTargetSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_cast_f_place_target_a(EffectBeamTargetSpell *spell, f32 *out_pos, f32 dist);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_blast_emitter_update(EffectBeamTargetSpell *spell);
void effect_beam_emitter_update(EffectBeamTargetSpell *spell);
void effect_target_orb_seek_update(EffectBeamTargetSpell *spell);
void effect_target_orb_burst_update(EffectBeamTargetSpell *spell);
void effect_ground_trail_emitter_update(EffectBeamTargetSpell *spell);

#endif
