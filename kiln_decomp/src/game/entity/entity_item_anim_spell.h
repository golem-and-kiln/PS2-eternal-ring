/* Inventory/magic grants, consumable item effects, skeletal animation blending, and spell helpers. */
#ifndef ER_ENTITY_ENTITY_ITEM_ANIM_SPELL_H
#define ER_ENTITY_ENTITY_ITEM_ANIM_SPELL_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u8 effect_type;    /* 0x00 */
    u8 consume_mode;   /* 0x01 */
    u8 consume_chance; /* 0x02 */
    u8 pad_03[0x55];   /* 0x03 */
    s32 param_a;       /* 0x58 */
    s32 param_b;       /* 0x5C */
    u8 pad_60[0x20];   /* 0x60 */
} EntityItemRecord;    /* 0x80 */

typedef struct {
    u8 pad_00[0x3E];    /* 0x00 */
    u16 item_script_id; /* 0x3E */
} EntityItemTargetMeta;

typedef struct {
    u8 pad_00[0xFC];            /* 0x00 */
    EntityItemTargetMeta *meta; /* 0xFC */
} EntityItemTargetSlot;

typedef struct {
    u8 pad_000[0x04];          /* 0x000 */
    s16 cur_hp;                /* 0x004 */
    s16 max_hp;                /* 0x006 */
    s16 cur_mp;                /* 0x008 */
    s16 max_mp;                /* 0x00A */
    u8 pad_00C[0x14];          /* 0x00C */
    s16 total_elem_levels[8];  /* 0x020 */
    u8 pad_030[0x30];          /* 0x030 */
    u32 ring_owned_flags[4];   /* 0x060 */
    u8 pad_070[0x19E];         /* 0x070 */
    u16 hit_damage_accum;      /* 0x20E */
    u8 pad_210[0x5E];          /* 0x210 */
    s16 equipped_item_id;      /* 0x26E */
} EntityItemGameCtrl;

typedef struct {
    u8 pad_000[0xF8];                   /* 0x000 */
    EntityItemTargetSlot *item_target;  /* 0x0F8 */
    u8 pad_0FC[0x76];                   /* 0x0FC */
    u8 equipped_ring_id;                /* 0x172 */
    u8 pad_173[0x49];                   /* 0x173 */
    s16 overlay_timer;                  /* 0x1BC */
    u16 overlay_duration;               /* 0x1BE */
} EntityItemRenderCtrl;

typedef struct {
    u16 frame_time;            /* 0x00 */
    u16 duration;              /* 0x02 */
    u8 pad_04[0x0C];           /* 0x04 */
    sceVu0FVECTOR pos;         /* 0x10 */
    sceVu0FVECTOR pos_in_tan;  /* 0x20 */
    sceVu0FVECTOR pos_out_tan; /* 0x30 */
    sceVu0FVECTOR rot;         /* 0x40 */
    sceVu0FVECTOR rot_in_tan;  /* 0x50 */
    sceVu0FVECTOR rot_out_tan; /* 0x60 */
    sceVu0FVECTOR scale;       /* 0x70 */
} EntityAnimKeyframe;          /* 0x80 */

typedef struct {
    u16 keyframe_count;            /* 0x00 */
    u8 pad_02[0x2E];               /* 0x02 */
    EntityAnimKeyframe *keyframes; /* 0x30 */
    u8 pad_34[0x0C];               /* 0x34 */
} EntityAnimBoneTrack;             /* 0x40 */

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 duration;    /* 0x0C */
} EntityAnimClip;

typedef struct {
    EntityAnimClip *clips[32];       /* 0x000 */
    EntityAnimBoneTrack *tracks[32]; /* 0x080 */
    u8 clip_count;                   /* 0x100 */
} EntityAnimBank;

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad_70[0x0C];     /* 0x70 */
    s32 keyframe_idx;    /* 0x7C */
    u8 pad_80[0x08];     /* 0x80 */
    u8 skip_anim;        /* 0x88 */
    u8 anim_id;          /* 0x89 */
    u8 channel_mask;     /* 0x8A */
    u8 pad_8B;           /* 0x8B */
    u16 frame_timer;     /* 0x8C */
    u8 pad_8E[0x12];     /* 0x8E */
} EntityAnimBone;        /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];          /* 0x000 */
    u16 bone_count;           /* 0x004 */
    u8 pad_06[0x4A];          /* 0x006 */
    sceVu0FMATRIX world_mat;  /* 0x050 */
    sceVu0FVECTOR pos;        /* 0x090 */
    sceVu0FVECTOR rot;        /* 0x0A0 */
    sceVu0FVECTOR scale;      /* 0x0B0 */
    u8 pad_C0[0x20];          /* 0x0C0 */
    EntityAnimBone *bones;    /* 0x0E0 */
    EntityAnimBank *anim_bank; /* 0x0E4 */
    u8 pad_E8[0x5E];          /* 0x0E8 */
    u8 loop_mask;             /* 0x146 */
    u8 active_mask;           /* 0x147 */
    u8 channel_anims[8];      /* 0x148 */
} EntityAnimActor;

