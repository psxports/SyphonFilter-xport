#include "game_draft.h"
#include "batch.h"

/* TODO Resolve exact missing SDK declarations and adapters */

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x80087FE4u 0x80087fe4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_geometry_flip_values(uint32 owner, uint8 restore)
{
    uint32 node = r_u32(owner + 40);
    uint32 result = 1;
    if (restore == 1)
    {
        sint32 count = r_s32(0x8011613C);
        uint32 index = 0;
        if (count > 0)
        {
            do
            {
                uint32 position = r_u32(0x80121098 + 4 * index);
                uint32 y = r_u16(position + 2);
                ++index;
                w_u16(position + 2, 0 - y);
            } while ((sint32)index < count);
            result = 0;
        }
        w_u32(0x8011613C, 0);
        while (node)
        {
            uint32 position = r_u32(node + 16);
            uint32 y = r_u16(position + 2);
            result = 0 - y;
            w_u16(position + 2, result);
            node = r_u32(node + 4);
        }
    }
    else
    {
        while (node)
        {
            sint32 vertex_count = r_s32(node + 8);
            uint32 index = 0;
            if (vertex_count > 0)
            {
                do
                {
                    sint32 cached_count = r_s32(0x8011613C);
                    uint32 position = r_u32(node + 28 + 4 * index);
                    uint32 found = 0;
                    uint32 append = 1;
                    if (cached_count > 0)
                    {
                        do
                        {
                            uint32 saved = r_u32(0x80121098 + 4 * found);
                            if (saved == position)
                                break;
                            ++found;
                        } while ((sint32)found < cached_count);
                        cached_count = r_s32(0x8011613C);
                        if ((sint32)found < cached_count)
                            append = 0;
                    }
                    if (append)
                    {
                        uint32 used = r_u32(0x8011613C);
                        result = used + 1;
                        if ((sint32)used >= 400)
                            return (sint32)result;
                        w_u32(0x8011613C, result);
                        {
                            uint32 y = r_u16(position + 2);
                            w_u16(position + 2, 0 - y);
                        }
                        w_u32(0x80121098 + 4 * used, position);
                    }
                    ++index;
                } while ((sint32)index < vertex_count);
            }
            {
                uint32 position = r_u32(node + 16);
                uint32 y = r_u16(position + 2);
                result = 0 - y;
                w_u16(position + 2, result);
            }
            node = r_u32(node + 4);
        }
    }
    return (sint32)result;
}

sint32 sub_80087FE4(uint32 object, uint8 restore)
{
    FUNCTION_MARKER(0x80087FE4, "SCUS_942.40");
    return sf_geometry_flip_values(r_u32(object + 8), restore);
}

sint32 sf_geometry_flip_model(uint32 model, uint8 restore)
{
    return sf_geometry_flip_values(model, restore);
}

sint32 sub_800DF6EC(uint8 mode)
{
    uint8 active, position[3];
    uint32 timer, callback, descriptor;
    FUNCTION_MARKER(0x800DF6EC, "SCUS_942.40");
    if (!r_u8(0x80116604))
        return 0;
    timer = r_u32(0x80116610);
    if (timer)
        sub_800D89D8(timer);
    timer = r_u32(0x8011660C);
    w_u32(0x80116610, 0);
    if (timer)
        sub_800D89D8(timer);
    active = r_u8(0x80116604);
    w_u32(0x8011660C, 0);
    if (!active)
        return 0;
    callback = r_u32(0x80116608);
    w_u8(0x80116604, 0);
    if (callback)
        sf_draft_call(callback, 0, NULL);
    w_u32(0x80116608, 0);
    descriptor = r_u32(0x80116600);
    if (sf_file_stream_cancel_native(descriptor, mode, position) != 0)
    {
        sub_800DF43C(37);
        return 37;
    }
    w_u8(r_u32(0x80116600) + 12, position[0]);
    w_u8(r_u32(0x80116600) + 13, position[1]);
    w_u8(r_u32(0x80116600) + 14, position[2]);
    w_u32(0x80116600, 0);
    return 0;
}

