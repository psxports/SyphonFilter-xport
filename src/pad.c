#include "game.h"

#include "pad.h"

/* initial physical-button action mapping from MAIN 0x8010BAF4 */
uint32 controller_bindings[9] = {3, 4, 0, 2, 1, 5, 6, 7, 8};

const char *const controller_button_labels[9] = {"%l2", "%r2", "%l1", "%r1", "%t", "%c", "%x", "%sq", "%se"};

static intptr controller_input_decode(CONTROLLER_RECORD *pad, const uint8 *packet, sint32 port);

static void analog(void);

CONTROLLER_INPUT controller_input;

uint32 EGSDeviceControllerInit(void)
{
    FUNCTION_MARKER(0x800D7AAC, "SCUS_942.40");
    /* card-library initialization follows the native save contract */
    PadInitDirect(controller_input.wire[0], controller_input.wire[1]);
    xport_input_init();
    PadStartComPSX();
    controller_rumble.enabled = 1;
    return 0;
}

uint32 EGSDeviceControllerPoll(void)
{
    FUNCTION_MARKER(0x800D837C, "SCUS_942.40");
    analog();
    for (sint32 port = 0; port < 2; ++port)
    {
        // refresh the shared SDK packet at the existing20Hz game poll
        uint16 released = (uint16)~PadRead(port);
        pad_publish(port, 1, (uint16)(released >> 8 | released << 8));
        uint8 *packet = controller_input.wire[port];
        CONTROLLER_RECORD *pad = &controller_input.pads[4 * port];
        if (packet[1] == 128)
        {
            controller_input_decode(pad, packet + 2, port << 4);
            controller_input_decode(pad + 1, packet + 10, port << 4);
            controller_input_decode(pad + 2, packet + 18, port << 4);
            controller_input_decode(pad + 3, packet + 26, port << 4);
        }
        else
        {
            controller_input_decode(pad, packet, port << 4);
            pad[1].kind = 0;
            pad[2].kind = 0;
            pad[3].kind = 0;
        }
    }
    return 0;
}

uint32 EGSDeviceControllerRead(CONTROLLER_RECORD **pad, uint32 slot)
{
    FUNCTION_MARKER(0x800D84E8, "SCUS_942.40");
    if (slot >= 8)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egsdev, 692);
        return 1;
    }
    *pad = &controller_input.pads[slot];
    return 0;
}

static uint32 EGSDeviceControllerGetStatus(uint32 slot, uint8 *status)
{
    FUNCTION_MARKER(0x800D8548, "SCUS_942.40");
    if (slot >= 8)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egsdev, 718);
        return 1;
    }
    *status = controller_input.pads[slot].status;
    return 0;
}

uint32 controller_button_mask(const CONTROLLER_RECORD *pad, sint32 bit)
{
    if (bit < 0 || bit >= 16)
        abort();
    return pad->buttons & 1u << bit;
}

