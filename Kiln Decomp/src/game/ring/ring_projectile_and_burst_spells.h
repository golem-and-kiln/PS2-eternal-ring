/* Ring burst, homing bolt, and lobbed projectile spell handlers and particle helpers. */
#ifndef ER_RING_RING_PROJECTILE_AND_BURST_SPELLS_H
#define ER_RING_RING_PROJECTILE_AND_BURST_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingBurstVec4;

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
} RingBurstParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingBurstParticleExtra;

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} RingBurstActorSlot;

typedef struct {
    u16 active;                 /* 0x00 */
    u16 kind_id;                /* 0x02 */
    u32 timer;                  /* 0x04 */
    void *owner;                /* 0x08 */
    u32 flags;                  /* 0x0C */
    s32 max_timer;              /* 0x10 */
    s32 sub_timer;              /* 0x14 */
    s32 state;                  /* 0x18 */
    u8 pad_1C[0x04];            /* 0x1C */
    RingBurstActorSlot *target; /* 0x20 */
    u8 pad_24[0x0C];            /* 0x24 */
    f32 vel[2];                 /* 0x30 */
    f32 orb_size;               /* 0x38 */
    f32 orb_alpha;              /* 0x3C */
    u8 pad_40[0x10];            /* 0x40 */
    f32 pos[4];                 /* 0x50 */
    f32 rot[4];                 /* 0x60 */
    s32 kind;                   /* 0x70 */
    s32 damage;                 /* 0x74 */
    s8 active_flag;             /* 0x78 */
    u8 pad_79[0x02];            /* 0x79 */
    s8 se_slot;                 /* 0x7B */
    u8 pad_7C[0x24];            /* 0x7C */
} __attribute__((aligned(8))) RingBurstSpell;

typedef void (*RingBurstStateFunc)(RingBurstSpell *spell);
typedef s32 (*RingBurstMoveFunc)(RingBurstSpell *spell);

extern RingBurstMoveFunc effect_spell_gravity_move_funcs[];
extern RingBurstStateFunc effect_spell_state_funcs[];
extern RingBurstParticleParams effect_particle_params;
extern RingBurstParticleExtra effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern f32 ring_burst_neg_zero_bias;
extern const RingBurstVec4 wind_spell_unit_vec;
extern const RingBurstVec4 wind_spell_gray_color;
extern const RingBurstVec4 ring_bolt_trail_scale_vec4;
extern const RingBurstVec4 ring_floor_ripple_scale_vec4;
extern const RingBurstVec4 ring_burst_cyan_tint_vec4;
extern const RingBurstVec4 ring_lob_trail_scale_vec4;
extern const RingBurstVec4 ring_lob_trail_color_vec4;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern s32 effect_check_spell_hit(RingBurstSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void effect_w29_b_max_actor_rank(RingBurstActorSlot *actor_slot, s32 value);
extern void effect_w29_b_set_spell_faction(RingBurstSpell *spell, s32 param);
extern RingBurstSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_find_spell_target(RingBurstSpell *spell);
extern s32 effect_w33_c_follow_target_center(RingBurstSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_w33_a_set_launch_vel(RingBurstSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 ui_menu_effect_probe_max_c(void *probe_pos, f32 *out_max);
extern f32 ui_menu_effect_sin_acos_c(f32 value);

void ring_spawn_floor_reflect_particle(RingBurstSpell *spell);
void ring_burst_spell_charge_state(RingBurstSpell *spell);
void ring_burst_spell_fly_state(RingBurstSpell *spell);
void ring_burst_spell_detonate_state(RingBurstSpell *spell);
void ring_bolt_spell_update(RingBurstSpell *spell);
void ring_lob_spell_init(RingBurstSpell *spell);
void ring_lob_spell_update(RingBurstSpell *spell);
void ring_arc_orb_spell_init(RingBurstSpell *spell);

#endif
