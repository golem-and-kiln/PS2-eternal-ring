/* Twin-flare orbit, target converge, and burst spell types and handler prototypes. */
#ifndef ER_EFFECT_EFFECT_TWIN_FLARE_SPELLS_H
#define ER_EFFECT_EFFECT_TWIN_FLARE_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectTwinFlareVec4;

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
} EffectTwinFlareParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectTwinFlareParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    u8 pad_A0[0x78]; /* 0x0A0 */
    f32 height;      /* 0x118 */
} EffectTwinFlareTargetActor;

typedef struct {
    EffectTwinFlareTargetActor *actor; /* 0x000 */
    u8 pad_04[0x60];                   /* 0x004 */
    s16 health;                        /* 0x064 */
    u16 hit_count;                     /* 0x066 */
    u16 player_hit_count;              /* 0x068 */
    u8 pad_6A[0x116];                  /* 0x06A */
} EffectTwinFlareTargetSlot;

typedef struct {
    u16 active;                        /* 0x00 */
    u16 spell_id;                      /* 0x02 */
    u32 timer;                         /* 0x04 */
    void *owner;                       /* 0x08 */
    u32 flags;                         /* 0x0C */
    u32 max_timer;                     /* 0x10 */
    s32 sub_timer;                     /* 0x14 */
    s32 state;                         /* 0x18 */
    u8 pad_1C[0x04];                   /* 0x1C */
    EffectTwinFlareTargetSlot *target; /* 0x20 */
    u8 pad_24[0x1C];                   /* 0x24 */
    f32 scale;                         /* 0x40 */
    f32 orbit_angle_x;                 /* 0x44 */
    f32 orbit_angle_y;                 /* 0x48 */
    u8 pad_4C[0x04];                   /* 0x4C */
    f32 pos[4];                        /* 0x50 */
    f32 rot[4];                        /* 0x60 */
    s32 kind;                          /* 0x70 */
    void *meta;                        /* 0x74 */
    s8 active_flag;                    /* 0x78 */
    u8 pad_79[0x27];                   /* 0x79 */
} __attribute__((aligned(8))) EffectTwinFlareSpell;

typedef void (*EffectTwinFlareStateFunc)(EffectTwinFlareSpell *spell);

extern EffectTwinFlareParticleParams effect_particle_params;
extern EffectTwinFlareParticleExtra effect_particle_extra;
extern const EffectTwinFlareVec4 effect_scale_one_vec4;
extern const EffectTwinFlareVec4 effect_color_128_vec4;
extern const f64 effect_twin_flare_neg_half_pi;
extern const f64 effect_twin_flare_pitch_span_dp;
extern const f64 effect_twin_flare_pitch_base_dp;
extern EffectTwinFlareStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern s32 effect_check_spell_hit(EffectTwinFlareSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w29_b_max_actor_mark(EffectTwinFlareTargetSlot *target, s32 sfx_id);
extern s32 effect_w33_c_follow_target_center(EffectTwinFlareSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(EffectTwinFlareSpell *spell, f32 distance);
extern void effect_w46_e_bind_spell_target(EffectTwinFlareSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void player_emit_flare_core_halo(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha);
extern void ring_helix_spawn_arc_segment(EffectTwinFlareSpell *spell, f32 *pos_a, f32 *pos_b);
extern void ring_helix_compute_orbit_points(EffectTwinFlareSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius);
extern void player_w37_h_emit_floor_ring(EffectTwinFlareSpell *spell);
extern s32 ring_act_check_target_timeout(EffectTwinFlareSpell *spell);
extern void ring_act_spawn_random_arc(EffectTwinFlareSpell *spell, f32 radius);
extern s32 ring_cast_f_probe_max_height(void *probe_pos, f32 *out_max);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_twin_flare_spell_init(EffectTwinFlareSpell *spell);
void effect_twin_flare_orbit_update(EffectTwinFlareSpell *spell);
void effect_twin_flare_converge_update(EffectTwinFlareSpell *spell);
void effect_twin_flare_burst_update(EffectTwinFlareSpell *spell);

#endif
