/* Player spell projectile tracking update and camera-relative rotation. */
#include "common.h"
#include "player/player_act.h"

extern void player_w48_g_reflect_target_spell(SpellProjectile *spell);
extern SpellProjectile *player_spell_find_nearest_homing_target(SpellProjectile *self, s32 team);
extern void ring_cast_e_orbit_follow_a(SpellProjectile *spell, s32 param);
extern void ring_bind_emit_orb_quartet(SpellProjectile *spell);
extern s32 ring_seal_check_target_hit(void *spell);

void player_spell_track_update(SpellProjectile *spell) {
    u32 team;
    s32 step_result;
    s32 next_team;
    SpellOwnerCtrl *owner;

    team = (spell->flags & 0x300) >> 8;
    step_result = ring_seal_check_target_hit(spell);
    ring_cast_e_orbit_follow_a(spell, step_result);
    if (step_result == 2) {
        player_w48_g_reflect_target_spell(spell);
    }
    ring_bind_emit_orb_quartet(spell);
    switch (team) {
        case 1:
            next_team = 2;
            spell->target.proj = player_spell_find_nearest_homing_target(spell, next_team);
            break;
        case 2:
            owner = spell->owner;
            if (owner == NULL) {
                spell->active = 0;
            } else if ((owner->flags & 0x80) != 0) {
                spell->active = 0;
            } else {
                next_team = 1;
                spell->target.proj = player_spell_find_nearest_homing_target(spell, next_team);
            }
            break;
    }
}

void player_spell_rotate_dir_a(f32 *vec, f32 angle) {
    sceVu0FMATRIX inv_mat;
    s32 table_idx;

    table_idx = (s32)((angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    vec[0] = sin_cos_table[table_idx + 0x400];
    vec[1] = sin_cos_table[table_idx];
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    sceVu0InversMatrix(inv_mat, view_proj_matrix_a);
    Vector_ApplyMatrix(vec, inv_mat, vec);
}
