/* Entity root-tree nearest peer lookup helper (0x0012E428 - 0x0012E488). */
#include "common.h"
#include "entity/entity_w49_c.h"

static inline EntityW49CCtrl *entity_w49_c_find_root(EntityW49CCtrl *ctrl) {
    // match: volatile prevents CSE from caching root->parent in $v1 across the loop
    volatile EntityW49CCtrl *root;

    if (ctrl == NULL) {
        return NULL;
    }
    root = ctrl;
    while (root->parent != NULL) {
        root = root->parent;
    }
    return (EntityW49CCtrl *)root;
}

EntityW49CCtrl *entity_w49_c_find_nearest_peer(EntityW49CCtrl *ctrl, f32 max_dist) {
    EntityW49CCtrl *root;
    EntityW49CCtrl *nearest;

    root = entity_w49_c_find_root(ctrl);
    nearest = NULL;
    if (root != NULL) {
        nearest = entity_find_nearest_peer_node(ctrl, root, &max_dist);
    }
    return nearest;
}
