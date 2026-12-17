/* Screen fullscreen pulse overlay helpers. */
#ifndef ER_UI_UI_W28_J_H
#define ER_UI_UI_W28_J_H

#include "common.h"

extern s16 player_status_timer_b[];
extern s16 player_status_timer_d[];

extern void Sprite_DrawFullscreenQuad(s32 red, s32 green, s32 blue, s32 alpha);

void ui_w28_j_draw_pulse_yellow(s32 enabled);
void ui_w28_j_draw_pulse_magenta(s32 enabled);

#endif
