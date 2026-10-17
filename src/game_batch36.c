#include "game_draft.h"
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sub_800D8E60(uint32 object, uint32 output);
extern uint32 sub_800E29B0();
extern uint32 sub_800E4214();

extern uint32 sub_800E90D4(uint32 parent, uint32 output);

extern uint32 sub_800ED6FC();
extern uint32 sub_800F2C24();
extern uint32 sub_800F58E8();
extern uint32 sub_800F5B18();

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8008B164u 0x8008b164
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8008B164(sint32 a1, sint32 a2, sint8 a3)
{
    FUNCTION_MARKER(0x8008B164u, "SCUS_942.40");
    int v4;
    _DWORD *v5;
    int v6;
    int v8;
    int result;
    _DWORD *v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int v18;
    int v19;

    v4 = a2;
    v5 = 0;
    v6 = 0;
    switch (a2)
    {
        case 15:
            v6 = 1;
            v4 = 6;
            break;
        case 14:
            v6 = 2;
            v4 = 6;
            break;
        case 6:
            v6 = 3;
            break;
    }
    sub_8008AD30(a1, v4);
    v8 = *SF_DRAFT_PTR(_DWORD, (a1 + 12));
    if ((*SF_DRAFT_PTR(_DWORD, (v8 + 404)) & (1 << v4)) == 0 || !a1)
        return 0;
    result = 0;
    if (!v8)
        return result;
    v10 = SF_DRAFT_PTR(_DWORD, r_u32((v8 + 408)));
    if (!v10)
        return 0;
    switch (v4)
    {
        case 3:
            v5 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x8010D0A0u)));
            break;
        case 4:
            v5 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x8010D10Cu)));
            break;
        case 5:
            v5 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x8010D178u)));
            break;
        case 6:
            if (v6 == 1 && (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 404)) & 0x8000) != 0 || v6 == 2 && (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 404)) & 0x4000) != 0 || v6 == 3)
            {
                v5 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x8010D1E4u)));
            }
            break;
        case 7:
            v5 = SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(uint32, 0x8010D250u)));
            break;
        default:
            break;
    }
    if (!v5)
        return 0;
    result = 1;
    if (a3)
    {
        v11 = v5[1];
        v12 = v5[2];
        v13 = v5[3];
        v10[31] = *v5;
        v10[32] = v11;
        v10[33] = v12;
        v10[34] = v13;
        v14 = v5[9];
        v15 = v5[10];
        v16 = v5[11];
        v10[35] = v5[8];
        v10[36] = v14;
        v10[37] = v15;
        v10[38] = v16;
        v17 = v5[13];
        v18 = v5[14];
        v19 = v5[15];
        v10[39] = v5[12];
        v10[40] = v17;
        v10[41] = v18;
        v10[42] = v19;
        return 1;
    }
    return result;
}

void sub_800F60F4(sint32 a1)
{
    uint32 counter = 0xF2000002u, callback, previous;
    uint16 target = 17640u;
    sint32 mode, divisor, irq, delay;
    FUNCTION_MARKER(0x800F60F4u, "SCUS_942.40");
    for (delay = 998; delay >= 0; --delay)
        ;
    mode = (sint32)r_u32(0x80115658u);
    w_u8(0x8011566Au, 6u);
    w_u8(0x80115668u, 0u);
    w_u8(0x80115669u, 0u);
    w_u32(0x80115664u, 0u);
    if (mode == 3)
        target = 35280u;
    else if (mode == 5)
    {
        w_u8(0x8011566Au, 0u);
        if (a1 != 0)
        {
            counter = 0xF2000003u;
            target = 1u;
        }
        else
            w_u8(0x80115668u, 1u);
    }
    else if (mode == 0)
    {
        w_u8(0x8011566Au, 127u);
        return;
    }
    else if (mode != 2)
    {
        if (r_u32(0x8011565Cu) != 0u)
            return;
        divisor = (sint32)r_u32(0x80115658u);
        if (divisor == 0)
        {
            fprintf(stderr, "Original BREAK7 timer division at sub_800F60F4\n");
            abort();
        }
        if (divisor < 70)
        {
            target = (uint16)(2116800 / divisor);
            w_u8(0x80115669u, (uint8)(r_u8(0x80115669u) + 1u));
        }
        else
            target = (uint16)(4233600 / divisor);
    }
    if ((sint8)r_u8(0x80115668u) != 0)
    {
        sub_800E3F34();
        sub_800E4214((sint32)r_u32(0x80115660u));
    }
    else
    {
        sub_800E3F34();
        sub_800F653C(counter);
        sub_800F6404(counter, target, 4096u);
        irq = (sint8)r_u8(0x8011566Au);
        if (irq == 0)
        {
            previous = sub_800E41B4(0, 0u);
            irq = (sint8)r_u8(0x8011566Au);
            callback = 0x800F6364u;
            w_u32(0x80115664u, previous);
        }
        else
            callback = (sint8)r_u8(0x80115669u) != 0 ? 0x800F63B0u : r_u32(0x80115660u);
        sub_800E41B4(irq, callback);
    }
    sub_800E3F44();
}

