/* Stage actor stub helpers, particle pool clearing, and light color setup. */
#ifndef ER_ENTITY_ENTITY_ACT_B_H
#define ER_ENTITY_ENTITY_ACT_B_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u16 active_id;       /* 0x00 */
    u16 owner_id;        /* 0x02 */
    s32 timer;           /* 0x04 */
    u8 pad_08[0x98];     /* 0x08 */
} EntityActBParticle;    /* 0xA0 */

typedef struct {
    u32 words[0x24];     /* 0x00 */
} EntityActBEffectSlot;  /* 0x90 */

extern sceVu0FMATRIX entity_color_matrix;
extern EntityActBEffectSlot memory_work_buf_primary[];
extern EntityActBParticle menu_spell_slots[];
extern s32 entity_particle_pool_b_flag;

extern void Memory_ZeroWords(void *dst, s32 word_count);

void entity_act_b_nop_a(void);
void entity_act_b_nop_b(void);
void entity_act_b_clear_owner_particles(s32 owner_id);
void entity_act_b_clear_particle_pool_b(void);
void entity_act_b_set_light_colors(f32 *color0, f32 *color1, f32 *color2);

#endif
