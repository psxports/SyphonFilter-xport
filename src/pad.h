#ifndef PAD_H
#define PAD_H

#include "xport.h"

extern uint32 controller_bindings[9];
extern const char *const controller_button_labels[9];

#include "psx.h"

typedef struct
{
    uint8 status;
    uint8 kind;
    uint8 analog;
    uint16 buttons;
    uint8 right_x, right_y, left_x, left_y;
    VECTOR digital;
    VECTOR left_stick;
    VECTOR right_stick;
} CONTROLLER_RECORD;

typedef struct
{
    CONTROLLER_RECORD pads[8];
    uint8 wire[2][34];
} CONTROLLER_INPUT;

extern CONTROLLER_INPUT controller_input;

uint32 EGSDeviceControllerInit(void);
uint32 EGSDeviceControllerPoll(void);
uint32 EGSDeviceControllerRead(CONTROLLER_RECORD **pad, uint32 slot);

uint32 controller_button_mask(const CONTROLLER_RECORD *pad, sint32 bit);

typedef struct
{
    uint8 amplitude[2];
    uint8 enabled;
    uint8 alignment[6];
} CONTROLLER_RUMBLE;

extern CONTROLLER_RUMBLE controller_rumble;

sint32 EGSDeviceControllerVibrate(sint32 cmd, uint32 amplitude, uint32 ticks);

#endif
