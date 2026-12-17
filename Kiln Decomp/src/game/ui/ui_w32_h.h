/* Spell emitter state dispatcher and flight particle spawner (0x001B4DF8, 0x001B4ED0). */
#ifndef ER_UI_UI_W32_H_H
#define ER_UI_UI_W32_H_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} UiW32HVec4;

typedef struct {
    u32 pad_0 : 18;
    u32 attr_flag_bit2 : 1;
} UiW32HParticleFlags;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiW32HParticleParams;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x34];   /* 0x1C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) UiW32HSpell;

typedef void (*UiW32HStateFunc)(UiW32HSpell *spell);

extern UiW32HParticleParams effect_particle_params;
extern UiW32HStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern UiW32HStateFunc ui_emitter_a_state_funcs[];
extern const UiW32HVec4 wind_spell_unit_vec;
extern const UiW32HVec4 wind_spell_gray_color;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(UiW32HSpell *spell, s32 param, f32 scale);
extern void effect_w33_c_find_spell_target(void);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ui_w32_h_spell_update(UiW32HSpell *spell);
void ui_w32_h_spell_fly(UiW32HSpell *spell);

#endif
