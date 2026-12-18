/* Enemy debug menu scale, transform, hit state, and pose reset handlers. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "math/vu0.h"

extern f32 entity_ctrl_dist_xz_to_target(EnemyDebugCtrl *ctrl);
extern void entity_act_e_dispatch_actor_action(EnemyDebugCtrl *ctrl);
extern void enemy_debug_menu_main(EnemyDebugMenu *menu);

void enemy_debug_menu_edit_scale(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugTuneData *tune_data) {
    f32 *target;

    target = &tune_data->tune_scale;
    enemy_debug_tune_scale_fields[0].target = target;
    enemy_debug_tune_scale_fields[1].target = target;
    debug_tune_f32_default(enemy_debug_tune_scale_fields, 2);
    ctrl->actor->tune_scale = tune_data->tune_scale;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_main);
    }
}

void enemy_debug_menu_edit_transform(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl) {
    enemy_debug_transform = ctrl->transform;
    enemy_debug_transform.angle = (enemy_debug_transform.angle * 180.0f) / PI;
    entity_ctrl_dist_xz_to_target(ctrl);
    debug_tune_f32_default(enemy_debug_transform_fields, 6);
    ctrl->transform = enemy_debug_transform;
    ctrl->transform.angle = (enemy_debug_transform.angle * PI) / 180.0f;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_main);
    }
}

void enemy_debug_menu_edit_hit_state(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl) {
    if (panel->base.initialized == 0) {
        panel->base.selected = 0;
        panel->base.initialized = 1;
    }
    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x20, 0x80, &panel->base.selected, 1, 0, 0xA, 1);
    if (panel->base.selected < panel->base.counter && panel->base.selected != 0xA) {
        ctrl->hit_state = 0;
        panel->base.counter = 0;
    } else {
        ctrl->hit_state = 0xFFFF;
    }
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_main);
    }
}

void enemy_debug_menu_reset_pose(EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl) {
    EnemyDebugActor *actor;

    ctrl->state = 0x17;
    actor = ctrl->actor;
    Vector_Copy(actor->saved_pose[0], actor->pos);
    actor = ctrl->actor;
    Vector_Copy(actor->saved_pose[1], actor->rot);
    actor = ctrl->actor;
    Vector_Copy(actor->saved_pose[2], actor->scale);
    entity_act_e_dispatch_actor_action(ctrl);
    enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_noop);
}