// FUNCTION_MARKER 0x8003CA74u 0x8003ca74
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003CA74(sint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8003CA74u, "SCUS_942.40");
    int v3 = SF_DRAFT_GP;
    int v4;
    int v5;
    int *v6;
    int v7;
    int v8;
    int v9;
    int *v10;
    int v11;
    int v12;
    int *v13;
    int v14;
    int v15;
    int *v16;
    int v17;
    int v18;
    int v19;
    int *v20;
    int v21;
    int v22;
    int v23;
    int v24;
    int result;
    int v26 = SF_DRAFT_GP;

    v4 = 0;
    v5 = a1 & 0xFFFFFF;
    v6 = SF_DRAFT_PTR(uint32, 0x8011BB4Cu);
    v7 = 0;
    *SF_DRAFT_PTR(_DWORD, (v3 + 3200)) = v5;
    do
    {
        SF_DRAFT_PTR(uint32, 0x8011BB50u)[v7] = v5 | 0x28000000;
        v7 += 9;
        ++v4;
        *((_BYTE *)v6 + 7) |= 2u;
        v6 += 9;
    } while (v4 < 2);
    v8 = a2 & 0xFFFFFF;
    v9 = 0;
    v10 = SF_DRAFT_PTR(uint32, 0x8011BC00u);
    (*SF_DRAFT_PTR(uint32, 0x8011BBE0u)) = 805306368;
    v11 = 0;
    (*SF_DRAFT_PTR(uint32, 0x8011BBE8u)) = v5;
    (*SF_DRAFT_PTR(uint32, 0x8011BBF0u)) = v5;
    *SF_DRAFT_PTR(_DWORD, (v3 + 3248)) = v8;
    HIBYTE((*SF_DRAFT_PTR(uint32, 0x8011BBE0u))) = 50;
    do
    {
        SF_DRAFT_PTR(uint32, 0x8011BC04u)[v11] = v8 | 0x40000000;
        v11 += 6;
        ++v9;
        *((_BYTE *)v10 + 7) |= 2u;
        v10 += 6;
    } while (v9 < 5);
    v12 = 0;
    v13 = SF_DRAFT_PTR(uint32, 0x8011BC78u);
    v14 = 0;
    do
    {
        SF_DRAFT_PTR(uint32, 0x8011BC7Cu)[v14] = v8 | 0x40000000;
        v14 += 6;
        ++v12;
        *((_BYTE *)v13 + 7) |= 2u;
        v13 += 6;
    } while (v12 < 4);
    v15 = 0;
    v16 = SF_DRAFT_PTR(int, 0x8011B87Cu);
    v17 = 0;
    do
    {
        SF_DRAFT_PTR(uint32, 0x8011B880u)[v17] = v8 | 0x40000000;
        v17 += 6;
        ++v15;
        *((_BYTE *)v16 + 7) |= 2u;
        v16 += 6;
    } while (v15 < 6);
    v18 = 0;
    v19 = v8 | 0x28000000;
    v20 = SF_DRAFT_PTR(uint32, 0x8011BB94u);
    v21 = 0;
    do
    {
        SF_DRAFT_PTR(uint32, 0x8011BB98u)[v21] = v19;
        v21 += 9;
        ++v18;
        *((_BYTE *)v20 + 7) |= 2u;
        v20 += 9;
    } while (v18 < 2);
    v22 = *SF_DRAFT_PTR(uint16, (v3 + 680));
    *SF_DRAFT_PTR(_DWORD, (v3 + 728)) = a3;
    if (v22 != 0xFFFF)
        sub_80086E44(v22, (uint8)a3, BYTE1(a3), BYTE2(a3));
    v23 = *SF_DRAFT_PTR(uint16, (v3 + 682));
    if (v23 != 0xFFFF)
        sub_80086E44(v23, (uint8)a3, BYTE1(a3), BYTE2(a3));
    v24 = *SF_DRAFT_PTR(uint16, (v3 + 684));
    if (v24 != 0xFFFF)
        sub_80086E44(v24, (uint8)a3, BYTE1(a3), BYTE2(a3));
    sub_80086E44(*SF_DRAFT_PTR(uint16, (v3 + 696)), (uint8)a3, BYTE1(a3), BYTE2(a3));
    result = 5;
    *SF_DRAFT_PTR(_DWORD, (v26 + 700)) = 5;
    return result;
}

// FUNCTION_MARKER 0x800498B4u 0x800498b4
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800498B4(void)
{
    uint32 node, body, transform, index, value, fourth;
    uint32 matrix_padding = 0u, point_padding = 0u;
    int matrix_bound = 0, point_bound = 0;
    sint32 result, selected[3], bounds[8], minimum_y, maximum_y;
    sint16 corners[32];

    union
    {
        uint16 halves[16];
        uint32 words[8];
    } matrix;

    FUNCTION_MARKER(0x800498B4u, "SCUS_942.40");
    node = r_u32(0x80115FD4u);
    if (!node)
    {
        /* TODO Bind the original incoming result for an empty list */
        return (sint32)sf_native_point_list_input(0u, 0u);
    }
    do
    {
        body = r_u32(node + 12u);
        if ((uint32)r_u8(node + 34u) - 1u < 2u)
            result = sub_80048B0C(node);
        else
        {
            result = 3;
            if (r_u8(body + 265u) == 3u)
            {
                transform = r_u32(r_u32(node + 8u) + 12u);
                for (index = 0u; index < 9u; ++index)
                {
                    value = r_u16(transform + 2u * index);
                    matrix.halves[index] = (uint16)((index & 1u) ? 0u - value : value);
                }
                matrix.words[5] = r_u32(transform + 20u);
                matrix.words[6] = 0u - r_u32(transform + 24u);
                matrix.words[7] = r_u32(transform + 28u);
                sub_800D8E60(r_u32(node + 8u), sf_draft_guest_address(bounds));
                maximum_y = (sint32)(0u - (uint32)bounds[5]);
                minimum_y = (sint32)(0u - (uint32)bounds[1]);
                bounds[1] = maximum_y;
                bounds[5] = minimum_y;
                if (!matrix_bound)
                {
                    /* TODO Bind the matrix halfword left unwritten throughout this call */
                    matrix_padding = sf_native_point_list_input(node, 1u);
                    matrix_bound = 1;
                }
                matrix.halves[9] = (uint16)matrix_padding;
                sf_draft_call(0x800E29B0u, 3u, (uint32[]){sf_draft_guest_address(bounds), sf_draft_guest_address(corners), sf_draft_guest_address(&matrix)});
                selected[0] = corners[0];
                selected[1] = corners[1];
                selected[2] = corners[2];
                for (index = 1u; index < 8u; ++index)
                {
                    if (corners[4u * index + 1u] < selected[1])
                    {
                        selected[0] = corners[4u * index];
                        selected[1] = corners[4u * index + 1u];
                        selected[2] = corners[4u * index + 2u];
                    }
                }
                result = selected[0];
                if (!point_bound)
                {
                    /* TODO Bind the fourth point word left unwritten throughout this call */
                    point_padding = sf_native_point_list_input(node, 2u);
                    point_bound = 1;
                }
                fourth = point_padding;
                w_u32(body + 268u, (uint32)selected[0]);
                w_u32(body + 272u, (uint32)selected[1]);
                w_u32(body + 276u, (uint32)selected[2]);
                w_u32(body + 280u, fourth);
            }
        }
        node = r_u32(body + 420u);
    } while (node);
    return result;
}

