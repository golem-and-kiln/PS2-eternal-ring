/* Spell particle spark emitters, color cycling, and active actor slot / HP updates. */
#ifndef ER_UI_UI_SPELL_SPARKS_AND_ACTORS_H
#define ER_UI_UI_SPELL_SPARKS_AND_ACTORS_H

#include "common.h"
#include <libvu0.h>
#include "ui/ui_w29_g.h"

typedef struct {
    sceVu0FVECTOR vec;
} UiSparkVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} UiSparkParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} UiSparkParticleExtra;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
} UiSparkOrbNode;

typedef struct {
    u16 active;          /* 0x00 */
    u16 pad_02;          /* 0x02 */
    u32 timer;           /* 0x04 */
    u8 pad_08[0x10];     /* 0x08 */
    UiSparkOrbNode *orb; /* 0x18 */
    u8 pad_1C[0x34];     /* 0x1C */
    f32 pos[4];          /* 0x50 */
    f32 rot[4];          /* 0x60 */
} __attribute__((aligned(8))) UiSparkSpellEffect;

typedef struct {
    u32 pad_00;       /* 0x00 */
    u16 active_slots; /* 0x04 */
} UiActorLoopStageControl;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} UiActorLoopCamera;

typedef struct {
    u8 pad_00[0x163];      /* 0x000 */
    u8 death_mode;         /* 0x163 */
    u8 pad_164[0x0C];      /* 0x164 */
    u16 death_seq_counter; /* 0x170 */
    u8 pad_172[0x26];      /* 0x172 */
    s32 aura_flag;         /* 0x198 */
    u8 pad_19C[0x1C];      /* 0x19C */
    s16 rumble_power;      /* 0x1B8 */
    s16 rumble_timer;      /* 0x1BA */
} UiActorLoopRenderWork;

typedef struct {
    u8 pad_00[0x04];          /* 0x000 */
    s16 cur_hp;               /* 0x004 */
    u16 max_hp;               /* 0x006 */
    u16 cur_mp;               /* 0x008 */
    u16 max_mp;               /* 0x00A */
    u8 pad_0C[0x200];         /* 0x00C */
    u16 damage_flash_timer;   /* 0x20C */
    u16 hp_damage_pending;    /* 0x20E */
    u8 pad_210[0x04];         /* 0x210 */
    s8 clock_pause_b;         /* 0x214 */
    s8 area_mode_state;       /* 0x215 */
    s16 area_mode_timer;      /* 0x216 */
    s8 revive_fx_timer;       /* 0x218 */
    s8 actor_update_parity;   /* 0x219 */
    u8 pad_21A[0x48];         /* 0x21A */
    u8 equipped_rings[10];    /* 0x262 */
    u8 pad_26C[0x16];         /* 0x26C */
    u16 hp_damage_step;       /* 0x282 */
    u8 pad_284[0x04];         /* 0x284 */
    u32 mode_flags;           /* 0x288 */
} UiActorLoopGameWork;

typedef struct {
    f32 spawn_pos[4];  /* 0x00 */
    u8 pad_10[0x24];   /* 0x10 */
    u16 parity_flags;  /* 0x34 */
    u8 despawn_mode;   /* 0x36 */
    u8 pad_37[0x3B];   /* 0x37 */
    s16 drop_item_a;   /* 0x72 */
    s16 drop_item_b;   /* 0x74 */
    u8 drop_rate_a;    /* 0x76 */
    u8 drop_rate_b;    /* 0x77 */
} UiActorLoopConfig;

typedef struct {
    u8 pad_00[0x1E4]; /* 0x000 */
    u16 flags;        /* 0x1E4 */
} UiActorLoopModel;

