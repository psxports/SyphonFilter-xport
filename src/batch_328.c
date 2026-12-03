#include "game_draft.h"
#include "batch.h"

/* original: SCUS_942.40 8001748C..80017530, complete MIPS and pseudocode */
uint32 sub_8001748C(void)
{
    FUNCTION_MARKER(0x8001748Cu, "SCUS_942.40");
    sub_80016094();
    uint32 callback = r_u32(0x80115CC0u);
    if (callback)
        sf_scene_callback_native(callback);
    sint32 level = r_s16(0x80130C88u);
    uint32 name = r_u32(0x80102D1Cu + 4u * (uint32)level);
    /* authorized repair: define only previously unproduced request bytes */
    SF_MOVIE_REQUEST request = {0};
    const char *name_view = sf_file_string_native(name);
    if (!name_view || strlen(name_view) + sizeof("\\EOL\\") > sizeof(request.path))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001748C: movie request name exceeds path capacity\n"));
        abort();
    }
    sf_sprintf_one_string_native(request.path, 0x80115D68u, name);
    request.width = 320;
    request.height = 240;
    request.y = 40;
    request.flag = 1u;
    request.event = 33u;
    request.x = 0;
    request.data0 = 65534u;
    request.data1 = 65534u;
    return sf_movie_request_native(&request);
}
