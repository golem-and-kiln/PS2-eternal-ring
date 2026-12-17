/* Sentinel beacon linked entity active check (0x001450F8 - 0x0014511F). */
#include "common.h"
#include "collision/collision_ai.h"

s32 sentinel_beacon_linked_active(SentinelBeaconCtrl *ctrl) {
    HoverEntityCtrl *linked;

    linked = ctrl->linked;
    if (linked->active == 0) {
        return 0;
    }
    return (linked->state_bits & 0xC00000) == 0;
}
