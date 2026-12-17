/* Arc/wisp motion effects and textured HUD badge tile helpers. */
#ifndef ER_EFFECT_EFFECT_WISP_AND_BADGE_H
#define ER_EFFECT_EFFECT_WISP_AND_BADGE_H

#include "common.h"
#include "effect/effect_fx.h"

extern const f64 effect_wisp_gravity_step_dp;

extern void item_particle_step_pos(EffectFx *effect);
extern void item_particle_bounce_decay_update(EffectFx *effect);
extern void item_calc_aim_angles(f32 *pos, f32 *target_pos, f32 *out_pitch, f32 *out_yaw);
extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

void effect_trail_motion_init(EffectFx *effect);
void effect_trail_motion_update(EffectFx *effect);
void effect_arc_lightning_init(EffectFx *effect);
s32 effect_arc_jitter_steer(EffectFx *effect, f32 *pos, f32 *rot);
void effect_wisp_flutter_update(EffectFx *effect);
void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);
void effect_draw_wide_badge_tile(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade);
void effect_draw_small_badge_tile(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade);

#endif
