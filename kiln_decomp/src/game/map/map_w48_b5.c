/* Sentry scout shot helper (0x001432E8). */
#include "common.h"
#include "map/map_w48_b.h"

// match: retail caller masks effect_id to u16 before passing in $a1
extern void *entity_w44_e_spawn_aimed_bone_spell(void *ctrl, s32 effect_id, s32 attack_idx, s32 bone_idx);
extern void sentry_scout_set_cooldown(void *ctrl, s32 min_val, s32 max_val);

s32 map_w48_b_sentry_fire_shot(MapW48BSentryCtrl *ctrl, s32 effect_id, s32 attack_idx, s32 min_cd, s32 max_cd) {
    if (ctrl->cooldown > 0) {
        return 0;
    }
    if (entity_w44_e_spawn_aimed_bone_spell(ctrl, effect_id & 0xFFFF, attack_idx, 0xA) == NULL) {
        return 0;
    }
    sentry_scout_set_cooldown(ctrl, min_cd, max_cd);
    return 1;
}
