/* Entity sentinel, caster, and patrol AI state machines and helpers. */
#ifndef ER_ENTITY_ENTITY_AI_H
#define ER_ENTITY_ENTITY_AI_H

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} EntityOffsetPair;

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x48]; /* 0x40 */
    u8 visible;     /* 0x88 */
    u8 pad_89[3];   /* 0x89 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EntityAiBone;

typedef struct {
    EntityAiBone bones[16]; /* 0x000 */
} EntityAiModel;

typedef struct {
    u8 pad_00[0x90];      /* 0x000 */
    f32 pos[4];           /* 0x090 */
    f32 rot[4];           /* 0x0A0 */
    f32 scale[4];         /* 0x0B0 */
    u8 pad_C0[0x20];      /* 0x0C0 */
    EntityAiModel *model; /* 0x0E0 */
    u8 pad_E4[0x48];      /* 0x0E4 */
    f32 clip_dist;        /* 0x12C */
    u8 pad_130[0x17];     /* 0x130 */
    u8 anim_flags;        /* 0x147 */
} EntityAiActor;

typedef struct EntityAiCtrl EntityAiCtrl;

typedef struct {
    u16 active;          /* 0x00 */
    u8 pad_02[6];        /* 0x02 */
    EntityAiCtrl *owner; /* 0x08 */
    u8 pad_0C[0x68];     /* 0x0C */
    u8 *data_ptr;        /* 0x74 */
} EntityAiSummon;

typedef struct {
    u8 pad_00[8];        /* 0x00 */
    EntityAiCtrl *owner; /* 0x08 */
} EntityAiHitInfo;

typedef void (*EntityAiSubActionFn)(EntityAiCtrl *ctrl, EntityAiActor *target);
typedef void (*EntityAiUpdateFn)(EntityAiCtrl *ctrl, EntityAiActor *actor);
typedef void (*EntityAiHitFn)(EntityAiCtrl *ctrl);
typedef void (*EntityAiDamageFn)(EntityAiCtrl *ctrl, EntityAiActor *actor);
typedef s32 (*EntityAiHitCheckFn)(EntityAiCtrl *ctrl, EntityAiHitInfo *hit);

struct EntityAiCtrl {
    EntityAiActor *actor;           /* 0x000 */
    u16 entity_id;                  /* 0x004 */
    u8 pad_06;                      /* 0x006 */
    u8 sub_flag;                    /* 0x007 */
    s8 anim_sub;                    /* 0x008 */
    s8 anim_sub_b;                  /* 0x009 */
    u8 pad_0A[4];                   /* 0x00A */
    s8 phase;                       /* 0x00E */
    s8 track_target;                /* 0x00F */
    s32 life_timer;                 /* 0x010 */
    u8 pad_14[0x0C];                /* 0x014 */
    s32 hover_timer;                /* 0x020 */
    s32 action_timer;               /* 0x024 */
    s32 phase_timer;                /* 0x028 */
    EntityAiSubActionFn sub_action; /* 0x02C */
    u8 pad_30[0x10];                /* 0x030 */
    s32 sub_mode;                   /* 0x040 */
    f32 offset_x;                   /* 0x044 */
    f32 offset_y;                   /* 0x048 */
    void *linked_entity;            /* 0x04C */
    u8 pad_50[0x0A];                /* 0x050 */
    u8 flags;                       /* 0x05A */
    u8 pad_5B[0x11];                /* 0x05B */
    s16 step_timer;                 /* 0x06C */
    s16 step_state;                 /* 0x06E */
    u8 pad_70[4];                   /* 0x070 */
    s16 wait_limit;                 /* 0x074 */
    u8 pad_76[0x0A];                /* 0x076 */
    f32 anchor_pos[4];              /* 0x080 */
    f32 velocity[4];                /* 0x090 */
    u8 pad_A0[0x20];                /* 0x0A0 */
    EntityAiUpdateFn on_update;     /* 0x0C0 */
    EntityAiHitFn on_hit_a;         /* 0x0C4 */
    EntityAiHitFn on_hit_b;         /* 0x0C8 */
    EntityAiDamageFn on_damage;     /* 0x0CC */
    u8 pad_D0[4];                   /* 0x0D0 */
    EntityAiHitCheckFn on_hit_check; /* 0x0D4 */
    u8 pad_D8[0x10];                /* 0x0D8 */
    EntityAiCtrl *parent;           /* 0x0E8 */
    EntityAiCtrl *child;            /* 0x0EC */
    EntityAiCtrl *sibling;          /* 0x0F0 */
    u8 pad_F4[4];                   /* 0x0F4 */
    void *on_alt_hit;               /* 0x0F8 */
    u8 pad_FC[0x34];                /* 0x0FC */
    f32 *target_pos;                /* 0x130 */
    u8 pad_134[0x1D];               /* 0x134 */
    s8 ai_kind;                     /* 0x151 */
};

