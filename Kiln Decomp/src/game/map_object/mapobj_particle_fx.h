/* Map object particle fade updates and spell vortex effect state handlers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_PARTICLE_FX_H
#define ER_MAP_OBJECT_MAPOBJ_PARTICLE_FX_H

#include "common.h"
#include "core/boot_data.h"
#include "map_object/mapobj_act_a.h"
#include "math/vu0.h"

extern f32 sin_cos_table[];
extern s32 mapobj_burst_effect_ids[4][4];
extern const MapObjActAVec4 mapobj_unit_vec4;
extern const MapObjActAVec4 mapobj_vortex_origin;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_w44_c_aim_effect_xz(void *effect, f32 *target_pos);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void mapobj_particle_burst_update(MapObjActAEffect *effect);
void mapobj_particle_fade_height_update(MapObjActAEffect *effect);
void mapobj_particle_fade_init(MapObjActAEffect *effect);
void mapobj_particle_fade_update(MapObjActAEffect *effect);
void mapobj_vortex_init(MapObjActAEffect *effect);
void mapobj_vortex_drop_update(MapObjActAEffect *effect);
void mapobj_vortex_spiral_update(MapObjActAEffect *effect);
void mapobj_vortex_burst_emit(MapObjActAEffect *effect);

#endif
