#include "batch.h"

/* original SCUS_942.40:8002FAFC sha256 966efc806557b7a8bb88776bbcdf77c5a0e805a0192c10fc24169622385e6e02 */
sint32 sub_8002FAFC(uint32 disabled)
{
    FUNCTION_MARKER(0x8002FAFCu, "SCUS_942.40");
    return sub_8002FA48(disabled == 0);
}
