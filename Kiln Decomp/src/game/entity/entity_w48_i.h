/* Entity debug mode initialization and player combat alert blend/push handlers. */
#ifndef ER_ENTITY_ENTITY_W48_I_H
#define ER_ENTITY_ENTITY_W48_I_H

#include "common.h"

typedef struct EntityW48ICtrl EntityW48ICtrl;
typedef struct EntityW48IActor EntityW48IActor;

typedef void (*EntityW48IUpdateFn)(EntityW48ICtrl *ctrl, EntityW48IActor *actor);

struct EntityW48IActor {
    u8 pad_00[0x147]; /* 0x000 */
    u8 anim_flags;    /* 0x147 */
};

struct EntityW48ICtrl {
    EntityW48IActor *actor;      /* 0x000 */
    u8 pad_04[0x0B];             /* 0x004 */
    s8 sub_phase;                /* 0x00F */
    u8 pad_10[0x14];             /* 0x010 */
    s32 debug_menu_index;        /* 0x024 */
    u8 pad_28[0x44];             /* 0x028 */
    u16 step_timer;              /* 0x06C */
    s16 step_state;              /* 0x06E */
    u64 flags_ext;               /* 0x070 */
    u8 pad_78[0x48];             /* 0x078 */
    EntityW48IUpdateFn on_frame; /* 0x0C0 */
    u8 pad_C4[0x08];             /* 0x0C4 */
    void *on_death;              /* 0x0CC */
    void *on_debug_cam;          /* 0x0D0 */
    void *on_debug_menu;         /* 0x0D4 */
};

extern u8 player_combat_flag[];
extern s32 entity_act_c_blend_channels(void *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_e_debug_enter_cam(EntityW48ICtrl *ctrl);
extern s32 entity_act_e_debug_enter_menu(EntityW48ICtrl *ctrl, void *hit);
extern void entity_act_e_init_health(EntityW48ICtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_debug_health_step(EntityW48ICtrl *ctrl, EntityW48IActor *actor);
extern f32 model_combat_apply_push(void *ctrl, void *target, f32 scale);
extern void player_combat_alert_turn(void *ctrl);

void entity_w48_i_init_debug_mode(EntityW48ICtrl *ctrl);
void entity_w48_i_player_alert_blend(EntityW48ICtrl *ctrl, EntityW48IActor *target);
void entity_w48_i_player_alert_push(EntityW48ICtrl *ctrl, EntityW48IActor *target);

#endif
