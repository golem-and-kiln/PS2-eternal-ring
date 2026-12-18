/* Entity motion, SFX, voice, and debug parameter tuning helpers. */
#ifndef ER_ENTITY_ENTITY_OPS_H
#define ER_ENTITY_ENTITY_OPS_H

#include "common.h"

typedef struct {
    u8 pad00[4];   /* 0x00 */
    f32 *target;   /* 0x04 */
    f32 step;      /* 0x08 */
    f32 min_val;   /* 0x0C */
    f32 max_val;   /* 0x10 */
} TunerF32Field;

typedef struct {
    u8 pad00[0x8A]; /* 0x00 */
    s8 part_flag;   /* 0x8A */
    u8 pad8B[0x15]; /* 0x8B */
} EntityPart;

typedef struct {
    u8 pad00[0x1A4]; /* 0x000 */
    s16 sfx_ids[32]; /* 0x1A4 */
} EntityActorData;

typedef struct {
    u8 pad00[0x90];        /* 0x000 */
    f32 position[4];       /* 0x090 */
    u8 padA0[0x7C];        /* 0x0A0 */
    EntityActorData *data; /* 0x11C */
} EntityActor;

typedef struct {
    EntityActor *actor;  /* 0x000 */
    u8 pad04[0x75];      /* 0x004 */
    u8 voice_id;         /* 0x079 */
    u8 pad7A[0x66];      /* 0x07A */
    EntityPart *parts;   /* 0x0E0 */
    u8 padE4[0x62];      /* 0x0E4 */
    u8 motion_mask;      /* 0x146 */
    u8 pad147;           /* 0x147 */
    u8 motion_ids[8];    /* 0x148 */
    u8 sfx_params[4][2]; /* 0x150 */
} EntitySlot;

void entity_get_target_vec(f32 *out);
void debug_tune_f32_default(TunerF32Field *entries, s32 count);
s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap, f32 step, f32 min_val, f32 max_val);
s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val, s32 max_val, s32 wrap);
s32 entity_motion_op_b540(EntitySlot *slot, s32 anim_id, s32 flags);
s32 entity_motion_op_b5f8(EntitySlot *slot, s32 anim_id, s32 blend, s32 loop);
s32 entity_motion_slot_b5f8(EntitySlot *slot, s32 idx, s32 blend);
s32 entity_motion_primary_b5f8(EntitySlot *slot, s32 blend);
s32 entity_motion_op_b6b0(EntitySlot *slot, s32 anim_id, s32 blend);
s32 entity_motion_op_b890(EntitySlot *slot, s32 anim_id, s32 timer, s16 blend, s32 flags);
s32 entity_motion_op_b930(EntitySlot *slot, s32 anim_id, s32 timer, s16 blend, s32 flags);
s32 entity_motion_op_ba30(EntitySlot *slot, s32 anim_id);
s32 entity_motion_op_bae0(EntitySlot *slot, s32 anim_id);
void entity_set_part_flag(EntitySlot *slot, s32 index, s8 flag);
s32 entity_play_sfx(EntitySlot *slot, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume);
s32 entity_play_sfx_1c4(EntitySlot *slot);
s32 entity_play_sfx_1c6(EntitySlot *slot);
u8 entity_alloc_voice(EntitySlot *slot, s32 index, s32 param_a, s32 param_b);
void entity_free_voice(EntitySlot *slot, s32 stop_flag);
s32 entity_try_apply(EntitySlot *slot, s32 mode);

void entity_matrix_to_euler_yzx(f32 *out);
void entity_debug_tune_f32(TunerF32Field *entries, s32 count, void *unused, s32 wrap);
s32 core_check_actor_bone_group_player_hit(EntitySlot *slot, s32 mode);
void entity_apply_actor_spell_damage(EntitySlot *slot, s32 mode);

extern s32 entity_tuner_f32_fmt[];
#endif
