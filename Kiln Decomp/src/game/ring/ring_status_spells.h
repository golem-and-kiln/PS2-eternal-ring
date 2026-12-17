/* Ring snare detonation, cure, and barrier status spell handlers and particle helpers. */
#ifndef ER_RING_RING_STATUS_SPELLS_H
#define ER_RING_RING_STATUS_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} RingStatusVec4;

typedef union {
    u64 raw;
    struct {
        s32 low;
        s32 high;
    } words;
} RingStatusParticleTag;

typedef struct {
    RingStatusParticleTag tag; /* 0x00 */
    s32 life;                  /* 0x08 */
    s32 fade;                  /* 0x0C */
    s32 param_10;              /* 0x10 */
    s32 param_14;              /* 0x14 */
    s32 param_18;              /* 0x18 */
    u32 ctrl;                  /* 0x1C */
} RingStatusParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingStatusParticleExtra;

typedef struct {
    u8 pad_00[0x272];     /* 0x000 */
    s16 status_timers[8]; /* 0x272 */
    u8 pad_282[0x27E];    /* 0x282 */
} RingStatusGameWorkState;

typedef struct {
    u8 pad_00[0x19C];  /* 0x000 */
    s32 barrier_timer; /* 0x19C */
    u8 pad_1A0[0x20];  /* 0x1A0 */
} RingStatusRenderWork;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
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
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) RingStatusSpell;

extern const RingStatusVec4 map_spell_default_color;
extern const RingStatusVec4 ring_snare_flash_color;
extern const f64 ring_cure_particle_scale_min;
extern const RingStatusVec4 effect_scale_one_vec4;
extern RingStatusParticleParams effect_particle_params;
extern RingStatusParticleExtra effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern RingStatusGameWorkState game_work_state;
extern RingStatusRenderWork player_render_work;
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(RingStatusSpell *spell, s32 param, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_cast_c_calc_front_pos(RingStatusSpell *spell, f32 *out_pos);
extern void ring_cast_c_spawn_charge_orb(RingStatusSpell *spell, f32 scale);
extern void ring_spell_snare_hide_actor(RingStatusSpell *spell);
extern void ring_spell_snare_show_actor(RingStatusSpell *spell);
extern void ring_snare_spawn_detonate_fx(RingStatusSpell *spell);
extern void ring_snare_spawn_vortex_fx(f32 *pos);
extern void ring_snare_spawn_shatter_fx(f32 *pos);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_spell_snare_detonate(RingStatusSpell *spell);
void ring_spell_cure_update(RingStatusSpell *spell);
void ring_cure_spawn_particles(void);
void ring_cure_spawn_sparkle_flash(void);
void ring_spell_barrier_update(RingStatusSpell *spell);
void ring_barrier_spawn_aura_pulse(void);

#endif
