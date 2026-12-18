/* Light matrix color copy helper (0x0012A140 - 0x0012A19C). */
#include "common.h"
#include "entity/entity_act_b.h"
#include "math/vu0.h"

void entity_act_b_set_light_colors(f32 *color0, f32 *color1, f32 *color2) {
    Vector_Copy(entity_color_matrix[0], color0);
    Vector_Copy(entity_color_matrix[1], color1);
    Vector_Copy(entity_color_matrix[2], color2);
}
