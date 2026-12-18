#ifndef ER_MENU_MOUSE_H
#define ER_MENU_MOUSE_H

#include <cstdint>
#include "ps2_runtime.h"

namespace er_menu_mouse
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn));
    void applyPadHooks(uint8_t *rdram, uint8_t *padBuf) noexcept;
    void onFrameEnd(uint8_t *rdram) noexcept;
} // namespace er_menu_mouse

#endif /* ER_MENU_MOUSE_H */
