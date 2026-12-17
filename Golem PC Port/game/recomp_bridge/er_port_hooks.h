#ifndef ER_PORT_HOOKS_H
#define ER_PORT_HOOKS_H

#include <cstdint>
#include "ps2_runtime.h"

namespace er_port_hooks
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn));
    bool isInGameplay(const uint8_t *rdram) noexcept;
    bool isInCutscene(const uint8_t *rdram) noexcept;
    bool isIntroOrCreditsSkipAllowed() noexcept;
    bool isOnTitleScreen() noexcept;
    void applyModernPadHooks(uint8_t *rdram, uint8_t *padBuf) noexcept;
} // namespace er_port_hooks

extern "C" {
void Widescreen_Mark(int what);
uint32_t er_game_frame_counter(void);
int er_is_in_gameplay_c(void);
}

#endif /* ER_PORT_HOOKS_H */
