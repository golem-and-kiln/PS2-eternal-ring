/* Orbiting spell follow, particle emission, and target steering helpers (0x001B8680 - 0x001B8BBC). */
#ifndef ER_UI_UI_ORBIT_SPELL_H
#define ER_UI_UI_ORBIT_SPELL_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} UiOrbitVec4;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
} UiOrbitActor;

typedef struct {
    UiOrbitActor *actor; /* 0x00 */
    u8 pad_04[0x56];     /* 0x04 */
    u8 flags;            /* 0x5A */
} UiOrbitOwnerSlot;

typedef struct {
    u8 pad_00[0x14]; /* 0x00 */
    f32 max_dist;    /* 0x14 */
    u8 pad_18[0x08]; /* 0x18 */
    u16 turn_rate;   /* 0x20 */
} UiOrbitSpellMeta;

typedef struct UiOrbitSpellTag {
    u16 active;                      /* 0x00 */
    u16 pad_02;                      /* 0x02 */
    u32 timer;                       /* 0x04 */
    UiOrbitOwnerSlot *owner;         /* 0x08 */
    u32 flags;                       /* 0x0C */
    u8 pad_10[0x10];                 /* 0x10 */
    struct UiOrbitSpellTag *target;  /* 0x20 */
    u8 pad_24[0x2C];                 /* 0x24 */
    f32 pos[4];                      /* 0x50 */
    f32 rot[4];                      /* 0x60 */
    s32 kind;                        /* 0x70 */
    UiOrbitSpellMeta *meta;          /* 0x74 */
    u8 pad_78[0x28];                 /* 0x78 */
} __attribute__((aligned(8))) UiOrbitSpell;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiOrbitParticleParams;

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern UiOrbitParticleParams effect_particle_params;
extern const UiOrbitVec4 wind_spell_unit_vec;
extern const UiOrbitVec4 wind_spell_gray_color;
extern const f64 ui_orbit_angle_step_dp;

extern void Vector_Copy(void *dst, void *src);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);

void ui_orbit_spell_noop_a(void);
void ui_orbit_spell_noop_b(void);
void ui_orbit_spell_noop_c(void);
void ui_orbit_spell_noop_d(void);
void ui_orbit_spell_noop_e(void);
s32 ui_orbit_spell_follow_target(UiOrbitSpell *spell);
void ui_orbit_spell_emit_particles(UiOrbitSpell *spell);
s32 ui_orbit_spell_steer_to_target(UiOrbitSpell *spell);

#endif
