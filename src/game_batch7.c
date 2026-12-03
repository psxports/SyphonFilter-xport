#include "game_draft.h"
#include "batch.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve external dependency signatures */
uint32 sub_8001D1F0(uint8 enabled, uint32 entity, uint32 other, uint8 flag);
uint32 sub_80020BC0(uint32 entity);
uint32 sub_80020F48(uint32 source, uint32 follower);
uint32 sub_8002D224(sint32 entity);
uint32 sub_80040BA8(sint32 mode);
uint32 sub_80040E7C(void);
uint32 sub_80040F04(uint32 phase);
uint32 sub_8006C9D4(sint32 mode, sint32 entity_index);
uint32 sub_80088E58(uint32 unused, uint32 owner, uint32 bounds, uint8 force);
uint32 sub_8008C5E0();
void sub_8008C6A4(void);

static uint32 sf_side_panel_point(uint32 x, uint32 y)
{
    return (x & 0xFFFF) | (y << 16);
}

sint32 sub_800426A0(uint32 enabled)
{
    uint32 resource, phase, index, packet, owner, value, half, first, second;
    uint32 scale, speed, point;
    sint32 positive_y, negative_y, positive_tip, negative_tip, y, edge_y, tip_y;
    sint32 x_edge, x_inner, x_outer, x_tip, x_axis, row, coordinate, x5, x8;
    sint32 top_y, odd_y, even_y, bar_y, gap;
    uint8 active = (uint8)enabled, flags;
    FUNCTION_MARKER(0x800426A0, "SCUS_942.40");
    resource = sub_80039F60(46);
    if (r_s32(0x8010C370) < 0)
    {
        if (r_u32(0x80115F44))
            goto occupied;
        for (index = 0; index < 2; ++index)
            if (r_u32(0x8011C840 + 28 * index))
                goto occupied;
        for (index = 0; index < 18; ++index)
            if (r_u32(0x8011C138 + 24 * index))
                goto occupied;
        for (index = 0; index < 16; ++index)
            if (r_u32(0x8011C498 + 36 * index))
                goto occupied;
    }
    if (!(uint8)sub_80040B50(active, 0x8010C370))
        return 0;
    phase = r_u32(0x8010C370);
    if (!active && (sint32)phase < 0)
    {
        sub_80040E7C();
        for (index = 0; index < 2; ++index)
            sub_800C7BF8(r_s32(0x80116998), 0x8011C840 + 28 * index);
        for (index = 0; index < 18; ++index)
            sub_800C7BF8(r_s32(0x80116998), 0x8011C138 + 24 * index);
        for (index = 0; index < 16; ++index)
            sub_800C7BF8(r_s32(0x80116998), 0x8011C498 + 36 * index);
        for (index = 0; index < 5; ++index)
            sub_800C7B68(r_s32(0x80116998), (sint32)(resource + 44 * index));
        sub_800CFD84(r_u32(r_u32(0x80115D84)));
        sub_8003CA74(0x503028, 0xE77E6B, 0xD0D0D0);
        w_u32(0x80115F24, 5);
        for (index = 25; index < 28; ++index)
        {
            packet = sub_80039F60((sint32)index);
            w_u8(packet + 22, 128);
            w_u8(packet + 21, 128);
            w_u8(packet + 20, 128);
        }
        for (index = 0; index < 4; ++index)
        {
            packet = 0x8011B87C + 24 * index;
            w_u32(packet + 4, 0x40E77E6B);
            flags = r_u8(packet + 7);
            w_u8(packet + 7, flags | 2);
        }
        return 0;
    }
    if (active && !phase)
    {
        sub_80040BA8(r_s32(0x80115F3C));
        w_u16(resource + 68, 0xFFFF);
        half = (r_u16(resource + 140) >> 1) + 0xFFFF;
        first = r_u16(resource + 8);
        second = r_u16(resource + 96);
        w_u16(resource + 24, (uint16)first);
        first = r_u16(resource + 140) >> 1;
        value = r_u16(resource + 140) >> 1;
        w_u16(resource + 112, (uint16)(second + half));
        w_u16(resource + 156, (uint16)(first - 1));
        w_u16(resource + 200, (uint16)(1 - value));
        for (index = 0; index < 5; ++index)
        {
            packet = resource + 44 * index;
            w_u8(packet + 22, 32);
            w_u8(packet + 21, 32);
            w_u8(packet + 20, 32);
            owner = r_u32(0x80116998);
            w_u16(packet + 6, 0);
            w_u16(packet + 4, 0);
            value = (uint32)sub_800DE5E0(owner + 144, (sint32)packet);
            w_u32(packet + 40, value);
        }
        for (index = 0; index < 16; ++index)
        {
            packet = 0x8011C498 + 36 * index;
            w_u32(packet + 12, 0x28106010);
            flags = r_u8(packet + 15);
            w_u8(packet + 15, flags | 2);
            sub_800C7BB0(r_s32(0x80116998), packet);
        }
        sub_80040FDC((sint32)0x8011C138, 18, 0x106010, 1);
        for (index = 0; index < 2; ++index)
        {
            packet = 0x8011C840 + 28 * index;
            flags = r_u8(packet + 15);
            w_u8(packet + 15, flags | 2);
            sub_800C7BB0(r_s32(0x80116998), packet);
        }
        sub_800CFC9C(r_u32(r_u32(0x80115D84)), 0);
        sub_8003CA74(0x285030, 0x40FF40, 0x20D020);
        w_u32(0x80115F24, 5);
        for (index = 25; index < 28; ++index)
        {
            packet = sub_80039F60((sint32)index);
            w_u8(packet + 22, 32);
            w_u8(packet + 20, 32);
            w_u8(packet + 21, 160);
        }
    }
    scale = (uint32)((sint32)(phase << 12) / 12);
    positive_y = (sint32)(50 * phase) / 12;
    negative_y = (sint32)(0 - 50 * phase) / 12;
    positive_tip = (sint32)(31 * phase) / 12;
    negative_tip = (sint32)(0 - 31 * phase) / 12;
    w_u16(resource + 72, (uint16)scale);
    w_u16(resource + 28, (uint16)scale);
    w_u16(resource + 206, (uint16)scale);
    w_u16(resource + 162, (uint16)scale);
    w_u16(resource + 118, (uint16)scale);
    for (index = 0; index < 2; ++index)
    {
        y = index ? positive_y : negative_y;
        edge_y = y + (index ? 2 : -2);
        tip_y = index ? positive_tip : negative_tip;
        x_edge = index ? 140 : -140;
        x_inner = index ? 137 : -137;
        x_outer = index ? 155 : -155;
        x_axis = index ? -1 : 1;
        x_tip = index ? 2 : -2;
        packet = 0x8011C498 + 144 * index;
        w_u32(packet + 16, sf_side_panel_point((uint32)x_axis, (uint32)y));
        point = sf_side_panel_point((uint32)x_edge, (uint32)y);
        w_u32(packet + 64, point);
        w_u32(packet + 20, point);
        w_u32(packet + 24, sf_side_panel_point((uint32)x_axis, (uint32)edge_y));
        w_u32(packet + 28, sf_side_panel_point((uint32)x_edge, (uint32)edge_y));
        w_u32(packet + 60, sf_side_panel_point((uint32)x_inner, (uint32)y));
        w_u32(packet + 56, sf_side_panel_point((uint32)x_edge, 0 - (uint32)y));
        w_u32(packet + 88, sf_side_panel_point((uint32)x_inner, 0 - (uint32)edge_y));
        w_u32(packet + 100, sf_side_panel_point((uint32)x_outer, 0 - (uint32)y));
        w_u32(packet + 92, sf_side_panel_point((uint32)x_outer, 0 - (uint32)edge_y));
        w_u32(packet + 124, sf_side_panel_point((uint32)x_tip, (uint32)tip_y));
        w_u32(packet + 128, sf_side_panel_point((uint32)x_axis, (uint32)tip_y));
        w_u32(packet + 136, sf_side_panel_point((uint32)x_axis, (uint32)y));
        point = sf_side_panel_point((uint32)x_inner, 0 - (uint32)y);
        w_u32(packet + 52, point);
        w_u32(packet + 96, point);
        w_u32(packet + 132, sf_side_panel_point((uint32)x_tip, (uint32)y));
    }
    x5 = (sint32)(5 * phase) / 12;
    x8 = (sint32)(8 * phase) / 12;
    speed = 10 * phase;
    for (index = 0; index < 9; ++index)
    {
        row = (sint32)index - 4;
        coordinate = (sint32)((uint32)row * speed) / 12;
        packet = 0x8011C138 + 24 * index;
        value = 139 - (uint32)(index & 1 ? x5 : x8);
        w_u32(packet + 16, sf_side_panel_point(value, (uint32)coordinate));
        value = 139 + (uint32)((sint32)phase / 3);
        w_u32(packet + 20, sf_side_panel_point(value, (uint32)coordinate));
    }
    top_y = (sint32)(0 - 55 * phase) / 12;
    even_y = (sint32)(0 - 46 * phase) / 12;
    odd_y = (sint32)(0 - 48 * phase) / 12;
    for (index = 0; index < 9; ++index)
    {
        coordinate = -140 * ((sint32)index + 1) / 10;
        packet = 0x8011C210 + 24 * index;
        w_u32(packet + 16, sf_side_panel_point((uint32)coordinate, (uint32)top_y));
        w_u32(packet + 20, sf_side_panel_point((uint32)coordinate, (uint32)(index & 1 ? odd_y : even_y)));
    }
    bar_y = 52;
    for (index = 0; index < 8; ++index)
    {
        gap = 2 * (sint32)index + 4;
        bar_y -= 2 + gap;
        packet = 0x8011C5B8 + 36 * index;
        point = (uint32)bar_y << 16;
        w_u32(packet + 16, point | 0xFF6B);
        w_u32(packet + 20, point | 0xFF70);
        coordinate = (sint32)((uint32)gap * phase) / 12;
        point = (uint32)(bar_y + coordinate) << 16;
        w_u32(packet + 24, point | 0xFF6B);
        w_u32(packet + 28, point | 0xFF70);
    }
    w_u32(0x8011C850, (uint16)(140 - (sint32)phase / 4));
    value = (140 - phase) & 0xFFFF;
    w_u32(0x8011C854, value | 0x30000);
    w_u32(0x8011C858, value | 0xFFFD0000);
    w_u32(0x8011C86C, ((uint32)negative_y << 16) | 0xFFBA);
    coordinate = (sint32)(0 - 43 * phase) / 12;
    point = (uint32)coordinate << 16;
    w_u32(0x8011C870, point | 0xFFBE);
    w_u32(0x8011C874, point | 0xFFB6);
    sub_80040F04(phase);
    return 1;
occupied:
    return r_u32(0x80115F3C) == 3;
}

