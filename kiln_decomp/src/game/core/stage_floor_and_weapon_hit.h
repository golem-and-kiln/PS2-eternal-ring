/* Player weapon sweep hit detection and stage floor height collision helpers. */
#ifndef ER_CORE_STAGE_FLOOR_AND_WEAPON_HIT_H
#define ER_CORE_STAGE_FLOOR_AND_WEAPON_HIT_H

#include "common.h"
#include <libvu0.h>

#define CORE_STAGE_HIT_SPR_RESULT_BASE 0x70000000
#define CORE_STAGE_HIT_SPR_VERTS_BASE  0x70000100
#define CORE_STAGE_HIT_SPR_RESULT      ((CoreStageHitSprResult *)CORE_STAGE_HIT_SPR_RESULT_BASE)
#define CORE_STAGE_HIT_SPR_VERTS       ((sceVu0FVECTOR *)CORE_STAGE_HIT_SPR_VERTS_BASE)

#define CORE_STAGE_HIT_FALL_FLOOR_Y         65536.0f
#define CORE_STAGE_HIT_DROP_OFFSET_Y        80.0f
#define CORE_STAGE_HIT_HAZARD_DROP_LIMIT    -50.0f
#define CORE_STAGE_HIT_SWEEP_REACH_SCALE    1.4f
#define CORE_STAGE_HIT_ACTOR_POOL_CAP       0x100

typedef struct {
    sceVu0FVECTOR point;        /* 0x00 */
    union {
        struct {
            s32 hit;            /* 0x10 */
            f32 distance;       /* 0x14 */
        } ray;
        sceVu0FVECTOR prev_pos; /* 0x10 */
    } extra;
    s16 attack_id;              /* 0x20 */
    u8 pad_22[0x0E];            /* 0x22 */
} CoreStageHitSprResult;

typedef struct {
    s16 chance;   /* 0x00 */
    u16 duration; /* 0x02 */
} CoreStageHitStatusSpec;

typedef struct {
    s16 elem_power[8];                        /* 0x00 */
    CoreStageHitStatusSpec status_effects[8]; /* 0x10 */
} CoreStageHitSpellPower;                     /* 0x30 */

typedef struct {
    u8 attack_id;                      /* 0x00 */
    u8 pad_01;                         /* 0x01 */
    u8 flip_flag;                      /* 0x02 */
    u8 pad_03[0x09];                   /* 0x03 */
    CoreStageHitSpellPower power_data; /* 0x0C */
} CoreWeaponAttackSpec;

typedef struct {
    u8 pad_00[0x102]; /* 0x000 */
    u16 frame_idx;    /* 0x102 */
} CoreWeaponAnimState;

typedef struct {
    u8 pad_00[0xE4];                 /* 0x000 */
    CoreWeaponAnimState *anim_state; /* 0x0E4 */
} CoreWeaponModelSlot;

typedef struct {
    f32 *vertex_ptr; /* 0x00 */
    s32 wall_flag;   /* 0x04 */
    s32 floor_flag;  /* 0x08 */
    s32 surface_type; /* 0x0C */
} CoreStageHitMeshEntry;

typedef struct {
    u16 strip_vertex_count; /* 0x00 */
    u8 pad_02[0x1E];        /* 0x02 */
} CoreStageHitMeshGroup;

typedef struct {
    s32 group_count;               /* 0x00 */
    CoreStageHitMeshGroup *groups; /* 0x04 */
    sceVu0FVECTOR *vertices;       /* 0x08 */
    u32 vertex_count;              /* 0x0C */
    f32 bounding_radius;           /* 0x10 */
} CoreStageHitCollisionMesh;

typedef struct {
    u8 pad_00[0x34]; /* 0x00 */
    u16 zone_flags;  /* 0x34 */
    u8 pad_36[0x06]; /* 0x36 */
    u8 room_id;      /* 0x3C */
} CoreStageHitModelInfo;

typedef struct {
    u8 pad_00[0x08];                  /* 0x000 */
    u8 flags;                         /* 0x008 */
    u8 pad_09[0x07];                  /* 0x009 */
    CoreStageHitSpellPower attacks[8]; /* 0x010 */
    s16 resist_table[8];              /* 0x190 */
    u8 pad_1a0[0x44];                 /* 0x1A0 */
    u16 status_immunity_mask;         /* 0x1E4 */
} CoreStageHitActorBehavior;

