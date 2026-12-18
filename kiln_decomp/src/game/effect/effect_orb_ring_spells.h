/* Spinning multi-ring orb, aura burst, and trailing bolt spell update handlers. */
#ifndef ER_EFFECT_EFFECT_ORB_RING_SPELLS_H
#define ER_EFFECT_EFFECT_ORB_RING_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectOrbRingVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectOrbRingParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectOrbRingParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x2C];   /* 0x1C */
    f32 orbit_angle_x; /* 0x48 */
    f32 orbit_angle_y; /* 0x4C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    void *meta;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x02];   /* 0x79 */
    s8 se_slot;        /* 0x7B */
    u8 pad_7C[0x24];   /* 0x7C */
} __attribute__((aligned(8))) EffectOrbRingSpell;

typedef void (*EffectOrbRingStateFunc)(EffectOrbRingSpell *spell);

extern EffectOrbRingParticleParams effect_particle_params;
extern EffectOrbRingParticleExtra effect_particle_extra;
extern const EffectOrbRingVec4 effect_scale_one_vec4;
extern const EffectOrbRingVec4 effect_color_128_vec4;
extern EffectOrbRingStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern EffectOrbRingSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectOrbRingSpell *spell, s32 param, f32 scale);
extern void player_emit_aura_burst_particles(EffectOrbRingSpell *spell);
extern void ring_emit_helix_burst_particles(EffectOrbRingSpell *spell);
extern void ring_seal_spawn_floor_wave(EffectOrbRingSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_spinning_orb_spell_update(EffectOrbRingSpell *spell);
void effect_aura_burst_spell_update(EffectOrbRingSpell *spell);
void effect_trail_bolt_spell_update(EffectOrbRingSpell *spell);
void effect_calc_random_rear_offset(EffectOrbRingSpell *spell, f32 *out_pos, f32 *out_rot);

#endif