sint32 sub_8007F650(uint32 request)
{
    FUNCTION_MARKER(0x8007F650, "SCUS_942.40");
    uint32 actor = r_u32(request + 4);
    uint32 kind = r_u8(actor + 34);
    uint8 active = r_u8(request);
    uint32 result = kind - 1 < 2;
    uint32 model, mode, enabled, node, source, index, amount, dot, scale;
    uint32 first[4], second[4], baseline[4], orientation[4], angles[3];
    sint32 forward_x, forward_z, point[3], displacement[3], delta[3];

    if (!result)
        return 0;
    model = r_u32(actor + 8);
    result = r_u32(r_u32(model + 16) + 40) & 0x400000;
    if (!result)
        return 0;
    result = r_u8(model + 8) & 16;
    if (result)
        return result;
    result = r_u32(actor + 12);
    if (!result)
        return 0;
    for (index = 0; index < 4; ++index)
        first[index] = r_u32(0x80012330 + 4 * index);
    for (index = 0; index < 4; ++index)
        second[index] = r_u32(0x80012330 + 4 * index);
    enabled = r_u32(request + 12);
    mode = r_u32(request + 40);
    enabled = enabled && mode - 1 < 2;
    forward_x = r_s16(r_u32(r_u32(actor + 8) + 12) + 4);
    (void)r_s16(r_u32(r_u32(actor + 8) + 12) + 10);
    forward_z = r_s16(r_u32(r_u32(actor + 8) + 12) + 16);
    if (active)
    {
        amount = r_u32(request + 68);
        if (amount && enabled)
        {
            scale = mode == 1 ? 56 : 79;
            first[0] += (sint32)(scale * amount) / 10;
            if (mode == 1)
                second[0] += (sint32)(79 * r_u32(request + 68)) / 10;
        }
        if (r_u32(request + 76))
        {
            uint32 x = r_u32(request + 80);
            uint32 z = r_u32(request + 88);
            dot = x * (uint32)forward_x + z * (uint32)forward_z;
            scale = (sint32)dot > 0 ? -170 : 170;
            amount = r_u32(request + 76);
            first[0] += (sint32)(scale * amount) / 10;
        }
        if (enabled)
        {
            if (r_u32(request + 20) != 2)
                enabled = 0;
            else
            {
                for (index = 0; index < 4; ++index)
                    baseline[index] = r_u32(0x80012330 + 4 * index);
                node = r_u32(r_u32(r_u32(actor + 8) + 24) + (mode == 1 ? 44 : 32));
                point[0] = r_s32(node + 20);
                point[1] = r_s32(node + 24);
                point[2] = r_s32(node + 28);
                point[1] = 0 - (uint32)point[1];
                for (index = 0; index < 3; ++index)
                    displacement[index] = r_u32(request + 24 + 4 * index) - (uint32)point[index];
                orientation[1] = sub_800EC124(displacement[0], displacement[2]);
                sf_vector_integer_pitch_native((const uint32 *)displacement, (sint32 *)&orientation[0]);
                orientation[2] = 0;
                orientation[3] = 0;
                baseline[1] = sub_800EC124(forward_x, forward_z);
                for (index = 0; index < 3; ++index)
                {
                    delta[index] = orientation[index] - baseline[index];
                    if (delta[index] >= 2049)
                        delta[index] = (uint32)delta[index] - 4096;
                    else if (delta[index] < -2048)
                        delta[index] = (uint32)delta[index] + 4096;
                }
                if (delta[1] < -512)
                    delta[1] = -512;
                else if (delta[1] > 512)
                    delta[1] = 512;
                if (mode == 2)
                {
                    uint32 negative = 0 - (uint32)delta[0];
                    first[0] += (uint32)((sint32)(negative + (negative >> 31)) >> 1);
                }
                orientation[0] = baseline[0] + (uint32)delta[0];
                orientation[1] = baseline[1] + (uint32)delta[1];
                orientation[2] = baseline[2] + (uint32)delta[2] - 1024;
                if (mode == 1)
                    orientation[0] += 56;
                for (index = 0; index < 4; ++index)
                    w_u32(request + 48 + 4 * index, orientation[index]);
            }
        }
        if (first[0] || first[1] || first[2])
        {
            angles[0] = 0 - (uint32)r_s16(r_u32(r_u32(actor + 8) + 36) + 104);
            angles[1] = r_s16(r_u32(r_u32(actor + 8) + 36) + 106);
            angles[2] = 0 - (uint32)r_s16(r_u32(r_u32(actor + 8) + 36) + 108);
            angles[0] += first[0];
            angles[1] += first[1];
            angles[2] += first[2];
            node = r_u32(r_u32(r_u32(actor + 8) + 24) + 52);
            source = r_u32(node + 32);
            sf_model_set_angles_native(node, source ? r_u32(source + 32) : 0, angles);
        }
        if (second[0] || second[1] || second[2] || (enabled && mode == 1))
        {
            angles[0] = second[0] + 113;
            angles[1] = second[1];
            angles[2] = second[2];
            node = r_u32(r_u32(r_u32(actor + 8) + 24) + 36);
            source = r_u32(node + 32);
            return sf_model_set_angles_native(node, source ? r_u32(source + 32) : 0, angles);
        }
        return enabled ? 113 : 1;
    }
    if (enabled)
    {
        SVECTOR packed;
        MATRIX rotation;
        sint16 original[9];
        for (index = 0; index < 4; ++index)
            baseline[index] = r_u32(request + 48 + 4 * index);
        node = r_u32(r_u32(r_u32(actor + 8) + 24) + (mode == 1 ? 44 : 32));
        packed.vx = (sint16)(0 - baseline[0]);
        packed.vy = (sint16)baseline[1];
        packed.vz = (sint16)(0 - baseline[2]);
        RotMatrixYXZ(&packed, &rotation);
        for (index = 0; index < 9; ++index)
            original[index] = rotation.m[index / 3][index % 3];
        rotation.m[0][0] = original[1];
        rotation.m[0][1] = (sint16)-original[2];
        rotation.m[0][2] = original[0];
        rotation.m[1][0] = (sint16)-original[4];
        rotation.m[1][1] = original[5];
        rotation.m[1][2] = (sint16)-original[3];
        rotation.m[2][0] = original[7];
        rotation.m[2][1] = (sint16)-original[8];
        rotation.m[2][2] = original[6];
        if (r_u32(node + 32))
        {
            uint16 coefficients[9];
            for (index = 0; index < 9; ++index)
                coefficients[index] = rotation.m[index / 3][index % 3];
            sf_model_rotation_native(node, 0, coefficients);
        }
        else
        {
            for (index = 0; index < 9; ++index)
            {
                uint32 value = (uint16)rotation.m[index / 3][index % 3];
                if (index & 1)
                    value = 0 - value;
                w_u16(node + 2 * index, value);
            }
        }
    }
    return sub_800C777C(r_u32(r_u32(actor + 8) + 12));
}

