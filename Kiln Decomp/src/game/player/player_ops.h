/* Player/unit AI action states, alert scanning, and debug movement helpers. */
#ifndef ER_PLAYER_PLAYER_OPS_H
#define ER_PLAYER_PLAYER_OPS_H

#include "common.h"
#include "core/game.h"
#include "math/vec_math.h"

typedef union {
    u64 raw;
    struct {
        u32 flags_lo;
        s16 wait_timer;
        u16 flags_hi;
    } parts;
} PlayerActionFlags;

typedef struct {
    u8 pad00[0x1A2]; /* 0x000 */
    u16 init_hp;     /* 0x1A2 */
} PlayerActorData;

typedef struct {
    u8 pad00[0x90];        /* 0x000 */
    f32 pos[4];            /* 0x090 */
    f32 rot[4];            /* 0x0A0 */
    u8 padB0[0x6C];        /* 0x0B0 */
    PlayerActorData *data; /* 0x11C */
    u8 pad120[0x0C];       /* 0x120 */
    f32 sight_range;       /* 0x12C */
} PlayerActor;

typedef struct PlayerCtrl PlayerCtrl;

struct PlayerCtrl {
    PlayerActor *actor; /* 0x000 */
    u16 slot_type; /* 0x004 */
    u8 pad06[2]; /* 0x006 */
    s8 move_flag; /* 0x008 */
    u8 pad09[5]; /* 0x009 */
    s8 phase; /* 0x00E */
    s8 sub_phase; /* 0x00F */
    s32 slot_counts[7]; /* 0x010 */
    PlayerActor *target_actor; /* 0x02C */
    u8 pad30[0x2A]; /* 0x030 */
    u8 status_flags; /* 0x05A */
    u8 pad5B[9]; /* 0x05B */
    s16 health; /* 0x064 */
    u8 pad66[6]; /* 0x066 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    PlayerActionFlags action_flags; /* 0x070 */
    u8 pad78[0x48]; /* 0x078 */
    void (*on_enter)(PlayerCtrl *ctrl); /* 0x0C0 */
    void (*on_update_a)(PlayerCtrl *ctrl); /* 0x0C4 */
    void (*on_update_b)(PlayerCtrl *ctrl); /* 0x0C8 */
    void (*on_hit)(PlayerCtrl *ctrl, PlayerActor *target); /* 0x0CC */
    void (*on_damage)(PlayerCtrl *ctrl); /* 0x0D0 */
    s32 (*on_collide)(PlayerCtrl *ctrl, ActorState *actor); /* 0x0D4 */
    u8 padD8[0x10]; /* 0x0D8 */
    PlayerCtrl *parent; /* 0x0E8 */
    PlayerCtrl *child_a; /* 0x0EC */
    PlayerCtrl *child_b; /* 0x0F0 */
    u8 padF4[4]; /* 0x0F4 */
    void (*on_event)(PlayerCtrl *ctrl); /* 0x0F8 */
    u8 padFC[0x84]; /* 0x0FC */
};

void player_motion_idle_blend(PlayerCtrl *ctrl);
void player_idle_enter(PlayerCtrl *ctrl);
void player_idle_wait(PlayerCtrl *ctrl);
void player_idle_reset(PlayerCtrl *ctrl);
void player_check_reset(PlayerCtrl *ctrl);
void player_check_idle_state(PlayerCtrl *ctrl);
void player_init_alert(PlayerCtrl *ctrl);
void player_alert_noop(PlayerCtrl *ctrl, PlayerActor *target);
void player_alert_parent(PlayerCtrl *ctrl, PlayerActor *target);
void player_enable_hit_handler(PlayerCtrl *ctrl);
s32 player_record_hit(PlayerCtrl *ctrl, ActorState *actor);
void player_enter_debug_move(PlayerCtrl *ctrl);
void player_init_combat(PlayerCtrl *ctrl);
PlayerCtrl *player_find_alert_node(PlayerCtrl *node);
void player_combat_alert_turn(PlayerCtrl *ctrl);
void player_combat_pause(PlayerCtrl *ctrl);
void player_combat_check_reset(PlayerCtrl *ctrl);
void player_combat_on_event(PlayerCtrl *ctrl);

#endif
