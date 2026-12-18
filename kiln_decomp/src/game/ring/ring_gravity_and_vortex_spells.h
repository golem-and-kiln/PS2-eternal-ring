/* Gravity-moving burst orb, beam charge VFX, and ground-following vortex spell handlers. */
#ifndef ER_RING_RING_GRAVITY_AND_VORTEX_SPELLS_H
#define ER_RING_RING_GRAVITY_AND_VORTEX_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingGravityVortexVec4;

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
} RingGravityVortexParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingGravityVortexParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 kind_id;     /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x1C]; /* 0x1C */
    f32 orb_size;    /* 0x38 */
    f32 orb_alpha;   /* 0x3C */
    u8 pad_40[0x10]; /* 0x40 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x02]; /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) RingGravityVortexSpell;

typedef u32 (*RingGravityVortexMoveFunc)(RingGravityVortexSpell *spell);

extern RingGravityVortexMoveFunc effect_spell_move_ground_fn;
extern RingGravityVortexMoveFunc effect_spell_gravity_move_funcs[];
extern RingGravityVortexParticleParams effect_particle_params;
extern RingGravityVortexParticleExtra effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern f32 ring_vortex_color_bias_r;
extern const RingGravityVortexVec4 wind_spell_unit_vec;
extern const RingGravityVortexVec4 wind_spell_gray_color;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern s32 effect_check_spell_hit(RingGravityVortexSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w33_c_find_spell_target(RingGravityVortexSpell *spell);
extern void menu_spell_clear_extra(RingGravityVortexSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void ring_gravity_burst_spell_update(RingGravityVortexSpell *spell);
void ring_beam_spawn_charge_fx(RingGravityVortexSpell *spell, f32 *pos, f32 *rot);
void ring_ground_vortex_spell_update(RingGravityVortexSpell *spell);

#endif
