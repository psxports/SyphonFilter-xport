#include "game_draft.h"
#include "batch.h"
#include <stdio.h>
#include <stdlib.h>

uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve external dependency signatures */
uint32 sub_80020224(uint8 enabled);
uint32 sub_80024284(sint16 identity);
uint32 sub_8002DE00(uint32 actor);
uint32 sub_8006AAF0(sint32 identity, uint32 position, uint8 enabled);
uint32 sub_8008C358(sint16 identity, sint16 event);
uint32 sub_8008C464(sint16 identity);
uint32 sub_8008C928(uint32 entity, uint8 flags);
uint32 sub_800C7C6C(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2);
uint32 sub_800CD68C(uint32 slot);

static uint32 sf_1e8a4_snapshot(uint32 flag_offset, uint32 source_offset, uint32 *position)
{
    uint32 camera = r_u32(0x80115D84u);
    uint32 complete = r_u32(camera + flag_offset);
    position[0] = r_u32(camera + source_offset);
    if (complete)
    {
        position[1] = r_u32(camera + source_offset + 4u);
        position[2] = r_u32(camera + source_offset + 8u);
        position[3] = r_u32(camera + source_offset + 12u);
    }
    return complete;
}

sint32 sub_80055F5C(void)
{
    FUNCTION_MARKER(0x80055F5Cu, "SCUS_942.40");
    return sub_80055F60((uint32)(sint32)r_s16(0x80116A9Cu));
}

void sub_80016F88(void)
{
    FUNCTION_MARKER(0x80016F88u, "SCUS_942.40");
}

static void sf_1e8a4_publish(uint32 *position, uint32 complete, uint32 stage)
{
    uint32 camera = r_u32(0x80115D84u);
    if (!complete)
    {
        /* authorized repair: scalar record leaves required vector words unwritten */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF 8001E8A4: stage %u requires a vector record\n", stage));
        abort();
    }
    w_u32(camera + 0xD1Cu, position[0]);
    w_u32(camera + 0xD20u, position[1]);
    w_u32(camera + 0xD24u, position[2]);
    w_u32(camera + 0xD28u, position[3]);
}

static void sf_1e8a4_orientation(void)
{
    uint32 camera = r_u32(0x80115D84u);
    w_u32(camera + 0xD30u, 1u);
    w_u32(camera + 0xD34u, 1u);
    w_u32(camera + 0xD38u, 1u);
    /* authorized repair: define the unproduced orientation fourth word */
    w_u32(camera + 0xD3Cu, 0u);
}

sint32 sub_8001E8A4(void)
{
    uint32 camera, complete, x;
    uint32 position[4], output_position[4];
    FUNCTION_MARKER(0x8001E8A4u, "SCUS_942.40");
    camera = r_u32(0x80115D84u);
    complete = r_u32(camera + 0x808u);
    x = r_u32(camera + 0x840u);
    if (complete)
    {
        /* retain reads without overwriting saved native registers */
        (void)r_u32(camera + 0x844u);
        (void)r_u32(camera + 0x848u);
        (void)r_u32(camera + 0x84Cu);
    }
    camera = r_u32(0x80115D84u);
    w_u32(camera + 0xD1Cu, x);
    sub_80018994(camera, 1, 5, 0);

    complete = sf_1e8a4_snapshot(0xA90u, 0xAC8u, position);
    sf_1e8a4_publish(position, complete, 7u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 7, 0);
    sub_8001D9A4();

    complete = sf_1e8a4_snapshot(0x94Cu, 0x984u, position);
    sf_1e8a4_publish(position, complete, 6u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 6, 0);
    sub_8001E314();

    complete = sf_1e8a4_snapshot(0x2F8u, 0x330u, position);
    sf_1e8a4_publish(position, complete, 1u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 1, 0);
    sub_8001B51C();
    sub_8001E350();

    complete = sf_1e8a4_snapshot(0x1B4u, 0x1ECu, position);
    sf_1e8a4_publish(position, complete, 0u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 0, 0);
    /* authorized repair: the original private fourth input has no producer */
    output_position[3] = 0u;
    sf_camera_offset_position_native(output_position);
    sf_1e8a4_publish(output_position, 1u, 2u);
    sf_1e8a4_orientation();
    camera = r_u32(0x80115D84u);
    w_u8(camera + 0xD40u, 0u);
    sub_80018994(r_u32(0x80115D84u), 1, 2, 1);

    sf_1e8a4_publish(output_position, 1u, 2u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 2, 0);
    sub_80020258();

    complete = sf_1e8a4_snapshot(0x580u, 0x5B8u, position);
    sf_1e8a4_publish(position, complete, 3u);
    sf_1e8a4_orientation();
    sub_80018994(r_u32(0x80115D84u), 1, 3, 0);

    camera = r_u32(0x80115D84u);
    complete = r_u32(camera + 0xBD4u);
    x = r_u32(camera + 0xC0Cu);
    if (complete)
    {
        /* retain reads without overwriting saved registers or the caller frame */
        (void)r_u32(camera + 0xC10u);
        (void)r_u32(camera + 0xC14u);
        (void)r_u32(camera + 0xC18u);
    }
    camera = r_u32(0x80115D84u);
    w_u32(camera + 0xD1Cu, x);
    return sub_80018994(camera, 1, 8, 0);
}