sint32 sub_8008A41C(uint32 a1)
{
    FUNCTION_MARKER(0x8008A41C, "SCUS_942.40");
    static const uint32 mask_words[15] = {0x8010D038, 0x8010D040, 0x8010D03C, 0x8010D0A4, 0x8010D0AC, 0x8010D0A8, 0x8010D110, 0x8010D118, 0x8010D114, 0x8010D17C, 0x8010D184, 0x8010D180, 0x8010D1E8, 0x8010D1F0, 0x8010D1EC};
    uint32 first_mask = r_u32(mask_words[0]);
    uint32 index, body, values[4], node, descriptor, flags = 0;
    w_u8(0x8010D254, 0);
    w_u32(0x8010DDB8, 0);
    for (index = 0; index < 15; ++index)
    {
        uint32 bit = index ? r_u32(mask_words[index]) : first_mask;
        if (bit)
        {
            uint32 address = r_u32(a1 + 12) + 404;
            uint32 previous = r_u32(address);
            w_u32(address, previous & ~((uint32)1 << (bit & 31)));
        }
    }
    body = r_u32(a1 + 12);
    values[0] = r_u32(body);
    values[1] = r_u32(body + 4);
    values[2] = r_u32(body + 8);
    values[3] = r_u32(body + 12);
    for (index = 0; index < 4; ++index)
        w_u32(0x8010D258 + 4 * index, values[index]);
    w_u32(0x8010D298, r_u32(r_u32(r_u32(r_u32(a1 + 8) + 24) + 32) + 20));
    w_u32(0x8010D29C, r_u32(r_u32(r_u32(r_u32(a1 + 8) + 24) + 32) + 24));
    body = r_u32(r_u32(r_u32(a1 + 8) + 24) + 32);
    values[0] = r_u32(0x8010D29C);
    values[1] = r_u32(body + 28);
    w_u32(0x8010D29C, 0 - values[0]);
    w_u32(0x8010D2A0, values[1]);
    w_u32(0x8010D2A8, r_u32(r_u32(r_u32(r_u32(a1 + 8) + 24) + 8) + 20));
    w_u32(0x8010D2AC, r_u32(r_u32(r_u32(r_u32(a1 + 8) + 24) + 8) + 24));
    w_u32(0x8010D2B0, r_u32(r_u32(r_u32(r_u32(a1 + 8) + 24) + 8) + 28));
    w_u32(0x8010D2AC, 0 - r_u32(0x8010D2AC));
    for (index = 0; index < 4; ++index)
        values[index] = r_u32(0x8010D258 + 4 * index);
    for (index = 0; index < 4; ++index)
        w_u32(0x8010D288 + 4 * index, values[index]);
    w_u32(0x8010D28C, sub_80088ACC(a1, 0));
    w_u32(0x8010D268, r_s16(r_u32(r_u32(a1 + 8) + 12) + 4));
    w_u32(0x8010D26C, r_s16(r_u32(r_u32(a1 + 8) + 12) + 10));
    body = r_u32(r_u32(a1 + 8) + 12);
    values[0] = r_u32(0x8010D26C);
    values[1] = r_s16(body + 16);
    w_u32(0x8010D26C, 0 - values[0]);
    w_u32(0x8010D270, values[1]);
    for (index = 0; index < 3; ++index)
    {
        uint32 left, right;
        body = r_u32(a1 + 12);
        left = r_u32(body + 96 + 4 * index);
        right = r_u32(body + 112 + 4 * index);
        if (index == 2)
            values[0] = r_u32(0x8010D278);
        w_u32(0x8010D278 + 4 * index, left + right);
    }
    for (index = 0; index < 3; ++index)
    {
        uint32 scaled;
        if ((sint32)values[0] < 0)
            scaled = 0 - (uint32)((sint32)(0 - values[0]) >> 12);
        else
            scaled = (sint32)values[0] >> 12;
        if (index < 2)
            values[0] = r_u32(0x8010D27C + 4 * index);
        w_u32(0x8010D278 + 4 * index, scaled);
    }
    for (node = r_u32(r_u32(a1 + 8) + 40); node; node = r_u32(node + 4))
    {
        uint32 mask_address = r_u32(node + 12);
        uint8 mask = r_u8(mask_address);
        if (mask)
        {
            uint32 kind = r_u32(node + 8);
            uint32 flag_address = mask_address - (kind == 4 ? 1 : 12);
            if (!(r_u8(flag_address) & 8))
            {
                sint32 count, normal_y;
                uint32 slot = node + 28;
                uint32 edge_index;
                uint32 normal_pointer = r_u32(node + 16);
                count = r_s32(node + 8);
                r_s16(normal_pointer);
                normal_y = r_s16(r_u32(node + 16) + 2);
                r_s16(r_u32(node + 16) + 4);
                for (edge_index = 0; (sint32)edge_index < count; ++edge_index, slot += 4)
                {
                    uint32 edge_flags = (mask >> ((2 * edge_index) & 31)) & 3;
                    if (edge_flags)
                    {
                        uint32 used = r_u32(0x8010DDB8);
                        uint32 next_index = edge_index + 1;
                        uint32 edge, first_slot, second_slot, prior, scan = 0;
                        uint32 start_x, start_y, start_z, end_x, end_y, end_z;
                        uint32 normal[3];
                        if ((sint32)used >= 32)
                            return 0;
                        edge = 0x8010D2B8 + 88 * used;
                        if (next_index == (uint32)count)
                            next_index = 0;
                        first_slot = normal_y > 2048 ? slot : node + 28 + 4 * next_index;
                        second_slot = normal_y > 2048 ? node + 28 + 4 * next_index : slot;
                        w_u32(edge, r_s16(r_u32(first_slot)));
                        w_u32(edge + 4, r_s16(r_u32(first_slot) + 2));
                        w_u32(edge + 8, r_s16(r_u32(first_slot) + 4));
                        w_u32(edge + 16, r_s16(r_u32(second_slot)));
                        w_u32(edge + 20, r_s16(r_u32(second_slot) + 2));
                        w_u32(edge + 24, r_s16(r_u32(second_slot) + 4));
                        end_x = r_u32(edge + 16);
                        start_x = r_u32(edge);
                        start_y = r_u32(edge + 4);
                        start_z = r_u32(edge + 8);
                        w_u32(edge + 32, end_x - start_x);
                        end_y = r_u32(edge + 20);
                        end_z = r_u32(edge + 24);
                        w_u32(edge + 36, end_y - start_y);
                        w_u32(edge + 40, end_z - start_z);
                        used = r_u32(0x8010DDB8);
                        if ((sint32)used > 0)
                        {
                            start_x = r_u32(edge);
                            prior = 0x8010D2B8;
                            do
                            {
                                uint32 previous = r_u32(prior);
                                uint32 component;
                                if (previous == start_x)
                                {
                                    for (component = 1; component < 6; ++component)
                                    {
                                        uint32 offset = component < 3 ? component * 4 : component * 4 + 4;
                                        uint32 current;
                                        previous = r_u32(prior + offset);
                                        current = r_u32(edge + offset);
                                        if (previous != current)
                                            break;
                                    }
                                    if (component == 6)
                                        break;
                                }
                                ++scan;
                                prior += 88;
                            } while ((sint32)scan < (sint32)used);
                            if ((sint32)scan < (sint32)r_u32(0x8010DDB8))
                                continue;
                        }
                        normal[0] = 0 - r_u32(edge + 40);
                        normal[1] = 0;
                        normal[2] = r_u32(edge + 32);
                        sf_vector_normalize_guest_native(normal, edge + 48);
                        w_u32(edge + 76, edge_flags);
                        w_u32(0x8010DDB8, r_u32(0x8010DDB8) + 1);
                    }
                }
            }
        }
    }
    descriptor = r_u32(a1 + 16);
    values[0] = r_u8(descriptor + 8);
    if (values[0] == 4)
        flags = 1;
    else
    {
        values[1] = r_u32(descriptor);
        if ((values[1] & 0x1000) || values[0] == 10 || (values[1] & 0x8000) || values[0] == 12)
            flags = 1;
    }
    values[0] = r_u32(0x8010DDB8);
    w_u32(0x8010D05C, 0);
    if ((sint32)values[0] > 0)
    {
        index = 0;
        body = 0x8010D2B8;
        do
        {
            sub_80088E58(a1, 0x8010D038, body, flags);
            ++index;
            body += 88;
        } while ((sint32)index < (sint32)r_u32(0x8010DDB8));
    }
    return sub_8008A0AC(a1, 0x8010D038, flags);
}