typedef struct {
    u8 pad_00[0x02];           /* 0x000 */
    u16 flags;                 /* 0x002 */
    u8 pad_04[0x8C];           /* 0x004 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_B0[0x3A];           /* 0x0B0 */
    u16 flags2;                /* 0x0EA */
    u8 pad_EC[0x10];           /* 0x0EC */
    UiActorLoopConfig *config; /* 0x0FC */
    u8 pad_100[0x10];          /* 0x100 */
    f32 range_sq;              /* 0x110 */
    f32 pad_114;               /* 0x114 */
    f32 height;                /* 0x118 */
    UiActorLoopModel *model;   /* 0x11C */
    u8 pad_120[0x30];          /* 0x120 */
    s16 death_timer;           /* 0x150 */
    s16 hit_flash_timer;       /* 0x152 */
} UiActorLoopActor;

typedef struct {
    UiActorLoopActor *actor; /* 0x000 */
    u16 slot_id;             /* 0x004 */
    u8 pad_06;               /* 0x006 */
    u8 active_flag;          /* 0x007 */
    u8 pad_08[0x50];         /* 0x008 */
    union {
        u64 raw;             /* 0x058 */
        u8 bytes[8];         /* 0x058..0x05F */
    } status;                /* 0x058 */
    u8 pad_60[0x04];         /* 0x060 */
    s16 hp;                  /* 0x064 */
    u16 damage_accum;        /* 0x066 */
    s16 exp_flag;            /* 0x068 */
    s16 respawn_timer;       /* 0x06A */
    u8 pad_6C[0x12];         /* 0x06C */
    s16 anim_lock_timer;     /* 0x07E */
    u8 pad_80[0x80];         /* 0x080 */
    s16 poison_timer;        /* 0x100 */
    u16 pad_102;             /* 0x102 */
    s16 stun_timer;          /* 0x104 */
    u16 pad_106;             /* 0x106 */
    s16 cam_lock_timer;      /* 0x108 */
    s16 effect_timer_a;      /* 0x10A */
    s16 effect_timer_b;      /* 0x10C */
    s16 damage_clear_timer;  /* 0x10E */
    sceVu0FVECTOR cam_pos;   /* 0x110 */
    sceVu0FVECTOR cam_rot;   /* 0x120 */
    f32 *cam_pos_ptr;        /* 0x130 */
    f32 *cam_rot_ptr;        /* 0x134 */
    u8 pad_138[0x48];        /* 0x138 */
} UiActorLoopSlot;           /* 0x180 */

extern UiSparkVec4 ui_cycle_palette_table[];
extern const UiSparkVec4 wind_spell_unit_vec;
extern const UiSparkVec4 wind_spell_gray_color;
extern const UiSparkVec4 wind_spell_white_color;
extern f32 ui_actor_cam_fallback_pos[];

extern UiSparkParticleParams effect_particle_params;
extern UiSparkParticleExtra effect_particle_extra;
extern UiActorLoopStageControl *stage_control;
extern UiActorLoopCamera game_camera;
extern UiActorLoopRenderWork player_render_work;
extern UiActorLoopGameWork game_work_state;
extern UiActorLoopSlot active_actor_slots[0x40];
extern u8 stage_entity_spawn_flags[];
extern s32 current_stage_id;
extern u8 ring_owned_counts[];

extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void entity_spawn_prop_drop(s16 item_id, s32 mode, f32 *pos, f32 *rot);
extern void entity_step_controller(UiActorLoopSlot *slot);
extern s32 ui_update_actor_range_and_model_flag(UiActorLoopSlot *slot);
extern void player_award_enemy_exp(UiActorLoopModel *actor_stats);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern void core_recalc_equipped_ring_flags(void);
extern void Sound_FadeOutAndStopAll(void);

void ui_sample_cycle_color(UiSparkSpellEffect *spell, f32 *dst_color);
void ui_spawn_spell_spark_scatter(UiSparkSpellEffect *spell);
void ui_spawn_spell_palette_scatter(UiSparkSpellEffect *spell);
void ui_spawn_core_orb_sparks(UiSparkSpellEffect *spell);
void ui_spawn_ring_burst_sparks(UiSparkSpellEffect *spell);
void ui_update_active_actor_slots_and_hp(void);

#endif