sint32 sub_800BF2A0(sint16 a1, sint16 a2)
{
    FUNCTION_MARKER(0x800BF2A0, "SCUS_942.40");
    uint32 slot;
    uint32 index;
    uint32 count;
    uint32 bank;
    uint32 record;
    uint32 offset;
    uint32 parent;
    uint32 source_index;
    uint32 source_offset;
    uint32 source_record;
    uint32 value;
    uint32 kind;
    uint16 word;

    for (slot = 0x801311B0; slot < 0x801311F0; slot += 4)
    {
        bank = r_u32(slot);
        if (!bank)
            continue;
        uint32 flags = r_u32(bank + 12);
        if ((sint32)flags < 0)
            continue;
        count = flags & 0xFF;
        for (index = 0; index < count; ++index)
        {
            offset = 24 * index;
            record = r_u32(r_u32(slot) + 4) + offset;
            if ((r_u16(record) & 0x1F) == 2)
            {
                parent = sub_800C2FA8(r_s32(record + 20));
                record = r_u32(r_u32(slot) + 4) + offset;
                value = parent ? r_u16(parent + 12) : 99;
                w_u8(record + 3, value);
            }
        }
    }
    for (slot = 0x801311B0; slot < 0x801311F0; slot += 4)
    {
        bank = r_u32(slot);
        if (!bank)
            continue;
        count = r_u8(bank + 12);
        for (index = 0; index < count; ++index)
        {
            offset = 24 * index;
            bank = r_u32(slot);
            record = r_u32(bank + 4) + offset;
            word = r_u16(record);
            kind = word & 0x1F;
            if ((r_u32(bank + 12) & 0x80000000) && (word & 0xFFE0))
            {
                kind = (word & 0x8000) ? 10 : 9;
                w_u32(record + 20, (word >> 11) & 0xF);
                record = r_u32(r_u32(slot) + 4) + offset;
                w_u8(record + 2, (r_u16(record) >> 5) & 0x3F);
            }
            if ((kind - 7 >= 2) && (kind - 9 >= 2))
            {
                bank = r_u32(slot);
                record = r_u32(bank + 4) + offset;
                w_u8(record + 2, r_u32(bank + 8));
            }
            else
            {
                record = r_u32(r_u32(slot) + 4) + offset;
                source_index = r_u8(record + 2);
                if (kind - 7 < 2)
                    parent = sub_800C2EE0(r_s32(record + 20));
                else
                    parent = sub_800C2F28(r_s32(record + 20));
                if (parent)
                {
                    record = r_u32(r_u32(slot) + 4) + offset;
                    w_u8(record + 2, r_u32(parent + 8));
                    source_offset = 24 * source_index;
                    source_record = r_u32(parent + 4) + source_offset;
                    record = r_u32(r_u32(slot) + 4) + offset;
                    value = r_u8(source_record + 3);
                    w_u8(record + 3, value);
                    source_record = r_u32(parent + 4) + source_offset;
                    record = r_u32(r_u32(slot) + 4) + offset;
                    value = r_u8(source_record + 4);
                    w_u8(record + 4, value);
                    source_record = r_u32(parent + 4) + source_offset;
                    record = r_u32(r_u32(slot) + 4) + offset;
                    value = r_u8(source_record + 5);
                    w_u8(record + 5, value);
                    source_record = r_u32(parent + 4) + source_offset;
                    record = r_u32(r_u32(slot) + 4) + offset;
                    value = r_u8(source_record + 6);
                    w_u8(record + 6, value);
                    if (kind == 7 || kind == 9)
                    {
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u8(source_record + 7);
                        w_u8(record + 7, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u8(source_record + 8);
                        w_u8(record + 8, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u8(source_record + 9);
                        w_u8(record + 9, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u16(source_record + 10);
                        w_u16(record + 10, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u8(source_record + 12);
                        w_u8(record + 12, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u16(source_record + 14);
                        w_u16(record + 14, value);
                        source_record = r_u32(parent + 4) + source_offset;
                        record = r_u32(r_u32(slot) + 4) + offset;
                        value = r_u8(source_record + 18);
                        w_u8(record + 18, value);
                    }
                    source_record = r_u32(parent + 4) + source_offset;
                    record = r_u32(r_u32(slot) + 4) + offset;
                    value = r_u16(source_record);
                    if (kind == 9 || kind == 10)
                    {
                        value = (value & 0x1F) | (source_index << 5) | (r_u32(record + 20) << 11);
                        if (kind == 10)
                            value |= 0x8000;
                    }
                    w_u16(record, value);
                }
            }
            bank = r_u32(slot);
            record = r_u32(bank + 4) + offset;
            if ((r_u16(record) & 0x1F) != 2 && !(r_u32(bank + 12) & 0x80000000))
                w_u8(record + 3, r_u8(record + 7));
        }
        if (count)
            bank = r_u32(slot);
        w_u32(bank + 12, r_u32(bank + 12) | 0x80000000);
    }
    return sub_800C2C94(a1, a2);
}

sint32 sub_8004C7B0(sint32 a1, sint32 a2)
{
    uint32 object = (uint32)a1;
    uint32 random, camera, camera_output, particle, mode, mask, base, value, shift;
    uint32 x, y, z, velocity_x, velocity_y, velocity_z;
    sint32 index, remaining = a2, result, numerator, divisor, angle;
    uint32 age_shift;

    FUNCTION_MARKER(0x8004C7B0u, "SCUS_942.40");
    random = sub_800EC8F4();
    age_shift = (random & 1u) + 2u;
    index = (sint16)r_u16(object + 30u);
    value = r_u32(0x801166D0u);
    mask = r_u32(0x8011697Cu);
    w_u8(object + 34u, (uint8)((sint32)value >> 1));
    camera = r_u32(0x80115D84u);
    value = r_u32(0x801166D8u);
    w_u32(object + 4u, mask);
    w_u32(object, value);
    result = sf_model_object_native(camera, &camera_output);
    if (index < 0)
        return result;

    do
    {
        particle = 0x80137740u + 104u * (uint32)index;
        mode = r_u32(0x80116714u);
        if (mode == 1u)
        {
            random = sub_800EC8F4();
            mask = r_u32(0x8011CE68u);
            base = r_u32(0x8011CE48u);
            w_u32(particle, base + (mask & random));
            random = sub_800EC8F4();
            mask = r_u32(0x8011CE6Cu);
            base = r_u32(0x8011CE4Cu);
            w_u32(particle + 4u, base + (mask & random));
            random = sub_800EC8F4();
            mask = r_u32(0x8011CE70u);
            base = r_u32(0x8011CE50u);
            w_u32(particle + 8u, base + (mask & random));
        }
        else if (mode == 0u)
        {
            x = r_u32(0x8011CE48u);
            y = r_u32(0x8011CE4Cu);
            z = r_u32(0x8011CE50u);
            w_u32(particle, x);
            w_u32(particle + 4u, y);
            w_u32(particle + 8u, z);
            w_u32(particle + 12u, r_u32(0x8011CE54u));
        }
        else
        {
            random = sub_800EC8F4();
            mask = r_u32(0x8011CE68u);
            value = r_u32(0x8011CE58u);
            base = r_u32(0x8011CE48u);
            numerator = (sint32)((random & mask) * (value - base));
            divisor = (sint32)mask;
            if (!divisor)
                _break(7u, 0);
            if (divisor == -1 && numerator == (sint32)0x80000000u)
                _break(6u, 0);
            w_u32(particle, base + (uint32)(numerator / divisor));
            random = sub_800EC8F4();
            mask = r_u32(0x8011CE6Cu);
            base = r_u32(0x8011CE4Cu);
            x = r_u32(particle);
            w_u32(particle + 4u, base - (mask & random));
            base = r_u32(0x8011CE48u);
            value = r_u32(0x80116710u);
            value = (x - base) * value;
            base = r_u32(0x8011CE50u);
            w_u32(particle + 8u, base + (uint32)((sint32)value >> 8));
        }

        if (r_u32(0x80116724u))
        {
            random = sub_800EC8F4();
            mask = r_u32(0x80116724u);
            value = r_u32(0x8011CE78u) + ((mask & random) << 8);
            x = (uint32)((sint32)value < 0);
            random = sub_800EC8F4();
            mask = r_u32(0x80116724u);
            base = r_u32(0x8011CE78u);
            shift = (12u - r_u32(0x80116728u)) & 31u;
            value = base + ((mask & random) << 8);
            velocity_x = x ? 0u - (uint32)((sint32)(0u - value) >> shift) : (uint32)((sint32)value >> shift);
            w_u32(particle + 16u, velocity_x);
            random = sub_800EC8F4();
            mask = r_u32(0x80116724u);
            shift = r_u32(0x80116728u) & 31u;
            value = r_u32(0x8011CE7Cu) + ((mask & random) << 8);
            velocity_y = value << shift;
            w_u32(particle + 20u, velocity_y);
            random = sub_800EC8F4();
            mask = r_u32(0x80116724u);
            value = r_u32(0x8011CE80u) + ((mask & random) << 8);
            z = (uint32)((sint32)value < 0);
            random = sub_800EC8F4();
            mask = r_u32(0x80116724u);
            base = r_u32(0x8011CE80u);
            shift = (12u - r_u32(0x80116728u)) & 31u;
            value = base + ((mask & random) << 8);
            velocity_z = z ? 0u - (uint32)((sint32)(0u - value) >> shift) : (uint32)((sint32)value >> shift);
        }
        else
        {
            shift = r_u32(0x80116728u);
            velocity_x = (uint32)((sint32)r_u32(0x8011CE78u) >> ((12u - shift) & 31u));
            w_u32(particle + 16u, velocity_x);
            velocity_y = r_u32(0x8011CE7Cu) << (shift & 31u);
            w_u32(particle + 20u, velocity_y);
            velocity_z = (uint32)((sint32)r_u32(0x8011CE80u) >> ((12u - shift) & 31u));
        }
        w_u32(particle + 24u, velocity_z);
        x = r_u32(particle);
        velocity_x = r_u32(particle + 16u);
        velocity_y = r_u32(particle + 20u);
        velocity_z = r_u32(particle + 24u);
        w_u32(particle, x + velocity_x);
        y = r_u32(particle + 4u);
        z = r_u32(particle + 8u);
        w_u32(particle + 4u, y + (uint32)((sint32)velocity_y >> 12));
        w_u32(particle + 8u, z + velocity_z);
        value = r_u32(0x801166D0u) + (uint32)(remaining >> age_shift);
        w_u16(particle + 36u, (uint16)value);
        mode = r_u32(object + 48u);
        remaining = (sint32)((uint32)remaining - 1u);
        if (mode < 2u)
        {
            w_u32(particle + 32u, r_u32(0x801166D4u));
            random = sub_800EC8F4();
            w_u16(particle + 98u, (uint16)random);
            random = sub_800EC8F4();
            mask = r_u32(0x8011671Cu);
            base = r_u32(0x80116718u);
            value = (mask & random) - (uint32)((sint32)mask >> 1) + base;
            w_u16(particle + 86u, (uint16)value);
            angle = ((sint16)value >> 1) + 2048;
            w_u16(particle + 92u, (uint16)angle);
            random = sub_800EC8F4();
            mask = r_u32(0x80116720u);
            w_u16(particle + 100u, (uint16)((mask & random) - (uint32)((sint32)mask >> 1)));
            value = r_u32(object + 4u);
            base = r_u32(0x801166D4u);
            if (value & 0x8000u)
                sub_800C7C6C(particle + 40u, base, 400, 0, 400, 0, 400, 0);
            else
                sub_800C7C40(particle + 40u, (sint32)base, 400, 400, 400);
        }
        else if (mode == 4u)
        {
            sub_800DE120((sint32)r_u32(0x8010C254u), (sint32)(particle + 40u), 128, 128, 0, 0);
            w_u32(particle + 32u, r_u32(0x801166D4u));
        }
        else if (mode == 2u)
            sub_800C8148(particle + 40u, (sint32)r_u32(0x801166D4u), 400, 400);
        else if (mode == 3u)
        {
            base = r_u32(0x801166D4u);
            w_u32(particle + 32u, base);
            sub_800C811C(particle + 40u, 0, 400, 400, (sint32)base);
        }
        if (mode < 4u)
        {
            sub_800C7BB0((sint32)camera_output, particle + 40u);
        }
        index = (sint16)r_u16(particle + 38u);
        result = index * 2;
    } while (index >= 0);
    return result;
}

sint32 sub_80055F60(uint32 entry_flag)
{
    FUNCTION_MARKER(0x80055F60u, "SCUS_942.40");
    uint32 base, index, object, type, transform, position[3];
    w_u32(0x801166F4u, 0);
    if (entry_flag && r_s16(r_u32(r_u32(0x80116B9Cu) + 24u) + 8u) > 0)
    {
        uint32 allowed = 1;
        if (r_u32(0x80115E80u))
        {
            uint32 mode = r_u32(0x80115FB8u);
            allowed = mode - 12u >= 2u && mode != 18u;
        }
        if (allowed)
        {
            uint32 player_index = r_u32(0x80116AB0u);
            uint32 frame = r_u32(0x80116A88u);
            if (((frame + 4u * player_index) & 31u) == 0)
            {
                if (r_s16(0x80130C88u) == 9)
                    sf_chopper_batch_34.sub_8014AC70(player_index);
                else
                    sf_baseext_batch_14.sub_8014AB64(player_index);
            }
        }
    }
    sub_80067294();
    sub_80055D90();
    if (r_s16(0x801166F0u) > 0)
    {
        base = r_u32(0x80116930u);
        index = 0;
        if (r_u8(base) != 255u)
        {
            do
            {
                uint32 id = r_u8(base + index);
                object = r_u32(0x80116920u) + 52u * id;
                if (r_s16(object + 30u) >= 0)
                {
                    if (r_u8(object + 39u))
                    {
                        if (r_u32(object + 44u) == 8u)
                            sub_80050980(object);
                    }
                    else if (r_s16(object + 22u))
                    {
                        type = r_u32(object + 44u);
                        if (type == 8u)
                        {
                            sint32 source_identity;
                            sint32 particle_index;
                            position[0] = r_s16(object + 8u);
                            source_identity = r_s16(object + 24u);
                            position[1] = r_s16(object + 10u);
                            position[2] = r_s16(object + 12u);
                            particle_index = r_s16(object + 30u);
                            sub_8004BEDC((sint32)object, (sint32)(0x80137740u + 104u * (uint32)particle_index), 0, particle_index);
                            type = r_u32(0x8011CDD8u);
                            --index;
                            if (type)
                                sub_800CD68C(0x8011CDD8u);
                            sf_explosion_native(source_identity, position, 1u);
                        }
                        w_u16(object + 22u, 0);
                    }
                }
                base = r_u32(0x80116930u);
                ++index;
            } while (r_u8(base + index) != 255u);
        }
        if (r_s16(0x80116AE6u))
        {
            if (!r_u32(0x80115E80u))
                sub_800456D0((sint32)r_u32(0x80116B9Cu), 0x8011CE88u);
            else
            {
                uint32 actor = r_u32(0x80116B9Cu);
                uint32 x, y, z, other_x, other_y, other_z;
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 44u);
                x = r_u32(transform + 20u);
                w_u32(0x8011CE88u, x);
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 44u);
                y = r_u32(transform + 24u);
                w_u32(0x8011CE8Cu, y);
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 44u);
                z = r_u32(transform + 28u);
                y = 0u - y;
                w_u32(0x8011CE8Cu, y);
                w_u32(0x8011CE90u, z);
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 20u);
                other_x = r_u32(transform + 20u);
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 20u);
                other_y = r_u32(transform + 24u);
                transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 20u);
                other_z = r_u32(transform + 28u);
                other_y = 0u - other_y;
                w_u32(0x8011CE88u, x + (x - other_x));
                w_u32(0x8011CE90u, z + (z - other_z));
                w_u32(0x8011CE8Cu, y - 64u);
            }
            sub_800DC8AC(r_u32(0x8011CE04u), 0, 0x8011CE98u);
        }
        {
            uint32 actor = r_u32(0x80116AB0u);
            sint32 height = r_s32(r_u32(r_u32(r_u32(0x80115CCCu) + 76u * actor + 52u) + 12u) + 300u);
            if (height >= -31999)
                w_u16(0x80116B58u, height);
        }
        object = r_u32(0x8013C730u);
        if (r_u16(object + 6u) & 1u)
            object = 0x8013C730u;
        else
            object = r_u32(0x80115D84u);
        sub_80018430(object, 0x801166F8u);
        index = 0;
        base = r_u32(0x80115D84u);
        position[0] = r_s16(r_u32(r_u32(base)) + 4u);
        position[1] = r_s16(r_u32(r_u32(base)) + 10u);
        position[1] = 0u - position[1];
        transform = r_u32(r_u32(base));
        object = r_u32(0x801166F8u);
        position[2] = r_s16(transform + 16u);
        w_u16(0x8011670Cu, (sint32)position[1] < 0 ? 0u - position[1] : position[1]);
        sub_800C8D98((sint32)object);
        base = r_u32(0x80116930u);
        if (r_u8(base) != 255u)
        {
            do
            {
                uint32 id;
                uint8 countdown;
                base = r_u32(0x80116930u);
                id = r_u8(base + index);
                object = r_u32(0x80116920u) + 52u * id;
                if (r_s16(object + 30u) >= 0)
                {
                    countdown = r_u8(object + 39u);
                    if (!countdown)
                        sub_80055D14(object);
                    else
                        w_u8(object + 39u, countdown - 1u);
                }
                base = r_u32(0x80116930u);
                if (id == r_u8(base + index))
                    ++index;
            } while (r_u8(base + index) != 255u);
        }
        object = r_u32(0x801166F4u);
        if (object)
            sub_8006BC98(2, 23, 0, (sint32)object);
    }
    return sub_80015364(16, 4, 65534, 65534, 0, 0, 0, 0);
}

