#include "game_draft.h"
#include "batch.h"

uint32 sub_800D8A70(sint16 samples)
{
    FUNCTION_MARKER(0x800D8A70, "SCUS_942.40");
    uint32 index = r_u32(0x80116584);
    uint32 previous = index - samples;
    uint32 end = r_u32(0x8012269C + (index << 2));
    uint32 rate = sub_800E4C68() ? 50 : 60;
    if ((sint32)previous < 0)
        previous += 100;
    uint32 start = r_u32(0x8012269C + (previous << 2));
    uint32 elapsed = end - start;
    uint32 numerator = samples * (sint32)rate;
    if (!elapsed)
        xport_mips_break(7);
    uint32 result = numerator / elapsed;
    uint32 limit = rate >> 1;
    return result > limit ? limit : result;
}
