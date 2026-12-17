/* Area banner queue, scripted dialog box state machine, and spell targeting/hit dispatch. */
#ifndef ER_ITEM_ITEM_DIALOG_BANNER_AND_SPELL_HIT_H
#define ER_ITEM_ITEM_DIALOG_BANNER_AND_SPELL_HIT_H

#include "common.h"
#include "eeregs.h"

#define ITEM_SPELL_HIT_SCRATCH ((ItemSpellHitScratch *)EE_SPR_BASE)

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemDialogSplitWord;

typedef struct {
    s32 timer;      /* 0x00 */
    s32 slot;       /* 0x04 */
    u8 pad_08[0x18]; /* 0x08 */
} ItemDialogQuickBar;

typedef struct {
    s32 active;      /* 0x00 */
    s32 timer;       /* 0x04 */
    s32 color_id;    /* 0x08 */
    s32 fade_step;   /* 0x0C */
    s32 fade_state;  /* 0x10 */
    u8 pad_14[0x0C]; /* 0x14 */
    char text[0xE0]; /* 0x20 */
} ItemDialogBannerSlot; /* 0x100 */

typedef struct {
    s32 state;          /* 0x000 */
    s32 count;          /* 0x004 */
    u16 sub_id;         /* 0x008 */
    s16 cmd_id;         /* 0x00A */
    s16 revealed_chars; /* 0x00C */
    s16 reveal_delay;   /* 0x00E */
    s16 pause_timer;    /* 0x010 */
    s16 box_height;     /* 0x012 */
    s16 fade_timer;     /* 0x014 */
    u16 fade_duration;  /* 0x016 */
    s16 alpha;          /* 0x018 */
    s16 fade_dir;       /* 0x01A */
    u8 pad_1C[0x24];    /* 0x01C */
    u32 tokens[0x100];  /* 0x040 */
} ItemDialogScriptState;

typedef struct {
    u8 pad_00[0x14];        /* 0x00 */
    s16 spell_charge_gauge; /* 0x14 */
    u8 pad_16[0x72];        /* 0x16 */
    s64 hud_frame_ticks;    /* 0x88 */
} ItemDialogGameWork;

typedef struct {
    u8 pad_00[0xF1];   /* 0x00 */
    u8 spell_hit_mask; /* 0xF1 */
    u8 pad_F2[0x02];   /* 0xF2 */
} ItemDialogRenderWork;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} ItemDialogCamera;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    u8 pad_A0[0x74]; /* 0x0A0 */
    f32 radius;      /* 0x114 */
    f32 height;      /* 0x118 */
} ItemSpellActorData;

typedef struct {
    f32 hit_pos[4]; /* 0x00 */
    union {
        struct {
            s32 hit;      /* 0x10 */
            f32 distance; /* 0x14 */
        } ray;
        f32 prev_pos[4]; /* 0x10 */
    } extra;             /* 0x10 */
    u16 spell_id;        /* 0x20 */
    u8 pad_22[0x0E];     /* 0x22 */
} ItemSpellHitScratch;

struct ItemSpellSlotTag;

typedef struct ItemSpellActorSlotTag {
    ItemSpellActorData *actor; /* 0x000 */
    u8 pad_04[0x02];           /* 0x004 */
    u8 bit_index;              /* 0x006 */
    u8 slot_active;            /* 0x007 */
    u8 pad_08[0x59];           /* 0x008 */
    u8 hit_mask_flags;         /* 0x061 */
    u8 pad_62;                 /* 0x062 */
    u8 hit_spell_id;           /* 0x063 */
    u8 pad_64[0x70];           /* 0x064 */
    s32 (*on_hit)(struct ItemSpellActorSlotTag *actor_slot, struct ItemSpellSlotTag *spell,
                  ItemSpellHitScratch *scratch); /* 0x0D4 */
    void (*on_proximity)(struct ItemSpellActorSlotTag *actor_slot, struct ItemSpellSlotTag *spell,
                         ItemSpellHitScratch *scratch); /* 0x0D8 */
    u8 pad_DC[0x08];                                    /* 0x0DC */
    f32 proximity_range;                                /* 0x0E4 */
    u8 pad_E8[0x26];                                    /* 0x0E8 */
    s16 damage_clear_timer;                             /* 0x10E */
    u8 pad_110[0x70];                                   /* 0x110 */
} ItemSpellActorSlot;                                   /* 0x180 */

