/* Spell projectile movement, damage calculation, and slot lookup helpers. */
#ifndef ER_ITEM_ITEM_MENU_H
#define ER_ITEM_ITEM_MENU_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} MenuSplitWord;

typedef struct {
    u8 pad_00[0x20E];
    u16 cur_hp;
    u8 pad_210[0x40];
} MenuGameWork;

typedef struct {
    u8 pad_00[0x90];
    f32 pos[4];
    u8 pad_A0[0x74];
    f32 radius;
    f32 height;
} MenuActorData;

typedef struct {
    MenuActorData *actor;
    u8 pad_04[0x62];
    u16 hit_damage;
    u16 player_damage;
    u8 pad_6A[0x116];
} MenuActorSlot;

typedef struct {
    u8 pad_00[0x18];
    f32 speed;
    u8 pad_1C[0x06];
} MenuSpellMeta;

typedef struct {
    u16 active;
    u16 spell_id;
    u32 timer;
    void *owner;
    MenuSplitWord flags;
    u32 max_timer;
    s32 sub_timer;
    u8 pad_18[0x08];
    MenuActorSlot *target;
    u8 pad_24[0x0C];
    f32 move_speed;
    f32 vel_y;
    f32 gravity;
    u8 pad_3C[0x14];
    f32 pos[4];
    f32 rot[4];
    s32 kind;
    MenuSpellMeta *meta;
    u8 pad_78[0x08];
    u32 extra[8];
} MenuSpellSlot;

typedef struct {
    s16 damage;
    u16 event_flags;
    u8 pad_04[0x2C];
} MenuDamageResult;

typedef struct {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} MenuColorEntry;

extern MenuGameWork game_work_state;
extern MenuSpellSlot menu_spell_slots[0x200];

s32 menu_spell_move_3d(MenuSpellSlot *spell);
s32 menu_spell_move_ground(MenuSpellSlot *spell);
s32 menu_spell_move_gravity(MenuSpellSlot *spell);
void menu_spell_noop_a(void);
s32 menu_spell_apply_actor_damage(MenuSpellSlot *spell, MenuActorSlot *actor_slot, f32 power_scale);
s32 menu_spell_apply_player_damage(MenuSpellSlot *spell, s32 kind, f32 power_scale);
s32 menu_spell_return_zero(void);
void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
void menu_spell_clear_extra(MenuSpellSlot *spell);
MenuSpellSlot *menu_spell_find_matching_slot(MenuSpellSlot *spell);
void menu_spell_bind_owner(MenuSpellSlot *spell);
void menu_spell_noop_b(void);

extern f32 sin_cos_table[];
extern u8 spell_damage_attacker_buf[];
extern u8 spell_damage_defender_buf[];
extern MenuDamageResult craft_preview_result;
extern MenuColorEntry map_spell_trail_palette[];
extern MenuActorSlot active_actor_slots[0x40];

#endif
