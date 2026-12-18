/* Map zone C beam and guardian entity behaviors. */
#ifndef ER_MAP_MAP_ZONE_C_H
#define ER_MAP_MAP_ZONE_C_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) MapZoneCVec4;

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4];/* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 skip_anim;    /* 0x88 */
    u8 anim_id;      /* 0x89 */
    u8 channel_mask; /* 0x8A */
    u8 pad_8B;       /* 0x8B */
    u16 frame_timer; /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapZoneCBone;      /* 0xA0 */

typedef struct {
    u8 pad_00[0x50];       /* 0x000 */
    f32 world_mat[4][4];   /* 0x050 */
    f32 pos[4];            /* 0x090 */
    f32 rot[4];            /* 0x0A0 */
    u8 pad_B0[0x30];       /* 0x0B0 */
    MapZoneCBone *bones;   /* 0x0E0 */
    u8 pad_E4[0x48];       /* 0x0E4 */
    f32 cull_dist;         /* 0x12C */
    u8 pad_130[0x17];      /* 0x130 */
    u8 active_mask;        /* 0x147 */
} MapZoneCActor;

typedef struct MapZoneCCtrl MapZoneCCtrl;

struct MapZoneCCtrl {
    MapZoneCActor *actor; /* 0x000 */
    u8 pad_04[0x09];      /* 0x004 */
    s8 active_flag;       /* 0x00D */
    s8 anim_mode;         /* 0x00E */
    s8 track_target;      /* 0x00F */
    s32 action_timer;     /* 0x010 */
    u8 pad_14[0x10];      /* 0x014 */
    s32 attack_cooldown;  /* 0x024 */
    s32 mode;             /* 0x028 */
    s32 mode_timer;       /* 0x02C */
    u8 pad_30[0x10];      /* 0x030 */
    f32 origin_x;         /* 0x040 */
    f32 origin_y;         /* 0x044 */
    f32 aim_pitch;        /* 0x048 */
    f32 move_speed;       /* 0x04C */
    u8 pad_50[0x0A];      /* 0x050 */
    u8 state_flags;       /* 0x05A */
    u8 pad_5B[0x09];      /* 0x05B */
    s16 health;           /* 0x064 */
    u8 pad_66[0x06];      /* 0x066 */
    s16 step_timer;       /* 0x06C */
    s16 step_state;       /* 0x06E */
    u8 pad_70[0x20];      /* 0x070 */
    f32 vel[4];           /* 0x090 */
    u8 pad_A0[0x1C];      /* 0x0A0 */
    void *prev_step_fn;   /* 0x0BC */
    void *on_cleanup;     /* 0x0C0 */
    void *on_hit_a;       /* 0x0C4 */
    void *on_hit_b;       /* 0x0C8 */
    u8 pad_CC[0x04];      /* 0x0CC */
    void *on_trigger_a;   /* 0x0D0 */
    void *on_trigger_b;   /* 0x0D4 */
    u8 pad_D8[0x08];      /* 0x0D8 */
    void *on_voice_free;  /* 0x0E0 */
    u8 pad_E4[0x04];      /* 0x0E4 */
    MapZoneCCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44];      /* 0x0EC */
    f32 *target_pos;      /* 0x130 */
};

s8 map_zone_c_get_parent_track_target(MapZoneCCtrl *ctrl);
s32 map_zone_c_is_parent_dead(MapZoneCCtrl *ctrl);
void map_zone_c_beam_init(MapZoneCCtrl *ctrl);
void map_zone_c_beam_attack(MapZoneCCtrl *ctrl, MapZoneCActor *actor);
void map_zone_c_guardian_wake(MapZoneCCtrl *ctrl, MapZoneCActor *actor);
void map_zone_c_guardian_idle(MapZoneCCtrl *ctrl);
void map_zone_c_guardian_attack_b(MapZoneCCtrl *ctrl, MapZoneCActor *actor);
void map_zone_c_guardian_update(MapZoneCCtrl *ctrl, MapZoneCActor *actor);
void map_zone_c_guardian_aim_head(MapZoneCActor *actor, f32 pitch_rad);
void map_zone_c_guardian_on_hit(MapZoneCCtrl *ctrl);

extern f32 map_zone_c_beam_voice_program;
extern sceVu0FMATRIX identity_matrix;
extern const MapZoneCVec4 map_zone_c_guardian_aim_offset_vec4;
extern f32 map_zone_c_guardian_aim_lock_ticks;
extern f32 map_zone_c_guardian_attack_timeout;
extern f32 map_zone_c_guardian_pitch_ease_rate;

#endif
