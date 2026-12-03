#include "game_draft.h"
#include "batch.h"

static uint32 sub_80146DAC(sint16 object_index)
{
    uint32 objects, types, result;
    sint32 type_index;
    FUNCTION_MARKER(0x80146DAC, "FULL.MUSEUM2.OVL");
    if (object_index != 666)
    {
        objects = r_u32(0x80115CCC);
        type_index = r_s32(objects + 76 * (uint32)(sint32)object_index);
        types = r_u32(0x80116B98);
        if (r_s16(types + 20 * (uint32)type_index) == 34)
        {
            result = sub_8002A2A0(0x8014682C, 45, (sint32)object_index, (sint32)object_index);
            sub_800CD818(392);
            return result;
        }
    }
    result = sub_8006C2E4(0x80147C4C);
    return sub_80016834(0x80146B50, 380, 0, result);
}

const SF_MUSEUM2_BATCH_61 sf_museum2_batch_61 = {sub_80146DAC};
