/* Wind zone actor reset helper. */
#include "enemy/enemy_ops.h"
#include "math/vu0.h"

extern void entity_actor_world_to_local_delta(f32 *out_vec, EnemyActor *actor, f32 *origin);

void wind_zone_setup(WindZoneCtrl *wind, EnemyActor *actor) {
    f32 local_vec[4];

    wind->health = 0x7530;
    Vector_Copy(actor->pos, wind->spawn_pos);
    actor->scale[3] = 0.0f;
    actor->scale[0] = 1.0f;
    actor->scale[1] = 1.0f;
    actor->scale[2] = 1.0f;
    entity_actor_world_to_local_delta(local_vec, actor, game_camera);
}
