/* Ring spell launch velocity, particle timer copy, beam state machine, and floor-snap helpers. */
#ifndef ER_RING_RING_W33_A_H
#define ER_RING_RING_W33_A_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingW33AVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingW33AParticleParams;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    f32 speed;       /* 0x18 */
} RingW33AMeta;

typedef struct {
    u16 active;         /* 0x00 */
    u16 pad_02;         /* 0x02 */
    u32 timer;          /* 0x04 */
    void *owner;        /* 0x08 */
    u32 flags;          /* 0x0C */
    s32 max_timer;      /* 0x10 */
    s32 sub_timer;      /* 0x14 */
    s32 state;          /* 0x18 */
    u8 pad_1C[0x14];    /* 0x1C */
    f32 vel[2];         /* 0x30 */
    f32 orb_size;       /* 0x38 */
    f32 orb_alpha;      /* 0x3C */
    u8 pad_40[0x10];    /* 0x40 */
    f32 pos[4];         /* 0x50 */
    f32 rot[4];         /* 0x60 */
    s32 kind;           /* 0x70 */
    RingW33AMeta *meta; /* 0x74 */
    s8 active_flag;     /* 0x78 */
    u8 pad_79[0x27];    /* 0x79 */
} __attribute__((aligned(8))) RingW33ASpell;

typedef void (*RingW33AStateFunc)(RingW33ASpell *spell);

extern RingW33AParticleParams effect_particle_params;
extern RingW33AStateFunc ring_beam_tornado_spell_funcs[];
extern const RingW33AVec4 wind_spell_unit_vec;
extern const RingW33AVec4 wind_spell_gray_color;
extern s32 stage_actor_model_slots;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern void effect_w45_a_offset_pos_by_rot(RingW33ASpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(RingW33ASpell *spell);
extern void ring_beam_spawn_charge_fx(RingW33ASpell *spell, f32 *pos, f32 *rot);
extern f32 effect_w29_b_calc_launch_pitch(RingW33ASpell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void ui_menu_effect_aim_player_bones(RingW33ASpell *spell);
extern void ui_menu_effect_step_back_by_rot(f32 *pos, f32 *rot);

void ring_w33_a_set_launch_vel(RingW33ASpell *spell);
void ring_w33_a_copy_particle_timer(RingW33ASpell *spell);
void ring_w33_a_init_beam_spell(RingW33ASpell *spell);
void ring_w33_a_update_beam_spell(RingW33ASpell *spell);
void ring_w33_a_beam_charge_update(RingW33ASpell *spell);
void ring_w33_a_beam_fire_update(RingW33ASpell *spell);
void ring_w33_a_init_floor_spell(RingW33ASpell *spell);

#endif
