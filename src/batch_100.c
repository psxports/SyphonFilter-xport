#include "game_draft.h"

sint32 sub_800DBEFC(uint32 model, uint32 input)
{
    FUNCTION_MARKER(0x800DBEFCu, "SCUS_942.40");
    uint32 parent = r_u32(model + 32u);
    uint32 reference = 0u;
    if (parent)
        reference = r_u32(parent + 32u);
    return sub_800DBD18(model, reference, input);
}

sint32 sub_800DBF38(uint32 model, uint32 input)
{
    FUNCTION_MARKER(0x800DBF38u, "SCUS_942.40");
    uint32 parent = r_u32(model + 32u);
    uint32 reference = 0u;
    if (parent)
        reference = r_u32(parent + 32u);
    return sub_800DBDF8(model, reference, input);
}

sint32 sub_800DCA90(uint32 model, uint32 input)
{
    FUNCTION_MARKER(0x800DCA90u, "SCUS_942.40");
    uint32 parent = r_u32(model + 32u);
    uint32 reference = 0u;
    if (parent)
        reference = r_u32(parent + 32u);
    return sub_800DC9D8(model, reference, input);
}

