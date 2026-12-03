#include "game_draft.h"
#include "batch.h"

uint32 sub_80050AB0(void)
{
    uint32 flag, owner, model, position[3], velocity[3], slot, effect, record, ordinal;
    sint32 rotation_x, rotation_y, rotation_z, offset_x, offset_z, floor_y, node, age;
    FUNCTION_MARKER(0x80050AB0u, "SCUS_942.40");
    flag = r_u8(0x80116BA0u);
    if (flag)
        return flag;
    owner = r_u32(0x801166F8u);
    model = r_u32(owner);
    position[0] = r_u32(model + 20u);
    model = r_u32(owner);
    position[1] = r_u32(model + 24u);
    model = r_u32(owner);
    position[2] = r_u32(model + 28u);
    position[1] = 0u - position[1];
    model = r_u32(owner);
    rotation_x = (sint16)r_u16(model + 4u);
    model = r_u32(owner);
    rotation_y = r_s16(model + 10u);
    w_u8(0x80116BA0u, 1u);
    model = r_u32(owner);
    floor_y = r_s16(0x80116B58u);
    rotation_z = (sint16)r_u16(model + 16u);
    position[0] += rotation_x >> 2;
    position[1] = floor_y;
    position[2] += rotation_z >> 2;
    sub_8004C5DC(16u, 0x808080u);
    w_u32(0x8011697Cu, 0x3010u);
    offset_x = -(rotation_z >> 3);
    offset_z = rotation_x >> 3;
    position[0] -= offset_x;
    position[2] -= offset_z;
    velocity[0] = (-rotation_x) >> 7;
    velocity[2] = (-rotation_z) >> 7;
    velocity[1] = (uint32)rotation_y << 5;
    for (slot = 0u; slot < 3u; ++slot)
    {
        position[0] += offset_x;
        position[2] += offset_z;
        effect = sf_effect_spawn_native(-1, position, 3u, 0xFFFFFFFFu, 0, 2048, 0);
        if (!effect)
            continue;
        node = r_s16(effect + 30u);
        ordinal = 1u;
        while (node >= 0)
        {
            record = 0x80137740u + 104u * (uint32)node;
            w_u32(record + 16u, velocity[0]);
            w_u32(record + 20u, velocity[1]);
            w_u32(record + 24u, velocity[2]);
            w_u32(record + 28u, 0u);
            w_u16(record + 96u, 12u);
            age = (sint16)r_u16(record + 96u);
            w_u16(record + 36u, ordinal);
            node = r_s16(record + 38u);
            ordinal += (uint32)(age / 3);
        }
        w_u16(effect + 8u, slot - 1u);
        w_u16(effect + 26u, 0u);
        w_u8(effect + 38u, 0x81u);
        w_u32(effect, 0x8000FF00u);
    }
    return sub_800CC790(100);
}