typedef struct {
    u16 pad_00;                                /* 0x000 */
    u16 flags;                                 /* 0x002 */
    u8 pad_04[0x8C];                           /* 0x004 */
    sceVu0FVECTOR pos;                         /* 0x090 */
    u8 pad_a0[0x5C];                           /* 0x0A0 */
    CoreStageHitModelInfo *model_info;         /* 0x0FC */
    u8 pad_100[0x14];                          /* 0x100 */
    f32 radius;                                /* 0x114 */
    f32 height;                                /* 0x118 */
    CoreStageHitActorBehavior *actor_behavior; /* 0x11C */
    u8 pad_120[0x38];                          /* 0x120 */
    u16 ground_slot_index;                     /* 0x158 */
    u8 pad_15a[0x26];                          /* 0x15A */
} CoreStageHitActorObj;

typedef struct CoreStageHitActorSlot {
    CoreStageHitActorObj *actor;                                                      /* 0x000 */
    u16 slot_id;                                                                      /* 0x004 */
    u8 pad_06[0x0A];                                                                  /* 0x006 */
    s32 hit_counter;                                                                  /* 0x010 */
    u8 pad_14[0x40];                                                                  /* 0x014 */
    f32 target_floor_y;                                                               /* 0x054 */
    u8 pad_58[0x08];                                                                  /* 0x058 */
    u8 hit_flags_60;                                                                  /* 0x060 */
    u8 pad_61;                                                                        /* 0x061 */
    u8 hit_flags_62;                                                                  /* 0x062 */
    u8 pad_63;                                                                        /* 0x063 */
    s16 health;                                                                       /* 0x064 */
    u16 damage_accum;                                                                 /* 0x066 */
    u16 pending_damage;                                                               /* 0x068 */
    u8 pad_6a[0x0E];                                                                  /* 0x06A */
    u8 collision_flags;                                                               /* 0x078 */
    u8 pad_79[0x57];                                                                  /* 0x079 */
    s32 (*on_hit_callback)(struct CoreStageHitActorSlot *slot, f32 *hit_pos, void *attack_data); /* 0x0D0 */
    u8 pad_d4[0x2C];                                                                  /* 0x0D4 */
    s16 status_timers[7];                                                             /* 0x100 */
    s16 damage_clear_timer;                                                           /* 0x10E */
    u8 pad_110[0x70];                                                                 /* 0x110 */
} CoreStageHitActorSlot;                                                              /* 0x180 */

typedef struct {
    u16 model_id;                              /* 0x000 */
    u16 flags;                                 /* 0x002 */
    u8 pad_04[0x4C];                           /* 0x004 */
    sceVu0FMATRIX matrix;                      /* 0x050 */
    sceVu0FVECTOR pos;                         /* 0x090 */
    u8 pad_a0[0x58];                           /* 0x0A0 */
    CoreStageHitCollisionMesh *collision_mesh; /* 0x0F8 */
    CoreStageHitModelInfo *model_info;         /* 0x0FC */
    u8 pad_100[0x14];                          /* 0x100 */
    f32 radius;                                /* 0x114 */
    f32 height;                                /* 0x118 */
    CoreStageHitActorBehavior *actor_behavior; /* 0x11C */
    u8 pad_120[0x60];                          /* 0x120 */
} CoreStageHitModelSlot;                       /* 0x180 */

typedef struct {
    u16 slot_count;   /* 0x00 */
    u16 prop_count;   /* 0x02 */
    u16 active_slots; /* 0x04 */
} CoreStageHitStageControl;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreStageHitCamera;

