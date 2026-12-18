/* Enemy debug menu SFX parameter editor (0x00158280 - 0x001583EF). */
#ifndef ER_ENEMY_ENEMY_W47_C_H
#define ER_ENEMY_ENEMY_W47_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x150];     /* 0x000 */
    u8 sfx_params[11][2]; /* 0x150 */
} EnemyW47CCtrl;

typedef struct EnemyW47CDebugMenu EnemyW47CDebugMenu;
typedef void (*EnemyW47CDebugMenuFn)(EnemyW47CDebugMenu *menu);

struct EnemyW47CDebugMenu {
    void *handler;    /* 0x00 */
    s32 initialized;  /* 0x04 */
    s32 counter;      /* 0x08 */
    s32 selected;     /* 0x0C */
    s32 sub_selected; /* 0x10 */
};

extern s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val, s32 max_val, s32 wrap);
extern void enemy_debug_menu_set_state(EnemyW47CDebugMenu *menu, EnemyW47CDebugMenuFn handler);
extern void entity_free_voice(EnemyW47CCtrl *ctrl, s32 stop_flag);
extern s32 entity_w46_h_step_u8_range(u16 flags, u16 inc_mask, u16 dec_mask, u8 *value, u8 step, u8 min_val, u8 max_val, s32 wrap);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern void enemy_debug_menu_main(EnemyW47CDebugMenu *menu);

extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;

void enemy_w47_c_debug_menu_edit_sfx(EnemyW47CDebugMenu *panel, EnemyW47CCtrl *ctrl);

#endif
