#include "xport.h"
static uint32 sub_80146B50(void);
#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146A78(const uint32 target[3])
{
    FUNCTION_MARKER(0x80146A78, "FULL.CHOPPER.OVL");
    sf_actor_target_native(r_u32(0x8014BA80u), target, 0);
    w_u32(0x8014BAE4u, target[0] - r_u32(0x8014BC00u));
    w_u32(0x8014BAE8u, target[1] - r_u32(0x8014BC04u));
    w_u32(0x8014BAECu, target[2] - r_u32(0x8014BC08u));
    return sub_800C720C(0x8014BAE4u, 0x8014BAE4u);
}

static uint32 sub_80146B0C(void)
{
    FUNCTION_MARKER(0x80146B0C, "FULL.CHOPPER.OVL");
    uint32 channel = r_u32(0x8014BBF0u);
    if (channel == 19)
        return channel;
    w_u32(0x8014BBF0u, 19);
    return sub_8006BC98(0, 19, 0, 0);
}

static uint32 sub_80146B50(void)
{
    FUNCTION_MARKER(0x80146B50, "FULL.CHOPPER.OVL");
    if (r_u32(0x8014BBF0u) != 19)
        return 19;
    w_u32(0x8014BBF0u, 0xFFFFFFFFu);
    return sub_8006BE10(0, 19);
}

static uint32 sub_80146B90(void)
{
    FUNCTION_MARKER(0x80146B90, "FULL.CHOPPER.OVL");
    sub_8006BE10(0, 18);
    return sub_80146B50();
}

static uint32 sub_80146BBC(void)
{
    FUNCTION_MARKER(0x80146BBC, "FULL.CHOPPER.OVL");
    uint32 actor;
    uint32 model;
    uint32 state;
    uint32 a, b, c, d;
    uint32 target[3];

    sub_800CD734(0x8014BA84u);
    actor = r_u32(0x8014BA80u);
    model = r_u32(actor + 8u);
    w_u8(model + 8u, r_u8(model + 8u) & 0xF7u);
    actor = r_u32(0x8014BA80u);
    a = r_u32(0x8014BAC4u);
    b = r_u32(0x8014BAC8u);
    c = r_u32(0x8014BACCu);
    w_u32(0x8014BC00u, a);
    w_u32(0x8014BC04u, b);
    w_u32(0x8014BC08u, c);
    d = r_u32(0x8014BAD0u);
    w_u32(0x8014BC0Cu, d);
    state = r_u32(actor + 12u);
    w_u8(0x8014AFCDu, 1);
    a = r_u32(0x8014BC00u);
    b = r_u32(0x8014BC04u);
    c = r_u32(0x8014BC08u);
    d = r_u32(0x8014BC0Cu);
    w_u32(state + 64u, a);
    w_u32(state + 68u, b);
    w_u32(state + 72u, c);
    w_u32(state + 76u, d);
    state = r_u32(r_u32(0x80116B9Cu) + 12u);
    a = r_u32(state);
    b = r_u32(state + 4u);
    c = r_u32(state + 8u);
    d = r_u32(state + 12u);
    w_u32(0x8014BAD4u, a);
    w_u32(0x8014BAD8u, b);
    w_u32(0x8014BADCu, c);
    w_u32(0x8014BAE0u, d);
    target[0] = r_u32(0x8014BAD4u);
    target[1] = r_u32(0x8014BC04u);
    target[2] = r_u32(0x8014BADCu);
    sub_80146A78(target);
    w_u32(0x8014BBF4u, 2);
    w_u8(0x8014AFD3u, 1);
    return 2;
}

static uint32 sub_80146CEC(void)
{
    FUNCTION_MARKER(0x80146CEC, "FULL.CHOPPER.OVL");
    sint16 identity = r_s16(r_u32(0x8014BA80u) + 2u);
    return sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
}

static uint32 sub_80146D38(uint32 controller)
{
    FUNCTION_MARKER(0x80146D38, "FULL.CHOPPER.OVL");
    uint32 actor;
    uint32 result;
    if (controller && (r_u32(controller + 16u) & 1u))
    {
        sub_80146BBC();
        sub_8006BC98(0, 18, 0, 0);
    }
    else
        sub_800CD790(0x8014BA84u);
    actor = r_u32(0x8014BA80u);
    w_u8(actor + 35u, r_u8(actor + 35u) & 0xFDu);
    actor = r_u32(0x8014BA80u);
    w_u8(actor + 35u, r_u8(actor + 35u) | 1u);
    actor = r_u32(0x8014BA80u);
    result = sub_80073CD8(actor, 1, 0, 0);
    return sub_80016834(0x80146CECu, 1, 0, result);
}

static uint32 sub_80146D30(void)
{
    FUNCTION_MARKER(0x80146D30, "FULL.CHOPPER.OVL");
    return sub_80146D38(r_u32(0x8011699Cu));
}

static uint32 sub_80146DF8(void)
{
    FUNCTION_MARKER(0x80146DF8, "FULL.CHOPPER.OVL");
    uint32 current;
    sub_80016834(0x80146E7Cu, 0, 0, 0);
    current = r_u32(0x801168D4u);
    w_u8(0x8014AFDAu, 0);
    if (current != 0x8014AF5Cu)
    {
        uint32 resource = r_u32(0x801162E4u);
        uint16 item;
        w_u32(0x801168D4u, 0x8014AF5Cu);
        item = sub_80085D04(resource, 0);
        if (item != 0xFFFFu)
            sub_800861AC(item, 1);
    }
    return sub_80146D30();
}

static uint32 sub_80146E7C(void)
{
    FUNCTION_MARKER(0x80146E7C, "FULL.CHOPPER.OVL");
    uint32 playing = (uint8)sub_8006C180();
    uint32 current;
    if (playing)
        return sub_80016834(0x80146E7Cu, 20, 0, playing);
    sub_80016834(0x80146DF8u, 0, 0, playing);
    current = r_u32(0x801168D4u);
    w_u8(0x8014AFDAu, 0);
    if (current != 0x8014AF5Cu)
    {
        uint32 resource = r_u32(0x801162E4u);
        uint16 item;
        w_u32(0x801168D4u, 0x8014AF5Cu);
        item = sub_80085D04(resource, 0);
        if (item != 0xFFFFu)
            sub_800861AC(item, 1);
    }
    return sub_80146D30();
}

static uint32 sub_80146F34(uint32 actor)
{
    FUNCTION_MARKER(0x80146F34, "FULL.CHOPPER.OVL");
    w_u8(actor + 35u, r_u8(actor + 35u) | 2u);
    actor = r_u32(0x8014BA80u);
    w_u8(actor + 35u, r_u8(actor + 35u) & 0xFEu);
    return sub_80073DF8(r_u32(0x8014BA80u));
}

static uint32 sub_80146F2C(void)
{
    FUNCTION_MARKER(0x80146F2C, "FULL.CHOPPER.OVL");
    return sub_80146F34(r_u32(0x8014BA80u));
}

const SF_CHOPPER_BATCH_30 sf_chopper_batch_30 = {sub_80146A78, sub_80146B0C, sub_80146B50, sub_80146B90, sub_80146BBC, sub_80146CEC, sub_80146D30, sub_80146D38, sub_80146DF8, sub_80146E7C, sub_80146F2C, sub_80146F34};