typedef struct {
    u8 pad_00[0x20]; /* 0x00 */
    u16 turn_rate;   /* 0x20 */
} ItemSpellMeta;

typedef struct ItemSpellSlotTag {
    u16 active;                 /* 0x00 */
    u16 spell_id;               /* 0x02 */
    u32 timer;                  /* 0x04 */
    void *owner;                /* 0x08 */
    ItemDialogSplitWord flags;  /* 0x0C */
    u32 max_timer;              /* 0x10 */
    s32 sub_timer;              /* 0x14 */
    u8 pad_18[0x08];            /* 0x18 */
    ItemSpellActorSlot *target; /* 0x20 */
    u8 pad_24[0x2C];            /* 0x24 */
    f32 pos[4];                 /* 0x50 */
    f32 rot[4];                 /* 0x60 */
    s32 kind;                   /* 0x70 */
    ItemSpellMeta *meta;        /* 0x74 */
    u8 pad_78[0x28];            /* 0x78 */
} ItemSpellSlot;

typedef s32 (*ItemSpellHitCheckFn)(ItemSpellSlot *spell, ItemSpellActorSlot *actor_slot);

extern ItemDialogQuickBar item_quick_bar_state;
extern ItemDialogBannerSlot item_banner_slots[0x20];
extern ItemDialogScriptState script_external_state;
extern ItemDialogGameWork game_work_state;
extern ItemDialogRenderWork player_render_work;
extern ItemDialogCamera game_camera;
extern ItemDialogSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern s32 stage_freeze_timer;
extern const char item_banner_prefix_fmt[];
extern ItemSpellHitCheckFn spell_hit_check_funcs[];
extern ItemSpellActorSlot *effect_targetable_actor_slots[];
extern s32 effect_targetable_actor_count;
extern f32 effect_last_spawn_pos[];
extern ItemSpellActorSlot player_actor_slot;

extern void item_draw_font_text_add(s32 pos_x, s32 pos_y, const char *text);
extern void item_act_f_close_quick_item_bar(void);
extern void item_hud_draw_bar_panel(s32 pos_x, s32 pos_y, s32 height_flags);
extern void item_draw_dialog_script_text(s32 flags);
extern void Vector_Copy(void *dst, void *src);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);
extern void item_calc_aim_angles(f32 *target_pos, f32 *src_pos, f32 *out_yaw, f32 *out_pitch);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern s32 effect_w33_c_is_actor_hit(ItemSpellSlot *spell, ItemSpellActorSlot *actor_slot);
extern void effect_w33_c_mark_actor_hit(ItemSpellSlot *spell, ItemSpellActorSlot *actor_slot);
extern u64 effect_w33_c_is_player_hit(ItemSpellSlot *spell);
extern void effect_w33_c_mark_player_hit(ItemSpellSlot *spell);
extern s32 menu_spell_apply_actor_damage(ItemSpellSlot *spell, ItemSpellActorSlot *actor_slot, f32 power_scale);
extern s32 menu_spell_apply_player_damage(ItemSpellSlot *spell, s32 kind, f32 power_scale);

void item_hud_push_area_banner(const char *text, s32 color_id);
void item_hud_draw_area_banner(void);
void item_hud_reset_overlays_and_charge(void);
void item_hud_reset_overlays(void);
s32 item_update_dialog_script(void);
s32 item_steer_spell_to_target(ItemSpellSlot *spell);
ItemSpellActorSlot *effect_find_nearest_target(f32 *out_dist);
s32 effect_check_spell_hit(ItemSpellSlot *spell, s32 hit_mask, f32 power_scale);

#endif
