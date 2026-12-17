/* Map creature yaw-alignment, flyer setup/FX, guardian strafe/aim, and wing SFX helpers. */
#ifndef ER_MAP_MAP_CREATURE_MOTION_AI_H
#define ER_MAP_MAP_CREATURE_MOTION_AI_H

#include "common.h"
#include "map/map_behav.h"
#include "map_object/mapobj_ops.h"

typedef struct {
    u8 pad_00[0x88]; /* 0x00 */
    u8 visible;      /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} MapFlyerSetupBone; /* 0xA0 */

typedef struct {
    MapFlyerSetupBone bones[6]; /* 0x000 */
} MapFlyerSetupModel;

typedef struct {
    u8 pad_00[0xE0];           /* 0x000 */
    MapFlyerSetupModel *model; /* 0x0E0 */
    u8 pad_E4[0x40];           /* 0x0E4 */
    f32 height_limit;          /* 0x124 */
    f32 pad_128;               /* 0x128 */
    f32 cull_dist;             /* 0x12C */
} MapFlyerSetupActor;

typedef struct {
    MapFlyerSetupActor *actor; /* 0x000 */
    u8 pad_04[0x10];           /* 0x004 */
    void *effect;              /* 0x014 */
    u8 pad_18[0x2C];           /* 0x018 */
    f32 pitch_speed;           /* 0x044 */
    f32 yaw_speed;             /* 0x048 */
    f32 move_speed;            /* 0x04C */
    u8 pad_50[0x0A];           /* 0x050 */
    u8 state_flags;            /* 0x05A */
    u8 pad_5B[0x65];           /* 0x05B */
    void *on_update;           /* 0x0C0 */
    void *on_hit_a;            /* 0x0C4 */
    void *on_hit_b;            /* 0x0C8 */
    void *on_die;              /* 0x0CC */
    u8 pad_D0[0x08];           /* 0x0D0 */
    void *on_extra;            /* 0x0D8 */
    u8 pad_DC[0x04];           /* 0x0DC */
    void *on_voice_free;       /* 0x0E0 */
    f32 wake_range_sq;         /* 0x0E4 */
} MapFlyerSetupCtrl;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
} MapFlyerFxTarget;

typedef struct {
    u8 pad_00[0x18];           /* 0x00 */
    MapFlyerFxTarget *pos_ref; /* 0x18 */
} MapFlyerFxHandle;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} MapFlyerAuraActor;

typedef struct {
    MapFlyerAuraActor *actor; /* 0x00 */
    u8 pad_04[0x10];          /* 0x04 */
    MapFlyerFxHandle *effect; /* 0x14 */
} MapFlyerAuraCtrl;

typedef struct {
    void *actor;        /* 0x000 */
    u16 entity_id;      /* 0x004 */
    u8 pad_06[0x06];    /* 0x006 */
    s8 descend_flag;    /* 0x00C */
    s8 move_active;     /* 0x00D */
    s8 aim_active;      /* 0x00E */
    s8 track_active;    /* 0x00F */
    u8 pad_10[0x14];    /* 0x010 */
    s32 action_timer;   /* 0x024 */
    s32 motion_timer_a; /* 0x028 */
    s32 motion_timer_b; /* 0x02C */
    u8 pad_30[0x0C];    /* 0x030 */
    f32 roll_angle;     /* 0x03C */
    u8 pad_40[0x1A];    /* 0x040 */
    u8 state_flags;     /* 0x05A */
    u8 pad_5B[0x25];    /* 0x05B */
    f32 spawn_pos[4];   /* 0x080 */
    u8 pad_90[0x30];    /* 0x090 */
    void *on_update;    /* 0x0C0 */
    void *on_hit_a;     /* 0x0C4 */
    void *on_hit_b;     /* 0x0C8 */
    void *on_die;       /* 0x0CC */
    void *on_aggro_a;   /* 0x0D0 */
    void *on_aggro_b;   /* 0x0D4 */
    void *on_evade;     /* 0x0D8 */
    u8 pad_DC[0x08];    /* 0x0DC */
    f32 wake_range_sq;  /* 0x0E4 */
} MapDrakeInitCtrl;

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x60]; /* 0x40 */
} MapZoneGuardianBone; /* 0xA0 */

typedef struct {
    MapZoneGuardianBone bones[4]; /* 0x000 */
} MapZoneGuardianModel;

