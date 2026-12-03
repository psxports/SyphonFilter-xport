#include "game_draft.h"
#include "batch.h"

static uint32 sub_8014AB64(uint32 object_index)
{
    uint32 record, actor, context, value, matrix, position[3], effect, particle;
    uint32 intensity, x, z;
    sint32 basis_x, basis_y, basis_z, particle_index;
    FUNCTION_MARKER(0x8014AB64, "FULL.BASEEXT.OVL");
    record = r_u32(0x80115CCC) + 76 * object_index;
    context = r_u32(0x80116AB0);
    actor = r_u32(record + 52);
    if (object_index == context)
    {
        value = r_u32(0x80115E80);
        if (value)
            return value;
    }
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    position[0] = r_u32(matrix + 20);
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    value = r_u32(matrix + 24);
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    position[1] = 8u - value;
    position[2] = r_u32(matrix + 28);
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    basis_x = r_s16(matrix + 4);
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    basis_y = r_s16(matrix + 10);
    matrix = r_u32(r_u32(r_u32(actor + 8) + 24));
    basis_z = r_s16(matrix + 16);
    basis_y = -basis_y;
    sub_8004C5DC(8, 0x1E1E1E);
    w_u32(0x8011697C, 16);
    effect = sf_effect_spawn_native(-1, position, 1, 0, -1, 4095, 0);
    if (!effect)
        return 3;
    particle_index = r_s16(effect + 30);
    w_u8(effect + 35, 3);
    context = r_u32(actor + 8);
    particle = 0x80137740 + 104 * (uint32)particle_index;
    intensity = sub_800D0028(context);
    w_u8(effect + 38, intensity);
    context = r_u32(0x80116AB0);
    if (object_index == context)
        w_u8(effect + 38, intensity + 30);
    w_u16(effect + 28, 3);
    value = r_u16(0x8010C264);
    w_u16(particle + 100, value - 1);
    x = - (basis_x / 1024);
    w_u32(particle + 16, x);
    w_u32(particle + 20, (0u - (uint32)basis_y) << 2);
    z = - (basis_z / 1024);
    w_u32(particle + 24, z);
    value = r_u32(particle + 16);
    w_u32(particle, position[0] + 4 * value);
    w_u32(particle + 4, position[1]);
    value = r_u32(particle + 24);
    w_u32(particle + 8, position[2] + 4 * value);
    value = (sub_800EC8F4() & 7) + 12;
    w_u16(particle + 36, value);
    w_u16(particle + 96, value);
    return sub_800DE31C(particle + 40, 1);
}

const SF_BASEEXT_BATCH_14 sf_baseext_batch_14 = {sub_8014AB64};