typedef struct {
    s16 chance;   /* 0x00 */
    u16 duration; /* 0x02 */
} EntitySpellStatusSpec;

typedef struct {
    s16 elem_power[7];                       /* 0x00 */
    s16 sfx_id;                              /* 0x0E */
    EntitySpellStatusSpec status_effects[8]; /* 0x10 */
} EntitySpellAttackSpec;                     /* 0x30 */

typedef struct {
    u8 pad_00[0x10];                  /* 0x000 */
    EntitySpellAttackSpec attacks[8]; /* 0x010 */
    s16 resist_table[8];              /* 0x190 */
} EntitySpellCasterData;

typedef struct {
    u8 pad_00[0x11C];            /* 0x000 */
    EntitySpellCasterData *data; /* 0x11C */
} EntitySpellCasterActor;

typedef struct {
    EntitySpellCasterActor *actor; /* 0x000 */
    u8 pad_04[0x02];               /* 0x004 */
    u8 team_id;                    /* 0x006 */
    u8 pad_07[0xF9];               /* 0x007 */
    s16 status_timers[8];          /* 0x100 */
} EntitySpellCasterCtrl;

typedef struct {
    s16 elem_power[8];                       /* 0x00 */
    EntitySpellStatusSpec status_effects[8]; /* 0x10 */
} EntitySpellPowerBlock;

typedef struct {
    void *power_data;         /* 0x00 */
    s16 *resist_table;        /* 0x04 */
    u16 status_immunity_mask; /* 0x08 */
    u8 pad_0A[0x02];          /* 0x0A */
    s16 *status_timers;       /* 0x0C */
    s32 mode_flag;            /* 0x10 */
} EntitySpellDamageTarget;

typedef struct {
    s16 damage;      /* 0x00 */
    u16 event_flags; /* 0x02 */
    u8 pad_04[0x2C]; /* 0x04 */
} EntitySpellDamageResult;

typedef struct {
    s16 effect_id;   /* 0x00 */
    u8 pad_02[0x3E]; /* 0x02 */
} EntitySpellDef;

typedef struct {
    u8 pad_00[0x74];           /* 0x00 */
    EntitySpellDef *spell_def; /* 0x74 */
} EntitySpawnedSpell;

extern EntityItemGameCtrl game_work_state;
extern EntityItemRenderCtrl player_render_work;
extern s8 ring_icon_flags[];
extern s8 item_icon_flags[];
extern s8 ring_owned_counts[];
extern s8 magic_level_table[];
extern u8 *item_info_table;
extern u8 *spell_def_table;
extern EntityItemRecord entity_active_item_record;
extern EntitySpellPowerBlock player_spell_power_buf;
extern s16 player_status_timer_a[];
extern s16 player_status_timer_b[];
extern s16 player_status_timer_c[];
extern s16 player_status_timer_d[];
extern EntitySpellDamageTarget spell_damage_attacker_buf;
extern EntitySpellDamageTarget spell_damage_defender_buf;
extern EntitySpellDamageResult craft_preview_result;
extern u32 entity_spell_spawn_flags;

extern void Memory_CopyWords(void *dst, const void *src, s32 word_count);
extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern EntitySpawnedSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat);
extern void entity_w31_a_build_actor_view_matrix(EntityAnimActor *actor);
extern void entity_w41_c_add_element_exp(s32 elem_idx, s32 amount);
extern void entity_w41_c_add_hp(s32 amount);
extern void entity_w41_c_add_mp(s32 amount);
extern void libdev_calc_player_spell_damage(void);
extern s32 libdev_spawn_script_vm(s32 script_id, s32 target);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern void tex_ops_a_hermite_blend(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 blend_t);

void entity_add_inventory_count(s32 entry_id, s32 delta);
void entity_use_consumable_item(s32 item_id);
void entity_init_actor_anim_pose(EntityAnimActor *actor);
void entity_step_actor_anim(EntityAnimActor *actor, s32 channel_mask, s32 step_delta, f32 blend_alpha);
s32 entity_play_actor_anim(EntityAnimActor *actor, s32 channel, s32 anim_id, s32 loop);
s16 entity_apply_actor_spell_damage(EntitySpellCasterCtrl *ctrl, s32 attack_idx);
EntitySpawnedSpell *entity_spawn_actor_spell(EntitySpellCasterCtrl *ctrl, s32 spell_id, s32 attack_idx, f32 *pos, f32 *rot);
void entity_world_to_actor_local_neg_xz(f32 *out_local, EntityAnimActor *actor, f32 *world_pos);

#endif
