/* Wave burst, aura orb ring, and bind/seal spell state handlers. */
#ifndef ER_RING_RING_AURA_BIND_SEAL_SPELLS_H
#define ER_RING_RING_AURA_BIND_SEAL_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} RingAuraBindSealVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingAuraBindSealParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingAuraBindSealParticleExtra;

typedef struct {
    u8 pad_00[0xE0];       /* 0x000 */
    f32 height;            /* 0x0E0 */
    f32 eye_height_offset; /* 0x0E4 */
    u8 pad_E8[0xB8];       /* 0x0E8 */
    s32 aura_timer;        /* 0x1A0 */
} RingAuraBindSealRenderWork;

typedef struct {
    f32 pos[4]; /* 0x00 */
} RingAuraBindSealCamera;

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
    void *target_actor;/* 0x20 */
    void *active_slot; /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    u32 pad_74;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) RingAuraBindSealSpell;

extern const RingAuraBindSealVec4 effect_scale_one_vec4;
extern const RingAuraBindSealVec4 effect_color_128_vec4;
extern const RingAuraBindSealVec4 ring_aura_orb_scale_vec4;
extern RingAuraBindSealParticleParams effect_particle_params;
extern RingAuraBindSealParticleExtra effect_particle_extra;
extern RingAuraBindSealRenderWork player_render_work;
extern RingAuraBindSealCamera game_camera;
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void *effect_find_nearest_target(f32 *out_dist);
extern s32 effect_check_spell_hit(RingAuraBindSealSpell *spell, s32 param, f32 scale);
extern void effect_w29_b_max_actor_mark(void *target, s32 sfx_id);
extern RingAuraBindSealSpell *menu_spell_find_matching_slot(RingAuraBindSealSpell *spell);
extern void menu_spell_clear_extra(RingAuraBindSealSpell *spell);
extern s32 ring_cast_a_snap_to_target_center(RingAuraBindSealSpell *spell);
extern void ring_act_hide_target(RingAuraBindSealSpell *spell);
extern void ring_act_release_target(RingAuraBindSealSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

extern void ring_shockwave_spawn_pulse_burst(RingAuraBindSealSpell *spell);
extern void ring_shockwave_spawn_final_burst(RingAuraBindSealSpell *spell);
extern void ring_flank_emit_wing_particles(RingAuraBindSealSpell *spell);
extern void ring_flank_spawn_crests(RingAuraBindSealSpell *spell);
extern void ring_burst_fx_spawn_charge_sparks(RingAuraBindSealSpell *spell);
extern void ring_burst_fx_spawn_radial_explosion(RingAuraBindSealSpell *spell);
extern void ring_burst_fx_spawn_expanding_wings(RingAuraBindSealSpell *spell, u32 timer);
extern void ring_burst_fx_spawn_eased_wings(RingAuraBindSealSpell *spell, u32 timer);

void ring_wave_spell_burst(RingAuraBindSealSpell *spell);
void ring_act_aura_update(RingAuraBindSealSpell *spell);
void ring_act_aura_spawn_orb(RingAuraBindSealSpell *spell, f32 angle, f32 alpha_scale);
void ring_act_bind_init(RingAuraBindSealSpell *spell);
void ring_act_bind_charge(RingAuraBindSealSpell *spell);
void ring_act_bind_active(RingAuraBindSealSpell *spell);
void ring_act_seal_charge(RingAuraBindSealSpell *spell);
void ring_act_seal_active(RingAuraBindSealSpell *spell);

#endif