static sint32 sf_polygon_point_values(uint32 point, uint32 polygon, sint32 tolerance, const uint32 *native_point, const uint8 *native_vertices)
{
    uint32 normal = r_u32(polygon + 8);
    sint32 count = r_s32(polygon);
    sint32 nx = r_s16(normal);
    sint32 nz = r_s16(normal + 4);
    sint32 ax = nx < 0 ? -nx : nx;
    sint32 ny = r_s16(normal + 2);
    sint32 az = nz < 0 ? -nz : nz;
    sint32 ay = ny < 0 ? -ny : ny;
    uint32 first_axis, second_axis, first_point, second_point;
    sint32 projected[4][2];
    sint32 index;

    if (count > 4)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid polygon vertex count %d in 80078254\n", count));
        abort();
    }
    if (ax >= ay && ax >= az)
    {
        sint32 negative = r_s16(normal) < 0;
        first_axis = negative ? 2 : 4;
        second_axis = negative ? 4 : 2;
    }
    else if (ay >= az)
    {
        sint32 negative = r_s16(normal + 2) < 0;
        first_axis = negative ? 4 : 0;
        second_axis = negative ? 0 : 4;
    }
    else
    {
        sint32 negative = r_s16(normal + 4) < 0;
        first_axis = negative ? 0 : 2;
        second_axis = negative ? 2 : 0;
    }
    first_point = native_point ? native_point[first_axis / 2] : r_u32(point + 2 * first_axis);
    second_point = native_point ? native_point[second_axis / 2] : r_u32(point + 2 * second_axis);
    for (index = 0; index < count; ++index)
    {
        uint32 slot = polygon + 20 + 4 * (uint32)index;
        if (native_vertices)
        {
            sint16 component;
            memcpy(&component, native_vertices + 8u * (uint32)index + first_axis, sizeof(component));
            projected[index][0] = component;
            memcpy(&component, native_vertices + 8u * (uint32)index + second_axis, sizeof(component));
            projected[index][1] = component;
        }
        else
        {
            projected[index][0] = r_s16(r_u32(slot) + first_axis);
            projected[index][1] = r_s16(r_u32(slot) + second_axis);
        }
    }
    for (index = 0; index < count; ++index)
    {
        sint32 next = index + 1 == count ? 0 : index + 1;
        uint32 edge[3];
        sint32 length;
        uint32 first_delta, second_delta, dot, limit;
        edge[0] = (uint32)projected[index][1] - (uint32)projected[next][1];
        edge[1] = 0;
        edge[2] = (uint32)projected[next][0] - (uint32)projected[index][0];
        if (!r_u8(0x80116061))
        {
            sf_vector_length_native(edge, &length);
            if (length <= 0)
                length = 1;
        }
        else
        {
            sint32 x = (sint32)edge[0];
            sint32 z = (sint32)edge[2];
            sint32 abs_x = x < 0 ? -x : x;
            sint32 abs_z = z < 0 ? -z : z;
            sint32 sum = abs_x + abs_z;
            sint32 difference = abs_x >= abs_z ? abs_x - abs_z : abs_z - abs_x;
            sint32 half = sum >> 1;
            sint32 quarter = sum >> 2;
            if (difference < half)
                length = sum - quarter;
            else if (half + quarter >= difference)
                length = sum - (sum >> 3);
            else
                length = sum;
            if (length < 2)
                length = 1;
        }
        first_delta = first_point - (uint32)projected[index][0];
        second_delta = second_point - (uint32)projected[index][1];
        dot = first_delta * edge[0] + second_delta * edge[2];
        limit = (uint32)tolerance * (uint32)length;
        if ((sint32)limit < (sint32)dot)
            return 0;
    }
    return 1;
}

