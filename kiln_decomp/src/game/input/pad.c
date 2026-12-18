/* DualShock/digital controller polling, setup state machine, auto-repeat, and actuator helpers. */
#include "input/pad.h"
#include <libpad.h>

#define PAD_STATE_DISCONNECTED 0
#define PAD_STATE_FINDCTP1     2
#define PAD_STATE_STABLE       6

#define PAD_REQSTATE_COMPLETE 0
#define PAD_REQSTATE_FAILED   1

#define PAD_TYPE_NEGCON          2
#define PAD_TYPE_KONAMI_GUN      3
#define PAD_TYPE_DIGITAL         4
#define PAD_TYPE_ANALOG_JOYSTICK 5
#define PAD_TYPE_NAMCO_GUN       6
#define PAD_TYPE_DUALSHOCK       7

#define PAD_PHASE_IDENTIFY             0x00
#define PAD_PHASE_QUERY_DIGITAL        0x28
#define PAD_PHASE_QUERY_DUALSHOCK      0x46
#define PAD_PHASE_SET_DIGITAL          0x64
#define PAD_PHASE_WAIT_SET_DIGITAL     0x65
#define PAD_PHASE_SET_ANALOG           0x6E
#define PAD_PHASE_WAIT_SET_ANALOG      0x6F
#define PAD_PHASE_ENTER_PRESSURE       0x78
#define PAD_PHASE_WAIT_ENTER_PRESSURE  0x79
#define PAD_PHASE_EXIT_PRESSURE        0x82
#define PAD_PHASE_WAIT_EXIT_PRESSURE   0x83
#define PAD_PHASE_ALIGN_ACTUATORS      0xC8
#define PAD_PHASE_WAIT_ALIGN_ACTUATORS 0xC9
#define PAD_PHASE_SETTLED_DIGITAL      0xFD
#define PAD_PHASE_SETTLED_ANALOG       0xFE
#define PAD_PHASE_SETTLED_PRESSURE     0xFF

static PadSystem pad_system __attribute__((aligned(64)));

static int Pad_Read(PadSlot *pad, int port, int slot) {
    PadReport report;
    int old_type;

    old_type = pad->pad_type;
    if (scePadRead(port, slot, &report) == 0) {
        return 0;
    }
    if (report.status == 0) {
        pad->pad_type = report.type_and_length >> 4;
        if (old_type != 0 && pad->pad_type != old_type) {
            return -1;
        }
        pad->report = report;
        pad->report.held = ~pad->report.held;
    }
    return 1;
}

static void Pad_StepRepeat(PadSlot *pad) {
    int i;
    u16 bit;
    PadRepeatKey *key;

    pad->report.repeated = 0;
    for (i = 0; i < 16; i++) {
        key = &pad->repeat_keys[i];
        bit = 1 << i;
        if (pad->repeat_mask & bit) {
            if (!(pad->report.held & bit)) {
                key->fired = 0;
            } else if (pad->report.pressed & bit) {
                pad->report.repeated |= bit;
                key->fired = 1;
                key->countdown = key->delay;
            } else if (--key->countdown == 0) {
                pad->report.repeated |= bit;
                key->fired = 2;
                key->countdown = key->interval;
            }
        }
    }
}

int Pad_Init(int mode) {
    PadSlot *pad;

    pad_system.open_slots[0] = 0;
    pad_system.open_slots[1] = 0;
    pad = pad_system.slots;
    do {
        pad->report.pressed = 0;
        pad->report.repeated = 0;
        pad->repeat_mask = 0;
        pad->phase = PAD_PHASE_IDENTIFY;
        pad->pad_type = 0;
        pad->mode = PAD_MODE_NONE;
        pad->mode_request = PAD_MODE_NONE;
        pad->mode_lock = 0;
        pad++;
    } while (pad < &pad_system.slots[8]);
    return scePadInit(mode);
}

int Pad_OpenPort(int port, int slot) {
    pad_system.open_slots[port] |= 1 << slot;
    return scePadPortOpen(port, slot, pad_system.slots[port * 4 + slot].dma_buffer);
}

