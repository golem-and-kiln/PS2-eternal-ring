/* Ring target steering and timeout check helpers. */
#include "common.h"
#include "ring/ring_act.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

void ring_act_steer_target(RingActSpell *spell, RingActSteerPoint *point) {
    f32 target_pos[4];
    f32 *spell_pos;
    f32 half_dist;
    f32 yaw;
    f32 rot_x;
    f32 rot_y;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    if (game_frame_counter & 1) {
        spell_pos = spell->pos;
        target_pos[0] = point->pos_x;
        target_pos[1] = point->pos_y;
        target_pos[2] = point->pos_z;
        half_dist = (f32)((f64)Vec_Distance3D(target_pos, spell_pos) * 0.5);
        Vector_Subtract(target_pos, target_pos, spell_pos);
        yaw = atan2f(-target_pos[0], -target_pos[2]);
        yaw += DEG_TO_RAD(30.0f) - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * DEG_TO_RAD(60.0f);
        yaw -= (yaw > PI) ? TWO_PI : ((yaw < -PI) ? -TWO_PI : 0.0f);
        point->pos_x = spell->pos[0] - half_dist * sinf(yaw);
        point->pos_y = spell->pos[1];
        point->pos_z = spell->pos[2] - half_dist * cosf(yaw);
        return;
    }
    rot_x = spell->rot[0] - (HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI);
    spell->rot[0] = rot_x;
    rot_x -= (rot_x > PI) ? TWO_PI : ((rot_x < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = rot_x;
    rot_y = spell->rot[1] - (HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI);
    spell->rot[1] = rot_y;
    rot_y -= (rot_y > PI) ? TWO_PI : ((rot_y < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = rot_y;
}

s32 ring_act_check_target_timeout(RingActSpell *spell) {
    ActiveActorSlot *target_slot;
    RingActTargetActor *actor;

    target_slot = spell->target_actor;
    if (target_slot == NULL) {
        return 0;
    }
    actor = (RingActTargetActor *)target_slot->actor;
    return (player_light_dark_stats[0] - actor->stats->timer_val) >= 0x32;
}
