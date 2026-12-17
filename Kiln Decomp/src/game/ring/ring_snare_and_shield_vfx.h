/* Ring snare lock-ring sparks, gyro shield rings, sphere burst, and beam arc VFX. */
#ifndef ER_RING_RING_SNARE_AND_SHIELD_VFX_H
#define ER_RING_RING_SNARE_AND_SHIELD_VFX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingSnareShieldVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 20;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 11;
    } bits;
} RingSnareShieldParticleCtrl;

typedef struct {
    s32 life;                         /* 0x00 */
    s32 fade;                         /* 0x04 */
    s32 param_08;                     /* 0x08 */
    s32 param_0C;                     /* 0x0C */
    s32 param_10;                     /* 0x10 */
    s32 param_14;                     /* 0x14 */
    s32 param_18;                     /* 0x18 */
    RingSnareShieldParticleCtrl ctrl; /* 0x1C */
} RingSnareShieldParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingSnareShieldParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    s32 phase_timer;   /* 0x1C */
    void *target;      /* 0x20 */
    void *active_slot; /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
} __attribute__((aligned(8))) RingSnareShieldSpell;

extern f32 sin_cos_table[];
extern RingSnareShieldParticleParams effect_particle_params;
extern RingSnareShieldParticleExtra effect_particle_extra;
extern const RingSnareShieldVec4 effect_scale_one_vec4;
extern const RingSnareShieldVec4 effect_color_128_vec4;
extern const RingSnareShieldVec4 player_burst_spark_color_vec4;
extern RingSnareShieldVec4 map_spell_trail_palette[];

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_cast_c_calc_front_pos(void *spell, f32 *out_pos);

void ring_snare_vfx_spawn_node_sparks(f32 *pos);
void ring_snare_vfx_spawn_lock_ring(RingSnareShieldSpell *spell);
void ring_shield_vfx_emit_gyro_rings(RingSnareShieldSpell *spell);
void ring_shield_vfx_spawn_sphere_burst(RingSnareShieldSpell *spell);
void ring_shield_vfx_emit_beam_arc(f32 *pos, f32 *vel, f32 *target_pos);

#endif
