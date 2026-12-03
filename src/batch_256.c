#include "game_draft.h"
#include "batch.h"

static sint32 sub_80147E34(sint32 angle)
{
    sint32 first_cosine, second_sine, phase, amplitude, phase_cosine, phase_sine;
    sint32 x, z;
    uint32 second_angle, first_angle;
    FUNCTION_MARKER(0x80147E34, "FULL.PARK.OVL");
    first_cosine = rcos(angle);
    second_sine = rsin(r_s32(0x80149D94));
    phase = (second_sine >> 5) + 512;
    amplitude = (second_sine + first_cosine + 16384) >> 6;
    phase_cosine = rcos(phase);
    phase_sine = rsin(phase);
    x = (amplitude * phase_cosine) >> 12;
    z = (amplitude * phase_sine) >> 12;
    second_angle = r_u32(0x80149D94);
    first_angle = r_u32(0x80149D90);
    w_u32(0x80149D94, second_angle + 4u);
    w_u32(0x80149D90, first_angle + 3u);
    w_u32(0x8012FA20, x);
    w_u32(0x8012FA28, z);
    return z;
}

uint32 sub_80147E2C(void)
{
    FUNCTION_MARKER(0x80147E2C, "FULL.PARK.OVL");
    return sub_80147E34(r_s32(0x80149D90));
}

const SF_PARK_BATCH_256 sf_park_batch_256 =
{
    sub_80147E2C,
    sub_80147E34
};