static intptr controller_input_decode(CONTROLLER_RECORD *pad, const uint8 *packet, sint32 port)
{
    FUNCTION_MARKER(0x800D7AEC, "SCUS_942.40");
    if (packet[0] == 255)
    {
        *pad = (CONTROLLER_RECORD){.status = 255};
        return 255;
    }
    pad->status = packet[0];
    uint8 id = packet[1];
    pad->analog = 0;
    pad->kind = id >> 4;
    pad->buttons = ~((uint32)packet[2] << 8 | packet[3]);
    pad->right_x = packet[4];
    pad->right_y = packet[5];
    pad->left_x = packet[6];
    pad->left_y = packet[7];
    sint32 state = PadGetState(port);
    if (PadInfoAct(port, -1, 0) >= 2 && state == 6)
    {
        if (PadSetActAlign(port, controller_rumble.alignment))
            PadSetAct(port, controller_rumble.amplitude, 2);
    }
    pad->digital.vx = 0;
    pad->digital.vy = 0;
    pad->digital.vz = 0;
    if (pad->buttons & 1 << 12)
        pad->digital.vz = 127;
    if (pad->buttons & 1 << 14)
        pad->digital.vz -= 127;
    if (pad->buttons & 1 << 13)
        pad->digital.vx += 127;
    if (pad->buttons & 1 << 15)
        pad->digital.vx -= 127;
    if (pad->buttons & 1 << 12 && pad->buttons & 1 << 14)
    {
        pad->buttons &= ~(1u << 12);
        pad->buttons &= ~(1u << 14);
    }
    if (pad->buttons & 1 << 13 && pad->buttons & 1 << 15)
    {
        pad->buttons &= ~(1u << 13);
        pad->buttons &= ~(1u << 15);
    }
    if (pad->buttons & 1 << 12 || pad->buttons & 1 << 14)
    {
        pad->buttons &= ~(1u << 13);
        pad->buttons &= ~(1u << 15);
    }
    else if (pad->buttons & 1 << 13 || pad->buttons & 1 << 15)
    {
        pad->buttons &= ~(1u << 12);
        pad->buttons &= ~(1u << 14);
    }
    if (pad->kind != 2 && pad->kind != 5 && pad->kind != 7)
        return 7;
    sint32 lx = pad->left_x;
    pad->analog = 1;
    lx -= 127;
    if (lx >= 128)
        lx = 127;
    sint32 ly = pad->left_y;
    pad->left_stick.vx = lx;
    pad->left_stick.vy = 0;
    sint32 rx = pad->right_x;
    pad->left_stick.vz = (ly - 127 >= 128 ? -127 : 127 - ly);
    rx -= 127;
    if (rx >= 128)
        rx = 127;
    sint32 ry = pad->right_y;
    pad->right_stick.vx = rx;
    pad->right_stick.vy = 0;
    sint32 axis = pad->digital.vx;
    pad->right_stick.vz = (ry - 127 >= 128 ? -127 : 127 - ry);
    if (axis)
        return axis;
    axis = pad->digital.vy;
    if (axis)
        return axis;
    axis = pad->digital.vz;
    if (axis)
        return axis;
    sint32 mag_z = pad->left_stick.vz < 0 ? (uint32)0 - (uint32)pad->left_stick.vz : pad->left_stick.vz;
    if (mag_z < 97)
    {
        if ((sint32)(pad->left_stick.vx < 0 ? (uint32)0 - (uint32)pad->left_stick.vx : pad->left_stick.vx) < 97)
            return 0;
    }
    uint32 bit;
    if ((sint32)(pad->left_stick.vx < 0 ? (uint32)0 - (uint32)pad->left_stick.vx : pad->left_stick.vx) < mag_z)
    {
        if (pad->left_stick.vz >= 97)
            bit = 12;
        else if (pad->left_stick.vz < -96)
            bit = 14;
        else
            return 0;
    }
    else
    {
        if (pad->left_stick.vx >= 97)
            bit = 13;
        else if (pad->left_stick.vx < -96)
            bit = 15;
        else
            return 0;
    }
    pad->buttons |= 1u << bit;
    return (intptr)&pad->buttons;
}

static void analog(void)
{
    /* host controllers have no PS1 analog-mode button */
    for (sint32 port = 0; port <= 0x10; port += 0x10)
    {
        if (PadInfoMode(port, 2, 0) && PadInfoMode(port, 3, 0) == 0)
            PadSetMainMode(port, 1, 0);
    }
}

static uint32 EGSDeviceControllerStop(void)
{
    FUNCTION_MARKER(0x800D86A4, "SCUS_942.40");
    PadStopCom();
    return 0;
}

static sint32 psyq_PadInfoMode(sint32 port, sint32 term, sint32 offset)
{
    FUNCTION_MARKER(0x800FF5A0, "SCUS_942.40");
    return PadInfoMode(port, term, offset);
}

#include <stdlib.h>

static void controller_rumble_stop(uint32 motor);

CONTROLLER_RUMBLE controller_rumble = {
    .alignment = {0, 1, 255, 255, 255, 255}
};

static const TIMER_CALLBACK rumble_stop_timer = {.kind = TIMER_CALLBACK_UINT32_VOID, .function.uint32_void = controller_rumble_stop};

sint32 EGSDeviceControllerVibrate(sint32 cmd, uint32 amplitude, uint32 ticks)
{
    FUNCTION_MARKER(0x800D85BC, "SCUS_942.40");
    switch (cmd)
    {
        case 0:
            if (controller_rumble.enabled == 0)
                break;
            controller_rumble.amplitude[0] = (uint8)amplitude != 0;
            EGSDisplayQueueInterrupt(&rumble_stop_timer, (uint8)ticks, 0);
            break;
        case 1:
            if (controller_rumble.enabled == 0)
                return 6;
            controller_rumble.amplitude[1] = amplitude;
            EGSDisplayQueueInterrupt(&rumble_stop_timer, (uint8)ticks, 1);
            break;
        case 2:
            controller_rumble.amplitude[0] = 0;
            controller_rumble.amplitude[1] = 0;
            break;
        case 3:
            controller_rumble.enabled = 1;
            break;
        case 4:
            controller_rumble.enabled = 0;
            controller_rumble.amplitude[0] = 0;
            controller_rumble.amplitude[1] = 0;
            break;
        default:
            break;
    }
    return controller_rumble.enabled != 0 ? 7 : 6;
}

static void controller_rumble_stop(uint32 motor)
{
    FUNCTION_MARKER(0x800D85A8, "SCUS_942.40");
    if (motor >= 2)
        abort();
    controller_rumble.amplitude[motor] = 0;
}