sint32 sub_80078254(uint32 point, uint32 polygon, sint32 tolerance)
{
    FUNCTION_MARKER(0x80078254, "SCUS_942.40");
    return sf_polygon_point_values(point, polygon, tolerance, NULL, NULL);
}

static sint32 sf_78724_shift12(sint32 value)
{
    if (value < 0)
    {
        sint32 magnitude = (sint32)(0u - (uint32)value);
        return (sint32)(0u - (uint32)(magnitude >> 12));
    }
    return value >> 12;
}

static uint32 sf_triangle_contact_values(uint32 ray, uint32 descriptor, uint32 position, uint32 normal, uint8 *native_vertices, uint32 *native_position, uint32 *native_normal, const uint32 *native_ray)
{
    uint32 edge1[3];
    uint32 edge2[3];
    uint32 index = 0u;
    uint32 slot = descriptor;
    uint32 result = 0u;
    uint32 sum = 0u;
    sint32 denominator;
    if (r_s32(descriptor) > 0)
    {
        do
        {
            sint32 count;
            if (native_vertices)
            {
                uint16 y;
                memcpy(&y, native_vertices + 8u * index + 2u, sizeof(y));
                y = (uint16)(0u - y);
                memcpy(native_vertices + 8u * index + 2u, &y, sizeof(y));
            }
            else
            {
                uint32 vertex = r_u32(slot + 20u);
                uint32 y = r_u16(vertex + 2u);
                w_u16(vertex + 2u, (uint16)(0u - y));
            }
            count = r_s32(descriptor);
            ++index;
            slot += 4u;
            if ((sint32)index >= count)
                break;
        } while (1);
    }
    for (index = 0u; index < 3u; ++index)
    {
        sint32 a, b;
        if (native_vertices)
        {
            sint16 component;
            memcpy(&component, native_vertices + 16u + 2u * index, sizeof(component));
            a = component;
            memcpy(&component, native_vertices + 8u + 2u * index, sizeof(component));
            b = component;
        }
        else
        {
            uint32 first = r_u32(descriptor + 28u);
            uint32 second = r_u32(descriptor + 24u);
            a = r_s16(first + 2u * index);
            b = r_s16(second + 2u * index);
        }
        edge1[index] = (uint32)a - (uint32)b;
    }
    for (index = 0u; index < 3u; ++index)
    {
        sint32 a, b;
        if (native_vertices)
        {
            sint16 component;
            memcpy(&component, native_vertices + 0u + 2u * index, sizeof(component));
            a = component;
            memcpy(&component, native_vertices + 8u + 2u * index, sizeof(component));
            b = component;
        }
        else
        {
            uint32 first = r_u32(descriptor + 20u);
            uint32 second = r_u32(descriptor + 24u);
            a = r_s16(first + 2u * index);
            b = r_s16(second + 2u * index);
        }
        edge2[index] = (uint32)a - (uint32)b;
    }
    if (native_normal)
    {
        sint32 first[3], second[3], cross[3];
        for (index = 0u; index < 3u; ++index)
        {
            first[index] = (sint32)edge1[index];
            second[index] = (sint32)edge2[index];
        }
        sf_outer_product0_native(first, second, cross);
        for (index = 0u; index < 3u; ++index)
            native_normal[index] = (uint32)cross[index];
        sf_triangle_normalize_native(native_normal);
    }
    else
    {
        sf_cross_native_guest(edge1, edge2, normal);
        sub_80077A18(normal, normal);
    }
    for (index = 0u; index < 3u; ++index)
    {
        uint32 output = r_u32(descriptor + 8u);
        uint32 component = (native_normal ? native_normal[index] : r_u32(normal + 4u * index));
        w_u16(output + 2u * index, (uint16)component);
    }
    for (index = 0u; index < 3u; ++index)
    {
        uint32 direction = (native_ray ? native_ray[4u + index] : r_u32(ray + 16u + 4u * index));
        uint32 component = (native_normal ? native_normal[index] : r_u32(normal + 4u * index));
        sum += direction * component;
    }
    denominator = sf_78724_shift12((sint32)sum);
    if (denominator)
    {
        uint32 point[3];
        uint32 displacement[3];
        sint32 scaled[3];
        sint32 numerator;
        for (index = 0u; index < 3u; ++index)
        {
            if (native_vertices)
            {
                sint16 component;
                memcpy(&component, native_vertices + 8u + 2u * index, sizeof(component));
                point[index] = (uint32)(sint32)component;
            }
            else
                point[index] = (uint32)r_s16(r_u32(descriptor + 24u) + 2u * index);
        }
        for (index = 0u; index < 3u; ++index)
            displacement[index] = point[index] - (native_ray ? native_ray[index] : r_u32(ray + 4u * index));
        sum = 0u;
        for (index = 0u; index < 3u; ++index)
            sum += displacement[index] * (native_normal ? native_normal[index] : r_u32(normal + 4u * index));
        numerator = sf_78724_shift12((sint32)sum);
        for (index = 0u; index < 3u; ++index)
            scaled[index] = sub_800C6D90((native_ray ? (sint32)native_ray[4u + index] : r_s32(ray + 16u + 4u * index)), denominator);
        for (index = 0u; index < 3u; ++index)
            scaled[index] = sub_800C6D4C(scaled[index], numerator);
        for (index = 0u; index < 3u; ++index)
        {
            uint32 value = (native_ray ? native_ray[index] : r_u32(ray + 4u * index)) + (uint32)scaled[index];
            if (native_position)
                native_position[index] = value;
            else
                w_u32(position + 4u * index, value);
        }
    }
    else
    {
        uint32 words[4];
        for (index = 0u; index < 4u; ++index)
            words[index] = (native_ray ? native_ray[index] : r_u32(ray + 4u * index));
        for (index = 0u; index < 4u; ++index)
        {
            if (native_position)
                native_position[index] = words[index];
            else
                w_u32(position + 4u * index, words[index]);
        }
        result = 1u;
    }
    if (!result)
    {
        sint32 tolerance = 4;
        if (r_u8(0x80116062u))
        {
            sint32 direction[3];
            sint32 alignment;
            uint32 dot = 0u;
            if (native_ray)
            {
                for (index = 0u; index < 3u; ++index)
                    direction[index] = (sint32)native_ray[4u + index];
                sf_vector_normalize_native(direction);
            }
            else
                sf_vector_normalize_guest_output_native(ray + 16u, direction);
            for (index = 0u; index < 3u; ++index)
                dot += (uint32)sub_800C6D4C(direction[index], (native_normal ? (sint32)native_normal[index] : r_s32(normal + 4u * index)));
            alignment = (sint32)dot;
            if (alignment < 0)
                alignment = (sint32)(0u - dot);
            if (alignment <= 0)
                alignment = 0;
            else if (alignment >= 4097)
                alignment = 4096;
            tolerance += (27 * (4096 - alignment)) >> 12;
        }
        result = (uint8)sf_polygon_point_values(position, descriptor, tolerance, native_position, native_vertices) != 1u;
    }
    index = 0u;
    slot = descriptor;
    if (r_s32(descriptor) > 0)
    {
        do
        {
            sint32 count;
            if (native_vertices)
            {
                uint16 y;
                memcpy(&y, native_vertices + 8u * index + 2u, sizeof(y));
                y = (uint16)(0u - y);
                memcpy(native_vertices + 8u * index + 2u, &y, sizeof(y));
            }
            else
            {
                uint32 vertex = r_u32(slot + 20u);
                uint32 y = r_u16(vertex + 2u);
                w_u16(vertex + 2u, (uint16)(0u - y));
            }
            count = r_s32(descriptor);
            ++index;
            slot += 4u;
            if ((sint32)index >= count)
                break;
        } while (1);
    }
    slot = r_u32(descriptor + 8u);
    w_u16(slot + 2u, (uint16)(0u - r_u16(slot + 2u)));
    return result;
}

