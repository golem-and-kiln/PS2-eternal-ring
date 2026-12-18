/* Stage 1 ambient model primitive setup and octagonal particle emitter initialization. */
#include "common.h"
#include "core/stage_ambient_emitters.h"

void core_stage_ambient_emitters_init(void) {
    static const f32 emitter_xz[8][2] = {
        { 911.0f, 2200.0f },
        { -911.0f, 2200.0f },
        { 911.0f, -2200.0f },
        { -911.0f, -2200.0f },
        { 2200.0f, 911.0f },
        { -2200.0f, 911.0f },
        { 2200.0f, -911.0f },
        { -2200.0f, -911.0f },
    };
    f32 pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    StageAmbientVec4 scale;
    StageAmbientVec4 color;
    StageAmbientModelSlot *slot;
    s32 i;

    scale = stage_particle_unit_scale_vec;
    color = stage_particle_neutral_color_vec;

    slot = &((StageAmbientModelSlot *)(s64)stage_model_slots)[0x16];
    for (i = 0; i < 4; i++) {
        slot->flags |= STAGE_AMBIENT_MODEL_FLAG_ACTIVE;
        slot->flags2 |= STAGE_AMBIENT_MODEL_FLAG2_LIT;
        core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, STAGE_AMBIENT_PACKET_PRIM_BITS);
        slot++;
    }

    effect_particle_params.life = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = STAGE_AMBIENT_PARTICLE_CTRL;

    for (i = 0; i < 8; i++) {
        pos[0] = emitter_xz[i][0];
        pos[1] = -420.0f;
        pos[2] = emitter_xz[i][1];
        effect_spawn_particle(0x1B, 0xE, pos, vel, &scale, &color);
    }
}
