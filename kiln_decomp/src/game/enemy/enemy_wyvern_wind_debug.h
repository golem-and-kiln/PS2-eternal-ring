/* Wyvern neck aiming, wind zone camera push, enemy debug menu, and shockwave spawn helpers. */
#ifndef ER_ENEMY_ENEMY_WYVERN_WIND_DEBUG_H
#define ER_ENEMY_ENEMY_WYVERN_WIND_DEBUG_H

#include "common.h"
#include "enemy/enemy_ai.h"
#include "math/vu0.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min;   /* 0x08 */
    f32 yaw_max;   /* 0x0C */
} EnemyNeckAimLimits;

typedef struct {
    EnemyActor *actor; /* 0x00 */
    u8 pad04[0x28];    /* 0x04 */
    s32 wait_limit;    /* 0x2C */
    u8 pad30[0x08];    /* 0x30 */
    f32 push_strength; /* 0x38 */
    f32 half_width;    /* 0x3C */
    f32 range_ext_z;   /* 0x40 */
    f32 range_len_z;   /* 0x44 */
    f32 push_vel_x;    /* 0x48 */
    f32 push_vel_z;    /* 0x4C */
    u8 pad50[0x14];    /* 0x50 */
    s16 health;        /* 0x64 */
    u8 pad66[0x06];    /* 0x66 */
    s16 step_timer;    /* 0x6C */
    s16 step_state;    /* 0x6E */
    u64 status_flags;  /* 0x70 */
    u8 pad78[0x48];    /* 0x78 */
    void *on_update;   /* 0xC0 */
    u8 padC4[0x08];    /* 0xC4 */
    void *on_step;     /* 0xCC */
} EnemyWindZoneCtrl;

typedef struct {
    char *label;              /* 0x00 */
    EnemyDebugMenuFn handler; /* 0x04 */
} EnemyDebugMenuEntry;

typedef struct {
    u8 pad00[0x114]; /* 0x000 */
    f32 radius;      /* 0x114 */
    f32 tall;        /* 0x118 */
} EnemyDebugBoundsActor;

typedef struct {
    EnemyDebugBoundsActor *actor; /* 0x00 */
} EnemyDebugBoundsCtrl;

typedef struct {
    f32 radius;      /* 0x00 */
    f32 tall;        /* 0x04 */
    u8 pad08[0x196]; /* 0x08 */
    u16 damage_hp;   /* 0x19E */
    u8 pad1A0[0x02]; /* 0x1A0 */
    u16 max_hp;      /* 0x1A2 */
} EnemyDebugOtherSpec;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void enemy_w40_g_update_tail_aim(void *ctrl, void *actor);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 channel_mask);
extern void entity_actor_world_to_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern void entity_aim_bone_clamped_deg(void *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, void *limits_deg,
                                        f32 rate);
extern void entity_w31_a_build_bone_matrix(void *bone, void *parent_mat);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_debug_tune_s16(EnemyDebugEditField *entries, s32 count, void *unused, s32 wrap);

extern f32 enemy_wyvern_neck_targets[7][4];
extern EnemyNeckAimLimits enemy_wyvern_neck_aim_limits[7];
extern f32 enemy_wyvern_neck_aim_rates[];
extern EnemyDebugMenuEntry enemy_debug_menu_entries[];
extern EnemyDebugEditField enemy_debug_other_param_fields[];
extern ShockwaveCallback shockwave_init_callbacks[];
extern ShockwaveEffect enemy_shockwave_pool[32];
extern f32 wind_zone_default_strength;
extern f32 wind_zone_default_half_width;
extern f32 wind_zone_default_range_ext_z;
extern f32 wind_zone_default_range_len_z;
extern f32 wind_zone_default_wait_limit;
extern f32 wind_zone_push_damping;
extern u16 enemy_debug_hp_scratch[2];
extern s16 enemy_debug_radius_scratch;
extern s16 enemy_debug_tall_scratch;

void enemy_wyvern_update_frame(EnemyCtrl *ctrl, EnemyActor *actor);
void enemy_wyvern_aim_neck_chain(EnemyActor *actor, f32 (*target_points)[4]);
void wind_zone_init(EnemyWindZoneCtrl *wind);
void wind_zone_active_step(EnemyWindZoneCtrl *wind);
s32 wind_zone_calc_push(f32 *out_force, EnemyWindZoneCtrl *wind);
void enemy_debug_menu_main(EnemyDebugMenu *menu);
void enemy_debug_menu_edit_other_params(EnemyDebugMenu *menu, EnemyDebugBoundsCtrl *ctrl, EnemyDebugOtherSpec *params);
ShockwaveEffect *shockwave_spawn(s32 type, f32 *pos, f32 *dir, s32 timer, f32 strength, f32 radius);

#endif
