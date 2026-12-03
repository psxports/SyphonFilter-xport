#include <string.h>
#include "batch.h"

static uint32 sf_mission_message_values(uint32 text, const char *native_text)
{
    uint32 clock = r_u32(0x80116A88);
    uint32 deadline = r_u32(0x80116A40);
    uint32 duration;
    if (deadline >= clock)
        return 0;
    duration = (native_text ? (uint32)strlen(native_text) : (uint32)sub_800EC8A4(text)) << 1;
    clock = r_u32(0x80116A88);
    duration += 24;
    deadline = clock + duration + 16;
    w_u32(0x80116A40, deadline);
    sub_8008BE60(deadline);
    return native_text ? (uint32)sf_timed_text_native(native_text, (sint32)duration) : (uint32)sub_80085D04(text, (sint32)duration);
}

uint32 sub_80017B38(uint32 text)
{
    FUNCTION_MARKER(0x80017B38u, "SCUS_942.40");
    return sf_mission_message_values(text, NULL);
}

uint32 sf_mission_message_native(const char *text)
{
    return sf_mission_message_values(0, text);
}