void Pad_Update(void) {
    u8 align[6];
    int port;
    int slot;
    PadSlot *pad;
    int type;
    int extended_type;
    int i;
    int old_buttons;
    int read_result;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 4; slot++) {
            if (!((pad_system.open_slots[port] >> slot) & 1)) {
                continue;
            }
            pad = &pad_system.slots[port * 4 + slot];
            pad->state = scePadGetState(port, slot);
            if (pad->state == PAD_STATE_DISCONNECTED) {
                pad->phase = PAD_PHASE_IDENTIFY;
            }
            pad->request_state = scePadGetReqState(port, slot);
            switch (pad->phase) {
                case PAD_PHASE_IDENTIFY:
                    pad->mode = PAD_MODE_NONE;
                    if (pad->state == PAD_STATE_DISCONNECTED) {
                        continue;
                    }
                    type = scePadInfoMode(port, slot, 1, 0);
                    if (type == 0) {
                        continue;
                    }
                    extended_type = scePadInfoMode(port, slot, 2, 0);
                    pad->features = 0;
                    if (extended_type > 0) {
                        type = extended_type;
                    }
                    pad->actuators_aligned = 0;
                    switch (type) {
                        case PAD_TYPE_DIGITAL:
                            pad->phase = PAD_PHASE_QUERY_DIGITAL;
                            break;
                        case PAD_TYPE_DUALSHOCK:
                            pad->phase = PAD_PHASE_QUERY_DUALSHOCK;
                            break;
                        case PAD_TYPE_NEGCON:
                        case PAD_TYPE_KONAMI_GUN:
                        case PAD_TYPE_ANALOG_JOYSTICK:
                        case PAD_TYPE_NAMCO_GUN:
                        case 0x100:
                        case 0x300:
                            break;
                    }
                    continue;
                case PAD_PHASE_QUERY_DIGITAL:
                case PAD_PHASE_QUERY_DUALSHOCK:
                    if (pad->phase != PAD_PHASE_QUERY_DIGITAL || scePadInfoMode(port, slot, 4, -1) != 0) {
                        pad->features |= PAD_FEATURE_MODE_SWITCH;
                    }
                    pad->actuator_count = scePadInfoAct(port, slot, -1, 0);
                    if (pad->actuator_count != 0) {
                        pad->features |= PAD_FEATURE_ACTUATORS;
                    }
                    if (scePadInfoPressMode(port, slot) == 1) {
                        pad->features |= PAD_FEATURE_PRESSURE;
                    }
                    if ((pad->features & PAD_FEATURE_MODE_SWITCH) &&
                        (pad->mode_request == PAD_MODE_ANALOG || pad->mode_request == PAD_MODE_PRESSURE)) {
                        pad->phase = PAD_PHASE_SET_ANALOG;
                    } else if (pad->mode_request == PAD_MODE_DIGITAL) {
                        pad->phase = PAD_PHASE_SET_DIGITAL;
                    } else if (pad->phase == PAD_PHASE_QUERY_DIGITAL) {
                        pad->phase = PAD_PHASE_SETTLED_DIGITAL;
                    } else {
                        pad->phase = PAD_PHASE_SETTLED_ANALOG;
                    }
                    continue;
                case PAD_PHASE_SET_DIGITAL:
                    if (scePadSetMainMode(port, slot, 0, pad->mode_lock) == 1) {
                        pad->phase = PAD_PHASE_WAIT_SET_DIGITAL;
                    }
                    continue;
                case PAD_PHASE_WAIT_SET_DIGITAL:
                    if (pad->request_state == PAD_REQSTATE_FAILED) {
                        pad->phase = PAD_PHASE_SET_DIGITAL;
                    }
                    if (pad->request_state == PAD_REQSTATE_COMPLETE) {
                        if (pad->state == PAD_STATE_STABLE || pad->state == PAD_STATE_FINDCTP1) {
                            pad->actuators_aligned = 0;
                            pad->phase = PAD_PHASE_SETTLED_DIGITAL;
                        }
                    }
                    continue;
                case PAD_PHASE_SET_ANALOG:
                    if (scePadSetMainMode(port, slot, 1, pad->mode_lock) == 1) {
                        pad->phase = PAD_PHASE_WAIT_SET_ANALOG;
                    }
                    continue;
                case PAD_PHASE_WAIT_SET_ANALOG:
                    if (pad->request_state == PAD_REQSTATE_FAILED) {
                        pad->phase = PAD_PHASE_SET_ANALOG;
                    }
                    if (pad->request_state == PAD_REQSTATE_COMPLETE) {
                        if (pad->state == PAD_STATE_STABLE || pad->state == PAD_STATE_FINDCTP1) {
                            pad->actuators_aligned = 0;
                            if (scePadInfoPressMode(port, slot) == 1) {
                                pad->features |= PAD_FEATURE_PRESSURE;
                            }
                            pad->phase = PAD_PHASE_SETTLED_ANALOG;
                        }
                    }
                    continue;
                case PAD_PHASE_ENTER_PRESSURE:
                    if (scePadEnterPressMode(port, slot) == 1) {
                        pad->phase = PAD_PHASE_WAIT_ENTER_PRESSURE;
                    }
                    continue;
                case PAD_PHASE_WAIT_ENTER_PRESSURE:
                    if (pad->request_state == PAD_REQSTATE_FAILED) {
                        pad->phase = PAD_PHASE_ENTER_PRESSURE;
                    }
                    if (pad->request_state == PAD_REQSTATE_COMPLETE) {
                        if (pad->state == PAD_STATE_STABLE || pad->state == PAD_STATE_FINDCTP1) {
                            pad->phase = PAD_PHASE_SETTLED_PRESSURE;
                        }
                    }
                    continue;
                case PAD_PHASE_EXIT_PRESSURE:
                    if (scePadExitPressMode(port, slot) == 1) {
                        pad->phase = PAD_PHASE_WAIT_EXIT_PRESSURE;
                    }
                    continue;
                case PAD_PHASE_WAIT_EXIT_PRESSURE:
                    if (pad->request_state == PAD_REQSTATE_FAILED) {
                        pad->phase = PAD_PHASE_EXIT_PRESSURE;
                    }
                    if (pad->request_state == PAD_REQSTATE_COMPLETE) {
                        if (pad->state == PAD_STATE_STABLE || pad->state == PAD_STATE_FINDCTP1) {
                            pad->phase = PAD_PHASE_SETTLED_ANALOG;
                        }
                    }
                    continue;
                case PAD_PHASE_ALIGN_ACTUATORS:
                    for (i = 0; i < 6; i++) {
                        align[i] = 0xFF;
                        pad->actuators[i] = 0;
                    }
                    for (i = 0; i < pad->actuator_count; i++) {
                        align[i] = i;
                    }
                    if (scePadSetActAlign(port, slot, (char *)align) == 1) {
                        pad->phase++;
                    }
                    continue;
                case PAD_PHASE_WAIT_ALIGN_ACTUATORS:
                    if (pad->request_state == PAD_REQSTATE_FAILED) {
                        pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                    }
                    if (pad->request_state == PAD_REQSTATE_COMPLETE) {
                        pad->actuators_aligned = 1;
                        pad->phase = pad->next_phase;
                    }
                    continue;
                case PAD_PHASE_SETTLED_PRESSURE:
                    if (pad->mode_request == PAD_MODE_PRESSURE) {
                        pad->mode_request = PAD_MODE_NONE;
                    }
                    if (pad->mode_request < PAD_MODE_PRESSURE) {
                        pad->mode = PAD_MODE_NONE;
                        pad->phase = PAD_PHASE_EXIT_PRESSURE;
                        continue;
                    }
                    pad->mode = PAD_MODE_PRESSURE;
                    if (!pad->actuators_aligned && (pad->features & PAD_FEATURE_ACTUATORS)) {
                        pad->next_phase = pad->phase;
                        pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                        continue;
                    }
                    break;
                case PAD_PHASE_SETTLED_ANALOG:
                    if (pad->mode_request == PAD_MODE_ANALOG) {
                        pad->mode_request = PAD_MODE_NONE;
                    }
                    if (pad->mode_request == PAD_MODE_DIGITAL) {
                        pad->mode = PAD_MODE_NONE;
                        pad->phase = PAD_PHASE_IDENTIFY;
                        continue;
                    }
                    if (pad->mode_request == PAD_MODE_PRESSURE) {
                        pad->mode = PAD_MODE_NONE;
                        pad->phase = PAD_PHASE_ENTER_PRESSURE;
                        continue;
                    }
                    pad->mode = PAD_MODE_ANALOG;
                    if (!pad->actuators_aligned && (pad->features & PAD_FEATURE_ACTUATORS)) {
                        pad->next_phase = pad->phase;
                        pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                        continue;
                    }
                    break;
                case PAD_PHASE_SETTLED_DIGITAL:
                    if (pad->mode_request == PAD_MODE_DIGITAL) {
                        pad->mode_request = PAD_MODE_NONE;
                    }
                    if (pad->mode_request == PAD_MODE_ANALOG || pad->mode_request == PAD_MODE_PRESSURE) {
                        pad->mode = PAD_MODE_NONE;
                        pad->phase = PAD_PHASE_IDENTIFY;
                        continue;
                    }
                    pad->mode = PAD_MODE_DIGITAL;
                    if (!pad->actuators_aligned && (pad->features & PAD_FEATURE_ACTUATORS)) {
                        pad->next_phase = pad->phase;
                        pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                        continue;
                    }
                    break;
                default:
                    continue;
            }
            old_buttons = pad->report.held;
            read_result = Pad_Read(pad, port, slot);
            if (read_result == 0) {
                continue;
            }
            if (read_result == -1) {
                pad->phase = PAD_PHASE_IDENTIFY;
            }
            pad->report.pressed = pad->report.held & ~old_buttons;
            Pad_StepRepeat(pad);
            if ((pad->features & PAD_FEATURE_ACTUATORS) && pad->state == PAD_STATE_STABLE) {
                scePadSetActDirect(port, slot, pad->actuators);
            }
        }
    }
}

