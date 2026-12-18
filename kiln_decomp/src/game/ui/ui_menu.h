/* Ring spell target checks, ground snap, and orb scale visual helpers. */
#ifndef ER_UI_UI_MENU_H
#define ER_UI_UI_MENU_H

#include "common.h"
#include <libvu0.h>
#include <math.h>
#include "core/game.h"
#include "math/vu0.h"
#include "ring/ring_spell.h"

typedef struct {
    u8 pad_00[0x1E4]; /* 0x000 */
    union {
        u16 bits;    /* 0x1E4 */
        u8 low_byte; /* 0x1E4 */
    } flags;         /* 0x1E4 */
} UiMenuActorFlags;

typedef struct {
    u8 pad_00[0x11C];       /* 0x000 */
    UiMenuActorFlags *info; /* 0x11C */
} UiMenuTargetActor;

typedef struct {
    UiMenuTargetActor *actor; /* 0x00 */
} UiMenuTargetSlot;

typedef struct {
    u8 pad_00[0x30]; /* 0x00 */
    f32 scale[3];    /* 0x30 */
} UiMenuOrbNode;

typedef struct {
    u16 active;               /* 0x00 */
    u16 kind_id;              /* 0x02 */
    u32 timer;                /* 0x04 */
    u8 pad_08[0x10];          /* 0x08 */
    union {
        s32 stage;
        UiMenuOrbNode *orb;
    } effect;                 /* 0x18 */
    u8 pad_1C[0x04];          /* 0x1C */
    UiMenuTargetSlot *target; /* 0x20 */
    u8 pad_24[0x2C];          /* 0x24 */
    f32 pos[4];               /* 0x50 */
    f32 rot[4];               /* 0x60 */
    u8 pad_70[0x08];          /* 0x70 */
    s8 active_flag;           /* 0x78 */
    u8 pad_79[0x27];          /* 0x79 */
} __attribute__((aligned(8))) UiMenuSpell;

typedef struct {
    f32 min_height; /* 0x00 */
    f32 probe_y;    /* 0x04 */
    f32 out_height; /* 0x08 */
} UiMenuProbeBounds;

extern f32 sin_cos_table[];
extern UiMenuSpell menu_spell_slots[];
extern const RingSpellVec4 wind_spell_unit_vec;
extern const RingSpellVec4 wind_spell_white_color;
extern s32 stage_actor_model_slots;

extern void gfx_find_nth_bone_marker_pos(s32 actor_ptr, s32 bone_id, f32 *out_pos, s32 mode);
extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
extern f32 acosf(f32 value);

void ui_menu_effect_noop_a(void);
void ui_menu_effect_clear_active_flag(UiMenuSpell *spell);
void ui_menu_effect_noop_b(void);
f32 ui_menu_effect_sin_acos_a(f32 value);
s32 ui_menu_effect_probe_max_a(void *probe_pos, f32 *out_max);
s32 ui_menu_effect_check_target_flag40(UiMenuSpell *spell);
f32 ui_menu_effect_sin_acos_b(f32 value);
s32 ui_menu_effect_probe_max_b(void *probe_pos, f32 *out_max);
s32 ui_menu_effect_check_target_flag20(UiMenuSpell *spell);
void ui_menu_effect_calc_radial_offset(s32 slot_index, s32 step, f32 *out_vec);
s32 ui_menu_effect_probe_bounds(void *probe_pos, UiMenuProbeBounds *bounds);
s32 ui_menu_effect_has_active_sibling(UiMenuSpell *spell);
u64 ui_menu_effect_check_target_flag80(UiMenuSpell *spell);
f32 ui_menu_effect_sin_acos_c(f32 value);
s32 ui_menu_effect_probe_max_c(void *probe_pos, f32 *out_max);
void ui_menu_effect_aim_player_bones(UiMenuSpell *spell);
void ui_menu_effect_step_back_by_rot(f32 *pos, f32 *rot);
s32 ui_menu_effect_is_above_ground(UiMenuSpell *spell, f32 *out_pos);
s32 ui_menu_effect_snap_to_ground(UiMenuSpell *spell, f32 *out_pos);
void ui_menu_effect_spawn_core_orb(UiMenuSpell *spell);
void ui_menu_effect_pulse_core_orb(UiMenuSpell *spell);
void ui_menu_effect_calc_pulse_scale(UiMenuSpell *spell, f32 *out_scale);

#endif