uint32 sub_80078724(uint32 ray, uint32 descriptor, uint32 position, uint32 normal)
{
    FUNCTION_MARKER(0x80078724u, "SCUS_942.40");
    return sf_triangle_contact_values(ray, descriptor, position, normal, NULL, NULL, NULL, NULL);
}

uint32 sf_triangle_contact_native(uint32 ray, uint8 vertices[24], uint32 position[4], uint32 normal[3])
{
    return sf_triangle_contact_values(ray, 0x80128E20u, 0, 0, vertices, position, normal, NULL);
}

uint32 sf_triangle_contact_ray_native(const uint32 ray[8], uint32 descriptor, uint32 position, uint32 normal)
{
    return sf_triangle_contact_values(0, descriptor, position, normal, NULL, NULL, NULL, ray);
}

static uint8 sf_door_has_resource(uint32 event_index, uint32 *record_root)
{
    uint32 row, model_index, descriptor;
    *record_root = r_u32(0x80115CCC);
    row = *record_root + 76 * event_index;
    model_index = r_u32(row);
    descriptor = r_u32(0x80116B98) + 20 * model_index;
    return r_u8(r_u32(descriptor + 4));
}

static uint32 sf_event_80090D88_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 index, code, root, row, actor, value, destination, matrix, position[3], player[4], result, args[1];
    sint32 identity;
    index = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    code = (local_event ? local_event->kind : r_u16(event));
    root = r_u32(0x80115CCC);
    actor = r_u32(root + 76 * index + 52);
    if (code - 2 >= 41)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            args[0] = actor;
            return sf_draft_call(0x80150148, 1, args);
        case 5:
            result = sf_door_has_resource((local_event ? (uint32)local_event->owner : r_u32(event + 8)), &root);
            if (!result)
                return result;
            sub_80073DF8(actor);
            return sub_80073DD8(actor);
        case 6:
            result = sf_door_has_resource((local_event ? (uint32)local_event->owner : r_u32(event + 8)), &root);
            if (!result)
                return result;
            sub_80073CD8(actor, 1, 0, 0);
            return sub_80073D88(actor, 1, 0, 1, 0);
        case 18:
            result = r_u8(actor) & 32;
            if (result)
                return result;
            if (sf_door_has_resource((local_event ? (uint32)local_event->owner : r_u32(event + 8)), &root))
            {
                position[0] = r_u32(r_u32(r_u32(actor + 8) + 12) + 20);
                position[1] = r_u32(r_u32(r_u32(actor + 8) + 12) + 24);
                position[2] = r_u32(r_u32(r_u32(actor + 8) + 12) + 28);
                position[1] = 0 - position[1];
            }
            else
            {
                identity = r_s16(actor + 2);
                row = root + 76 * (uint32)identity;
                position[0] = r_u32(row + 24);
                position[1] = r_u32(row + 28);
                position[2] = r_u32(row + 32);
            }
            matrix = r_u32(r_u32(0x80116B9C) + 12);
            player[0] = r_u32(matrix + 268);
            player[1] = r_u32(matrix + 272);
            player[2] = r_u32(matrix + 276);
            player[3] = r_u32(matrix + 280);
            value = player[1] + 105;
            identity = r_s16(actor + 2);
            index = r_u32(0x80116AB0);
            sub_80015364((sint32)position[1] < (sint32)value ? 22 : 23, 4, identity, index, 0, 0, 0, 0);
            return sub_8008C928(actor, r_u8(actor + 1));
        case 19:
            result = r_u8(actor) & 32;
            if (result)
                return result;
            sub_8008C464(r_s16(actor + 2));
            identity = r_s16(actor + 2);
            index = r_u32(0x80116AB0);
            return sub_80015364(25, 4, identity, index, 0, 0, 0, 0);
        case 22:
        case 23:
        case 39:
            result = r_u8(actor) & 32;
            if (result)
                return result;
            index = (local_event ? (uint32)local_event->subject : r_u32(event + 4));
            result = r_u32(0x80116AB0);
            if (index != result)
                return result;
            if (!(sub_8008CF8C(1) & 0xFF))
                return 23;
            return sub_80090CDC((local_event ? local_event->kind : r_u16(event)) == 23 ? 65 : 36);
        case 41:
            destination = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            result = r_u8(actor);
            w_u32(destination, result);
            return result;
        case 42:
            destination = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            value = restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32(destination);
            w_u8(actor, value);
            if (!(value & 32))
                return 0;
            result = sf_door_has_resource((local_event ? (uint32)local_event->owner : r_u32(event + 8)), &root);
            if (!result)
                return result;
            matrix = r_u32(actor + 8);
            result = r_u8(matrix + 10) & 8;
            if (result)
                return sub_800D8F60(matrix);
            return result;
        default:
            return 0x80091208;
    }
}

