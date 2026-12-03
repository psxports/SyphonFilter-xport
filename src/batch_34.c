#include "game_draft.h"
#include "batch.h"

static uint32 sub_8014A348(void)
{
    FUNCTION_MARKER(0x8014A348, "FULL.CHOPPER.OVL");
    static const uint32 zero_words[] = {
        0x8014BB8Cu, 0x8014BBA8u, 0x8014BBA4u, 0x8014BBA0u,
        0x8014BB9Cu, 0x8014BB90u, 0x8014BBACu, 0x8014BBC4u,
        0x8014BBC0u, 0x8014BBBCu, 0x8014BBC8u, 0x8014BBDCu,
        0x8014BBE0u, 0x8014BBE4u, 0x8014BBECu
    };
    static const uint32 zero_bytes[] = {
        0x8014AFCCu, 0x8014AFCDu, 0x8014AFCEu, 0x8014AFCFu,
        0x8014AFD0u, 0x8014AFD1u, 0x8014AFD2u, 0x8014BBF8u,
        0x8014AFD4u, 0x8014AFD5u, 0x8014AFD6u, 0x8014AFD7u,
        0x8014AFD8u, 0x8014AFD9u, 0x8014AFDAu
    };
    uint32 controller;
    uint32 found = 0xFFFFFFFFu;
    uint32 index;
    uint32 count;
    uint32 objects;
    uint32 types;
    uint32 record;

    sub_800CDB34(0x8014B990u);
    w_u32(0x8014B9D0u, 768);
    sub_800CC7C4(0x8014AF7Cu, 0x8014AF80u, 4, 4, 0);
    w_u32(0x8014BA30u, 1345);
    w_u32(0x8014BA50u, -55);
    w_u32(0x8014BA38u, -5896);
    w_u32(0x8014BA58u, -7296);
    w_u32(0x8014BA40u, 5449);
    w_u32(0x8014BA60u, 6849);
    w_u32(0x8014BA48u, -3199);
    w_u32(0x8014BA68u, -1799);
    w_u32(0x8014BB84u, 1);
    w_u32(0x8014BB88u, 1);
    w_u32(0x8014BBF0u, 0xFFFFFFFFu);
    w_u32(0x8014BBF4u, 2);
    w_u32(0x8014BA34u, 800);
    w_u32(0x8014BA54u, 800);
    w_u32(0x8014BA44u, 800);
    w_u32(0x8014BA64u, 800);
    for (index = 0; index < 15; ++index)
        w_u32(zero_words[index], 0);
    for (index = 0; index < 15; ++index)
        w_u8(zero_bytes[index], 0);
    w_u16(0x80116A9Cu, 1);
    sub_80092308(0x8014AF90u, 0);
    controller = r_u32(0x8011699Cu);
    if (!r_u32(controller + 24u))
        sub_80017ED8(0, -1, 0);
    controller = r_u32(0x8011699Cu);
    if (controller && (r_u32(controller + 16u) & 1u))
        w_u32(0x801168D4u, 0x8014AF5Cu);
    sub_800686F4(0x8014A154u);
    sub_8001746C(0x8014A2A4u);
    sub_8008DE18(0x8014A2C4u);
    sub_8008BE90(0x8014A338u);
    count = r_u32(0x80116A5Cu);
    if ((sint32)count > 0)
    {
        objects = r_u32(0x80115CCCu);
        types = r_u32(0x80116B98u);
        record = objects;
        index = 0;
        do
        {
            sint32 kind = 666;
            if (index != 666)
                kind = r_s16(types + r_u32(record) * 20u);
            if (kind == 34)
            {
                uint32 link = r_u32(record + 48u);
                if (link != 666 && r_s16(types + r_u32(objects + link * 76u) * 20u) == 95)
                {
                    uint32 slot = r_u32(0x8014BBE4u);
                    if ((sint32)slot < 4)
                    {
                        w_u32(0x8014BA70u + slot * 4u, index);
                        w_u32(0x8014BBE4u, slot + 1u);
                    }
                }
            }
            else if (kind == 3)
                found = index;
            count = r_u32(0x80116A5Cu);
            ++index;
            record += 76u;
        } while ((sint32)index < (sint32)count);
    }
    w_u32(0x8014BBE8u, found);
    if (found != 0xFFFFFFFFu)
        sf_chopper_batch_31.sub_801472E4();
    w_u16(0x80116A20u, 3);
    return 3;
}

static uint32 sub_8014AC70(uint32 object_index)
{
    FUNCTION_MARKER(0x8014AC70, "FULL.CHOPPER.OVL");
    uint32 record = r_u32(0x80115CCCu) + object_index * 76u;
    uint32 context = r_u32(0x80116AB0u);
    uint32 actor = r_u32(record + 52u);
    uint32 value, matrix, effect, particle, intensity;
    uint32 position[3];
    sint32 basis_x, basis_y, basis_z, particle_index;

    if (object_index == context)
    {
        value = r_u32(0x80115E80u);
        if (value)
            return value;
    }
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    position[0] = r_u32(matrix + 20u);
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    value = r_u32(matrix + 24u);
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    position[1] = 8u - value;
    position[2] = r_u32(matrix + 28u);
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    basis_x = r_s16(matrix + 4u);
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    basis_y = r_s16(matrix + 10u);
    matrix = r_u32(r_u32(r_u32(actor + 8u) + 24u));
    basis_z = r_s16(matrix + 16u);
    basis_y = -basis_y;
    sub_8004C5DC(8, 0x1E1E1Eu);
    w_u32(0x8011697Cu, 16);
    effect = sf_effect_spawn_native(-1, position, 1, 0, -1, 4095, 0);
    if (!effect)
        return 3;
    particle_index = r_s16(effect + 30u);
    w_u8(effect + 35u, 3);
    context = r_u32(actor + 8u);
    particle = 0x80137740u + 104u * (uint32)particle_index;
    intensity = sub_800D0028(context);
    w_u8(effect + 38u, intensity);
    context = r_u32(0x80116AB0u);
    if (object_index == context)
        w_u8(effect + 38u, intensity + 30u);
    w_u16(effect + 28u, 3);
    w_u16(particle + 100u, r_u16(0x8010C264u) - 1u);
    w_u32(particle + 16u, -(basis_x / 1024));
    w_u32(particle + 20u, (0u - (uint32)basis_y) << 2);
    w_u32(particle + 24u, -(basis_z / 1024));
    value = r_u32(particle + 16u);
    w_u32(particle, position[0] + 4u * value);
    w_u32(particle + 4u, position[1]);
    value = r_u32(particle + 24u);
    w_u32(particle + 8u, position[2] + 4u * value);
    value = (sub_800EC8F4() & 7u) + 12u;
    w_u16(particle + 36u, value);
    w_u16(particle + 96u, value);
    return sub_800DE31C(particle + 40u, 1);
}

const SF_CHOPPER_BATCH_34 sf_chopper_batch_34 = {
    sub_8014A348, sub_8014AC70
};