sint32 sf_file_cancel_before_location_reset(sint8 mode, uint32 reset_handle)
{
    return sub_800DF6EC((uint8)mode);
}

sint32 sf_file_cancel_before_movie_dispose(uint32 handle)
{
    return sub_800DF6EC(1);
}

// FUNCTION_MARKER 0x80034A58u 0x80034a58
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80034A58(void)
{
    FUNCTION_MARKER(0x80034A58u, "SCUS_942.40");
    uint32 index, record;
    if (!r_u8(0x8010BB3Cu))
        w_u8(0x8010BCBCu, 1);
    w_u8(0x8010BB3Cu, 1);
    w_u32(0x80115EB4u, 0xFFFFFFFFu);
    sub_8003477C();
    sub_80034810();
    sub_80034870();
    sub_800348D0();
    sub_80034964();
    sub_800349F8();
    sub_8003545C(0);
    w_u32(0x8010BB48u, 0x80128E90u);
    for (index = 0; index < 9u; ++index)
        w_u32(0x8010BB58u + 4u * r_u32(0x8010BAF4u + 4u * index), index);
    w_u8(0x8010BB50u, 0);
    w_u32(0x8010BB98u, 4055u);
    w_u8(0x8010BB51u, 0);
    w_u8(0x8010BB52u, 0);
    w_u32(0x8010BB54u, 0);
    w_u32(0x8010BB9Cu, 0x8010BF48u);
    record = 0x8010BBCCu;
    for (index = 0; index < 4u; ++index, record += 60u)
    {
        w_u32(record, 0);
        w_u32(record + 4u, 0);
        w_u32(record + 8u, 0);
    }
    w_u32(0x8010BC90u, 0x8010BFB8u);
    w_u32(0x8010BC94u, 0);
    w_u32(0x8010BC98u, 0);
    w_u32(0x8010BC9Cu, 0);
    w_u32(0x8010BCA0u, 0);
    w_u32(0x8010BCA4u, 0);
    w_u32(0x8010BCA8u, 0);
    w_u8(0x8010BCACu, 0);
    w_u8(0x8010BB4Cu, 0);
    w_u8(0x8010BB4Du, 0);
    w_u32(0x8010BCB0u, 0);
    w_u32(0x8010BCB4u, 0);
    w_u32(0x8010BCB8u, 0);
    w_u16(0x8010BB4Eu, 0);
    return 0x8010BFB8u;
}

// FUNCTION_MARKER 0x80045E24u 0x80045e24
sint32 sub_80045E24(sint32 entity, sint32 selection, sint32 immediate)
{
    uint32 candidate, base;
    sint32 identity;
    FUNCTION_MARKER(0x80045E24, "SCUS_942.40");
    if ((uint32)entity == r_u32(0x80116B9C))
    {
        if (selection == 28)
            selection = (sint32)sub_800459F8(r_u32(0x80115FB8));
        else if (selection == 27)
        {
            candidate = (uint32)sub_80045A84(r_s32(0x80115FB8));
            if (!immediate)
            {
                for (;;)
                {
                    if (r_u8(0x8010C38D + 32 * candidate))
                        if (r_u16(0x8012F0B2 + 4 * candidate) || r_u16(0x8012F0B0 + 4 * candidate))
                            break;
                    candidate = (uint32)sub_80045A84((sint32)candidate);
                }
            }
            selection = (sint32)candidate;
        }
        w_u32(0x80115FB8, (uint32)selection);
        if (!immediate)
        {
            sub_80040294();
            sub_800463D0(selection);
            sub_80028F3C(r_s16((uint32)entity + 2), 37);
        }
        if (r_u32(0x8012B8A0) == 0xFFFFFFFF)
            w_u32(0x8012B8A0, (uint32)entity);
    }
    identity = r_s16((uint32)entity + 2);
    base = r_u32(0x80115CCC);
    w_u8(base + 76 * (uint32)identity + 36, (uint8)selection);
    return (sint32)base;
}
