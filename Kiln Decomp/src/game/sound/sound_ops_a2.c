#include "common.h"
#include "sound/sound_ops_a.h"

s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param) {
    s32 program;

    se_voice_scratch_ptr->state = 0;
    program = packed_param >> 16;
    if (program == 0) {
        program = 0x3C;
    }
    se_voice_scratch_ptr->sound_id = packed_param;
    se_voice_scratch_ptr->se_id = se_id;
    se_voice_scratch_ptr->program = program;
    se_voice_scratch_ptr->flags = 0;
    return item_play_se_voice();
}

s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param) {
    s32 program;

    se_voice_scratch_ptr->state = 0;
    program = packed_param >> 16;
    if (program == 0) {
        program = 0x3C;
    }
    se_voice_scratch_ptr->sound_id = packed_param;
    se_voice_scratch_ptr->se_id = se_id;
    se_voice_scratch_ptr->program = program;
    se_voice_scratch_ptr->flags = 1;
    return item_play_se_voice();
}

s32 sound_ops_a_play_se_3d(s32 se_id, s32 packed_param, f32 *pos, f32 range) {
    s32 program;

    se_voice_scratch_ptr->state = 1;
    program = packed_param >> 16;
    if (program == 0) {
        program = 0x3C;
    }
    se_voice_scratch_ptr->sound_id = packed_param;
    se_voice_scratch_ptr->se_id = se_id;
    se_voice_scratch_ptr->program = program;
    se_voice_scratch_ptr->flags = 0;
    se_voice_scratch_ptr->pos = pos;
    se_voice_scratch_ptr->range = range;
    return item_play_se_voice();
}

s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range) {
    s32 program;

    se_voice_scratch_ptr->state = 2;
    program = packed_param >> 16;
    if (program == 0) {
        program = 0x3C;
    }
    se_voice_scratch_ptr->sound_id = packed_param;
    se_voice_scratch_ptr->se_id = se_id;
    se_voice_scratch_ptr->program = program;
    se_voice_scratch_ptr->flags = 1;
    se_voice_scratch_ptr->pos = pos;
    se_voice_scratch_ptr->range = range;
    return item_play_se_voice();
}
