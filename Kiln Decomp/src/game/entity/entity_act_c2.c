/* Entity animation seek, channel blending, completion check, and pose blend (0x0012B5F8 - 0x0012BCDF). */
#include "common.h"
#include "entity/entity_act_c.h"

s32 entity_act_c_seek_anim(EntityActCActor *actor, s32 channel, s32 anim_id, u32 target_time, s32 loop) {
    EntityActCAnimBank *anim_bank;
    u32 duration;
    s32 channel_bit;
    s32 bone_idx;
    EntityActCBoneNode *bone;

    if (anim_id < 0 || (anim_bank = actor->anim_bank, anim_id >= anim_bank->clip_count)) {
        return 0;
    }
    duration = anim_bank->clips[anim_id]->duration;
    if (target_time > duration) {
        if (loop != 0) {
            target_time %= duration;
        } else {
            target_time = duration;
        }
    }
    actor->channel_anims[channel] = anim_id;
    channel_bit = (s16)(1 << channel);
    bone_idx = 0;
    bone = actor->bones;
    if (actor->bone_count != 0) {
        do {
            if (bone->channel_mask & channel_bit) {
                bone->anim_id = anim_id;
                bone->frame_timer = target_time;
            }
            bone_idx++;
            bone++;
        } while (bone_idx < actor->bone_count);
    }
    return 1;
}

s32 entity_act_c_try_play_anim(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed) {
    EntityActCActor *actor;
    s32 channel_bit;

    actor = ctrl->actor;
    channel_bit = (s16)(1 << channel);
    if (actor->channel_anims[channel] != anim_id) {
        if (entity_act_c_blend_pose(actor, channel, anim_id & 0xFF, blend_speed) != 0) {
            return entity_play_actor_anim(ctrl->actor, channel, anim_id, loop);
        }
        ctrl->actor->active_mask &= ~channel_bit;
        ctrl->actor->loop_mask &= ~channel_bit;
        ctrl->actor->loop_mask |= channel_bit;
        return 0;
    }
    actor->active_mask |= channel_bit;
    ctrl->actor->loop_mask &= ~channel_bit;
    if (loop != 0) {
        ctrl->actor->loop_mask |= channel_bit;
    }
    return 1;
}

s32 entity_act_c_blend_channels(EntityActCController *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed) {
    s32 result;
    s32 channel;

    anim_id &= 0xFF;
    result = 0;
    channel = 0;
    if (channel_mask & 1) {
        do {
            channel_mask >>= 1;
            result |= entity_act_c_blend_or_play(ctrl, channel, anim_id, timer, blend, blend_speed, loop);
            channel++;
        } while ((channel_mask & 1) && channel < 8);
    }
    return result;
}

s32 entity_act_c_blend_or_play(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop) {
    EntityActCActor *actor;

    anim_id &= 0xFF;
    if (timer >= blend) {
        actor = ctrl->actor;
        if (actor->channel_anims[channel] != anim_id) {
            return entity_play_actor_anim(actor, channel, anim_id, loop);
        }
        return 1;
    }
    entity_act_c_blend_pose(ctrl->actor, channel, anim_id, blend_speed);
    ctrl->actor->channel_anims[channel] = 0xFF;
    ctrl->actor->active_mask &= ~(1 << channel);
    return 0;
}

s32 entity_act_c_step_blend_and_play(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed) {
    EntityActCActor *actor;
    s32 channel_bit;

    if (timer > blend) {
        return 1;
    }
    if (timer < blend) {
        if (entity_act_c_try_play_anim(ctrl, channel, anim_id, loop, blend_speed) != 0) {
            timer = blend;
        }
    }
    if (timer == blend) {
        actor = ctrl->actor;
        if (actor->channel_anims[channel] != anim_id) {
            return entity_play_actor_anim(actor, channel, anim_id, loop);
        }
        channel_bit = 1 << channel;
        actor->active_mask |= channel_bit;
        ctrl->actor->loop_mask &= ~channel_bit;
        ctrl->actor->loop_mask |= channel_bit;
        return 1;
    }
    return 0;
}

s32 entity_act_c_is_anim_finished(EntityActCActor *actor, s32 channel, s32 anim_id) {
    s32 channel_bit;
    s32 bone_idx;
    EntityActCBoneNode *bone;
    EntityActCAnimClip **clips;

    if (!(actor->flags & 1)) {
        return 1;
    }
    if (actor->channel_anims[channel] != anim_id) {
        return 0;
    }
    channel_bit = (s16)(1 << channel);
    clips = actor->anim_bank->clips;
    bone = actor->bones;
    for (bone_idx = 0; bone_idx < actor->bone_count; bone_idx++, bone++) {
        if ((bone->channel_mask & channel_bit) && bone->skip_anim == 0 && bone->anim_id == anim_id) {
            if (bone->frame_timer < clips[anim_id]->duration) {
                return 0;
            }
        }
    }
    return 1;
}

s32 entity_act_c_blend_pose(EntityActCActor *actor, s32 channel, s32 anim_id, f32 blend_speed) {
    s32 result;
    s32 channel_bit;
    s32 bone_idx;
    EntityActCBoneNode *bone;
    EntityActCBoneTrack **tracks;

    tracks = actor->anim_bank->tracks;
    result = 1;
    channel_bit = (s16)(1 << channel);
    anim_id &= 0xFF;
    bone = actor->bones;
    for (bone_idx = 0; bone_idx < actor->bone_count; bone_idx++, bone++) {
        if (bone->skip_anim == 0 && (bone->channel_mask & channel_bit)) {
            EntityActCBoneTrack *track = &tracks[anim_id][bone_idx];
            EntityActCKeyframe *keyframe = track->keyframes;

            if (keyframe != NULL && track->keyframe_count != 0) {
                f32 rot_dx;
                f32 rot_dy;
                f32 rot_dz;
                f32 pos_dx;
                f32 pos_dy;
                f32 pos_dz;

                rot_dx = keyframe->rot[0] - bone->rot[0];
                bone->rot[0] += rot_dx * blend_speed;
                rot_dy = keyframe->rot[1] - bone->rot[1];
                bone->rot[1] += rot_dy * blend_speed;
                rot_dz = keyframe->rot[2] - bone->rot[2];
                bone->rot[2] += rot_dz * blend_speed;
                bone->rot[3] = keyframe->rot[3];
                pos_dx = keyframe->pos[0] - bone->pos[0];
                bone->pos[0] += pos_dx * blend_speed;
                pos_dy = keyframe->pos[1] - bone->pos[1];
                bone->pos[1] += pos_dy * blend_speed;
                pos_dz = keyframe->pos[2] - bone->pos[2];
                bone->pos[2] += pos_dz * blend_speed;
                bone->pos[3] = keyframe->pos[3];

                if (rot_dx <= -0.001f || rot_dx >= 0.001f ||
                    rot_dy <= -0.001f || rot_dy >= 0.001f ||
                    rot_dz <= -0.001f || rot_dz >= 0.001f ||
                    pos_dx <= -1.0f || pos_dx >= 1.0f ||
                    pos_dy <= -1.0f || pos_dy >= 1.0f ||
                    pos_dz <= -1.0f || pos_dz >= 1.0f) {
                    result = 0;
                }
            }
        }
    }
    return result;
}