int Pad_GetState(int port, int slot) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];

    return pad->state;
}

int Pad_GetRequestState(int port, int slot) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];

    return pad->request_state;
}

PadReport *Pad_GetReport(int port, int slot) {
    return &pad_system.slots[port * 4 + slot].report;
}

int Pad_GetButtons(int port, int slot) {
    return pad_system.slots[port * 4 + slot].report.held;
}

int Pad_GetPressed(int port, int slot) {
    return pad_system.slots[port * 4 + slot].report.pressed;
}

int Pad_GetRepeated(int port, int slot) {
    return pad_system.slots[port * 4 + slot].report.repeated;
}

void Pad_SetRepeat(int port, int slot, u16 buttons, u16 delay, u16 interval) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];
    int i;

    pad->repeat_mask |= buttons;
    for (i = 0; i < 16; i++) {
        if ((buttons >> i) & 1) {
            pad->repeat_keys[i].delay = delay;
            pad->repeat_keys[i].interval = interval;
            pad->repeat_keys[i].countdown = 0;
            pad->repeat_keys[i].fired = 0;
        }
    }
}

void Pad_ClearRepeat(int port, int slot, u16 buttons) {
    pad_system.slots[port * 4 + slot].repeat_mask &= ~buttons;
}

void Pad_SetActuators(int port, int slot, u8 *values) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];
    int i;

    for (i = 0; i < 6; i++) {
        pad->actuators[i] = values[i];
    }
}

void Pad_SetRumble(int port, int slot, int power) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];
    u8 big_motor = power;

    if (big_motor != 0) {
        pad->actuators[0] = 1;
    } else {
        pad->actuators[0] = 0;
    }
    pad->actuators[1] = big_motor;
}

void Pad_RequestDigital(int port, int slot, int lock) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];

    pad->mode_lock = lock;
    pad->mode_request = PAD_MODE_DIGITAL;
}

int Pad_RequestAnalog(int port, int slot, int lock) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];

    if (!(pad->features & PAD_FEATURE_MODE_SWITCH)) {
        return FALSE;
    }
    pad->mode_lock = lock;
    pad->mode_request = PAD_MODE_ANALOG;
    return TRUE;
}

int Pad_RequestPressure(int port, int slot) {
    PadSlot *pad = &pad_system.slots[port * 4 + slot];

    if (!(pad->features & PAD_FEATURE_PRESSURE)) {
        return FALSE;
    }
    pad->mode_request = PAD_MODE_PRESSURE;
    return TRUE;
}

int Pad_GetMode(int port, int slot) {
    return pad_system.slots[port * 4 + slot].mode;
}
