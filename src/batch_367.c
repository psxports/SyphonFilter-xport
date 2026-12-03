#include "batch.h"
#include "../../xport/src/psx_spu.h"

uint32 sub_800F90B4(sint16 delay)
{
    FUNCTION_MARKER(0x800F90B4u, "SCUS_942.40");
    spu_reverb_attributes.delay = delay;
    spu_reverb_attributes.mask = SPU_REV_DELAYTIME;
    return (uint32)SpuSetReverbModeParam(&spu_reverb_attributes);
}

uint32 sub_800F9CB4(sint16 feedback)
{
    FUNCTION_MARKER(0x800F9CB4u, "SCUS_942.40");
    spu_reverb_attributes.feedback = feedback;
    spu_reverb_attributes.mask = SPU_REV_FEEDBACK;
    return (uint32)SpuSetReverbModeParam(&spu_reverb_attributes);
}
