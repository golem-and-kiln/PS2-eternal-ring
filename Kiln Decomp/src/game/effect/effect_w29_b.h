/* Spell projectile targeting, damage-target setup, and slot lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W29_B_H
#define ER_EFFECT_EFFECT_W29_B_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectW29BSplitWord;

typedef struct {
    u8 pad_00[0x190];     /* 0x000 */
    s16 resist_table[42]; /* 0x190 */
    u16 guard_rate;       /* 0x1E4 */
} EffectW29BActorMeta;

typedef struct {
    u16 pad_00;                /* 0x000 */
    u16 flags;                 /* 0x002 */
    u8 pad_04[0x8C];           /* 0x004 */
    f32 pos[4];                /* 0x090 */
    u8 pad_A0[0x74];           /* 0x0A0 */
    f32 radius;                /* 0x114 */
    f32 height;                /* 0x118 */
    EffectW29BActorMeta *meta; /* 0x11C */
} EffectW29BActorData;

typedef struct {
    EffectW29BActorData *actor; /* 0x000 */
    u16 active;                 /* 0x004 */
    u8 pad_06;                  /* 0x006 */
    u8 slot_active;             /* 0x007 */
    u8 pad_08[0x52];            /* 0x008 */
    u8 status_flags;            /* 0x05A */
    u8 pad_5B[0x09];            /* 0x05B */
    s16 health;                 /* 0x064 */
    u8 pad_66[0x14];            /* 0x066 */
    u16 spell_mark;             /* 0x07A */
    u8 pad_7C[0x02];            /* 0x07C */
    s16 spell_rank;             /* 0x07E */
    u8 pad_80[0x80];            /* 0x080 */
    u8 extra_data[0x80];        /* 0x100 */
} EffectW29BActorSlot;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20];     /* 0x252 */
} EffectW29BPlayerStats;

typedef struct {
    f32 *pos;          /* 0x00 */
    s16 *resist_table; /* 0x04 */
    u16 guard_rate;    /* 0x08 */
    u8 pad_0A[0x02];   /* 0x0A */
    void *extra_data;  /* 0x0C */
} EffectW29BDamageTarget;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    f32 speed;       /* 0x18 */
} EffectW29BSpellMeta;

typedef struct {
    u16 active;                  /* 0x00 */
    u16 spell_id;                /* 0x02 */
    u32 timer;                   /* 0x04 */
    void *owner;                 /* 0x08 */
    EffectW29BSplitWord flags;   /* 0x0C */
    u32 max_timer;               /* 0x10 */
    s32 sub_timer;               /* 0x14 */
    s32 state;                   /* 0x18 */
    u8 pad_1C[0x04];             /* 0x1C */
    EffectW29BActorSlot *target; /* 0x20 */
    u8 pad_24[0x0C];             /* 0x24 */
    f32 move_speed;              /* 0x30 */
    u8 pad_34[0x1C];             /* 0x34 */
    f32 pos[4];                  /* 0x50 */
    f32 rot[4];                  /* 0x60 */
    s32 kind;                    /* 0x70 */
    EffectW29BSpellMeta *meta;   /* 0x74 */
    s8 active_flag;              /* 0x78 */
    u8 pad_79[0x02];             /* 0x79 */
    s8 target_index;             /* 0x7B */
    u8 pad_7C[0x24];             /* 0x7C */
} EffectW29BSpell;

typedef void (*EffectW29BSpellFunc)(EffectW29BSpell *spell);

extern f32 player_render_height[];
extern EffectW29BPlayerStats sound_player_base_stats;
extern EffectW29BSpellFunc spell_init_funcs[];
extern f32 effect_camera_spawn_pos[4];
extern EffectW29BSpellFunc effect_gust_ember_spell_funcs[];
extern EffectW29BActorSlot *effect_targetable_actor_slots[];
extern s32 effect_targetable_actor_count;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(f32 *dst, f32 *src);
extern f32 asinf(f32 value);
extern f32 atan2f(f32 y, f32 x);
extern s32 core_find_stage_floor_y(f32 *pos, f32 *out_y);
extern void effect_w45_a_offset_pos_by_rot(EffectW29BSpell *spell, f32 radius);
extern EffectW29BSpell *effect_alloc_spell_slot(s32 *out_slot_id);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(EffectW29BSpell *spell);
extern void menu_spell_bind_owner(EffectW29BSpell *spell);
extern void menu_spell_noop_b(void);

s32 effect_w29_b_copy_target_pos(EffectW29BSpell *spell);
s32 effect_w29_b_copy_target_xz(EffectW29BSpell *spell);
s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void effect_w29_b_init_actor_target(f32 *pos, EffectW29BDamageTarget *target, EffectW29BActorSlot *actor_slot);
void effect_w29_b_init_player_target(f32 *pos, EffectW29BDamageTarget *target);
void effect_w29_b_max_actor_mark(EffectW29BActorSlot *actor_slot, s32 value);
void effect_w29_b_set_active_actor_marks(s32 value);
void effect_w29_b_max_actor_rank(EffectW29BActorSlot *actor_slot, s32 value);
f32 effect_w29_b_get_actor_resist(EffectW29BActorSlot *actor_slot, s32 index);
s32 effect_w29_b_get_target_bounds(EffectW29BSpell *spell, f32 *out_radius, f32 *out_half_height, f32 scale);
f32 effect_w29_b_calc_launch_pitch(EffectW29BSpell *spell);
void effect_w29_b_set_spell_faction(EffectW29BSpell *spell, s32 faction);

EffectW29BSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
void effect_w29_b_dispatch_init(EffectW29BSpell *spell);

void effect_w29_b_spell_0_init(EffectW29BSpell *spell);
void effect_w29_b_spell_0_update(EffectW29BSpell *spell);

#endif
