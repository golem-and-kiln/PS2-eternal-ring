/* Ring spell state dispatchers, particle effects, and target helpers. */
#ifndef ER_RING_RING_SPELL_H
#define ER_RING_RING_SPELL_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingSpellVec4;

typedef struct {
    u8 pad_00[0xE8]; /* 0x00 */
    u16 flags;       /* 0xE8 */
} RingSpellActor;

typedef struct {
    u8 pad_00[0x04];       /* 0x00 */
    RingSpellActor *actor; /* 0x04 */
} RingSpellTargetSlot;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 pad_02;                       /* 0x02 */
    u32 timer;                        /* 0x04 */
    void *owner;                      /* 0x08 */
    u32 flags;                        /* 0x0C */
    s32 max_timer;                    /* 0x10 */
    s32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    s32 phase_timer;                  /* 0x1C */
    ActiveActorSlot *target_actor;    /* 0x20 */
    RingSpellTargetSlot *active_slot; /* 0x24 */
    u8 pad_28[0x28];                  /* 0x28 */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
    s32 kind;                         /* 0x70 */
    u32 pad_74;                       /* 0x74 */
    s8 active_flag;                   /* 0x78 */
    u8 pad_79[2];                     /* 0x79 */
    s8 se_slot;                       /* 0x7B */
    u8 pad_7C[0x24];                  /* 0x7C */
} __attribute__((aligned(8))) RingSpell;

typedef union {
    u64 raw;
    struct {
        s32 low;
        s32 high;
    } words;
} RingParticleTag;

typedef struct {
    u32 pad_0 : 20;
    u32 attr_flag_bit4 : 1;
} RingParticleFlags;

typedef struct {
    RingParticleTag tag; /* 0x00 */
    s32 life;            /* 0x08 */
    s32 fade;            /* 0x0C */
    s32 param_10;        /* 0x10 */
    s32 param_14;        /* 0x14 */
    s32 param_18;        /* 0x18 */
    u32 ctrl;            /* 0x1C */
} RingParticleParams;

typedef void (*RingSpellStateFunc)(RingSpell *spell);

extern RingParticleParams effect_particle_params;
extern s32 player_barrier_lightning_timer[];
extern RingSpellStateFunc ring_snare_state_funcs[];
extern RingSpellStateFunc ring_missile_state_funcs[];
extern RingSpellStateFunc ring_spell_beam_state_funcs[];
extern const RingSpellVec4 effect_color_128_vec4;
extern const RingSpellVec4 player_spell_scale_vec4;
extern const RingSpellVec4 effect_scale_three_quarter_vec4;

extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern void gfx_update_model_anim(s32 entity);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern RingSpell *menu_spell_find_matching_slot(RingSpell *spell);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void effect_w33_c_find_spell_target(void);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern void effect_w29_b_set_active_actor_marks(s32 sfx_id);
extern void effect_w29_b_set_spell_faction(RingSpell *spell, s32 param);
extern void ring_cure_spawn_particles(void);
extern void ring_cast_c_calc_front_pos(RingSpell *spell, f32 *out_pos);
extern void ring_cast_c_spawn_random_spark(f32 *pos);
extern void ring_cast_c_spawn_charge_orb(RingSpell *spell, f32 scale);
extern void ring_snare_vfx_spawn_lock_ring(RingSpell *spell);
extern void ring_w50_i_spawn_cast_flash(RingSpell *spell);
extern s32 ring_cast_c_snap_target_floor(RingSpell *spell, f32 dist);
extern void ring_w50_g_update_orbit_pos(RingSpell *spell, s32 timer);
extern void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);

void ring_spell_snare_hide_target(RingSpell *spell);
void ring_spell_snare_release_target(RingSpell *spell);
void ring_spell_snare_init(RingSpell *spell);
void ring_spell_snare_update(RingSpell *spell);
void ring_spell_snare_charge(RingSpell *spell);
void ring_spell_snare_lock(RingSpell *spell);
void ring_spell_snare_fade(RingSpell *spell);
void ring_spell_snare_hide_actor(RingSpell *spell);
void ring_spell_snare_show_actor(RingSpell *spell);
void ring_spell_cure_init(RingSpell *spell);
void ring_spell_barrier_init(RingSpell *spell);
void ring_spell_missile_update(RingSpell *spell);
void ring_spell_beam_init(RingSpell *spell);
void ring_spell_beam_update(RingSpell *spell);
void ring_spell_beam_sustain(RingSpell *spell);

#endif
