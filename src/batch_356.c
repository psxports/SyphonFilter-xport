#include "batch.h"

uint32 sub_8008250C(uint32 request)
{
    FUNCTION_MARKER(0x8008250C, "SCUS_942.40");
    uint32 callback = r_u32(request + 20);
    uint32 payload;
    if (callback)
    {
        payload = r_u32(request + 24);
        sf_file_completion_callback_native(callback, payload);
    }
    payload = r_u32(request + 24);
    if ((payload >> 24) == 255)
        w_u8(0x80102ACC, payload);
    return 255;
}
