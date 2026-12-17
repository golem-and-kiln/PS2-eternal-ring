/* Player spell explosion bursts, screen flash/flare, beam arc, and target search helpers. */
#ifndef ER_PLAYER_PLAYER_SPELL_FX_H
#define ER_PLAYER_PLAYER_SPELL_FX_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerSpellFxVec4;

typedef struct {
    u32 pad_0 : 20;
    u32 attr_flag_bit4 : 1;
} PlayerSpellFxCtrlBits;

typedef struct {
    u8 pad_00[0x1F];
    u8 flags_hi;
} PlayerSpellFxCtrlBytes;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerSpellFxParticleCfg;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerSpellFxParticleExtra;

typedef struct {
    u8 pad_00[0x198];    /* 0x000 */
    s32 screen_fx_timer; /* 0x198 */
} PlayerSpellFxRenderCtrl;

typedef struct {
    u8 pad_00[0x2C]; /* 0x00 */
    u8 enabled;      /* 0x2C */
} PlayerSpellFxMeta;

typedef struct {
    u16 active;              /* 0x00 */
    u16 pad_02;              /* 0x02 */
    u32 timer;               /* 0x04 */
    u32 pad_08;              /* 0x08 */
    u32 flags;               /* 0x0C */
    u8 pad_10[0x40];         /* 0x10 */
    f32 pos[4];              /* 0x50 */
    f32 rot[4];              /* 0x60 */
    u32 pad_70;              /* 0x70 */
    PlayerSpellFxMeta *meta; /* 0x74 */
    s8 active_flag;          /* 0x78 */
    u8 pad_79[2];            /* 0x79 */
    s8 se_slot;              /* 0x7B */
    u8 pad_7C[0x24];         /* 0x7C */
} __attribute__((aligned(8))) PlayerSpellFxSlot;

extern PlayerSpellFxRenderCtrl player_render_work;
extern u32 game_frame_counter;
extern PlayerSpellFxSlot menu_spell_slots[0x200];
extern PlayerSpellFxParticleCfg effect_particle_params;
extern PlayerSpellFxParticleExtra effect_particle_extra;
extern const PlayerSpellFxVec4 effect_scale_one_vec4;
extern const PlayerSpellFxVec4 effect_color_128_vec4;
extern const PlayerSpellFxVec4 map_spell_default_color;
extern const PlayerSpellFxVec4 player_spell_flash_color_vec4;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 model_slot, s32 type, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 effect_check_target_in_view(PlayerSpellFxSlot *target, f32 *out_dist);

void player_spell_emit_explosion_burst(PlayerSpellFxSlot *spell);
void player_spell_screen_flash_update(PlayerSpellFxSlot *spell);
void player_spell_spawn_screen_flare(void);
PlayerSpellFxSlot *player_spell_find_nearest_homing_target(PlayerSpellFxSlot *self, s32 team);
void player_spell_emit_beam_arc(f32 *pos_a, f32 *pos_b);
PlayerSpellFxSlot *player_spell_find_nearest_orb_target(PlayerSpellFxSlot *self, s32 team);
void player_spell_flash_ring_update(PlayerSpellFxSlot *spell);

#endif