static void sf_event_8002D58C_values(uint32 event, const SF_LOCAL_EVENT *local_event, uint8 *restore)
{
    uint32 objects, owner, row, full_row, type_index, callback, actor, linked;
    uint32 target, payload, mode, text_length, position[3];
    sint32 kind, sound;
    sint16 row_index;
    uint16 flags, event_kind;
    row_index = (local_event ? (sint16)(uint16)(uint32)local_event->owner : r_s16(event + 8));
    objects = r_u32(0x80115CCC);
    owner = (local_event ? (uint32)local_event->owner : r_u32(event + 8));
    row = objects + 76u * (uint32)(sint32)row_index;
    if (owner == 666)
        kind = 666;
    else
    {
        type_index = r_u32(objects + 76u * owner);
        kind = r_s16(r_u32(0x80116B98) + 20u * type_index);
    }
    event_kind = (local_event ? local_event->kind : r_u16(event));
    switch (event_kind)
    {
        case 2:
            flags = r_u16(row + 36);
            w_u16(row + 36, flags & 0xFF9F);
            if (kind == 104)
                goto notify;
            return;
        case 18:
            switch (kind)
            {
                case 14:
                    if (!(r_u16(row + 36) & 0x20) && (uint8)sub_80017698(0))
                    {
                        flags = r_u16(row + 36);
                        w_u16(row + 36, flags | 0x20);
                    }
                    return;
                case 93:
                    if (r_u16(row + 36) & 0x20)
                        return;
                    callback = r_u32(0x80115E54);
                    if (callback && !(uint8)sf_actor_identity_callback_native(callback, (sint16)owner))
                        return;
                    flags = r_u16(row + 36);
                    w_u8(0x80116A91, 0);
                    w_u16(row + 36, flags | 0x20);
                    sub_8002D224((sint32)owner);
                    return;
                case 34:
                case 95:
                    flags = r_u16(row + 36);
                    if (flags & 0x20)
                        return;
                    full_row = r_u32(0x80115CCC) + 76u * owner;
                    linked = r_u32(full_row + 48);
                    w_u16(row + 36, flags | 0x20);
                    if (kind == 95 && r_u32(full_row + 40) == 99)
                    {
                        if (r_u8(0x80116B24))
                            return;
                        actor = r_u32(0x80116B9C);
                        if (r_s16(r_u32(actor + 24) + 8) <= 0)
                            return;
                        if (r_u8(r_u32(actor + 16) + 8) == 6)
                            return;
                        text_length = (uint32)sub_800EC8A4(r_u32(0x801162E0));
                        sub_80017530(r_u32(0x801162E0), 2u * text_length + 24u);
                        sub_80092808();
                        return;
                    }
                    actor = 0;
                    if (kind == 34 && linked != 0xFFFFFFFF)
                        actor = r_u32(r_u32(0x80115CCC) + 76u * linked + 52);
                    if (actor && r_u8(actor + 34) == 13)
                    {
                        mode = r_u32(actor + 4);
                        if (mode >= r_u32(0x80116A88))
                        {
                            flags = r_u16(row + 36);
                            w_u16(row + 36, flags & 0xFFDF);
                            sub_8002CFAC((sint16)owner, 0xFFFFFFFF);
                        }
                        return;
                    }
                    callback = r_u32(0x80115E58);
                    goto invoke_identity;
                case 104:
                    callback = r_u32(0x80115E60);
                    sound = -1;
                    if (callback)
                        sound = (sint32)sf_actor_identity_callback_native(callback, (sint16)owner);
                    if (sound >= 0)
                        sub_8006BC98(0, sound, r_u32(row + 52), 0);
                    return;
                case 115:
                    sub_8002D2F8(owner, 115);
                    callback = r_u32(0x80115E5C);
                    if (callback)
                        sf_actor_pair_callback_native(callback, (sint16)owner, 115);
                    return;
                case 116:
                    full_row = r_u32(0x80115CCC) + 76u * owner;
                    mode = r_u32(full_row + 40);
                    sub_8002D2F8(owner, 116);
                    sub_80022024(mode != 1);
                    return;
                case 119:
                    objects = r_u32(0x80115CCC);
                    full_row = objects + 76u * owner;
                    target = objects + 76u * (uint32)(sint32)(sint16)owner;
                    linked = r_u32(full_row + 48);
                    position[0] = r_u32(target + 24);
                    position[1] = r_u32(target + 28);
                    position[2] = r_u32(target + 32);
                    sf_camera_effect_position_native(1, 0, position, 0, 1);
                    if (linked == 0xFFFFFFFF || linked == 666)
                        return;
                    objects = r_u32(0x80115CCC);
                    target = objects + 76u * linked;
                    type_index = r_u32(target);
                    if (r_s16(r_u32(0x80116B98) + 20u * type_index) != 34)
                        return;
                    mode = r_u32(target + 48);
                    if (mode != 0xFFFFFFFF)
                    {
                        actor = r_u32(objects + 76u * mode + 52);
                        if (r_u8(actor + 34) == 13)
                        {
                            mode = r_u32(actor + 4);
                            if (mode < r_u32(0x80116A88))
                                return;
                        }
                    }
                    sub_8002CFAC((sint16)linked, 0xFFFFFFFF);
                    return;
                case 127:
                    flags = r_u16(row + 36);
                    if (flags & 0x40)
                        return;
                    callback = r_u32(0x80115E64);
                    w_u16(row + 36, flags | 0x40);
                    if (callback)
                    {
                        payload = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
                        sf_trigger_payload_callback_native(callback, payload, 1);
                    }
                    return;
                default:
                    return;
            }
        case 19:
            if (kind == 119)
            {
                target = r_u32(0x80115CCC) + 76u * (uint32)(sint32)(sint16)owner;
                position[0] = r_u32(target + 24);
                position[1] = r_u32(target + 28);
                position[2] = r_u32(target + 32);
                if ((uint8)sub_8001C960(4))
                    sub_80020210();
                sf_camera_effect_position_native(0, 0, position, 0, 1);
            }
            else if (kind == 127)
            {
                flags = r_u16(row + 36);
                if (flags & 0x40)
                {
                    callback = r_u32(0x80115E64);
                    w_u16(row + 36, flags & 0xFFBF);
                    if (callback)
                    {
                        payload = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
                        sf_trigger_payload_callback_native(callback, payload, 0);
                    }
                }
            }
            return;
        case 41:
            payload = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            w_u32(payload, (uint32)(sint32)r_s16(row + 36));
            return;
        case 42:
        case 45:
            if (owner == 666)
                kind = 666;
            else
            {
                type_index = r_u32(r_u32(0x80115CCC) + 76u * owner);
                kind = r_s16(r_u32(0x80116B98) + 20u * type_index);
            }
            if (event_kind == 45)
            {
                if (kind == 95 || kind == 34)
                {
                    callback = r_u32(0x80115E68);
                    goto invoke_identity;
                }
                return;
            }
            payload = (local_event ? (uint32)local_event->payload[0] : r_u32(event + 12));
            flags = restore ? sf_event_restore_read_native(restore, 0, 1) : r_u8(payload);
            w_u16(row + 36, flags);
            if ((flags & 0x20) && kind == 116)
                goto notify;
            if ((flags & 0x40) && kind == 127)
                goto notify;
            return;
        default:
            return;
    }
invoke_identity:
    if (callback)
        sf_actor_identity_callback_native(callback, (sint16)owner);
    return;
notify:
    sub_80015364(18, 3, (sint32)owner, (sint32)owner, 0, 0, 0, 0);
}

