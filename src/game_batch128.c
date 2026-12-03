#include "game_draft.h"
#include "psx_spu.h"

sint32 sub_800FD36C(sint16 sequence_track)
{
    uint32 voice = 0u;
    sint32 result;
    FUNCTION_MARKER(0x800FD36Cu, "SCUS_942.40");
    result = r_s8(0x8012FF90u);
    if (result <= 0)
        return result;
    do
    {
        if ((r_u32(0x80115618u) & (1u << (voice & 31u))) == 0u && r_s16(0x80128890u + 54u * voice) == sequence_track)
        {
            w_u16(0x80130FF0u, (uint16)voice);
            sub_800FC2F4();
        }
        voice = (voice + 1u) & 0xFFu;
        result = (sint32)voice < r_s8(0x8012FF90u);
    } while (result);
    return result;
}

static uint32 sf_sequence_stop_key_off(sint16 identity)
{
    return (uint32)sub_800FD36C(identity);
}

sint32 sub_800F7314(sint32 sequence, sint16 track)
{
    FUNCTION_MARKER(0x800F7314u, "SCUS_942.40");
    sf_bind_audio_vm();
    xport_libsnd_bind_sequence_table(0x8013B8C8u);
    return spu_sequence_guest_stop((sint16)sequence, track, sf_sequence_stop_key_off);
}



uint32 sub_800F7AFC(sint32 sequence, sint16 track, uint16 left, uint16 right)
{
    uint32 record;
    FUNCTION_MARKER(0x800F7AFCu, "SCUS_942.40");
    record = r_u32(0x8013B8C8u + 4u * (uint32)(sint32)(sint16)sequence) + 176u * (uint32)(sint32)track;
    if (r_u32(record + 152u) == 1u)
        return sub_800FCCF4((sint16)((uint32)sequence | ((uint32)(sint32)track << 8)), (sint16)left, (sint16)right);
    w_u16(record + 88u, left);
    w_u16(record + 90u, right);
    return 1u;
}
