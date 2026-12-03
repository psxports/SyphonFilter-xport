#include "batch.h"

uint32 sub_8005ABC8(uint32 enabled)
{
    uint32 previous, entry, root, actor, state;
    sint32 index = 0, selected;
    FUNCTION_MARKER(0x8005ABC8, "SCUS_942.40");
    previous = r_u32(0x80115FE8);
    if (enabled == previous)
        return previous;
    entry = 0x8012F120;
    w_u32(0x80115FE8, enabled);
    w_u16(0x8011690E, 0);
    do
    {
        selected = r_s32(entry);
        if (selected >= 0)
        {
            w_u16(0x8011690E, (uint16)(index + 1));
            break;
        }
        ++index;
        entry += 4;
    } while (index < 6);
    while (selected >= 0)
    {
        root = r_u32(0x80115CCC);
        actor = r_u32(root + 76 * (uint32)selected + 52);
        state = r_u32(actor + 20);
        if (!(r_u32(state + 4) & 8))
        {
            if (enabled)
                sub_8003D000(r_s16(actor + 2));
            else
                sub_8003CCD8(r_s16(actor + 2));
        }
        index = r_s16(0x8011690E);
        selected = -1;
        if (index < 6)
        {
            entry = 0x8012F120 + ((uint32)index << 2);
            do
            {
                selected = r_s32(entry);
                if (selected >= 0)
                {
                    w_u16(0x8011690E, (uint16)(index + 1));
                    break;
                }
                ++index;
                entry += 4;
            } while (index < 6);
        }
    }
    return (uint32)selected << 2;
}