uint32 sub_80090D88(uint32 event)
{
    FUNCTION_MARKER(0x80090D88, "SCUS_942.40");
    return sf_event_80090D88_values(event, NULL, NULL);
}

uint32 sf_event_80090D88_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_80090D88_values(0, event, restore);
}

static uint32 sf_event_8008DE28_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 identity, table, actor, row, types, code, flags, result, model, callback, text;
    uint32 args[2], allowed, sound;
    sint32 current, type, health;
    identity = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    table = r_u32(0x80115CCC);
    actor = r_u32(table + 76 * identity + 52);
    current = r_s16(actor + 2);
    type = 666;
    if (current != 666)
    {
        row = r_u32(table + 76 * (uint32)current);
        types = r_u32(0x80116B98);
        type = r_s16(types + 20 * row);
    }
    code = (local_event ? local_event->kind : r_u16(event));
    if (code - 2 >= 44)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            args[0] = actor;
            args[1] = type;
            return sf_draft_call(0x8014EE38, 2, args);
        case 5:
            w_u8(actor, r_u8(actor) & 0xBF);
            sub_80073DF8(actor);
            result = r_u8(actor) & 1;
            if (result)
                return result;
            return sub_80073DD8(actor);
        case 6:
            w_u8(actor, r_u8(actor) | 64);
            sub_80073CD8(actor, 1, 0, 0);
            result = r_u8(actor) & 1;
            if (result)
                return result;
            return sub_80073D88(actor, 1, 0, 1, 1);
        case 13:
            goto health_update;
        case 18:
            result = r_u32(actor) & 0xA0;
            if (result)
                return result;
            sub_8008C358(r_s16(actor + 2), 1);
            result = r_u8(actor) & 8;
            if (result)
                return result;
            current = r_s16(actor + 2);
            identity = r_u32(0x80116AB0);
            return sub_80015364(21, 4, current, identity, 0, 0, 0, 0);
        case 19:
            result = r_u8(actor) & 32;
            if (result)
                return result;
            goto remove_message;
        case 20:
        case 27:
            flags = r_u8(actor);
            result = flags & 0xEF;
            if (flags & 16)
                w_u8(actor, result);
            return result;
        case 21:
        case 39:
            flags = r_u8(actor);
            if (flags & 16)
            {
                callback = r_u32(0x8011638C);
                if (!callback)
                    return 0;
                args[0] = r_s16(actor + 2);
                args[1] = type;
                text = sf_draft_call(callback, 2, args);
                if (!text)
                    return 0;
                return sub_80085D04(text, 0);
            }
            if (flags & 32)
                return flags & 128;
            if ((flags & 128) && r_s16(0x80130C88) == 8)
                return 8;
            w_u8(actor, flags | 32);
            callback = r_u32(0x80116398);
            allowed = 1;
            if (callback)
            {
                args[0] = r_s16(actor + 2);
                args[1] = type;
                allowed = sf_draft_call(callback, 2, args);
            }
            sound = (sub_800EC8F4() & 1) ? 33 : 34;
            sub_8006BC98(2, sound, actor, 0);
            if ((allowed & 0xFF) == 1)
                sub_8002A890(r_s16(actor + 2), 21, 3);
            return sub_8008CA44(r_s16(actor + 2));
        case 41:
            row = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            result = r_u8(actor);
            w_u32(row, result);
            return result;
        case 42:
            row = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            flags = restore ? sf_event_restore_read_native(restore, 0, 4) : r_u32(row);
            w_u8(actor, flags);
        health_update:
            health = r_s16(r_u32(actor + 24) + 8);
            if (health > 0)
                return health;
            flags = r_u8(actor);
            if (flags & 128)
            {
                model = r_u32(actor + 8);
                result = r_u8(model + 10) & 8;
                if (result)
                    return sub_800D8F60(model);
                return result;
            }
            w_u8(actor, flags | 128);
            (void)(local_event ? (uint32)local_event->subject : r_u32(event + 4));
            sub_8002DE00(actor);
            result = sub_8008BEA0(r_s16(actor + 2)) & 0xFF;
            if (!result)
                return result;
        remove_message:
            sub_8008C464(r_s16(actor + 2));
            result = r_u8(actor) & 8;
            if (result)
                return result;
            current = r_s16(actor + 2);
            identity = r_u32(0x80116AB0);
            return sub_80015364(25, 3, current, identity, 0, 0, 0, 0);
        case 45:
            callback = r_u32(0x80115E68);
            if (!callback)
                return 0x8008E1D0;
            result = r_u8(actor) & 32;
            if (!result)
                return result;
            args[0] = r_s16(actor + 2);
            args[1] = type;
            return sf_draft_call(callback, 2, args);
        default:
            return 0x8008E214;
    }
}

