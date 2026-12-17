/* Entity debug parameter tuners, slot SFX playback, bone-state apply, and bone aim helpers. */
#ifndef ER_ENTITY_ENTITY_TUNER_SFX_AIM_H
#define ER_ENTITY_ENTITY_TUNER_SFX_AIM_H

#include "common.h"
#include "core/game.h"
#include "entity/entity_act_h.h"
#include "entity/entity_ops.h"
#include "entity/entity_util.h"
#include "entity/entity_w30_e.h"

typedef struct {
    s32 field_id; /* 0x00 */
    s16 *target;  /* 0x04 */
    s16 step;     /* 0x08 */
    s16 min_val;  /* 0x0A */
    s16 max_val;  /* 0x0C */
    u8 pad_0E[2]; /* 0x0E */
} EntityTunerS16Field;

typedef struct {
    s32 field_id; /* 0x00 */
    s32 *target;  /* 0x04 */
    s32 step;     /* 0x08 */
    s32 min_val;  /* 0x0C */
    s32 max_val;  /* 0x10 */
} EntityTunerS32Field;

extern s32 entity_tuner_s16_index;
extern s32 entity_tuner_s16_active;
extern u32 entity_tuner_s16_frame;
extern s32 entity_tuner_s32_index;
extern s32 entity_tuner_s32_active;
extern u32 entity_tuner_s32_frame;
extern s32 entity_tuner_f32_index;
extern s32 entity_tuner_f32_active;
extern u32 entity_tuner_f32_frame;

extern void Vector_Copy(void *dst, void *src);
extern s32 entity_w46_h_step_s16_range(u16 flags, u16 inc_mask, u16 dec_mask, s16 *value, s16 step, s16 min_val, s16 max_val, s32 wrap);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void entity_ease_angles_toward_target(f32 *angles, f32 rate);
void entity_debug_tune_s16(EntityTunerS16Field *entries, s32 count, void *unused, s32 wrap);
void entity_debug_tune_s32(EntityTunerS32Field *entries, s32 count, void *unused, s32 wrap);
void entity_debug_tune_f32(TunerF32Field *entries, s32 count, void *unused, s32 wrap);
s32 entity_play_sfx_channel_default(EntitySlot *slot, s32 channel);
s32 entity_play_sfx_channel(EntitySlot *slot, s32 channel, f32 volume);
s32 entity_try_apply_in_bone_state_range(EntityW30ECtrl *ctrl, s32 tag_kind, s32 min_state, s32 max_state);
void entity_aim_bone_at_target_y_offset(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, EntityTurnRates *rates, f32 y_offset);

#endif
