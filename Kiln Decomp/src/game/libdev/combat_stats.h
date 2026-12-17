/* Player elemental stats initialization, ring/spell bonuses, and spell damage calculation. */
#ifndef ER_LIBDEV_COMBAT_STATS_H
#define ER_LIBDEV_COMBAT_STATS_H

#include "common.h"

typedef struct CombatActorSlot {
    void *actor;                                         /* 0x000 */
    u8 pad_04[0xD8];                                     /* 0x004 */
    void (*on_in_range)(struct CombatActorSlot *slot);   /* 0x0DC */
    void (*on_out_of_range)(struct CombatActorSlot *slot); /* 0x0E0 */
    u8 pad_E4[0x9C];                                     /* 0x0E4 */
} CombatActorSlot;

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u16 active_slots; /* 0x04 */
} CombatStageControl;

typedef struct {
    s16 level;                /* 0x000 */
    u16 pad_02;               /* 0x002 */
    s16 cur_hp;               /* 0x004 */
    s16 max_hp;               /* 0x006 */
    s16 cur_mp;               /* 0x008 */
    s16 max_mp;               /* 0x00A */
    s32 exp;                  /* 0x00C */
    u8 pad_10[0x08];          /* 0x010 */
    s32 next_exp;             /* 0x018 */
    s8 stat_rank_a;           /* 0x01C */
    s8 stat_rank_b;           /* 0x01D */
    s8 stat_rank_c;           /* 0x01E */
    u8 pad_1F;                /* 0x01F */
    s16 total_elem_levels[8]; /* 0x020 */
    s16 base_elem_levels[8];  /* 0x030 */
    s16 extra_elem_data[16];  /* 0x040 */
    u32 ring_owned_flags[4];  /* 0x060 */
    s8 sound_mode;            /* 0x070 */
    s8 rumble_enabled;        /* 0x071 */
    s8 auto_target_mode;      /* 0x072 */
    s8 pressure_mode;         /* 0x073 */
    s8 brightness_level;      /* 0x074 */
    s8 camera_invert_flag;    /* 0x075 */
    u8 pad_76[0x1A];          /* 0x076 */
    s16 synced_elem_levels[8]; /* 0x090 */
    u8 pad_A0[0x1C2];         /* 0x0A0 */
    u8 equipped_spells[10];   /* 0x262 */
} CombatGameWork;

typedef struct {
    u8 pad_00[0x172];    /* 0x000 */
    u8 equipped_ring_id; /* 0x172 */
    u8 pad_173[0x21];    /* 0x173 */
    s32 aura_timer_a;    /* 0x194 */
    s32 aura_timer_b;    /* 0x198 */
    s32 aura_timer_c;    /* 0x19C */
    s32 aura_timer_d;    /* 0x1A0 */
} CombatRenderWork;

typedef struct {
    s16 chance;   /* 0x00 */
    u16 duration; /* 0x02 */
} CombatStatusEffectSpec;

typedef struct {
    s16 elem_power[8];                        /* 0x00 */
    CombatStatusEffectSpec status_effects[8]; /* 0x10 */
} CombatSpellPowerData;

typedef struct {
    CombatSpellPowerData *power_data; /* 0x00 */
    s16 *resist_table;                /* 0x04 */
    u16 status_immunity_mask;         /* 0x08 */
    u8 pad_0A[0x02];                  /* 0x0A */
    s16 *status_timers;               /* 0x0C */
} CombatDamageTarget;

typedef struct {
    s16 damage;      /* 0x00 */
    u16 event_flags; /* 0x02 */
    u8 pad_04[0x2C]; /* 0x04 */
} CombatDamagePreview;

extern CombatActorSlot active_actor_slots[0x40];
extern CombatStageControl *stage_control;
extern CombatGameWork game_work_state;
extern CombatRenderWork player_render_work;
extern u8 *spell_entry_table;
extern u8 *ring_info_table;
extern s8 ring_owned_counts[];
extern u8 game_clock_hour;
extern s32 player_magic_barrier_timers[];
extern u32 ring_owned_bitmask[];
extern u8 equipped_spell_slots[];
extern CombatDamageTarget spell_damage_attacker_buf;
extern CombatDamageTarget spell_damage_defender_buf;
extern CombatDamagePreview craft_preview_result;
extern s32 level_exp_thresholds[];

extern s32 actor_update_range_flag(CombatActorSlot *slot);
extern void craft_clear_preview(void);
extern void item_act_h_reset_font_state(void);
extern void player_apply_status_ailment(s32 status_id);

void libdev_update_all_actor_ranges(void);
void libdev_init_player_stats(void);
void libdev_recalc_player_elem_stats(void);
void libdev_get_spell_elem_bonuses(s32 spell_id, s16 *out_bonuses);
void libdev_get_ring_elem_bonuses(s32 ring_id, s16 *out_bonuses);
void libdev_calc_actor_spell_damage(void);
void libdev_calc_player_spell_damage(void);
s32 libdev_calc_base_element_damage(const s16 *defender_elems, const s16 *attacker_powers);

#endif