// FUNCTION_MARKER 0x8003BE84u 0x8003be84
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_8003BE84(sint32 a1, sint32 a2)
{
    uint32 packet = 0x8011B904u + 36u * (uint32)a1;
    uint32 colour, previous, component, old_component, index, weight, result, sum;
    sint32 identity, target_identity;
    FUNCTION_MARKER(0x8003BE84u, "SCUS_942.40");
    w_u32(0x8011BB2Cu + 4u * (uint32)a1, (uint32)a2);
    if (a2 < 0)
        colour = 0x00FA6464u;
    else if (a2 < 1363)
        colour = (((uint32)a2 * 768u / 4096u) & 255u) | 0xFF00u;
    else if (a2 < 2727)
        colour = ((~(((uint32)a2 - 1363u) * 768u / 4096u) & 255u) << 8) | 255u;
    else
        colour = 255u;
    previous = r_u32(packet + 12u);
    for (index = 0u; index < 3u; ++index)
    {
        component = (colour >> (8u * index)) & 255u;
        old_component = (previous >> (8u * index)) & 255u;
        if (component >= old_component)
        {
            if (component > old_component + 10u)
                component = old_component + 10u;
        }
        else if ((sint32)component < (sint32)old_component - 10)
            component = old_component - 10u;
        colour = (colour & ~(255u << (8u * index))) | (component << (8u * index));
    }
    w_u32(packet + 12u, colour | 0x28000000u);
    identity = r_s16(r_u32(r_u32(0x80116B9Cu) + 20u));
    target_identity = r_s16(0x8011BA00u + 2u * (uint32)a1);
    result = (uint32)target_identity;
    if (identity == target_identity)
    {
        result = 0x00500000u;
        if (r_u8(0x80116B7Cu))
        {
            weight = (uint32)((sint32)((uint32)sub_800EA474((sint32)(r_u32(0x801169A4u) << 8)) + 4096u) >> 5);
            result = 0u;
            for (index = 0u; index < 3u; ++index)
            {
                component = (colour >> (8u * index)) & 255u;
                old_component = (0x00503028u >> (8u * index)) & 255u;
                sum = weight * component + (256u - weight) * old_component;
                result |= ((uint32)((sint32)sum >> 8) & 255u) << (8u * index);
            }
            result |= 0x28000000u;
            w_u32(0x8011B9E8u, result);
        }
    }
    return (sint32)result;
}

// FUNCTION_MARKER 0x800C6298u 0x800c6298
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_800C6298(sint32 event)
{
    uint32 result, elapsed, threshold, cue, next;
    uint16 failures;
    uint8 filter[2];
    FUNCTION_MARKER(0x800C6298u, "SCUS_942.40");
    if (event == 1)
    {
        result = r_u32(SF_DRAFT_GP + 1988u);
        if (!result)
            return result;
        elapsed = r_u32(SF_DRAFT_GP + 1980u) + 32u;
        threshold = r_u32(SF_DRAFT_GP + 3092u);
        w_u32(SF_DRAFT_GP + 1980u, elapsed);
        if (threshold < elapsed)
        {
            cue = r_u32(SF_DRAFT_GP + 3080u);
            if ((cue & 0xFFFFFFu) <= 0xFFFFu || (r_u32(0x801165F4u) & 0xFFFFFFu) < (cue & 0xFFFFFFu) || (cue & 3u))
            {
                sub_800EC914(SF_DRAFT_PTR(const char, 0x8001388Cu));
                w_u32(SF_DRAFT_GP + 3080u, 0x80122328u);
            }
            cue = r_u32(SF_DRAFT_GP + 3080u);
            if (r_u32(cue))
            {
                if (!sub_8006AFD0())
                {
                    sub_800ED6FC(9, 0u);
                    w_u32(SF_DRAFT_GP + 1988u, 0u);
                    return sub_800C6264();
                }
                cue = r_u32(SF_DRAFT_GP + 3080u);
                w_u32(SF_DRAFT_GP + 3092u, 64u);
                result = r_u32(cue);
                w_u32(SF_DRAFT_GP + 1980u, 0u);
                w_u32(SF_DRAFT_GP + 1996u, 0u);
                filter[0] = 1u;
                w_u32(SF_DRAFT_GP + 3088u, result);
                filter[1] = r_u8(cue + 4u);
                w_u32(SF_DRAFT_GP + 3096u, filter[1]);
                sub_800ED6FC(13, sf_draft_guest_address(filter));
                sub_800C64C0(6, (sint32)r_u32(SF_DRAFT_GP + 3088u));
                cue = r_u32(SF_DRAFT_GP + 3080u);
                w_u32(cue, 0u);
                next = cue + 12u;
                w_u32(SF_DRAFT_GP + 3080u, next);
                result = 0x80122328u;
                if (next > 0x8012237Cu)
                    w_u32(SF_DRAFT_GP + 3080u, result);
            }
            else
            {
                sub_800ED6FC(9, 0u);
                result = 1u;
                w_u32(SF_DRAFT_GP + 1988u, 0u);
                w_u32(SF_DRAFT_GP + 2004u, result);
            }
        }
        else
        {
            result = r_u32(SF_DRAFT_GP + 1996u);
            if (!result)
            {
                w_u32(SF_DRAFT_GP + 1996u, 1u);
                sub_800ED99C(0x80122388u, 16u);
                /* The original returns a signed table value, never a native pointer */
                result = (uint32)(sint32)r_s16(0x80122388u + (r_u32(SF_DRAFT_GP + 3096u) << 1));
                w_u32(SF_DRAFT_GP + 3092u, result);
            }
        }
        return result;
    }
    result = 5u;
    if (event == 5)
    {
        failures = (uint16)(r_u16(SF_DRAFT_GP + 2000u) + 1u);
        w_u16(SF_DRAFT_GP + 2000u, failures);
        result = (sint16)failures < 6;
        if (!result)
        {
            sub_800ED6FC(9, 0u);
            w_u32(SF_DRAFT_GP + 1988u, 0u);
            result = sub_800C6264();
            w_u16(SF_DRAFT_GP + 2000u, 0u);
        }
    }
    return result;
}

