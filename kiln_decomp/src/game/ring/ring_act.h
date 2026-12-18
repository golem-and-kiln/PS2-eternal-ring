/* Ring spell action handlers, target steering, and arc spawn helpers. */
#ifndef ER_RING_RING_ACT_H
#define ER_RING_RING_ACT_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"
#include "math/vec_math.h"

typedef struct {
    u8 pad_00[0xE8];
    u16 flags;
} RingActActor;

typedef struct {
    u8 pad_00[0x04];
    RingActActor *actor;
} RingActTargetSlot;

typedef struct {
    u8 pad_00[0x18];
    f32 speed;
} RingActMeta;

typedef struct {
    u8 pad_00[0x198];
    s16 timer_val;
} RingActTargetStats;

typedef struct {
    u8 pad_00[0x11C];
    RingActTargetStats *stats;
} RingActTargetActor;

typedef struct {
    u32 pad_00;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} RingActSteerPoint;

typedef struct {
    u16 active;
    u16 pad_02;
    u32 timer;
    void *owner;
    u32 flags;
    s32 max_timer;
    s32 sub_timer;
    s32 state;
    s32 phase_timer;
    ActiveActorSlot *target_actor;
    RingActTargetSlot *active_slot;
    u8 pad_28[0x08];
    f32 vel[4];
    u8 pad_40[0x10];
    f32 pos[4];
    f32 rot[4];
    s32 kind;
    RingActMeta *meta;
    s8 active_flag;
    u8 pad_79[0x27];
} __attribute__((aligned(8))) RingActSpell;

typedef struct {
    u8 pad_00[0x1A0];
    s32 aura_timer;
} RingActRenderView;

typedef void (*RingActStateFunc)(RingActSpell *spell);

extern f32 sin_cos_table[];
extern s32 player_magic_barrier_timers[];
extern s16 player_light_dark_stats[];
extern RingActStateFunc ring_bind_state_funcs[];
extern RingActStateFunc ring_act_seal_state_funcs[];

extern ActiveActorSlot *effect_find_nearest_target(f32 *out_dist);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern RingActSpell *menu_spell_find_matching_slot(RingActSpell *spell);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void effect_w29_b_max_actor_mark(ActiveActorSlot *target, s32 sfx_id);

void ring_act_aura_init(RingActSpell *spell);
void ring_act_aura_hold(RingActSpell *spell);
void ring_act_aura_noop(void);
void ring_act_bind_update(RingActSpell *spell);
void ring_act_bind_hold(void);
void ring_act_bind_fade(RingActSpell *spell);
void ring_act_hide_target(RingActSpell *spell);
void ring_act_release_target(RingActSpell *spell);
void ring_act_seal_init(RingActSpell *spell);
void ring_act_seal_update(RingActSpell *spell);
void ring_act_seal_hold(RingActSpell *spell);
void ring_act_seal_fade(RingActSpell *spell);
void ring_act_set_xy_velocity(RingActSpell *spell);
void ring_act_steer_target(RingActSpell *spell, RingActSteerPoint *point);
s32 ring_act_check_target_timeout(RingActSpell *spell);
void ring_act_spawn_random_arc(RingActSpell *spell, f32 radius);

#endif
