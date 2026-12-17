/* Special spell ID predicate (0x0017D930 - 0x0017D967). */
#include "common.h"
#include "effect/effect_w45_a.h"

s32 effect_w45_a_is_special_spell(s32 spell_id) {
    switch (spell_id) {
    case 0x1D:
    case 0x3B:
    case 0x40:
    case 0x41:
    case 0x44:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x55:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x74:
    case 0x75:
        return 1;
    default:
        return 0;
    }
}
