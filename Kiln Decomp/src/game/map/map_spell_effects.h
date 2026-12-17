/* Map spell effects, healing/cure emitters, and orb hover burst state handlers. */
#ifndef ER_MAP_MAP_SPELL_EFFECTS_H
#define ER_MAP_MAP_SPELL_EFFECTS_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} MapSpellVec4;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    u8 pad_A0[0x40]; /* 0xA0 */
    void *model;     /* 0xE0 */
} MapOrbHoverActor;

typedef struct {
    MapOrbHoverActor *actor; /* 0x00 */
    u8 pad_04[0x0C];         /* 0x04 */
    s32 action_timer;        /* 0x10 */
    u8 pad_14[0x1C];         /* 0x14 */
    f32 orbit_angle;         /* 0x30 */
    u8 pad_34[0x38];         /* 0x34 */
    s16 step_timer;          /* 0x6C */
    s16 step_state;          /* 0x6E */
    u8 pad_70[0x04];         /* 0x70 */
    s16 wait_limit;          /* 0x74 */
    u16 pad_76;              /* 0x76 */
} MapOrbHoverCtrl;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) MapSpellEffect;

typedef union {
    u64 raw;
    struct {
        s32 life;
        s32 fade;
    } life_fade;
    struct {
        s32 low;
        s32 high;
    } words;
} MapParticleHeader;

typedef struct {
    MapParticleHeader hdr; /* 0x00 */
    s32 param_08;          /* 0x08 */
    s32 param_0C;          /* 0x0C */
    s32 param_10;          /* 0x10 */
    s32 param_14;          /* 0x14 */
    s32 param_18;          /* 0x18 */
    u32 ctrl;              /* 0x1C */
} MapParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} MapParticleExtra;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20];     /* 0x252 */
} MapPlayerBaseStats;

typedef void (*MapSpellStateFunc)(MapSpellEffect *spell);

extern MapPlayerBaseStats sound_player_base_stats;
extern s16 player_status_timer_a[];
extern MapSpellVec4 map_spell_trail_palette[];
extern const MapSpellVec4 map_spell_default_color;
extern const f64 map_heal_particle_scale_min;
extern f32 map_orb_burst_count_min;
extern f32 map_orb_burst_count_max;
extern f32 map_orb_burst_delay_min;
extern f32 map_orb_burst_delay_max;
extern f32 map_orb_burst_radius_min;
extern f32 map_orb_burst_radius_max;

extern MapParticleParams effect_particle_params;
extern MapParticleExtra effect_particle_extra;
extern const MapSpellVec4 effect_scale_one_vec4;
extern const MapSpellVec4 effect_color_128_vec4;
extern f32 effect_last_spawn_pos[];
extern MapSpellStateFunc effect_spell_state_funcs[];
extern u32 game_frame_counter;

extern void effect_orb_steer_hover(MapOrbHoverCtrl *ctrl, MapOrbHoverActor *actor);
extern void effect_orb_choose_mode(MapOrbHoverCtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
extern void *entity_spawn_actor_spell(MapOrbHoverCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern s32 libdev_calc_base_element_damage(MapPlayerBaseStats *stats, s32 spell_kind);
extern void player_add_hp(s32 amount);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern MapSpellEffect *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 effect_check_spell_hit(MapSpellEffect *spell, s32 param, f32 scale);
extern void ring_shield_emit_green_gyro_rings(MapSpellEffect *spell);
extern void ring_cast_e_emit_core_glow(MapSpellEffect *spell);
extern void effect_w29_b_set_spell_faction(MapSpellEffect *spell, s32 param);
extern void menu_spell_clear_extra(MapSpellEffect *spell);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern void map_cure_b_spawn_burst_particles(void);
extern void map_cure_b_update_flash(MapSpellEffect *spell);

void map_orb_hover_burst_step(MapOrbHoverCtrl *ctrl, MapOrbHoverActor *actor);
void map_heal_spell_update(MapSpellEffect *spell);
void map_heal_spawn_particles(void);
void map_orb_spell_spawn_step(MapSpellEffect *spell);
void map_spell_projectile_update(MapSpellEffect *spell);
void map_spell_burst_trail_update(MapSpellEffect *spell);
void map_cure_spell_update(MapSpellEffect *spell);
void map_cure_spawn_cast_particles(void);

#endif