// FUNCTION_MARKER 0x800558C0u 0x800558c0
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800558C0(sint32 a1)
{
    sint32 screen_point[3];
    FUNCTION_MARKER(0x800558C0u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int v3;
    int v4;
    int v5;
    int *v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int result;
    int v21[4];

    v3 = *SF_DRAFT_PTR(__int16, (a1 + 30));
    v4 = 0;
    if (v3 >= 0)
    {
        v5 = 2 * v3;
        do
        {
            v6 = SF_DRAFT_PTR(int, SF_DRAFT_PTR(uint32, 0x80137740u)[8 * v5 + 8 * v3 + 2 * v3]);
            v7 = *((__int16 *)v6 + 19);
            v8 = *((uint16 *)v6 + 18) - 1;
            *((_WORD *)v6 + 18) = v8;
            if (v8 << 16)
            {
                v21[0] = *((__int16 *)v6 + 40);
                v21[1] = *((__int16 *)v6 + 41);
                v21[2] = *((__int16 *)v6 + 42);
                sub_800C6EAC(sf_draft_guest_address(v6), sf_draft_guest_address(&screen_point[0]));
                if (screen_point[2] <= 0 || (v6[16] = screen_point[0] - (screen_point[1] << 16), sub_800C6EAC(sf_draft_guest_address(v21), sf_draft_guest_address(&screen_point[0])), screen_point[2] <= 0))
                {
                    v6[16] = 67109888;
                    v6[14] = 67109888;
                }
                else
                {
                    v6[14] = screen_point[0] - (screen_point[1] << 16);
                    v9 = (screen_point[2] >> 2) - (screen_point[2] >> 4) + *SF_DRAFT_PTR(char, (a1 + 38)) - 16;
                    if (v9 < 0)
                        v6[11] = 0;
                    else
                        v6[11] = v9;
                }
                v10 = v6[4];
                *v6 += v10;
                v11 = v6[5];
                *((_WORD *)v6 + 40) += v10;
                if (v11 < 0)
                    v12 = -(-v11 >> 12);
                else
                    v12 = v11 >> 12;
                v13 = v6[6];
                v14 = v6[1] + v12;
                *((_WORD *)v6 + 41) += v12;
                v15 = v6[2];
                v16 = v6[6];
                v4 = v3;
                v6[1] = v14;
                LOWORD(v14) = *((_WORD *)v6 + 42) + v13;
                v6[2] = v15 + v16;
                *((_WORD *)v6 + 42) = v14;
                v3 = v7;
            }
            else
            {
                sub_8004BEDC(a1, sf_draft_guest_address(v6), v4, v3);
                v3 = v7;
            }
            v5 = 2 * v3;
        } while (v3 >= 0);
    }
    result = *SF_DRAFT_PTR(__int16, (a1 + 30));
    if (result < 0)
        *SF_DRAFT_PTR(_DWORD, (v1 + 2684)) = 0;
    return result;
}

sint32 sub_800CF77C(uint32 a1, sint32 a2, uint32 a3)
{
    struct
    {
        uint8 prefix[16];
        sint16 coordinates[4];
        sint32 count;
        sint32 sums[3];
    } accumulation;

    sint32 position[4], denominator, numerator;
    uint16 *output = SF_DRAFT_PTR(uint16, a3);
    uint32 matrix, node, bounds, index;
    FUNCTION_MARKER(0x800CF77Cu, "SCUS_942.40");
    matrix = r_u32((uint32)a2 + 12u);
    accumulation.coordinates[0] = (sint16)r_u32(matrix + 20u);
    accumulation.coordinates[1] = (sint16)r_u32(matrix + 24u);
    accumulation.coordinates[2] = (sint16)r_u32(matrix + 28u);
    accumulation.sums[2] = 0;
    accumulation.sums[1] = 0;
    accumulation.sums[0] = 0;
    accumulation.count = 0;
    sub_800DC780(r_u32((uint32)a2 + 12u), 0u, sf_draft_guest_address(position));
    node = a1;
    while (node != 0u)
    {
        bounds = r_u32(r_u32(node) + 16u);
        if ((r_u32(bounds + 40u) & 0x01000000u) != 0u && r_s32(bounds) < position[0] && position[0] < r_s32(bounds + 16u) && r_s32(bounds + 8u) < position[2] && position[2] < r_s32(bounds + 24u))
            sub_800D298C((sint32)r_u32(bounds + 32u), (sint32)sf_draft_guest_address(&accumulation));
        node = r_u32(node + 8u);
    }
    denominator = accumulation.count;
    if (denominator == 0)
    {
        output[2] = 450u;
        output[1] = 450u;
        output[0] = 450u;
        return 0;
    }
    for (index = 0u; index < 3u; ++index)
    {
        numerator = accumulation.sums[index];
        if (denominator == -1 && (uint32)numerator == 0x80000000u)
        {
            fprintf(stderr, "Original sub_800CF77C BREAK6 division overflow\n");
            abort();
        }
        output[index] = (uint16)((uint32)(numerator / denominator) << 4);
    }
    return 0;
}

// FUNCTION_MARKER 0x80075F98u 0x80075f98
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80075F98(sint32 a1)
{
    FUNCTION_MARKER(0x80075F98u, "SCUS_942.40");
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    bool v10;
    int v11;
    int v12;
    int v13 = SF_DRAFT_GP;
    int v14 = SF_DRAFT_GP;
    _DWORD *v15;
    int v16;
    int v17;
    int v18;
    _DWORD *v19;
    int v20;
    int v21;
    int v22;
    char v24[72];
    uint32 projection[19];
    uint32 projection_aux[4];

    v2 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) + 32)) + 4));
    projection[18] = sf_draft_guest_address(projection_aux);
    (*SF_DRAFT_PTR(uint32, 0x80128E20u)) = 3;
    (*SF_DRAFT_PTR(uint32, 0x80128E28u)) = (int)(*SF_DRAFT_PTR(uint32, 0x80128E2Cu));
    v3 = v2;
    v4 = 0;
    if (v2 >= 0)
    {
        v5 = 4 * v2;
        while (1)
        {
            v6 = *SF_DRAFT_PTR(_DWORD, (v5 + *SF_DRAFT_PTR(_DWORD, (a1 + 24))));
            v7 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) + 32)) + *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 16)) + 32)) + 20)) + 32 * v3;
            if (v3 != v2)
                goto LABEL_11;
            v8 = 76 * *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, (76 * (*SF_DRAFT_PTR(_WORD, (a1 + 20)) & 0x3FF) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52)) + 2)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
            v9 = *SF_DRAFT_PTR(uint8, (v8 + 36));
            v10 = v9 != 0;
            v11 = 32 * v9;
            if (!v10)
            {
                v12 = *SF_DRAFT_PTR(_DWORD, (v8 + 36)) & 0x3000;
                if (v12 == 4096)
                    v11 = 608;
                else
                    v11 = v12 == 0x2000 ? 0x280 : 0;
            }
            v7 = *SF_DRAFT_PTR(int, (SF_DRAFT_PTR(char, (*SF_DRAFT_PTR(uint32, 0x8010C388u))) + v11));
            if (v7)
                break;
            v4 *= 2;
        LABEL_13:
            --v3;
            v5 = 4 * v3;
            if (v3 < 0)
                return v4;
        }
        v6 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 24)) + 32));
    LABEL_11:
        projection_aux[3] = (uint32)v6;
        sub_80076630(sf_draft_guest_address(v24), v7, 0, 0);
        sub_80077BFC(v6);
        v4 *= 2;
        if (sub_80077278(sf_draft_guest_address(v24), *SF_DRAFT_PTR(__int16, (v13 + 3484)), sf_draft_guest_address(projection), sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8012C7B8u))))
        {
            v15 = SF_DRAFT_PTR(_DWORD, r_u32((v14 + 3208)));
            v16 = projection[9];
            v17 = projection[10];
            v18 = projection[11];
            v15[8] = projection[8];
            v15[9] = v16;
            v15[10] = v17;
            v15[11] = v18;
            v19 = SF_DRAFT_PTR(_DWORD, r_u32((v14 + 3208)));
            v4 |= 1u;
            v20 = projection[5];
            v21 = projection[6];
            v22 = projection[7];
            v19[4] = projection[4];
            v19[5] = v20;
            v19[6] = v21;
            v19[7] = v22;
        }
        goto LABEL_13;
    }
    return v4;
}