typedef struct {
    u8 pad_00[0xC5];                                /* 0x000 */
    u8 step_up_active;                              /* 0x0C5 */
    u8 step_down_active;                            /* 0x0C6 */
    u8 pad_c7[0x05];                                /* 0x0C7 */
    s16 step_up_timer;                              /* 0x0CC */
    s16 step_down_timer;                            /* 0x0CE */
    u8 pad_d0[0x0C];                                /* 0x0D0 */
    f32 radius;                                     /* 0x0DC */
    f32 height;                                     /* 0x0E0 */
    f32 eye_height_offset;                          /* 0x0E4 */
    u8 pad_e8[0x04];                                /* 0x0E8 */
    f32 target_floor_y;                             /* 0x0EC */
    u8 pad_f0[0x0C];                                /* 0x0F0 */
    CoreWeaponAttackSpec *attack_data;              /* 0x0FC */
    u8 pad_100[0x40];                               /* 0x100 */
    u8 hit_actor_mask[0x20];                        /* 0x140 */
    u8 pad_160[0x03];                               /* 0x160 */
    s8 surface_type;                                /* 0x163 */
    s16 surface_hazard_timer;                       /* 0x164 */
    s16 ground_slot_index;                          /* 0x166 */
} CoreStageHitRenderWork;

typedef struct {
    u8 pad_00[0x06];     /* 0x000 */
    u16 player_hp;       /* 0x006 */
    u8 pad_08[0x208];    /* 0x008 */
    u16 room_id;         /* 0x210 */
    u8 pad_212[0x07];    /* 0x212 */
    s8 active_zone;      /* 0x219 */
    u8 pad_21a[0x56];    /* 0x21A */
    u16 prev_room_id;    /* 0x270 */
    u8 pad_272[0x10];    /* 0x272 */
    u16 hazard_saved_hp; /* 0x282 */
    u8 pad_284[0x04];    /* 0x284 */
    u32 mode_flags;      /* 0x288 */
} CoreStageHitGameWork;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    s16 status_timers[0x10]; /* 0x252 */
} CoreStageHitPlayerStats;

typedef struct {
    CoreStageHitSpellPower *power_data; /* 0x00 */
    s16 *resist_table;                  /* 0x04 */
    u16 status_immunity_mask;           /* 0x08 */
    u8 pad_0a[0x02];                    /* 0x0A */
    s16 *status_timers;                 /* 0x0C */
} CoreStageHitDamageTarget;

typedef struct {
    s16 damage;      /* 0x00 */
    u16 event_flags; /* 0x02 */
    u8 pad_04[0x2C]; /* 0x04 */
} CoreStageHitDamageResult;

typedef struct {
    f32 best_floor_y;
    s32 hit_floor;
    s32 best_surface_type;
    f32 probe_y_base;
    f32 player_radius;
    f32 player_height;
} CoreStageGroundSyncAccum;

extern CoreStageHitRenderWork player_render_work;
extern CoreStageHitCamera game_camera;
extern CoreStageHitGameWork game_work_state;
extern CoreStageHitStageControl *stage_control;
extern CoreStageHitActorSlot active_actor_slots[0x40];
extern CoreStageHitActorSlot *collidable_actor_slot_ptrs[CORE_STAGE_HIT_ACTOR_POOL_CAP];
extern s32 stage_model_slots;
extern s32 stage_actor_model_slots;
extern s32 stage_prop_model_slots;
extern s32 current_stage_id;
extern s8 stage_tex_alt_bank_active;
extern sceVu0FVECTOR *player_weapon_hit_verts;
extern CoreStageHitPlayerStats sound_player_base_stats;
extern CoreStageHitSpellPower player_spell_power_buf;
extern CoreStageHitDamageTarget spell_damage_attacker_buf;
extern CoreStageHitDamageTarget spell_damage_defender_buf;
extern CoreStageHitDamageResult craft_preview_result;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void Vu0_LoadMatrix(void *matrix);
extern void core_step_player_down(void);
extern void core_step_player_up(void);
extern s32 core_test_slot_xz_bounds(void *slot, f32 *point, f32 radius);
extern void core_test_swept_cylinder_hit(f32 *cylinder_pos, f32 *ray_origin, f32 *ray_dir, f32 radius, f32 height, f32 ray_len);
extern void core_test_wall_triangle_collision(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 radius, f32 height);
extern void core_update_room_visibility(s32 stage_id);
extern void core_w45_d_cylinder_cylinder(f32 *base, f32 *other_base, f32 radius, f32 height, f32 other_radius, f32 other_height);
extern void core_w45_d_drop_onto_triangle(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void libdev_calc_actor_spell_damage(void);

void core_check_player_sword_hits(CoreWeaponModelSlot *weapon_model);
s32 core_find_stage_floor_y(f32 *pos, f32 *out_y);
void core_sync_player_stage_ground(void);
void core_snap_actors_to_stage_floor(void);

#endif
