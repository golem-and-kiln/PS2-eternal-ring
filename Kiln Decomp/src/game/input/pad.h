/* Controller pad driver types, button masks, and state accessors (Pad_Init..Pad_GetMode). */
#ifndef ER_INPUT_PAD_H
#define ER_INPUT_PAD_H

#include "common.h"

#define PAD_FEATURE_MODE_SWITCH 0x01
#define PAD_FEATURE_ACTUATORS   0x02
#define PAD_FEATURE_PRESSURE    0x04

#define PAD_MODE_DIGITAL  0
#define PAD_MODE_ANALOG   1
#define PAD_MODE_PRESSURE 2
#define PAD_MODE_NONE     0xFF

#define PAD_SELECT     0x0001
#define PAD_L3         0x0002
#define PAD_R3         0x0004
#define PAD_START      0x0008
#define PAD_UP         0x0010
#define PAD_RIGHT      0x0020
#define PAD_DOWN       0x0040
#define PAD_LEFT       0x0080
#define PAD_L2         0x0100
#define PAD_R2         0x0200
#define PAD_L1         0x0400
#define PAD_R1         0x0800
#define PAD_TRIANGLE   0x1000
#define PAD_CIRCLE     0x2000
#define PAD_CROSS      0x4000
#define PAD_SQUARE     0x8000
#define PAD_DIRECTIONS (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)

typedef struct {
    u8 status;
    u8 type_and_length;
    u16 held;
    u8 right_stick_x;
    u8 right_stick_y;
    u8 left_stick_x;
    u8 left_stick_y;
    char pad08[0x18];
    u16 pressed;
    u16 repeated;
} PadReport;

typedef struct {
    u8 delay;
    u8 interval;
    u8 countdown;
    u8 fired;
} PadRepeatKey;

typedef struct {
    u8 dma_buffer[0x100];
    PadReport report;
    PadRepeatKey repeat_keys[16];
    u16 repeat_mask;
    char pad166[0x02];
    int state;
    int request_state;
    int actuator_count;
    u8 actuators[6];
    u8 phase;
    u8 next_phase;
    u8 pad_type;
    u8 features;
    u8 mode;
    u8 mode_request;
    u8 mode_lock;
    u8 actuators_aligned;
    char pad182[0x3E];
} PadSlot;

typedef struct {
    PadSlot slots[8];
    u8 open_slots[2];
} PadSystem;

int Pad_Init(int mode);
int Pad_OpenPort(int port, int slot);
void Pad_Update(void);
int Pad_GetState(int port, int slot);
int Pad_GetRequestState(int port, int slot);
PadReport *Pad_GetReport(int port, int slot);
int Pad_GetButtons(int port, int slot);
int Pad_GetPressed(int port, int slot);
int Pad_GetRepeated(int port, int slot);
void Pad_SetRepeat(int port, int slot, u16 buttons, u16 delay, u16 interval);
void Pad_ClearRepeat(int port, int slot, u16 buttons);
void Pad_SetActuators(int port, int slot, u8 *values);
void Pad_SetRumble(int port, int slot, int power);
void Pad_RequestDigital(int port, int slot, int lock);
int Pad_RequestAnalog(int port, int slot, int lock);
int Pad_RequestPressure(int port, int slot);
int Pad_GetMode(int port, int slot);

extern s32 pad_enabled;
extern s32 pad_buttons_pressed;
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;

#endif