// FUNCTION_MARKER 0x800CB250u 0x800cb250
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_800CB250(sint32 a1, uint32 a2, sint16 a3, sint32 a4, sint8 a9, sint8 a10, sint32 a11, uint32 a12)
{
    _DWORD *native_a2 = SF_DRAFT_PTR(_DWORD, a2);
    uint32 *native_a12 = SF_DRAFT_PTR(uint32, a12);
    sint32 position[3];
    FUNCTION_MARKER(0x800CB250u, "SCUS_942.40");
    int v12 = SF_DRAFT_GP;
    __int16 v17;
    int *v18;
    int result;
    int v20;
    int v21;
    int v22;
    int v23;
    int v24;
    int v25;
    v17 = *SF_DRAFT_PTR(_WORD, (v12 + 2020));
    *SF_DRAFT_PTR(_WORD, (v12 + 2020)) = v17 + 1;
    v18 = SF_DRAFT_PTR(int, 0x8012D698u + 244u * (uint32)(sint32)v17);
    result = sub_800DB558(sf_draft_guest_address(v18));
    if (!result)
    {
        v18[5] = -1;
        *((_WORD *)v18 + 2) = a3;
        *((_BYTE *)v18 + 8) = a9;
        v18[3] = a4;
        *((_BYTE *)v18 + 9) = (uint8)v17;
        *((_BYTE *)v18 + 10) = a10;
        *((_WORD *)v18 + 3) = 0;
        v18[35] = 0;
        v18[36] = 0;
        v18[37] = 0;
        v18[38] = 0;
        v18[39] = 0;
        *((_BYTE *)v18 + 18) = 0;
        *((_BYTE *)v18 + 17) = 0;
        *((_BYTE *)v18 + 16) = 0;
        *((_BYTE *)v18 + 240) = 0;
        *((_BYTE *)v18 + 224) = 0x80;
        *((_BYTE *)v18 + 225) = 0x80;
        *((_BYTE *)v18 + 226) = 0x80;
        v20 = (*SF_DRAFT_PTR(uint32, 0x80130EE4u));
        v21 = (*SF_DRAFT_PTR(uint32, 0x80130EE8u));
        v18[26] = (*SF_DRAFT_PTR(uint32, 0x80130EE0u));
        v18[27] = v20;
        v18[28] = v21;
        v22 = (*SF_DRAFT_PTR(uint32, 0x80130EF0u));
        v23 = (*SF_DRAFT_PTR(uint32, 0x80130EF4u));
        v18[29] = (*SF_DRAFT_PTR(uint32, 0x80130EECu));
        v18[30] = v22;
        v18[31] = v23;
        v24 = (*SF_DRAFT_PTR(uint32, 0x80130EFCu));
        v18[32] = (*SF_DRAFT_PTR(uint32, 0x80130EF8u));
        v18[33] = v24;
        sub_800E90D4(0, sf_draft_guest_address(v18 + 6));
        v25 = *v18;
        v18[34] = sf_draft_guest_address(v18 + 6);
        sub_800DC780(v25, a1, sf_draft_guest_address(&position[0]));
        position[0] += *native_a2;
        position[1] += native_a2[1];
        position[2] += native_a2[2];
        sub_800DC8AC(*v18, a1, sf_draft_guest_address(&position[0]));
        result = 0;
        *native_a12 = sf_draft_guest_address(v18);
    }
    return result;
}