typedef struct {
    u8 pad_00[0x90];             /* 0x000 */
    f32 pos[4];                  /* 0x090 */
    u8 pad_A0[0x40];             /* 0x0A0 */
    MapZoneGuardianModel *model; /* 0x0E0 */
    u8 pad_E4[0x40];             /* 0x0E4 */
    f32 height_limit;            /* 0x124 */
} MapZoneGuardianActor;

typedef struct {
    MapZoneGuardianActor *actor; /* 0x000 */
    u8 pad_04[0x3C];             /* 0x004 */
    f32 strafe_vel;              /* 0x040 */
    f32 forward_vel;             /* 0x044 */
    f32 aim_pitch;               /* 0x048 */
    f32 head_pitch;              /* 0x04C */
    u8 pad_50[0x30];             /* 0x050 */
    f32 spawn_pos[4];            /* 0x080 */
    u8 pad_90[0xA0];             /* 0x090 */
    f32 *target_pos;             /* 0x130 */
} MapZoneGuardianCtrl;

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x49]; /* 0x40 */
    u8 anim_phase;   /* 0x89 */
    u8 pad_8A[0x02]; /* 0x8A */
    u16 frame_timer; /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapWingedSfxBone;  /* 0xA0 */

typedef struct {
    MapWingedSfxBone bones[41]; /* 0x0000 */
} MapWingedSfxModel;

typedef struct {
    u8 pad_00[0x1A4]; /* 0x000 */
    s16 sfx_ids[32];  /* 0x1A4 */
} MapWingedSfxActorCfg;

typedef struct {
    u8 pad_00[0xE0];           /* 0x000 */
    MapWingedSfxModel *model;  /* 0x0E0 */
    u8 pad_E4[0x38];           /* 0x0E4 */
    MapWingedSfxActorCfg *cfg; /* 0x11C */
    u8 pad_120[0x27];          /* 0x120 */
    u8 anim_flags;             /* 0x147 */
} MapWingedSfxActor;

typedef struct {
    MapWingedSfxActor *actor; /* 0x000 */
} MapWingedSfxCtrl;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} MapGuardianFaceActor;

typedef struct {
    MapGuardianFaceActor *actor; /* 0x000 */
    u8 pad_04[0x2C];             /* 0x004 */
    f32 target_yaw;              /* 0x030 */
    s32 turn_flag;               /* 0x034 */
    u8 pad_38[0x34];             /* 0x038 */
    s16 step_timer;              /* 0x06C */
    s16 step_state;              /* 0x06E */
    u8 pad_70[0xC0];             /* 0x070 */
    f32 *target_pos;             /* 0x130 */
} MapGuardianFaceCtrl;

void map_lurker_action_ready_spit(MapBehavCtrl *ctrl, MapBehavActor *actor);
void map_guardian_action_face_target(MapGuardianFaceCtrl *ctrl, MapGuardianFaceActor *actor);
void mapobj_ranged_attack_action(MapObjCtrl *ctrl, MapObjActor *actor);
void map_flyer_init(MapFlyerSetupCtrl *ctrl);
void map_flyer_update_aura_fx(MapFlyerAuraCtrl *ctrl, MapFlyerAuraActor *actor);
void mapobj_flyer_init(MapDrakeInitCtrl *ctrl);
s32 map_zone_c_guardian_strafe_and_aim(MapZoneGuardianCtrl *ctrl, s32 aim_flag);
void map_winged_play_flap_sfx(MapWingedSfxCtrl *ctrl, MapWingedSfxActor *actor);

extern f32 map_winged_flap_sfx_frames[];
extern f32 map_zone_c_guardian_strafe_accel;
extern f32 map_zone_c_guardian_forward_accel;
extern f32 map_zone_c_guardian_strafe_limit;
extern f32 map_zone_c_guardian_forward_limit;
extern f32 map_zone_c_guardian_forward_decay;
extern f32 map_zone_c_guardian_aim_max_deg;
extern f32 map_zone_c_guardian_aim_min_deg;
extern f32 map_zone_c_guardian_pitch_close_deg;
extern f32 map_zone_c_guardian_pitch_mid_deg;
extern f32 map_zone_c_guardian_pitch_far_deg;
extern f32 map_winged_flap_sfx_range;
extern f32 map_winged_flap_sfx_frame_a;
extern f32 map_winged_flap_sfx_frame_b;

#endif
