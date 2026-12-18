/* Screen status overlays, actor range/damage helpers, and memory card save state machine. */
#ifndef ER_UI_UI_OVERLAY_AND_MC_SAVE_H
#define ER_UI_UI_OVERLAY_AND_MC_SAVE_H

#include "common.h"
#include "item/item_w44_h.h"
#include "save/save_ops.h"
#include "ui/ui_ops.h"
#include "ui/ui_w28_j.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} UiOverlayPadButtons;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} UiOverlayCamera;

typedef struct {
    u8 pad_00[0x04];        /* 0x000 */
    s16 cur_hp;             /* 0x004 */
    u8 pad_06[0x206];       /* 0x006 */
    u16 damage_flash_timer; /* 0x20C */
    u8 pad_20E[0x06];       /* 0x20E */
    s8 clock_pause_b;       /* 0x214 */
    u8 pad_215[0x5D];       /* 0x215 */
    s16 poison_timer;       /* 0x272 */
} UiOverlayGameWork;

typedef struct {
    u16 pad_00;       /* 0x000 */
    u16 flags;        /* 0x002 */
    u8 pad_04[0x17C]; /* 0x004 */
} UiOverlayModelSlot; /* 0x180 */

typedef struct {
    u16 pad_00;          /* 0x000 */
    u16 flags;           /* 0x002 */
    u8 pad_04[0x8C];     /* 0x004 */
    f32 pos[4];          /* 0x090 */
    u8 pad_A0[0x70];     /* 0x0A0 */
    f32 range_sq;        /* 0x110 */
    f32 cam_dist_limit;  /* 0x114 */
    u8 pad_118[0x40];    /* 0x118 */
    u16 model_index;     /* 0x158 */
} UiOverlayActor;

typedef struct UiOverlayActorSlot {
    UiOverlayActor *actor;                                    /* 0x000 */
    u8 pad_04[0x60];                                          /* 0x004 */
    s16 health;                                               /* 0x064 */
    u16 damage_accum;                                         /* 0x066 */
    u8 pad_68[0x74];                                          /* 0x068 */
    void (*on_in_range)(struct UiOverlayActorSlot *slot);     /* 0x0DC */
    void (*on_out_of_range)(struct UiOverlayActorSlot *slot); /* 0x0E0 */
    u8 pad_E4[0x9C];                                          /* 0x0E4 */
} UiOverlayActorSlot;                                         /* 0x180 */

extern UiOverlayGameWork game_work_state;
extern UiOverlayCamera game_camera;
extern f32 sin_cos_table[];
extern s16 player_status_timer_c[];
extern s32 stage_model_slots;
extern UiOverlayPadButtons pad_buttons_held;

extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void gfx_set_gs_alpha(s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 fix_alpha, s32 pabe_flag);
extern s32 mc_save_step_init_check(void);
extern s32 mc_save_step_scan_slots(void);
extern s32 mc_save_step_select_slot_init(void);
extern s32 mc_save_step_select_slot(void);
extern s32 mc_save_step_save_slot(void);
extern s32 mc_save_step_load_slot(void);
extern s32 mc_save_step_confirm_overwrite(void);
extern s32 mc_save_step_confirm_format(void);
extern s32 mc_save_step_format_card(void);
extern s32 mc_save_step_confirm_cancel(void);
extern s32 save_mc_show_card_status_prompt(void);
extern s32 save_mc_show_no_space_prompt(void);

void ui_draw_damage_flash_and_shake(void);
void ui_update_poison_overlay_and_drain(s32 enabled);
void ui_draw_status_pulse_gray(s32 enabled);
void ui_apply_actor_pending_damage(UiOverlayActorSlot *slot);
s32 ui_update_actor_range_and_model_flag(UiOverlayActorSlot *slot);
s32 ui_mc_save_step_dispatch(void);
s32 ui_mc_save_probe_card_dir(void);
s32 ui_mc_save_poll_card_slots(void);

#endif