// FUNCTION_MARKER 0x80019B94u 0x80019b94
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80019B94(sint32 a1, sint32 a2, uint32 a3)
{
    _DWORD *native_a3 = SF_DRAFT_PTR(_DWORD, a3);
    FUNCTION_MARKER(0x80019B94u, "SCUS_942.40");
    int v6;
    __int16 v7;
    int v8;
    int result;
    __int16 v10;
    __int16 v11;
    __int16 v12;
    int v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int v18;
    __int16 v19[10];
    int v20;
    int v21;
    int v22;
    __int16 v23;
    __int16 v24;
    __int16 v25;
    __int16 v26;
    __int16 v27;
    __int16 v28;
    __int16 v29;
    __int16 v30;
    __int16 v31;

    v10 = (*SF_DRAFT_PTR(uint32, 0x80010168u));
    v11 = (*SF_DRAFT_PTR(uint32, 0x8001016Cu));
    v12 = (*SF_DRAFT_PTR(uint32, 0x80010170u));
    v23 = *SF_DRAFT_PTR(_WORD, a2);
    v24 = (0u - *SF_DRAFT_PTR(_WORD, (a2 + 2)));
    v25 = *SF_DRAFT_PTR(_WORD, (a2 + 4));
    v26 = (0u - *SF_DRAFT_PTR(_WORD, (a2 + 6)));
    v27 = *SF_DRAFT_PTR(_WORD, (a2 + 8));
    v6 = (0u - *SF_DRAFT_PTR(uint16, (a2 + 10)));
    v28 = (0u - *SF_DRAFT_PTR(_WORD, (a2 + 10)));
    v29 = *SF_DRAFT_PTR(_WORD, (a2 + 12));
    v30 = (0u - *SF_DRAFT_PTR(_WORD, (a2 + 14)));
    v7 = *SF_DRAFT_PTR(_WORD, (a2 + 16));
    v13 = v25;
    v14 = (__int16)v6;
    v31 = v7;
    v15 = v7;
    if ((_WORD)v6)
    {
        v14 = 0;
        sub_800C720C(sf_draft_guest_address(&v13), sf_draft_guest_address(&v13));
    }
    v19[3] = 0;
    v19[0] = v15;
    v19[6] = -(__int16)v13;
    v19[1] = v10;
    v19[4] = v11;
    v19[7] = v12;
    v19[2] = v13;
    v19[5] = v14;
    v19[8] = v15;
    v16 = *SF_DRAFT_PTR(_DWORD, (a2 + 20));
    v17 = *SF_DRAFT_PTR(_DWORD, (a2 + 24));
    v8 = *SF_DRAFT_PTR(_DWORD, (a2 + 28));
    v20 = v16;
    v17 = -v17;
    v21 = v17;
    v18 = v8;
    v22 = v8;
    sub_800EADF4(sf_draft_guest_address(v19), a1, sf_draft_guest_address(native_a3));
    *native_a3 += v20;
    native_a3[1] += v21;
    result = native_a3[2] + v22;
    native_a3[2] = result;
    return result;
}

// FUNCTION_MARKER 0x800CC47Cu 0x800cc47c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800CC47C(void)
{
    FUNCTION_MARKER(0x800CC47Cu, "SCUS_942.40");
    int v0 = SF_DRAFT_GP;
    int v1;
    int v2;
    int *v3;
    int v4;
    int v5;
    char v6;
    int v7;
    _DWORD *v8;
    char v9;
    int v10;
    __int16 v11;
    int v12;
    int v13;
    int v15;

    v1 = 0;
    if (*SF_DRAFT_PTR(int, (v0 + 2140)) > 0)
    {
        v2 = 0;
        while (1)
        {
            v3 = SF_DRAFT_PTR(int, 0x8012FA38u + 4u * (uint32)v2);
            v4 = SF_DRAFT_PTR(uint32, 0x8012FA38u)[v2 + 10];
            v5 = SF_DRAFT_PTR(uint32, 0x8012FA38u)[v2 + 2];
            if (v1 == 1)
                break;
            if (v4)
            {
                v7 = *SF_DRAFT_PTR(_DWORD, (v4 + 12));
                v8 = SF_DRAFT_PTR(_DWORD, (v7 + 20));
                v9 = *SF_DRAFT_PTR(_BYTE, (v4 + 10));
                *SF_DRAFT_PTR(_DWORD, (v4 + 40)) = 0;
                *SF_DRAFT_PTR(_BYTE, (v4 + 10)) = v9 | 2;
                goto LABEL_7;
            }
        LABEL_19:
            ++v1;
            v2 += 11;
            if (v1 >= *SF_DRAFT_PTR(sint32, (v0 + 2140)))
                goto LABEL_20;
        }
        v7 = *SF_DRAFT_PTR(_DWORD, (v5 + 12));
        v8 = SF_DRAFT_PTR(_DWORD, (v7 + 20));
        v6 = *SF_DRAFT_PTR(_BYTE, (v5 + 10));
        *SF_DRAFT_PTR(_DWORD, (v5 + 40)) = 0;
        *SF_DRAFT_PTR(_BYTE, (v5 + 10)) = v6 | 2;
    LABEL_7:
        v3[1] = v7;
        v3[3] = 0;
        *((_WORD *)v3 + 8) = *v8;
        v10 = v8[1];
        if (v1)
            v11 = v10 + 128;
        else
            v11 = v10 + 40;
        *((_WORD *)v3 + 9) = v11;
        v12 = v8[2];
        v3[6] = 0;
        v3[9] = 0;
        v3[8] = 0;
        v3[7] = 0;
        *((_WORD *)v3 + 10) = v12;
        if (v1 == 1)
        {
            v13 = *SF_DRAFT_PTR(_DWORD, (v0 + 2128)) + 64;
        }
        else
        {
            v13 = *SF_DRAFT_PTR(_DWORD, (v0 + 2128));
            *((_WORD *)v3 + 11) = v13;
            if (!v1)
            {
            LABEL_15:
                if (v4)
                {
                    if ((*SF_DRAFT_PTR(_BYTE, (v4 + 10)) & 0x10) != 0)
                    {
                        v3[3] = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v4 + 16)) + 28));
                        if (v1)
                        {
                            v15 = *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, r_u32((v4 + 24))) + 16));
                            *((_WORD *)v3 + 8) -= *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, r_u32((v4 + 24))) + 4)) >> 5;
                            *((_WORD *)v3 + 10) -= v15 >> 5;
                        }
                    }
                }
                goto LABEL_19;
            }
            LOWORD(v13) = v13 - 140;
        }
        *((_WORD *)v3 + 11) = v13;
        goto LABEL_15;
    }
LABEL_20:
    SF_DRAFT_PTR(uint32, 0x8012FA3Cu)[11 * *SF_DRAFT_PTR(_DWORD, (v0 + 2140))] = 0;
    sub_800CC700();
}

