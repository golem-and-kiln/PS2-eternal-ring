/* Recursive search for an alerted node in the controller hierarchy. */
#include "player/player_ops.h"

PlayerCtrl *player_find_alert_node(PlayerCtrl *node) {
    PlayerCtrl *found;

    if (node == NULL) {
        return NULL;
    }
    if (node->phase != 0) {
        return node;
    }
    found = player_find_alert_node(node->child_a);
    if (found == NULL) {
        found = player_find_alert_node(node->child_b);
    }
    return found;
}
