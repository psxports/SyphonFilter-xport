#include "game_draft.h"
#include "batch.h"

uint32 sub_80017BB0(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x80017BB0, "SCUS_942.40");
    if (r_u8(0x80116B24))
        return sub_8008B974();
    mode = r_u16(0x80130C88);
    if (mode - 10 >= 2 && mode - 12 >= 2)
        sub_8006C620(76, 0, 1);
    return sub_80017B38(r_u32(0x801162EC));
}

static uint32 sub_80147A54(sint16 object_index, sint16 flag_index)
{
    uint32 flags, pending, context;
    FUNCTION_MARKER(0x80147A54, "FULL.BASEEXT.OVL");
    flags = r_u32(0x8010C390 + 32 * (uint32)(sint32)flag_index);
    if ((flags >> 14) & 1)
        return 1;
    pending = r_u8(0x80116A95);
    if (pending)
        return (uint32)(uint16)object_index << 16;
    context = r_u32(0x80116AB0);
    if ((uint32)(sint32)object_index != context)
    {
        if ((uint8)sub_8006C180())
            sub_8006C7CC();
        sub_8006C620(177, 0, 1);
    }
    return sf_baseext_batch_4.sub_80147A10();
}

/* the original tail consumes the flag carried in v0 */
static uint32 sub_80147AF8(uint32 pending)
{
    uint32 controller, flags;
    FUNCTION_MARKER(0x80147AF8, "FULL.BASEEXT.OVL");
    if (!pending)
    {
        controller = r_u32(0x8011699C);
        if (controller)
        {
            flags = r_u32(controller + 16);
            if ((flags & 7) == 7)
                return 1;
        }
    }
    sub_80017BB0();
    return 0;
}

static uint32 sub_80147AF0(void)
{
    FUNCTION_MARKER(0x80147AF0, "FULL.BASEEXT.OVL");
    return sub_80147AF8(r_u8(0x80116B24));
}

static sint32 sub_80147B58(void)
{
    FUNCTION_MARKER(0x80147B58, "FULL.BASEEXT.OVL");
    return sub_8006BE10(0, 15);
}

const SF_BASEEXT_BATCH_5 sf_baseext_batch_5 =
{
    sub_80147A54,
    sub_80147AF0,
    sub_80147AF8,
    sub_80147B58
};