void entity_clamp_arena_pos(EntityAiActor *actor);
void entity_sentinel_spawn_wait(EntityAiCtrl *ctrl, EntityAiActor *target);
void entity_sentinel_idle_or_attack(EntityAiCtrl *ctrl, EntityAiActor *target);
void entity_sentinel_pursue_action(EntityAiCtrl *ctrl, EntityAiActor *target);
void entity_sentinel_stop_move(EntityAiCtrl *ctrl);
void entity_sentinel_nop(void);
void entity_sentinel_update(EntityAiCtrl *ctrl, EntityAiActor *actor);
s32 entity_sentinel_check_owner_hit(EntityAiCtrl *ctrl, EntityAiHitInfo *hit);
void entity_sentinel_on_hit(EntityAiCtrl *ctrl);
void entity_sentinel_on_die(EntityAiCtrl *ctrl, EntityAiActor *actor);
void entity_ai_set_sub_action(EntityAiCtrl *ctrl, EntityAiSubActionFn action_fn);
void entity_sentinel_advance_offset(EntityAiCtrl *ctrl);
void entity_ai_aim_at_target(EntityAiCtrl *ctrl, EntityAiActor *actor, f32 turn_rate);
void entity_caster_init(EntityAiCtrl *ctrl);
void entity_caster_idle(EntityAiCtrl *ctrl);
void entity_caster_attack_a(EntityAiCtrl *ctrl, EntityAiActor *actor);
void entity_caster_on_hit(EntityAiCtrl *ctrl);
void entity_caster_on_die(EntityAiCtrl *ctrl, void *target);
void entity_caster_update(EntityAiCtrl *ctrl, EntityAiActor *actor);
void entity_caster_aim_bones(EntityAiCtrl *ctrl, EntityAiActor *actor);
void entity_caster_ensure_summon(EntityAiCtrl *ctrl);
void entity_ai_reset_sub_timers(EntityAiCtrl *ctrl);
void entity_patrol_init(EntityAiCtrl *ctrl);

extern s32 current_stage_id;
extern f32 stage_17_arena_center_pos[];
extern f32 entity_sentinel_forward_accel;
extern f32 entity_sentinel_pursue_max_speed;
extern f32 entity_sentinel_hover_min_frames;
extern f32 entity_sentinel_hover_ticks_max_2;
extern f32 entity_sentinel_pause_min_frames;
extern f32 entity_sentinel_hover_ticks_max;
extern f32 entity_sentinel_pursue_aim_rate;
extern f32 entity_sentinel_turn_rate;
extern f32 entity_sentinel_pursue_ticks_min;
extern f32 entity_sentinel_pursue_max_frames;
extern f32 entity_sentinel_cast_wait_ticks;
extern f32 entity_sentinel_stop_vel_decay;
extern EntityOffsetPair entity_sentinel_patrol_offsets[];
extern f32 entity_caster_attack_a_blend_frames;
extern f32 entity_caster_attack_a_blend_speed;
extern f32 entity_caster_attack_a_wait_ticks;
extern u8 entity_caster_bone9_aim_limits[];
extern u8 entity_caster_bone_b_aim_limits_rad[];
extern f32 entity_caster_head_aim_rate;
extern f32 entity_caster_head_aim_rate_2;

#endif
extern void entity_build_xz_basis(f32 (*mat)[4], f32 *target_pos, f32 *pos);
