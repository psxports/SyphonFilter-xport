#include "batch.h"
#include "psx.h"

uint32 sub_80015BEC(const char *filename, uint32 callback)
{
    char path[56];
    uint32 index = 0, payload;
    uint8 character;
    FUNCTION_MARKER(0x80015BEC, "SCUS_942.40");
    DrawSync(0);
    sf_file_path_native(path, filename, 3);
    for (;;)
    {
        character = filename[index];
        if (character != r_u8(0x80102ACC + index))
            break;
        if (!character)
            return sf_file_completion_callback_native(callback, 0);
        ++index;
    }
    payload = 0xFF000000 | (uint8)filename[0];
    sf_file_request_native(path, 0x8013D630, 36864, payload, callback);
    index = 1;
    do
    {
        character = filename[index];
        w_u8(0x80102ACC + index, character);
        ++index;
    } while (character);
    w_u8(0x80102ACC, 0);
    return 0x80102ACD;
}