uint32 sub_8008DE28(uint32 event)
{
    FUNCTION_MARKER(0x8008DE28, "SCUS_942.40");
    return sf_event_8008DE28_values(event, NULL, NULL);
}

uint32 sf_event_8008DE28_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    return sf_event_8008DE28_values(0, event, restore);
}

sint32 sub_80021B68(uint32 identity_bits, uint32 event, sint32 third)
{
    FUNCTION_MARKER(0x80021B68u, "SCUS_942.40");
    sint32 identity = (sint16)identity_bits;
    uint32 table = r_u32(0x80115CCCu);
    uint32 row = table + 76u * (uint32)identity;
    sint32 selected = r_s32(0x80116AB0u);
    uint32 actor = r_u32(row + 52u);
    if (identity != selected)
        return (sint32)row;
    sub_80016F90(1);
    uint32 body = r_u32(actor + 12u);
    uint32 base[3];
    base[0] = r_u32(body);
    base[1] = r_u32(body + 4u);
    base[2] = r_u32(body + 8u);
    (void)r_u32(body + 12u);
    sint32 direction[3];
    direction[0] = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 4u);
    sint32 coefficient_y = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 10u);
    direction[2] = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 16u);
    direction[1] = -coefficient_y;
    if (event == 17u && ((uint32)randPSX() & 1u))
    {
        direction[0] = -direction[0];
        direction[2] = -direction[2];
    }
    sint32 tangent_x = direction[2] / 2;
    sint32 tangent_z = -direction[0] / 2;
    if ((uint32)randPSX() & 1u)
    {
        direction[0] += tangent_x;
        direction[2] += tangent_z;
    }
    else
    {
        direction[0] -= tangent_x;
        direction[2] -= tangent_z;
    }
    sf_vector_normalize_native(direction);
    uint32 mode = 0u;
    uint8 flag = 0u;
    /* authorized repair: define only words left unproduced by the original */
    uint32 position[4] = {0};
    uint32 delta[4] = {0};
    if (event == 20u)
    {
        sub_80024284((sint16)identity);
        mode = r_u32(0x801191ECu) != 12u ? 9u : 0u;
    }
    else if (event == 19u)
        mode = 9u;
    else if ((event >= 15u && event <= 18u) || event == 77u || event == 81u || event == 96u)
    {
        uint32 choice = (uint32)randPSX() & 1u;
        mode = choice || event == 96u ? 2u : 9u;
        if (mode == 2u)
        {
            flag = 1u;
            sint32 scale = event == 96u ? 0 : 320;
            uint32 x = (uint32)sub_800C6D4C(direction[0], scale);
            uint32 y = (uint32)sub_800C6D4C(direction[1], scale);
            uint32 z = (uint32)sub_800C6D4C(direction[2], scale);
            position[0] = x + base[0];
            position[2] = z + base[2];
            position[1] = y + base[1];
            if (event == 96u)
                position[1] += 624u;
            delta[0] = base[0] - position[0];
            delta[2] = base[2] - position[2];
            delta[1] = base[1] - position[1];
        }
    }
    if (mode)
        sf_camera_mode_vectors_native(1u, mode, actor, 0u, position, delta, 0x80118438u, flag);
    if (event == 96u)
        sub_80020224(0u);
    if ((uint8)sub_8006C180())
        return sub_8006C7CC();
    uint32 sound = r_u32(0x80116B4Cu);
    if (sound != 0xFFFFFFFFu)
        return sub_8006C620((sint32)sound, 0, 1);
    if (event == 20u)
        return sub_8006CB54(0x80103E7Cu);
    if (event == 18u)
        return sub_8006CB54(0x80103EC0u);
    if (event != 19u)
        return sub_8006CB54(0x80103E38u);
    return 19;
}

