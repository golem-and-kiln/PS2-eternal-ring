/* Flyer/drake behavior updates and map object particle effect updates. */
#ifndef ER_MAP_OBJECT_MAPOBJ_FLYER_AND_FX_H
#define ER_MAP_OBJECT_MAPOBJ_FLYER_AND_FX_H

#include "common.h"
#include "core/game.h"
#include "map_object/mapobj_behav.h"
#include "map_object/mapobj_act_a.h"
#include "map_object/mapobj_act_b.h"

extern f32 mapobj_flyer_head_aim_limits_deg[4];
extern f32 mapobj_effect_drift_wind_vel[4];
extern f32 mapobj_flyer_vel_y_step;
extern f32 mapobj_flyer_max_rise_vel;
extern f32 mapobj_flyer_max_fall_vel;
extern f32 mapobj_flyer_pos_ease_factor;
extern f32 mapobj_flyer_pos_ease_max_step;
extern f32 mapobj_flyer_wing_anim_step;
extern f32 mapobj_flyer_wing_tilt_deg;
extern f32 mapobj_drake_breath_aim_start_tick;
extern f32 mapobj_drake_breath_emit_end_tick;
extern f32 mapobj_drake_breath_aim_drop_offset;

void mapobj_flyer_update(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
f32 mapobj_flyer_get_flap_phase(MapObjBehavCtrl *ctrl, s32 play_sfx);
void mapobj_drake_breath_attack(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
void mapobj_effect_scale_pulse_init_active(MapObjActBEffect *effect);
void mapobj_effect_scale_pulse_update(MapObjActBEffect *effect);
void mapobj_effect_scale_pulse_init_inactive(MapObjActBEffect *effect);
void mapobj_effect_drift_fade_update(MapObjActBEffect *effect);
void mapobj_effect_spiral_rise_update(MapObjActBEffect *effect);

#endif
