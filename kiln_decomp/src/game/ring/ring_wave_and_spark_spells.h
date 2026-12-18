/* Wave and spark ring spell state handlers, shockwave emitters, and particle helpers. */
#ifndef ER_RING_RING_WAVE_AND_SPARK_SPELLS_H
#define ER_RING_RING_WAVE_AND_SPARK_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingWaveSparkVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingWaveSparkParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingWaveSparkParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    s32 phase_timer; /* 0x1C */
    u8 pad_20[0x30]; /* 0x20 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) RingWaveSparkSpell;

typedef void (*RingWaveSparkStateFunc)(RingWaveSparkSpell *spell);

extern f32 sin_cos_table[];
extern RingWaveSparkParticleParams effect_particle_params;
extern RingWaveSparkParticleExtra effect_particle_extra;
extern RingWaveSparkStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern const RingWaveSparkVec4 wind_spell_unit_vec;
extern const RingWaveSparkVec4 wind_spell_gray_color;
extern const RingWaveSparkVec4 ring_bolt_trail_scale_vec4;
extern const RingWaveSparkVec4 ring_wave_tint_color_vec4;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(RingWaveSparkSpell *spell, s32 param, f32 scale);
extern void effect_w29_b_set_spell_faction(RingWaveSparkSpell *spell, s32 param);
extern RingWaveSparkSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern s32 effect_w33_c_follow_target_center(RingWaveSparkSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(RingWaveSparkSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(RingWaveSparkSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 ui_menu_effect_check_target_flag20(RingWaveSparkSpell *spell);
extern s32 ui_menu_effect_probe_max_b(void *probe_pos, f32 *out_max);
extern f32 ui_menu_effect_sin_acos_b(f32 value);

void ring_wave_spell_init(RingWaveSparkSpell *spell);
void ring_wave_spell_charge_state(RingWaveSparkSpell *spell);
void ring_wave_spell_active_state(RingWaveSparkSpell *spell);
void ring_wave_spell_burst_state(RingWaveSparkSpell *spell);
void ring_spark_spell_charge_state(RingWaveSparkSpell *spell);
void ring_spark_spell_active_state(RingWaveSparkSpell *spell);

#endif
