/* Entity peer tree search and RNG range helpers (0x0012E488 - 0x0012E6B8). */
#include "common.h"
#include "entity/entity_util.h"
#include "math/vec_math.h"
#include <stdlib.h>

EntityUtilCtrl *entity_find_nearest_peer_node(EntityUtilCtrl *ctrl, EntityUtilCtrl *node, f32 *best_dist) {
    EntityUtilCtrl *best_node;
    f32 dist;

    if (node == NULL) {
        return NULL;
    }
    best_node = NULL;
    if (node->child != NULL) {
        best_node = entity_find_nearest_peer_node(ctrl, node->child, best_dist);
    }
    if (node->sibling != NULL) {
        best_node = entity_find_nearest_peer_node(ctrl, node->sibling, best_dist);
    }
    if (node->health > 0 && ctrl != node && node->entity_id == ctrl->entity_id) {
        dist = Vec_Distance3D(ctrl->actor->pos, node->actor->pos);
        if (dist < *best_dist) {
            *best_dist = dist;
            best_node = node;
        }
    }
    return best_node;
}

s32 entity_rand_range(s32 min_val, s32 max_val) {
    s32 span;

    span = max_val - min_val;
    if (span == 0) {
        return min_val;
    }
    return min_val + (rand() % (span + 1));
}

s32 entity_rand_signed_range(s32 min_val, s32 max_val) {
    s32 value;
    s32 span;

    value = min_val;
    span = max_val - value;
    if (span != 0) {
        value += rand() % (span + 1);
    }
    return ((rand() % 100) > 49) ? value : -value;
}

f32 entity_rand_range_f32(f32 min_val, f32 max_val) {
    f32 span;

    span = max_val - min_val;
    if (span == 0.0f) {
        return min_val;
    }
    return min_val + (span * (f32)(rand() & 0x7F)) / 127.0f;
}