void sub_8002D58C(uint32 event)
{
    FUNCTION_MARKER(0x8002D58C, "SCUS_942.40");
    sf_event_8002D58C_values(event, NULL, NULL);
}

void sf_event_8002D58C_native(const SF_LOCAL_EVENT *event, uint8 *restore)
{
    sf_event_8002D58C_values(0, event, restore);
}

static void sf_camera_transition_core(uint32 guest_event, const SF_LOCAL_EVENT *local_event)
{
    uint32 index, owner_root, entity, event, row, model, model_root, other;
    uint32 parent_row, parent_index, camera, callback, fresh_entity, allocated;
    uint32 flags[4], coordinates[4][3], group;
    uint8 completion[2], final_mode = 1u, entity_flags;
    sint32 id, kind, target, mode;
    const uint32 flag_offset[4] = {0x580u, 0x580u, 0x43Cu, 0x43Cu};
    const uint32 vector_offset[4] = {0x588u, 0x5B8u, 0x444u, 0x474u};
    index = local_event ? (uint32)local_event->owner : r_u32(guest_event + 8);
    owner_root = r_u32(0x80115CCCu);
    entity = r_u32(owner_root + 76u * index + 52u);
    if (!entity)
        return;
    event = local_event ? local_event->kind : r_u16(guest_event);
    if (event == 2u)
    {
        id = r_s16(entity + 2u);
        if (id == 666)
            return;
        model = r_u32(owner_root + 76u * (uint32)id);
        model_root = r_u32(0x80116B98u);
        kind = r_s16(model_root + 20u * model);
        if (kind != 8 && kind != 9)
            return;
        row = r_u32(entity + 24u);
        w_u8(entity + 34u, 0u);
        w_u16(row + 8u, 10u);
        entity_flags = r_u8(entity + 35u);
        w_u8(entity, 0u);
        w_u8(entity + 35u, (uint8)(entity_flags | 2u));
        allocated = (uint32)sub_800DE414(28);
        w_u32(entity + 8u, allocated);
        w_u32(allocated + 16u, 0u);
        sub_800DB558(r_u32(entity + 8u) + 12u);
        id = r_s16(entity + 2u);
        owner_root = r_u32(0x80115CCCu);
        w_u32(owner_root + 76u * (uint32)id + 36u, 0u);
        allocated = r_u32(entity + 8u);
        id = r_s16(entity + 2u);
        model = r_u32(allocated + 12u);
        sub_800DC40C(model, 0, owner_root + 76u * (uint32)id + 4u);
        sf_init_shared.sub_8015389C(entity, 1);
        return;
    }
    if (event == 19u)
    {
        w_u16(r_u32(entity + 24u) + 8u, 0u);
        return;
    }
    if (event != 10u && event != 18u)
        return;
    if (event == 18u)
    {
        id = r_s16(entity + 2u);
        if (id == 666)
            return;
        model = r_u32(owner_root + 76u * (uint32)id);
        model_root = r_u32(0x80116B98u);
        if (r_s16(model_root + 20u * model) != 8)
            return;
        if (r_s16(r_u32(entity + 24u) + 8u) <= 0 || r_u8(0x80116AF0u))
            return;
        w_u32(0x801169E0u, 1u);
        sub_8008C5E0();
        sub_80016F90(2);
        if (r_u32(0x80115E80u))
            sub_80028F3C(r_u32(0x80116AB0u), 13);
        id = r_s16(entity + 2u);
        owner_root = r_u32(0x80115CCCu);
        row = owner_root + 76u * (uint32)id;
        parent_index = r_u32(row + 48u);
        if (parent_index == 0xFFFFFFFFu)
            other = entity;
        else
        {
            parent_row = owner_root + 76u * parent_index;
            other = r_u32(parent_row + 52u);
            target = -1;
            if (id != 666)
            {
                model = r_u32(row);
                model_root = r_u32(0x80116B98u);
                kind = r_s16(model_root + 20u * model);
            }
            if (id != 666 && kind == 93)
            {
                target = (sint32)r_u32(parent_row + 40u);
                other = entity;
            }
            else
            {
                id = r_s16(other + 2u);
                owner_root = r_u32(0x80115CCCu);
                parent_index = r_u32(owner_root + 76u * (uint32)id + 48u);
                if (parent_index != 0xFFFFFFFFu && parent_index != 666u)
                {
                    parent_row = owner_root + 76u * parent_index;
                    model = r_u32(parent_row);
                    model_root = r_u32(0x80116B98u);
                    if (r_s16(model_root + 20u * model) == 93)
                        target = (sint32)r_u32(parent_row + 40u);
                }
            }
            if (target == -1)
            {
                if (r_s16(0x80130C88u) == 19)
                    w_u8(entity, 1u);
            }
            else
            {
                sub_8006C9D4(r_s16(0x80130C88u), target);
                mode = r_s16(0x80130C88u);
                sub_80028F3C(r_u32(0x80116AB0u), mode == 0 || mode == 7 ? 92 : 98);
            }
        }
        sub_8001D1F0(1u, entity, other, 1);
    }
    completion[0] = 1u;
    completion[1] = 0u;
    if (!r_u8(entity))
    {
        sub_8008B4E0(0);
        sub_80020BC0(entity);
        sub_8008B564();
    }
    if (r_s16(r_u32(entity + 24u) + 8u) > 0)
    {
        if (r_u32(entity + 12u))
            sf_path_completion_native(entity, 0, 1, &completion[0], &completion[1]);
        id = r_s16(entity + 2u);
        owner_root = r_u32(0x80115CCCu);
        parent_index = r_u32(owner_root + 76u * (uint32)id + 48u);
        if (parent_index == 0xFFFFFFFFu)
            final_mode = 0u;
        else
        {
            other = r_u32(owner_root + 76u * parent_index + 52u);
            final_mode = 0u;
            if (other && r_u32(other + 12u))
                sub_80020F48(entity, other);
        }
    }
    for (group = 0u; group < 4u; ++group)
    {
        camera = r_u32(0x80115D84u);
        flags[group] = r_u32(camera + flag_offset[group]);
        coordinates[group][0] = r_u32(camera + vector_offset[group]);
        if (flags[group])
        {
            coordinates[group][1] = r_u32(camera + vector_offset[group] + 4u);
            coordinates[group][2] = r_u32(camera + vector_offset[group] + 8u);
            r_u32(camera + vector_offset[group] + 12u);
        }
        else
        {
            coordinates[group][1] = 0;
            coordinates[group][2] = 0;
        }
    }
    if (completion[0] && !(uint8)sub_8006C180() && coordinates[0][0] - coordinates[1][0] + 3u < 7u && coordinates[0][1] - coordinates[1][1] + 3u < 7u && coordinates[0][2] - coordinates[1][2] + 3u < 7u && coordinates[2][0] - coordinates[3][0] + 3u < 7u && coordinates[2][1] - coordinates[3][1] + 3u < 7u && coordinates[2][2] - coordinates[3][2] + 3u < 7u)
        w_u16(r_u32(entity + 24u) + 8u, 0u);
    if (r_s16(r_u32(entity + 24u) + 8u) > 0)
    {
        id = r_s16(entity + 2u);
        sub_80015364(10u, 4u, id, id, 0, 0, 0, 0);
        return;
    }
    index = r_u32(0x801169D4u);
    owner_root = r_u32(0x80115CCCu);
    entity_flags = r_u8(entity);
    fresh_entity = r_u32(owner_root + 76u * index + 52u);
    if (entity_flags)
        final_mode = 1u;
    sub_8001D1F0(0, fresh_entity, fresh_entity, final_mode);
    sub_80020210();
    sub_80016F90(0);
    w_u32(0x801169E0u, 0u);
    sub_8008C6A4();
    callback = r_u32(0x80116B34u);
    if (callback)
        sf_draft_call(callback, 0u, NULL);
    if (r_u8(0x801168D0u))
        sub_80085D04(r_u32(0x8011634Cu), 80);
}

