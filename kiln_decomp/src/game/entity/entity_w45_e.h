/* Direction vector to Euler angle helpers. */
#ifndef ER_ENTITY_ENTITY_W45_E_H
#define ER_ENTITY_ENTITY_W45_E_H

#include "common.h"

void entity_w45_e_dir_to_angles(f32 *out_angles, f32 *dir);
void entity_w45_e_dir_to_wrapped_angles(f32 *out_angles, f32 *dir);

#endif
