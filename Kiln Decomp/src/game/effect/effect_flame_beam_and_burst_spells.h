/* Flame burst ring, continuous flame beam, beam detonation, and pillar burst spell handlers. */
#ifndef ER_EFFECT_EFFECT_FLAME_BEAM_AND_BURST_SPELLS_H
#define ER_EFFECT_EFFECT_FLAME_BEAM_AND_BURST_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectFlameBeamVec4;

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
} EffectFlameBeamParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectFlameBeamParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    u32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 move_speed;  /* 0x30 */
    u8 pad_34[0x1C]; /* 0x34 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectFlameBeamSpell;

typedef void (*EffectFlameBeamStateFunc)(EffectFlameBeamSpell *spell);
typedef void (*EffectFlameBeamBurstFunc)(EffectFlameBeamSpell *spell, f32 *burst_pos);

extern EffectFlameBeamParticleParams effect_particle_params;
extern EffectFlameBeamParticleExtra effect_particle_extra;
extern const EffectFlameBeamVec4 effect_scale_one_vec4;
extern const EffectFlameBeamVec4 effect_color_128_vec4;
extern EffectFlameBeamStateFunc effect_spell_state_funcs[];
extern EffectFlameBeamBurstFunc effect_flame_beam_burst_funcs[];
extern f32 effect_last_spawn_pos[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectFlameBeamSpell *spell, s32 param, f32 scale);
extern void effect_w33_c_find_spell_target(EffectFlameBeamSpell *spell);
extern void menu_spell_clear_extra(EffectFlameBeamSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_flame_burst_ring_update(EffectFlameBeamSpell *spell);
void effect_flame_beam_spell_update(EffectFlameBeamSpell *spell);
void effect_flame_beam_burst_emit(EffectFlameBeamSpell *spell, f32 *burst_pos);
void effect_flame_pillar_burst_update(EffectFlameBeamSpell *spell);

#endif