void sub_8002134C(uint32 event)
{
    FUNCTION_MARKER(0x8002134C, "SCUS_942.40");
    sf_camera_transition_core(event, NULL);
}

void sf_camera_transition_native(const SF_LOCAL_EVENT *event)
{
    sf_camera_transition_core(0, event);
}

sint32 sub_800BFC68(uint32 resource, sint16 index, sint16 volume, sint16 pan)
{
    FUNCTION_MARKER(0x800BFC68, "SCUS_942.40");
    uint32 records = r_u32(resource + 4);
    if (index == -1)
        return -1;
    sint32 count = r_u8(resource + 12);
    if (count - 1 < index)
        return -1;
    uint32 bank = r_u32(resource + 8);
    if (!r_u32(0x801311B0 + (bank << 2)))
        return -1;
    uint32 record = records + index * 24;
    uint32 parent_bank = r_u8(record + 2);
    if (!r_u32(0x801311B0 + parent_bank * 4))
        return -1;
    if ((r_u16(record) & 31) == 11)
    {
        count = r_u8(record + 5);
        sint32 member = 0;
        while (member < count)
        {
            uint32 child = records + (index + member) * 24;
            if (r_s8(child + 40) == -1)
                return sub_800BFC68(resource, (sint16)(index + member + 1), volume, pan);
            if ((r_u16(child + 24) & 31) == 14)
            {
                sint16 voice = sub_800C3470(r_s32(record + 20), member);
                uint32 note = r_u8(record + 7);
                uint32 bank_id = r_u8(record + 2);
                uint32 program = r_u8(record + 5);
                if ((sint16)sub_800FED54(voice, (bank_id << 8) | program, note))
                    return sub_800BFC68(resource, (sint16)(index + member + 1), volume, pan);
            }
            ++member;
            count = r_u8(record + 5);
        }
        return -1;
    }
    if (volume != -2)
        w_u8(record + 9, volume == -1 ? r_u8(record + 12) : volume);
    if (pan != -2)
        w_u16(record + 10, pan == -1 ? r_u16(record + 14) : pan);
    if (r_s16(0x80116400))
        sub_800C2C38();
    uint32 kind = r_u16(record) & 31;
    if (kind >= 7 && kind <= 10)
        return -1;
    if (kind != 0 && kind != 1 && kind != 2 && kind != 14)
        return index;
    if (kind == 1)
    {
        w_u16(0x801163D8, 0);
        if (r_s8(record + 16) != -1)
            return -1;
    }
    if (kind == 2 && r_u8(record + 3) == 99)
        return -1;
    sint16 current_volume = r_u8(record + 9);
    sint16 current_pan = r_s16(record + 10);
    sint16 bus = r_u8(record + 18);
    sint16 left, right;
    sf_audio_mix_native(current_volume, current_pan, &left, &right, bus);
    if (kind != 1 && !left && !right)
        return kind == 2 ? -1 : index;
    if (kind == 2)
    {
        sub_800C2900(resource, index);
        sint16 track = r_s8(record + 4);
        uint32 sequence = r_u8(record + 3);
        if (track == -1)
        {
            sub_800F7A94(sequence, left, right);
            sequence = r_u8(record + 3);
            sint16 repeats = r_u8(record + 5);
            sub_800F5914(sequence, 1, repeats);
        }
        else
        {
            sub_800F7AFC(sequence, track, left, right);
            sequence = r_u8(record + 3);
            track = r_s8(record + 4);
            sint16 repeats = r_u8(record + 5);
            sub_800F594C(sequence, track, 1, repeats);
        }
        return index;
    }
    if (kind == 14)
    {
        sint32 voices = r_s8(record + 16);
        sint32 member = 0;
        while (member < voices)
        {
            sint16 voice = sub_800C3470(r_s32(record + 20), member);
            uint32 note = r_u8(record + 7);
            uint32 bank_id = r_u8(record + 2);
            uint32 program = r_u8(record + 5);
            if (!(sint16)sub_800FED54(voice, (bank_id << 8) | program, note))
            {
                voice = sub_800C3470(r_s32(record + 20), member);
                bank_id = r_u8(record + 2);
                program = r_u8(record + 5);
                note = r_u8(record + 7);
                sub_800F8794(voice, bank_id, program, note, 0, 0);
                voice = sub_800C3470(r_s32(record + 20), member);
                sub_800F903C(voice);
            }
            ++member;
            voices = r_s8(record + 16);
        }
    }
    sub_800E3F34();
    uint32 bank_id = r_u8(record + 2);
    uint32 program = r_u8(record + 5);
    uint32 note = r_u8(record + 7);
    uint32 fine = r_u8(record + 8);
    uint32 mask = sub_800F79B4((bank_id << 8) | program, (note << 8) | fine, kind == 1 ? 1 : (uint16)left, kind == 1 ? 1 : (uint16)right);
    if (kind != 0)
        w_u32(record + 20, mask);
    sub_800E3F44();
    if (kind == 0)
        return index;
    if (kind == 1)
        note = r_u8(record + 7);
    w_u8(record + 16, 0);
    if (kind == 1)
        w_u8(record + 17, note);
    mask = r_u32(record + 20);
    for (uint32 bit = 0; bit < 24; ++bit)
        if ((mask >> bit) & 1)
            w_u8(record + 16, r_u8(record + 16) + 1);
    if (!r_s8(record + 16))
        w_u8(record + 16, 0xFF);
    if (kind == 1)
        sub_800C30EC(record, left, right);
    return index;
}