// FUNCTION_MARKER 0x800C0A78u 0x800c0a78
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
void sub_800C0A78(sint32 a1)
{
    FUNCTION_MARKER(0x800C0A78u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    int v2;
    int v3;
    int v4;
    int v5;
    int *v6;
    int v7 = SF_DRAFT_GP;
    int v8;
    int v9;
    int v10;
    int v11 = SF_DRAFT_GP;
    int v12;
    int v13;
    int v14 = SF_DRAFT_GP;

    v2 = *SF_DRAFT_PTR(_DWORD, (v1 + 1884));
    if (v2)
    {
        v3 = *SF_DRAFT_PTR(__int16, (v1 + 1892));
        v4 = 24 * v3 + v2;
        if (*SF_DRAFT_PTR(char, (v4 + 4)) != -1 && *SF_DRAFT_PTR(_DWORD, (v1 + 1896)) != a1)
        {
            if (a1)
            {
                *SF_DRAFT_PTR(_DWORD, (v1 + 1900)) = 0;
                v5 = 0;
                v6 = SF_DRAFT_PTR(int, SF_DRAFT_PTR(uint32, 0x8012FF98u)[sub_800C302C(*SF_DRAFT_PTR(uint8, (v4 + 3)))]);
                if (*SF_DRAFT_PTR(__int16, (*v6 + 6)) > 0)
                {
                    do
                    {
                        if (sub_800F2C24(*SF_DRAFT_PTR(uint8, (24 * *SF_DRAFT_PTR(__int16, (v7 + 1892)) + *SF_DRAFT_PTR(_DWORD, (v7 + 1884)) + 3)), (__int16)v5) << 16)
                        {
                            v8 = *SF_DRAFT_PTR(_DWORD, (v7 + 1900));
                            *SF_DRAFT_PTR(_DWORD, (v7 + 1896)) = 1;
                            SF_DRAFT_PTR(uint8, 0x80130D08u)[v8] = v5;
                            v9 = *SF_DRAFT_PTR(__int16, (v7 + 1892));
                            ++*SF_DRAFT_PTR(_DWORD, (v7 + 1900));
                            sub_800F58E8(*SF_DRAFT_PTR(uint8, (24 * v9 + *SF_DRAFT_PTR(_DWORD, (v7 + 1884)) + 3)), (__int16)v5);
                        }
                        ++v5;
                    } while (v5 < *SF_DRAFT_PTR(__int16, (*v6 + 6)));
                }
            }
            else
            {
                v10 = *SF_DRAFT_PTR(_DWORD, (v1 + 1900));
                *SF_DRAFT_PTR(_DWORD, (v1 + 1896)) = 0;
                if (v10)
                {
                    v12 = 0;
                    sub_800E3F34();
                    if (*SF_DRAFT_PTR(int, (v11 + 1900)) > 0)
                    {
                        do
                        {
                            v13 = (uint8)SF_DRAFT_PTR(uint8, 0x80130D08u)[v12++];
                            sub_800F5B18(*SF_DRAFT_PTR(uint8, (24 * *SF_DRAFT_PTR(__int16, (v11 + 1892)) + *SF_DRAFT_PTR(_DWORD, (v11 + 1884)) + 3)), v13);
                        } while (v12 < *SF_DRAFT_PTR(sint32, (v11 + 1900)));
                    }
                    *SF_DRAFT_PTR(_DWORD, (v11 + 1900)) = 0;
                    sub_800E3F44();
                }
                else if ((__int16)sub_800BFC68(*SF_DRAFT_PTR(_DWORD, (v1 + 1888)), v3, *SF_DRAFT_PTR(uint8, (v4 + 9)), *SF_DRAFT_PTR(_WORD, (v4 + 10))) == -1)
                {
                    *SF_DRAFT_PTR(_DWORD, (v14 + 1896)) = 1;
                }
            }
        }
    }
}

// FUNCTION_MARKER 0x80045138u 0x80045138
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80045138(void)
{
    FUNCTION_MARKER(0x80045138u, "SCUS_942.40");
    int v0;
    int *v1;
    int v2;
    int v3;
    int v4;
    int *v5;
    int *v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int *v11;
    int v12;
    int *v13;
    BOOL result;
    int v15[4];
    int v16;
    __int16 v17;
    __int16 v18;

    v0 = 0;
    v1 = SF_DRAFT_PTR(uint32, 0x8012B828u);
    v2 = 0;
    v3 = 0;
    do
    {
        v4 = SF_DRAFT_PTR(uint32, 0x80127CE8u)[v2];
        if (*v1 < 0)
            goto LABEL_16;
        if (!*SF_DRAFT_PTR(_DWORD, r_u32((60 * *v1 + (*SF_DRAFT_PTR(uint32, 0x80116994u))))))
        {
            if (!*SF_DRAFT_PTR(_DWORD, (v4 + 12)))
                goto LABEL_16;
            v13 = SF_DRAFT_PTR(int, 0x80115D84u);
            *SF_DRAFT_PTR(_DWORD, (v4 + 12)) = 0;
            v12 = *v13;
            goto LABEL_15;
        }
        if (!*SF_DRAFT_PTR(_DWORD, (v4 + 12)))
        {
            v5 = SF_DRAFT_PTR(int, 0x80115D84u);
            *SF_DRAFT_PTR(_DWORD, (v4 + 12)) = SF_DRAFT_PTR(uint32, 0x8011C97Cu)[v3];
            sub_800C818C(*v5, v4);
        }
        v6 = SF_DRAFT_PTR(int, r_u32(((*SF_DRAFT_PTR(uint32, 0x80116B9Cu)) + 12)));
        v7 = v6[1];
        v8 = v6[2];
        v9 = v6[3];
        v15[0] = *v6;
        v15[2] = v8;
        v15[3] = v9;
        v15[1] = -v7;
        sub_800E0364(sf_draft_guest_address(v15), *SF_DRAFT_PTR(_DWORD, (v4 + 12)) + 20, sf_draft_guest_address(&v16));
        if (v16 < 192)
        {
            sub_8008C900(*SF_DRAFT_PTR(uint8, (v4 + 22)), sf_draft_guest_address(&v17), sf_draft_guest_address(&v18));
            v10 = v18 ? (uint8)SF_DRAFT_PTR(uint8, 0x8010C38Fu)[32 * v18] : 0;
            if (v18 != 15)
            {
                sub_8008CC68(0xFFFFFFFFu, v17, v18, v10, 0);
                if ((uint8)sub_8008CF8C(0))
                {
                    v11 = SF_DRAFT_PTR(int, 0x80115D84u);
                    *v1 = -1;
                    v12 = *v11;
                LABEL_15:
                    sub_800C8218(v12, v4);
                }
            }
        }
    LABEL_16:
        ++v1;
        ++v2;
        result = ++v0 < 30;
        v3 += 9;
    } while (v0 < 30);
    return result;
}

// FUNCTION_MARKER 0x8001629Cu 0x8001629c
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_8001629C(void)
{
    FUNCTION_MARKER(0x8001629Cu, "SCUS_942.40");
    int v0;
    int v1;
    int v2 = SF_DRAFT_GP;
    int i;
    int v4;
    int v5 = SF_DRAFT_GP;
    uint32 result;

    v0 = sub_8006B854(2);
    sub_8006B824(2, 0);
    v1 = (*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u)));
    (*SF_DRAFT_PTR(uint8, 0x80116962u)) = 1;
    sub_800C7A8C(v1);
    sub_800D7A28(384, 240);
    sub_800D79E8(0);
    sub_800CADE4(0, 0);
    sub_8013E8F4();
    sub_80082EC0();
    sub_80082EC0();
    if (*SF_DRAFT_PTR(_DWORD, (v2 + 16)) == 3)
        sub_80016094();
    if ((*SF_DRAFT_PTR(uint8, 0x8013D558u)))
    {
        sub_800CA618();
        if (*SF_DRAFT_PTR(_DWORD, (v2 + 16)) == 4)
            goto LABEL_13;
        if ((*SF_DRAFT_PTR(uint8, 0x8013D549u)) != 33)
        {
            for (i = 0; i < 12; ++i)
            {
                v4 = (uint8)SF_DRAFT_PTR(uint8, 0x80102AE8u)[i];
                if (SF_DRAFT_PTR(uint8, 0x80127CA8u)[v4])
                    sub_8008040C(v4, 0);
            }
            sub_80082724();
        }
    }
    if (*SF_DRAFT_PTR(_DWORD, (v2 + 16)) != 4)
    {
        sub_80016F90(2);
        sub_800E5000(0);
        sub_800CA718();
        sub_800E5000(0);
        sub_800CA780(-1, 7, 0x8001625Cu);
    }
