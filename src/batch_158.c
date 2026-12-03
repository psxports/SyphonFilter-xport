#include "batch.h"

// original SCUS_942.40 800BF814; full MIPS and pseudocode reviewed
void sub_800BF814(void)
{
    FUNCTION_MARKER(0x800BF814, "SCUS_942.40");
    if (r_u32(0x801163C4))
        sub_800C0C74();
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 resource = r_u32(0x801311B0 + index * 4);
        if (resource)
            sub_800C2AA8(resource);
    }
    uint32 descriptor = r_u32(0x8012FF98);
    if (descriptor)
    {
        if (!r_s16(descriptor + 4))
        {
            sub_800F7494(r_s16(descriptor + 12));
            sub_800F2C64(r_s16(r_u32(0x8012FF98) + 12), 0, 0);
            sub_800F2750(r_s16(r_u32(0x8012FF98) + 12));
        }
        else
        {
            sint32 count = r_s16(descriptor + 6);
            sint32 track = 0;
            while (track < count)
            {
                sub_800F74BC(r_s16(r_u32(0x8012FF98) + 12), track);
                sub_800F2C64(r_s16(r_u32(0x8012FF98) + 12), track, 0);
                ++track;
                count = r_s16(r_u32(0x8012FF98) + 6);
            }
            sub_800F2774(r_s16(r_u32(0x8012FF98) + 12));
        }
        // the original closes only the first sequence slot here
        w_u32(0x8012FF98, 0);
    }
    sub_800F7E54();
    for (uint32 index = 0; index < 16; ++index)
    {
        uint32 slot = 0x801311B0 + index * 4;
        uint32 resource = r_u32(slot);
        if (resource)
        {
            sub_800FDB94(r_s16(resource + 8));
            w_u32(slot, 0);
        }
    }
    sub_800F29E4();
    sub_800F6324();
}
