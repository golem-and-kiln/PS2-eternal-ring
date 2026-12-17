/* Beacon pillar, storm vortex burst, ground storm chain, and wave bolt spell handlers. */
#ifndef ER_EFFECT_EFFECT_BEACON_AND_STORM_SPELLS_H
#define ER_EFFECT_EFFECT_BEACON_AND_STORM_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectBeaconStormVec4;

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
} EffectBeaconStormParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectBeaconStormParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x04]; /* 0x1C */
    void *target;    /* 0x20 */
    u8 pad_24[0x2C]; /* 0x24 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x02]; /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) EffectBeaconStormSpell;

typedef u32 (*EffectBeaconStormMoveFn)(EffectBeaconStormSpell *spell);

extern EffectBeaconStormParticleParams effect_particle_params;
extern EffectBeaconStormParticleExtra effect_particle_extra;
extern const EffectBeaconStormVec4 effect_scale_one_vec4;
extern const EffectBeaconStormVec4 effect_color_128_vec4;
extern EffectBeaconStormMoveFn effect_spell_move_ground_fn;
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void effect_w29_b_max_actor_mark(void *target, s32 value);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_find_spell_target(EffectBeaconStormSpell *spell);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectBeaconStormSpell *spell, s32 param, f32 scale);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 ring_cast_e_check_ground_hit(EffectBeaconStormSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_beacon_pillar_spell_update(EffectBeaconStormSpell *spell);
void effect_storm_vortex_burst_update(EffectBeaconStormSpell *spell);
void effect_ground_storm_chain_update(EffectBeaconStormSpell *spell);
void effect_ground_wave_bolt_update(EffectBeaconStormSpell *spell);

#endif