sint32 sub_80032C24(sint16 identity)
{
    FUNCTION_MARKER(0x80032C24, "SCUS_942.40");
    uint32 objects, actor, target = 0, control, flags, model, camera, selected;
    uint32 position[4], index;
    uint16 matrix[9];
    sint32 linked, direction[3];
    uint8 kind;
    objects = r_u32(0x80115CCC);
    actor = r_u32(objects + 76 * (uint32)(sint32)identity + 52);
    linked = r_s16(actor + 2);
    kind = r_u8(objects + 76 * (uint32)linked + 36);
    if (kind == 18)
        return 18;
    if (kind == 21 && !r_u32(0x8012F9B8))
        return 0;
    control = r_u32(actor + 20);
    linked = r_s16(control);
    if (linked >= 0)
    {
        objects = r_u32(0x80115CCC);
        flags = r_u32(r_u32(actor + 16));
        target = r_u32(objects + 76 * (uint32)linked + 52);
        if (!(flags & 0x200) && !r_u32(0x8012F9B8))
            goto check_target;
    }
    if (r_u8(0x80116B7C))
    {
        control = r_u32(actor + 20);
        if (r_s16(control) >= 0 && (r_u32(control + 4) & 8))
            goto check_target;
    }
    goto produce;

check_target:
    if ((uint32)r_u8(target + 34) - 1 < 2)
    {
        model = r_u32(target + 8);
        if (!(r_u32(r_u32(model + 16) + 40) & 0x400000))
            goto produce;
        if (r_u8(model + 8) & 0x10)
            goto produce;
        if (!r_u32(target + 12))
            goto produce;
    }
    if (!r_u32(target + 20))
        goto produce;
    if (!r_u32(target + 12))
        goto produce;
    return sub_8007E848(actor, 0, 0, 0);

produce:
    flags = r_u32(r_u32(actor + 16)) & 0x300;
    if (flags != 0x100)
        return (sint32)flags;
    linked = r_s16(actor + 2);
    selected = r_u32(0x801169D4);
    if ((uint32)linked == selected && actor == (uint32)sub_80020714() && ((uint8)sub_8001C960(0) || (uint8)sub_8001C960(2)))
    {
        camera = r_u32(0x80115D84);
        for (index = 0; index < 9; ++index)
        {
            matrix[index] = r_u16(r_u32(r_u32(camera)) + 2 * index);
            if (index & 1)
                matrix[index] = (uint16)(0 - matrix[index]);
        }
        direction[0] = -(sint32)(sint16)matrix[6];
        direction[1] = 0;
        direction[2] = (sint16)matrix[0];
    }
    else
    {
        direction[0] = r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
        direction[1] = r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
        direction[2] = r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
        direction[1] = -direction[1];
        if (direction[1])
        {
            direction[1] = 0;
            sf_vector_normalize_native(direction);
        }
    }
    position[0] = sub_800C6D4C(direction[0], 655360);
    position[1] = sub_800C6D4C(direction[1], 655360);
    position[2] = sub_800C6D4C(direction[2], 655360);
    position[0] += r_u32(r_u32(actor + 12));
    position[1] += r_u32(r_u32(actor + 12) + 4);
    position[2] += r_u32(r_u32(actor + 12) + 8);
    // define the originally unproduced queued coordinate word
    position[3] = 0;
    return sf_aim_position_native(actor, position, 1, 0);
}