LABEL_13:
    (*SF_DRAFT_PTR(uint8, 0x8013D558u)) = 0;
    if ((*SF_DRAFT_PTR(uint8, 0x8013D549u)))
    {
        if ((*SF_DRAFT_PTR(uint8, 0x8013D549u)) == 33)
            sub_800C8A9C(0x80016BFCu, 2, 0);
        else
            sub_80015364((*SF_DRAFT_PTR(uint8, 0x8013D549u)), 3u, (*SF_DRAFT_PTR(uint32, 0x8013D54Cu)), (*SF_DRAFT_PTR(uint32, 0x8013D550u)), 0, 0, 0, 0);
    }
    sub_8006B824(2, v0);
    sub_800CA618();
    result = r_u32(v5 + 24);
    if (result)
    {
        *SF_DRAFT_PTR(_DWORD, (v5 + 24)) = 0;
        return sf_draft_call(result, 0, NULL);
    }
    return result;
}

// FUNCTION_MARKER 0x80035D58u 0x80035d58
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
sint32 sub_80035D58(uint32 a1)
{
    _DWORD *native_a1 = SF_DRAFT_PTR(_DWORD, a1);
    FUNCTION_MARKER(0x80035D58u, "SCUS_942.40");
    int v2;
    int v3;
    int result;
    uint8 v5;
    int v6;
    int *v7;
    int v8;
    int v9;
    signed int v10;
    signed int v11;
    int v12;
    int v13;
    int v14;

    v2 = (*SF_DRAFT_PTR(uint32, 0x8010BB9Cu));
    v3 = *SF_DRAFT_PTR(_DWORD, (76 * (*SF_DRAFT_PTR(uint32, 0x801169D4u)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
    native_a1[88] = native_a1[89];
    result = 8;
    v5 = 0;
    if (*SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, (v3 + 16)) + 8)) == 8)
        goto LABEL_24;
    v6 = 0;
    v7 = SF_DRAFT_PTR(int, v2);
    while (1)
    {
        v8 = *v7;
        v9 = v7[1];
        v10 = 5;
        v13 = *v7;
        v14 = v9;
        if (((unsigned int)&v13 & 3) != 0)
            v10 = 8 * ((unsigned int)&v13 & 3) + 5;
        *(&v13 + (v10 >> 5)) &= ~(1 << (v10 & 0x1F));
        v11 = 5;
        if (((unsigned int)&v14 & 3) != 0)
            v11 = 8 * ((unsigned int)&v14 & 3) + 5;
        *(&v14 + (v11 >> 5)) &= ~(1 << (v11 & 0x1F));
        if (v6 != 3 && (v8 || v9) && (v7[2] || v7[3] || v7[4]))
            break;
        ++v6;
        v7 += 7;
        if (v6 >= 4)
            goto LABEL_15;
    }
    v5 = 1;
LABEL_15:
    v12 = native_a1[6];
    result = v5;
    if (v12)
    {
        result = 1;
        if (v5)
        {
            native_a1[89] = 1;
        }
        else
        {
            result = 3;
            if (v12 == 2)
                native_a1[89] = 2;
            else
                native_a1[89] = 3;
        }
        return result;
    }
    if (v5 || (result = (unsigned int)*SF_DRAFT_PTR(uint8, (*SF_DRAFT_PTR(_DWORD, (v3 + 16)) + 8)) - 1 < 2, (unsigned int)*SF_DRAFT_PTR(uint8, (*SF_DRAFT_PTR(_DWORD, (v3 + 16)) + 8)) - 1 >= 2) || (result = (unsigned int)(native_a1[89] - 2) < 2, (unsigned int)(native_a1[89] - 2) >= 2))
    {
    LABEL_24:
        native_a1[89] = 0;
    }
    return result;
}
