#include "game_draft.h"
#include "batch.h"

sint32 sub_80047A0C(uint32 input)
{
    uint32 slot, matrix, object, payload;
    sint32 axis, direction[3];
    VECTOR normalized, basis;
    FUNCTION_MARKER(0x80047A0Cu, "SCUS_942.40");
    direction[2] = 0;
    for (slot = 0; slot < 30u; ++slot, input += 8u)
    {
        sint16 present = r_s16(input + 6u);
        object = r_u32(0x80127CE8u + slot * 4u);
        if (!present)
        {
            w_u32(object + 12u, 0u);
            w_u32(0x8012B828u + slot * 4u, 0xFFFFFFFFu);
            continue;
        }
        matrix = 0x8011C97Cu + slot * 36u;
        w_u32(matrix + 20u, r_s16(input));
        w_u32(matrix + 24u, r_s16(input + 2u));
        w_u32(matrix + 28u, r_s16(input + 4u));
        w_u16(object + 22u, r_u8(input + 6u));
        w_u32(0x8012B828u + slot * 4u, (sint8)(r_u16(input + 6u) >> 8));
        axis = r_s16(matrix + 6u);
        if (axis != 1 && axis != -1)
        {
            direction[0] = 0;
            basis.vx = (randPSX() & 1u) ? 4096 : -4096;
            basis.vz = 0;
            basis.vy = 0;
            w_u16(matrix + 6u, basis.vx);
            w_u16(matrix + 8u, basis.vy);
            w_u16(matrix + 10u, basis.vz);
            for (;;)
            {
                direction[1] = randPSX() << 1;
                if (direction[1])
                    break;
                direction[2] = randPSX() << 1;
                if (direction[2])
                    break;
            }
            sf_vector_normalize_native(direction);
            normalized.vx = direction[0];
            normalized.vy = direction[1];
            normalized.vz = direction[2];
            OuterProduct12(&normalized, &basis, &basis);
            w_u16(matrix, direction[0]);
            w_u16(matrix + 2u, direction[1]);
            w_u16(matrix + 4u, direction[2]);
            w_u16(matrix + 12u, basis.vx);
            w_u16(matrix + 14u, basis.vy);
            w_u16(matrix + 16u, basis.vz);
        }
        payload = r_u16(input + 6u) & 63u;
        if (payload)
            payload = r_u32(0x8010C388u + payload * 32u);
        else
            payload = r_u32(0x801168E0u);
        w_u32(object + 16u, payload);
    }
    return 1;
}
