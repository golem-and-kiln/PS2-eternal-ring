/* Ring cast K bolt, target-snare, and wave effect state handlers. */
#ifndef ER_RING_RING_CAST_K_H
#define ER_RING_RING_CAST_K_H

#include "common.h"
#include "core/game.h"

typedef struct {
    u8 pad_00[0xE8]; /* 0x00 */
    u16 flags;       /* 0xE8 */
} RingCastKActor;

typedef struct {
    u8 pad_00[0x04];       /* 0x00 */
    RingCastKActor *actor; /* 0x04 */
} RingCastKTargetSlot;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 pad_02;                       /* 0x02 */
    u32 timer;                        /* 0x04 */
    void *owner;                      /* 0x08 */
    u32 flags;                        /* 0x0C */
    s32 max_timer;                    /* 0x10 */
    s32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    s32 phase_timer;                  /* 0x1C */
    ActiveActorSlot *target_actor;    /* 0x20 */
    RingCastKTargetSlot *active_slot; /* 0x24 */
    u8 pad_28[0x28];                  /* 0x28 */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
} __attribute__((aligned(8))) RingCastKSpell;

typedef void (*RingCastKStateFunc)(RingCastKSpell *spell);

extern RingCastKStateFunc ring_cast_bolt_state_funcs[];
extern RingCastKStateFunc ring_snare_helix_spell_funcs[];
extern RingCastKStateFunc ring_cast_k_wave_state_funcs[];

extern void tex_ops_a_select_anim_slot(s32 entity, s32 slot);
extern void gfx_update_model_anim(s32 entity);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void effect_w33_c_find_spell_target(void);

void ring_cast_k_update_bolt(RingCastKSpell *spell);
void ring_cast_k_update_snare(RingCastKSpell *spell);
void ring_cast_k_snare_flash(RingCastKSpell *spell);
void ring_cast_k_snare_fade(RingCastKSpell *spell);
void ring_cast_k_hide_target(RingCastKSpell *spell);
void ring_cast_k_release_target(RingCastKSpell *spell);
void ring_cast_k_update_wave(RingCastKSpell *spell);
void ring_cast_k_wave_start(RingCastKSpell *spell);

#endif
