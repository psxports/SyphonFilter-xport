#include "batch.h"
#include "../../xport/src/psx_spu.h"

uint32 sub_800F4684(uint8 value)
{
    FUNCTION_MARKER(0x800F4684u, "SCUS_942.40");
    return spu_sequence_vm_reverb_type(value);
}

uint32 sub_800F46B4(uint8 value)
{
    FUNCTION_MARKER(0x800F46B4u, "SCUS_942.40");
    return spu_sequence_vm_reverb_depth(value, value);
}

uint32 sub_800F46E4(uint8 value)
{
    FUNCTION_MARKER(0x800F46E4u, "SCUS_942.40");
    return sub_800F9CB4(value);
}

uint32 sub_800F4714(uint8 value)
{
    FUNCTION_MARKER(0x800F4714u, "SCUS_942.40");
    return sub_800F90B4(value);
}

uint32 sub_800F4744(uint8 value)
{
    FUNCTION_MARKER(0x800F4744u, "SCUS_942.40");
    return sub_800F90B4(value);
}
