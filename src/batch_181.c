#include "game_draft.h"
#include "batch.h"

uint32 sub_800CFA70(uint32 object, uint32 animation, sint32 steps)
{
    FUNCTION_MARKER(0x800CFA70, "SCUS_942.40");
    // original sha256: 7c719a5a3bd5da143cbc11b0519ba5a7717ec3f08cfcbf10e58cdf00ded3f59c
    uint32 metadata = r_u32(object + 16);
    uint32 geometry = r_u32(metadata + 32);
    sint32 count = r_s32(geometry + 4);
    for (sint32 index = 0; index < count; ++index)
    {
        uint32 records = r_u32(object + 36);
        uint32 source = records + ((uint32)index << 3);
        uint32 values[2];
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = source + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            uint32 left = r_masked_u32((address + 3) & 0xFFFFFFFC, 15 >> left_bytes);
            uint32 right = r_masked_u32(address & 0xFFFFFFFC, (15 << right_bytes) & 15);
            values[word] = right_bytes ? (left << (8 * left_bytes)) | (right >> (8 * right_bytes)) : right;
        }
        uint32 destination = animation + 52 + ((uint32)index << 3);
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = destination + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            w_masked_u32((address + 3) & 0xFFFFFFFC, values[word] >> (8 * left_bytes), 15 >> left_bytes);
            w_masked_u32(address & 0xFFFFFFFC, values[word] << (8 * right_bytes), (15 << right_bytes) & 15);
        }
    }

    for (sint32 step = 0; step < steps; ++step)
        sub_800D0F08(object, animation, 0);

    for (sint32 index = 0; index < count; ++index)
    {
        uint32 records = r_u32(object + 36);
        uint32 offset = (uint32)index << 3;
        uint32 source = records + offset;
        uint32 original[2];
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = source + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            uint32 left = r_masked_u32((address + 3) & 0xFFFFFFFC, 15 >> left_bytes);
            uint32 right = r_masked_u32(address & 0xFFFFFFFC, (15 << right_bytes) & 15);
            original[word] = right_bytes ? (left << (8 * left_bytes)) | (right >> (8 * right_bytes)) : right;
        }
        records = r_u32(object + 36);
        uint32 destination = records + offset;
        uint32 saved = animation + 52 + offset;
        uint32 applied[2];
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = saved + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            uint32 left = r_masked_u32((address + 3) & 0xFFFFFFFC, 15 >> left_bytes);
            uint32 right = r_masked_u32(address & 0xFFFFFFFC, (15 << right_bytes) & 15);
            applied[word] = right_bytes ? (left << (8 * left_bytes)) | (right >> (8 * right_bytes)) : right;
        }
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = destination + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            w_masked_u32((address + 3) & 0xFFFFFFFC, applied[word] >> (8 * left_bytes), 15 >> left_bytes);
            w_masked_u32(address & 0xFFFFFFFC, applied[word] << (8 * right_bytes), (15 << right_bytes) & 15);
        }
        for (uint32 word = 0; word < 2; ++word)
        {
            uint32 address = saved + 4 * word;
            uint32 left_bytes = 3 - ((address + 3) & 3);
            uint32 right_bytes = address & 3;
            w_masked_u32((address + 3) & 0xFFFFFFFC, original[word] >> (8 * left_bytes), 15 >> left_bytes);
            w_masked_u32(address & 0xFFFFFFFC, original[word] << (8 * right_bytes), (15 << right_bytes) & 15);
        }
    }

    uint32 next = r_u32(animation + 12);
    w_u32(animation + 20, 1);
    w_u32(animation + 16, next);
    uint32 flags = r_u32(animation + 8);
    uint32 result = (uint32)steps + 0x20000000;
    w_u32(animation + 8, flags | result);
    return result;
}
