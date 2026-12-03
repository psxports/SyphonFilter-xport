#include "game_draft.h"

/* original sha256: 28d103cf973b3f6f44c66548be5cbdf9f3c302e47bfdd0d90ba962d853489af9 */
uint32 sub_8002AAB4(uint32 subject)
{
    sint32 object_index;
    uint32 row, actor, descriptor;
    FUNCTION_MARKER(0x8002AAB4, "SCUS_942.40");
    object_index = (sint32)subject >> 16;
    row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
    actor = r_u32(row + 52);
    descriptor = r_u32(actor + 24);
    w_u16(descriptor + 8, subject);
    return descriptor;
}

/* original sha256: 6d64edf91449c1b17746c1ef18afa2eb25c70bdf1322ab3df5a2630993b7e2f1 */
uint32 sub_8002AB2C(uint32 previous_result)
{
    FUNCTION_MARKER(0x8002AB2C, "SCUS_942.40");
    return previous_result;
}
