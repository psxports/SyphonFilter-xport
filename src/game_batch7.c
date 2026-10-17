#include "game_draft.h"
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);

/* TODO Resolve external dependency signatures */
sint32 sub_80017530(uint32 text, sint32 width);
uint32 sub_80017698();
uint32 sub_8001D1F0(uint8 enabled, uint32 entity, uint32 other, uint8 flag);
uint32 sub_80020BC0(uint32 entity);
uint32 sub_80020F48(uint32 source, uint32 follower);
uint32 sub_80023130(uint32 entity, uint32 request, uint32 mode, uint32 complete_output, uint32 changed_output);
uint32 sub_8002CFAC();
uint32 sub_8002D224(sint32 entity);
uint32 sub_80040BA8(sint32 mode);
uint32 sub_80040E7C(void);
uint32 sub_80040F04(uint32 phase);
uint32 sub_8006C9D4(sint32 mode, sint32 entity_index);
uint32 sub_80088E58(uint32 unused, uint32 owner, uint32 bounds, uint8 force);
uint32 sub_8008C5E0();
void sub_8008C6A4(void);
uint32 sub_80092808();
uint32 sub_800CFC9C();
uint32 sub_800CFD84();
uint32 sub_800F5914();
uint32 sub_800F79B4(uint32 bank_program, uint32 note_fine, uint32 left, uint32 right);
uint32 sub_800F7A94();
uint32 sub_800F8794();
uint32 sub_800F903C();
sint32 sub_800FED54(uint32 voice, sint32 bank_program, sint16 note);

sint32 sub_800426A0(uint32 a1)
{
    FUNCTION_MARKER(0x800426A0u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int *v2;

    int v4;
    int *v5;
    int v6;
    int *v7;
    int v8;
    int *v9;

    int v11;

    int v13;
    int *v14;
    int *v15;
    int v16;
    int *v17;
    int *v18;
    int v19;
    int *v20;
    int *v21;
    int v22;
    int *v23;
    int *v24;
    int v25;

    int *v27;
    int v28;
    int *v29;
    int v30;
    int v32;

    __int16 v34;
    __int16 v35;
    int *v36;
    __int16 v37;
    unsigned int v38;
    int v39;
    int v40;
    int *v41;
    int *v42;
    int v43;
    int *v44;

    int v46;
    int *v47;
    int *v48;
    int *v49;
    int v50;

    int *v52;
    int v53;
    int v54;
    int v55;
    int v56;
    int v57;
    int v58;
    int v59;
    int v60;
    int v61;
    uint16 v62;
    uint16 v63;
    uint16 v64;
    uint16 v65;
    uint16 v66;
    int v67;
    int v68;
    int *v69;
    int v70;
    int v71;
    int v72;
    int v73;
    int v74;
    int v75;
    int v76;
    int v77;
    int v78;
    int v79;
    int *v80;
    int v81;
    int v82;
    int v83;
    __int64 v84; // kr00_8
    int v85;
    __int16 v86;
    int v87;
    int v88;
    int v89;
    int v90;
    int v91;
    int *v92;
    int v93;
    int v94;
    int v95;
    int v96;

    v2 = SF_DRAFT_PTR(int, sub_80039F60(46));
    if ((*SF_DRAFT_PTR(uint32, 0x8010C370u)) >= 0)
    {
    LABEL_12:
        if (!(uint8)sub_80040B50(a1, sf_draft_guest_address(&(*SF_DRAFT_PTR(uint32, 0x8010C370u)))))
            return 0;
        v11 = (*SF_DRAFT_PTR(uint32, 0x8010C370u));
        if ((*SF_DRAFT_PTR(uint32, 0x8010C370u)) >= 0)
        {
            if (!a1)
            {
            LABEL_39:
                v53 = 0;
                v54 = (50 * v11) >> 31;
                v55 = 0;
                v56 = (v11 << 12) / 12;
                v57 = (-50 * v11) >> 31;
                v58 = (int)((uint64)(35791394150LL * v11) >> 32) >> 1;
                v59 = (int)((0xFFFFFFF7AAAAAA9ALL * v11) >> 32) >> 1;
                *((_WORD *)v2 + 36) = v56;
                *((_WORD *)v2 + 14) = v56;
                *((_WORD *)v2 + 103) = v56;
                *((_WORD *)v2 + 81) = v56;
                *((_WORD *)v2 + 59) = v56;
                do
                {
                    v60 = v58 - v54;
                    if (!v53)
                        v60 = v59 - v57;
                    v61 = v60 + 2;
                    if (!v53)
                        v61 = v60 - 2;
                    v62 = -140;
                    if (v53)
                        v62 = 140;
                    v63 = -137;
                    if (v53)
                        v63 = 137;
                    v64 = -155;
                    if (v53)
                        v64 = 155;
                    v65 = 1;
                    if (v53)
                        v65 = -1;
                    v66 = -2;
                    if (v53)
                    {
                        v66 = 2;
                        v67 = 31 * v11 / 12;
                    }
                    else
                    {
                        v67 = -31 * v11 / 12;
                    }
                    v68 = v58 - v54;
                    if (!v53)
                        v68 = v59 - v57;
                    v69 = &SF_DRAFT_PTR(uint32, 0x8011C498u)[v55];
                    v70 = v60 << 16;
                    if (v53)
                        v71 = v70 | 0xFFFF;
                    else
                        v71 = v70 | 1;
                    v69[4] = v71;
                    v72 = v62 | (v60 << 16);
                    v73 = v61 << 16;
                    v69[16] = v72;
                    v69[5] = v72;
                    if (v53)
                        v74 = v73 | 0xFFFF;
                    else
                        v74 = v73 | 1;
                    v69[6] = v74;
                    v55 += 36;
                    ++v53;
                    v75 = v63 | (-65536 * v60);
                    v69[7] = v62 | (v61 << 16);
                    v69[15] = v63 | (v60 << 16);
                    v69[14] = v62 | (-65536 * v60);
                    v69[22] = v63 | (-65536 * v61);
                    v69[25] = v64 | (-65536 * v60);
                    v69[23] = v64 | (-65536 * v61);
                    v69[31] = v66 | (v67 << 16);
                    v69[32] = v65 | (v67 << 16);
                    v69[34] = v65 | (v68 << 16);
                    v69[13] = v75;
                    v69[24] = v75;
                    v69[33] = v66 | (v68 << 16);
                } while (v53 < 2);
                v76 = 0;
                v77 = 10 * v11;
                v78 = -4;
                v79 = 0;
                do
                {
                    v80 = &SF_DRAFT_PTR(uint32, 0x8011C138u)[v79];
                    v81 = (v78 * v77 / 12) << 16;
                    v82 = (uint16)(139 - (__int16)(5 * v11) / 12) | v81;
                    if ((v76 & 1) == 0)
                        v82 = (uint16)(139 - 8 * v11 / 12) | v81;
                    v80[4] = v82;
                    v83 = v78 * v77;
                    v84 = 715827883LL * v78 * v77;
                    ++v78;
                    v79 += 6;
                    ++v76;
                    v80[5] = (uint16)((__int16)v11 / 3 + 139) | (((SHIDWORD(v84) >> 1) - (v83 >> 31)) << 16);
                } while (v76 < 9);
                v85 = 0;
                v86 = -140;
                v87 = 0;
                do
                {
                    v88 = (uint16)(v86 / 10);
                    SF_DRAFT_PTR(uint32, 0x8011C210u)[v87 + 4] = v88 | ((-55 * v11 / 12) << 16);
                    if ((v85 & 1) != 0)
                        v89 = (uint16)(v86 / 10) | ((-48 * v11 / 12) << 16);
                    else
                        v89 = v88 | ((-46 * v11 / 12) << 16);
                    SF_DRAFT_PTR(uint32, 0x8011C210u)[v87 + 5] = v89;
                    v86 -= 140;
                    ++v85;
                    v87 += 6;
                } while (v85 < 9);
                v90 = 52;
                v91 = 0;
                v92 = SF_DRAFT_PTR(int, 0x8011C5B8u);
                do
                {
                    v93 = 2 * v91 + 4;
                    v90 = v90 - 2 - v93;
                    ++v91;
                    v92[4] = (v90 << 16) | 0xFF6B;
                    v92[5] = (v90 << 16) | 0xFF70;
                    v94 = (v90 + v93 * v11 / 12) << 16;
                    v92[6] = v94 | 0xFF6B;
                    v92[7] = v94 | 0xFF70;
                    v92 += 9;
                } while (v91 < 8);
                v95 = (uint16)(140 - v11);
                (*SF_DRAFT_PTR(uint32, 0x8011C850u)) = (uint16)(140 - v11 / 4);
                (*SF_DRAFT_PTR(uint32, 0x8011C854u)) = v95 | 0x30000;
                (*SF_DRAFT_PTR(uint32, 0x8011C858u)) = v95 | 0xFFFD0000;
                (*SF_DRAFT_PTR(uint32, 0x8011C86Cu)) = ((-50 * v11 / 12) << 16) | 0xFFBA;
                v96 = (-43 * v11 / 12) << 16;
                (*SF_DRAFT_PTR(uint32, 0x8011C870u)) = v96 | 0xFFBE;
                (*SF_DRAFT_PTR(uint32, 0x8011C874u)) = v96 | 0xFFB6;
                sub_80040F04(v11);
                return 1;
            }
        }
        else if (!a1)
        {
            v13 = 0;
            sub_80040E7C();
            v14 = SF_DRAFT_PTR(int, 0x8011C840u);
            do
            {
                v15 = v14;
                v14 += 7;
                ++v13;
                sub_800C7BF8((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v15));
            } while (v13 < 2);
            v16 = 0;
            v17 = SF_DRAFT_PTR(int, 0x8011C138u);
            do
            {
                v18 = v17;
                v17 += 6;
                ++v16;
                sub_800C7BF8((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v18));
            } while (v16 < 18);
            v19 = 0;
            v20 = SF_DRAFT_PTR(int, 0x8011C498u);
            do
            {
                v21 = v20;
                v20 += 9;
                ++v19;
                sub_800C7BF8((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v21));
            } while (v19 < 16);
            v22 = 0;
            v23 = v2;
            do
            {
                v24 = v23;
                v23 += 11;
                ++v22;
                sub_800C7B68((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v24));
            } while (v22 < 5);
            v25 = 25;
            sub_800CFD84(*SF_DRAFT_PTR(uint32, (*SF_DRAFT_PTR(uint32, 0x80115D84u))));
            sub_8003CA74(5255208, 15171179, 13684944);
            *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 700)) = 5;
            do
            {
                v27 = SF_DRAFT_PTR(int, sub_80039F60(v25++));
                *((_BYTE *)v27 + 22) = 0x80;
                *((_BYTE *)v27 + 21) = 0x80;
                *((_BYTE *)v27 + 20) = 0x80;
            } while (v25 < 28);
            v28 = 0;
            v29 = SF_DRAFT_PTR(int, 0x8011B87Cu);
            v30 = 0;
            do
            {
                SF_DRAFT_PTR(uint32, 0x8011B880u)[v30] = 1088913003;
                v30 += 6;
                ++v28;
                *((_BYTE *)v29 + 7) |= 2u;
                v29 += 6;
            } while (v28 < 4);
            return 0;
        }
        v32 = 0;
        if (!(*SF_DRAFT_PTR(uint32, 0x8010C370u)))
        {
            sub_80040BA8(*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 724)));
            *((_WORD *)v2 + 34) = -1;
            v34 = (*((_WORD *)v2 + 70) >> 1) - 1;
            v35 = *((_WORD *)v2 + 48);
            v36 = v2;
            *((_WORD *)v2 + 12) = *((_WORD *)v2 + 4);
            v37 = v35 + v34;
            v38 = *((uint16 *)v2 + 70);
            *((_WORD *)v2 + 56) = v37;
            *((_WORD *)v2 + 78) = (v38 >> 1) - 1;
            *((_WORD *)v2 + 100) = 1 - (v38 >> 1);
            do
            {
                *((_BYTE *)v36 + 22) = 32;
                *((_BYTE *)v36 + 21) = 32;
                *((_BYTE *)v36 + 20) = 32;
                v39 = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376));
                ++v32;
                *((_WORD *)v36 + 3) = 0;
                *((_WORD *)v36 + 2) = 0;
                v36[10] = sub_800DE5E0(v39 + 144, sf_draft_guest_address(v36));
                v36 += 11;
            } while (v32 < 5);
            v40 = 0;
            v41 = SF_DRAFT_PTR(int, 0x8011C498u);
            v42 = &(*SF_DRAFT_PTR(uint32, 0x8011C4A0u));
            v43 = 0;
            v44 = SF_DRAFT_PTR(int, 0x8011C498u);
            do
            {
                v41 += 9;
                SF_DRAFT_PTR(uint32, 0x8011C4A4u)[v43] = 672161808;
                v43 += 9;
                ++v40;
                *((_BYTE *)v42 + 7) |= 2u;
                v42 += 9;
                sub_800C7BB0((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v44));
                v44 = v41;
            } while (v40 < 16);
            sub_80040FDC(((*SF_DRAFT_PTR(uint32, 0x8011C138u))), 18, 1073168, 1);
            v46 = 0;
            v47 = SF_DRAFT_PTR(int, 0x8011C840u);
            v48 = SF_DRAFT_PTR(int, 0x8011C848u);
            v49 = SF_DRAFT_PTR(int, 0x8011C840u);
            do
            {
                v47 += 7;
                ++v46;
                *((_BYTE *)v48 + 7) |= 2u;
                v48 += 7;
                sub_800C7BB0((*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 3376))), sf_draft_guest_address(v49));
                v49 = v47;
            } while (v46 < 2);
            v50 = 25;
            sub_800CFC9C(*SF_DRAFT_PTR(uint32, (*SF_DRAFT_PTR(uint32, 0x80115D84u))), 0);
            sub_8003CA74(2641968, 4259648, 2150432);
            *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 700)) = 5;
            do
            {
                v52 = SF_DRAFT_PTR(int, sub_80039F60(v50++));
                *((_BYTE *)v52 + 22) = 32;
                *((_BYTE *)v52 + 20) = 32;
                *((_BYTE *)v52 + 21) = -96;
            } while (v50 < 28);
        }
        goto LABEL_39;
    }
    v4 = 0;
    if (!*SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 732)))
    {
        v5 = SF_DRAFT_PTR(int, 0x8011C840u);
        while (1)
        {
            ++v4;
            if (*v5)
                break;
            v5 += 7;
            if (v4 >= 2)
            {
                v6 = 0;
                v7 = SF_DRAFT_PTR(int, 0x8011C138u);
                while (1)
                {
                    ++v6;
                    if (*v7)
                        return *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 724)) == 3;
                    v7 += 6;
                    if (v6 >= 18)
                    {
                        v8 = 0;
                        v9 = SF_DRAFT_PTR(int, 0x8011C498u);
                        while (1)
                        {
                            ++v8;
                            if (*v9)
                                return *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 724)) == 3;
                            v9 += 9;
                            if (v8 >= 16)
                                goto LABEL_12;
                        }
                    }
                }
            }
        }
    }
    return *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 724)) == 3;
}

sint32 sub_8007F650(uint32 a1)
{
    uint32 actor, object, active, mode, enabled, node, result, amount, dot, publication_padding, translation;
    uint32 first[3], second[3], baseline[3], orientation[3];
    sint32 forward_x, forward_z, point[3], displacement[3], delta[3];
    sint16 packed_angles[3], rotation[16], original[9];
    uint32 index;
    FUNCTION_MARKER(0x8007F650u, "SCUS_942.40");
    actor = r_u32(a1 + 4u);
    result = (uint32)r_u8(actor + 34u) - 1u;
    active = r_u8(a1);
    if (result >= 2u)
        return 0;
    object = r_u32(actor + 8u);
    result = r_u32(r_u32(object + 16u) + 40u) & 0x400000u;
    if (!result)
        return 0;
    result = r_u8(object + 8u) & 16u;
    if (result)
        return (sint32)result;
    result = r_u32(actor + 12u);
    if (!result)
        return 0;
    for (index = 0; index < 3u; ++index)
        first[index] = r_u32(0x80012330u + index * 4u);
    r_u32(0x8001233Cu);
    for (index = 0; index < 3u; ++index)
        second[index] = r_u32(0x80012330u + index * 4u);
    r_u32(0x8001233Cu);
    enabled = r_u32(a1 + 12u);
    mode = r_u32(a1 + 40u);
    enabled = enabled && mode - 1u < 2u;
    forward_x = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 4u);
    r_s16(r_u32(r_u32(actor + 8u) + 12u) + 10u);
    forward_z = r_s16(r_u32(r_u32(actor + 8u) + 12u) + 16u);
    if (active)
    {
        amount = r_u32(a1 + 68u);
        if (amount && enabled)
        {
            first[0] += (uint32)((sint32)((mode == 1u ? 56u : 79u) * amount) / 10);
            if (mode == 1u)
                second[0] += (uint32)((sint32)(79u * r_u32(a1 + 68u)) / 10);
        }
        if (r_u32(a1 + 76u))
        {
            dot = r_u32(a1 + 80u) * (uint32)forward_x + r_u32(a1 + 88u) * (uint32)forward_z;
            amount = (sint32)dot > 0 ? (uint32)-170 : 170u;
            first[0] += (uint32)((sint32)(amount * r_u32(a1 + 76u)) / 10);
        }
        if (enabled)
        {
            if (r_u32(a1 + 20u) != 2u)
                enabled = 0u;
            else
            {
                for (index = 0; index < 3u; ++index)
                    baseline[index] = r_u32(0x80012330u + index * 4u);
                r_u32(0x8001233Cu);
                node = r_u32(r_u32(r_u32(actor + 8u) + 24u) + (mode == 1u ? 44u : 32u));
                point[0] = r_s32(node + 20u);
                point[1] = (sint32)(0u - r_u32(node + 24u));
                point[2] = r_s32(node + 28u);
                for (index = 0; index < 3u; ++index)
                    displacement[index] = (sint32)(r_u32(a1 + 24u + index * 4u) - (uint32)point[index]);
                orientation[1] = (uint32)sub_800EC124(displacement[0], displacement[2]);
                sub_800E0B8C(sf_draft_guest_address(displacement), sf_draft_guest_address(orientation));
                orientation[2] = 0u;
                baseline[1] = (uint32)sub_800EC124(forward_x, forward_z);
                for (index = 0; index < 3u; ++index)
                {
                    delta[index] = (sint32)(orientation[index] - baseline[index]);
                    if (delta[index] > 2048)
                        delta[index] = (sint32)((uint32)delta[index] - 4096u);
                    else if (delta[index] < -2048)
                        delta[index] = (sint32)((uint32)delta[index] + 4096u);
                }
                if (delta[1] < -512)
                    delta[1] = -512;
                else if (delta[1] > 512)
                    delta[1] = 512;
                if (mode == 2u)
                {
                    uint32 negative = 0u - (uint32)delta[0];
                    first[0] += (uint32)((sint32)(negative + (negative >> 31)) >> 1);
                }
                orientation[0] = baseline[0] + (uint32)delta[0] + (mode == 1u ? 56u : 0u);
                orientation[1] = baseline[1] + (uint32)delta[1];
                orientation[2] = baseline[2] + (uint32)delta[2] - 1024u;
                publication_padding = sf_native_aim_model_input(a1, 0u);
                for (index = 0; index < 3u; ++index)
                    w_u32(a1 + 48u + index * 4u, orientation[index]);
                w_u32(a1 + 60u, publication_padding);
            }
        }
        if (first[0] || first[1] || first[2])
        {
            point[0] = (sint32)(first[0] - (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 36u) + 104u));
            point[1] = (sint32)(first[1] + (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 36u) + 106u));
            point[2] = (sint32)(first[2] - (uint32)(sint32)r_s16(r_u32(r_u32(actor + 8u) + 36u) + 108u));
            sub_800DBF98((sint32)r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u), (sint32)sf_draft_guest_address(point));
        }
        if (second[0] || second[1] || second[2] || (enabled && mode == 1u))
        {
            point[0] = (sint32)(second[0] + 113u);
            point[1] = (sint32)second[1];
            point[2] = (sint32)second[2];
            return sub_800DBF98((sint32)r_u32(r_u32(r_u32(actor + 8u) + 24u) + 36u), (sint32)sf_draft_guest_address(point));
        }
        return enabled ? 113 : 1;
    }
    if (enabled)
    {
        for (index = 0; index < 3u; ++index)
            baseline[index] = r_u32(a1 + 48u + index * 4u);
        r_u32(a1 + 60u);
        node = r_u32(r_u32(r_u32(actor + 8u) + 24u) + (mode == 1u ? 44u : 32u));
        packed_angles[0] = (sint16)(0u - baseline[0]);
        packed_angles[1] = (sint16)baseline[1];
        packed_angles[2] = (sint16)(0u - baseline[2]);
        sub_800EBE94(sf_draft_guest_address(packed_angles), sf_draft_guest_address(rotation));
        for (index = 0; index < 9u; ++index)
            original[index] = rotation[index];
        /* MIPS rearranges the signed halfwords after column negation */
        rotation[0] = original[1];
        rotation[1] = (sint16)(0u - (uint32)(sint32)original[2]);
        rotation[2] = original[0];
        rotation[3] = (sint16)(0u - (uint32)(sint32)original[4]);
        rotation[4] = original[5];
        rotation[5] = (sint16)(0u - (uint32)(sint32)original[3]);
        rotation[6] = original[7];
        rotation[7] = (sint16)(0u - (uint32)(sint32)original[8]);
        rotation[8] = original[6];
        if (r_u32(node + 32u))
        {
            rotation[9] = (sint16)sf_native_aim_model_input(a1, 1u);
            for (index = 0u; index < 3u; ++index)
            {
                translation = sf_native_aim_model_input(a1, 2u + index);
                memcpy(&rotation[10u + 2u * index], &translation, sizeof(translation));
            }
            sub_800DC0B8((sint32)node, 0u, sf_draft_guest_address(rotation));
        }
        else
        {
            for (index = 0; index < 9u; ++index)
            {
                uint32 value = (uint32)(sint32)rotation[index];
                if (index & 1u)
                    value = 0u - value;
                w_u16(node + index * 2u, (uint16)value);
            }
        }
    }
    return sub_800C777C((sint32)r_u32(r_u32(actor + 8u) + 12u));
}

sint32 sub_8008A41C(uint32 a1)
{
    FUNCTION_MARKER(0x8008A41Cu, "SCUS_942.40");
    static const uint32 mask_words[15] = {0x8010D038u, 0x8010D040u, 0x8010D03Cu, 0x8010D0A4u, 0x8010D0ACu, 0x8010D0A8u, 0x8010D110u, 0x8010D118u, 0x8010D114u, 0x8010D17Cu, 0x8010D184u, 0x8010D180u, 0x8010D1E8u, 0x8010D1F0u, 0x8010D1ECu};
    uint32 first_mask = r_u32(mask_words[0]);
    uint32 index, body, values[4], node, descriptor, flags = 0;
    w_u8(0x8010D254u, 0);
    w_u32(0x8010DDB8u, 0);
    for (index = 0; index < 15u; ++index)
    {
        uint32 bit = index ? r_u32(mask_words[index]) : first_mask;
        if (bit)
        {
            uint32 address = r_u32(a1 + 12u) + 404u;
            uint32 previous = r_u32(address);
            w_u32(address, previous & ~(1u << (bit & 31u)));
        }
    }
    body = r_u32(a1 + 12u);
    values[0] = r_u32(body);
    values[1] = r_u32(body + 4u);
    values[2] = r_u32(body + 8u);
    values[3] = r_u32(body + 12u);
    for (index = 0; index < 4u; ++index)
        w_u32(0x8010D258u + 4u * index, values[index]);
    w_u32(0x8010D298u, r_u32(r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 32u) + 20u));
    w_u32(0x8010D29Cu, r_u32(r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 32u) + 24u));
    body = r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 32u);
    values[0] = r_u32(0x8010D29Cu);
    values[1] = r_u32(body + 28u);
    w_u32(0x8010D29Cu, 0u - values[0]);
    w_u32(0x8010D2A0u, values[1]);
    w_u32(0x8010D2A8u, r_u32(r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 8u) + 20u));
    w_u32(0x8010D2ACu, r_u32(r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 8u) + 24u));
    w_u32(0x8010D2B0u, r_u32(r_u32(r_u32(r_u32(a1 + 8u) + 24u) + 8u) + 28u));
    w_u32(0x8010D2ACu, 0u - r_u32(0x8010D2ACu));
    for (index = 0; index < 4u; ++index)
        values[index] = r_u32(0x8010D258u + 4u * index);
    for (index = 0; index < 4u; ++index)
        w_u32(0x8010D288u + 4u * index, values[index]);
    w_u32(0x8010D28Cu, (uint32)sub_80088ACC((sint32)a1, 0));
    w_u32(0x8010D268u, (uint32)(sint32)r_s16(r_u32(r_u32(a1 + 8u) + 12u) + 4u));
    w_u32(0x8010D26Cu, (uint32)(sint32)r_s16(r_u32(r_u32(a1 + 8u) + 12u) + 10u));
    body = r_u32(r_u32(a1 + 8u) + 12u);
    values[0] = r_u32(0x8010D26Cu);
    values[1] = (uint32)(sint32)r_s16(body + 16u);
    w_u32(0x8010D26Cu, 0u - values[0]);
    w_u32(0x8010D270u, values[1]);
    for (index = 0; index < 3u; ++index)
    {
        uint32 left, right;
        body = r_u32(a1 + 12u);
        left = r_u32(body + 96u + 4u * index);
        right = r_u32(body + 112u + 4u * index);
        w_u32(0x8010D278u + 4u * index, left + right);
    }
    for (index = 0; index < 3u; ++index)
    {
        uint32 address = 0x8010D278u + 4u * index;
        sint32 value = (sint32)r_u32(address);
        if (value < 0)
            value = (sint32)(0u - (uint32)((sint32)(0u - (uint32)value) >> 12));
        else
            value >>= 12;
        w_u32(address, (uint32)value);
    }
    for (node = r_u32(r_u32(a1 + 8u) + 40u); node; node = r_u32(node + 4u))
    {
        uint32 mask_address = r_u32(node + 12u);
        uint8 mask = r_u8(mask_address);
        if (mask)
        {
            uint32 kind = r_u32(node + 8u);
            uint32 flag_address = mask_address - (kind == 4u ? 1u : 12u);
            if (!(r_u8(flag_address) & 8u))
            {
                sint32 count, normal_y;
                uint32 slot = node + 28u;
                uint32 edge_index;
                r_s16(r_u32(node + 16u));
                count = (sint32)r_u32(node + 8u);
                normal_y = r_s16(r_u32(node + 16u) + 2u);
                r_s16(r_u32(node + 16u) + 4u);
                for (edge_index = 0; (sint32)edge_index < count; ++edge_index, slot += 4u)
                {
                    uint32 edge_flags = (mask >> ((2u * edge_index) & 31u)) & 3u;
                    if (edge_flags)
                    {
                        uint32 used = r_u32(0x8010DDB8u);
                        uint32 next_index = edge_index + 1u;
                        uint32 edge, first_slot, second_slot, prior, scan = 0;
                        uint32 start_x, start_y, start_z, end_x, end_y, end_z;
                        sint32 normal[3];
                        if ((sint32)used >= 32)
                            return 0;
                        edge = 0x8010D2B8u + 88u * used;
                        if (next_index == (uint32)count)
                            next_index = 0;
                        first_slot = normal_y > 2048 ? slot : node + 28u + 4u * next_index;
                        second_slot = normal_y > 2048 ? node + 28u + 4u * next_index : slot;
                        w_u32(edge, (uint32)(sint32)r_s16(r_u32(first_slot)));
                        w_u32(edge + 4u, (uint32)(sint32)r_s16(r_u32(first_slot) + 2u));
                        w_u32(edge + 8u, (uint32)(sint32)r_s16(r_u32(first_slot) + 4u));
                        w_u32(edge + 16u, (uint32)(sint32)r_s16(r_u32(second_slot)));
                        w_u32(edge + 20u, (uint32)(sint32)r_s16(r_u32(second_slot) + 2u));
                        w_u32(edge + 24u, (uint32)(sint32)r_s16(r_u32(second_slot) + 4u));
                        end_x = r_u32(edge + 16u);
                        start_x = r_u32(edge);
                        start_y = r_u32(edge + 4u);
                        start_z = r_u32(edge + 8u);
                        w_u32(edge + 32u, end_x - start_x);
                        end_y = r_u32(edge + 20u);
                        end_z = r_u32(edge + 24u);
                        w_u32(edge + 36u, end_y - start_y);
                        w_u32(edge + 40u, end_z - start_z);
                        used = r_u32(0x8010DDB8u);
                        if ((sint32)used > 0)
                        {
                            start_x = r_u32(edge);
                            prior = 0x8010D2B8u;
                            do
                            {
                                if (r_u32(prior) == start_x && r_u32(prior + 4u) == r_u32(edge + 4u) && r_u32(prior + 8u) == r_u32(edge + 8u) && r_u32(prior + 16u) == r_u32(edge + 16u) && r_u32(prior + 20u) == r_u32(edge + 20u) && r_u32(prior + 24u) == r_u32(edge + 24u))
                                    break;
                                ++scan;
                                prior += 88u;
                            } while ((sint32)scan < (sint32)used);
                            if ((sint32)scan < (sint32)r_u32(0x8010DDB8u))
                                continue;
                        }
                        normal[0] = (sint32)(0u - r_u32(edge + 40u));
                        normal[1] = 0;
                        normal[2] = (sint32)r_u32(edge + 32u);
                        sub_800C720C(sf_draft_guest_address(normal), edge + 48u);
                        w_u32(edge + 76u, edge_flags);
                        w_u32(0x8010DDB8u, r_u32(0x8010DDB8u) + 1u);
                    }
                }
            }
        }
    }
    descriptor = r_u32(a1 + 16u);
    values[0] = r_u8(descriptor + 8u);
    if (values[0] == 4u)
        flags = 1;
    else
    {
        values[1] = r_u32(descriptor);
        if ((values[1] & 0x1000u) || values[0] == 10u || (values[1] & 0x8000u) || values[0] == 12u)
            flags = 1;
    }
    values[0] = r_u32(0x8010DDB8u);
    w_u32(0x8010D05Cu, 0);
    if ((sint32)values[0] > 0)
    {
        index = 0;
        body = 0x8010D2B8u;
        do
        {
            sub_80088E58((sint32)a1, (sint32)0x8010D038u, body, (uint8)flags);
            ++index;
            body += 88u;
        } while ((sint32)index < (sint32)r_u32(0x8010DDB8u));
    }
    return sub_8008A0AC((sint32)a1, (sint32)0x8010D038u, flags);
}

void sub_8002D58C(sint32 a1)
{
    FUNCTION_MARKER(0x8002D58Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v2;
    int v3;
    int v4;
    int v5;
    uint32 v6;
    __int16 v7;
    __int16 v8;
    int v9;
    int v10;
    int v11;
    int v12;
    uint32 v13;
    uint32 v14;
    int v15;

    uint32 v17;
    int v18;
    _DWORD *v19;
    int v20;
    _DWORD *v21;
    int v22;
    bool v23;
    int v24;
    int v25;
    __int16 v26;
    uint32 v27;
    _DWORD *v28;
    __int16 v29;
    uint32 v30;
    int v31;
    __int16 v32;
    int v33;

    struct
    {
        int v37, v38, v39;
    } point;

    int v41[6];

    v2 = *SF_DRAFT_PTR(_DWORD, (a1 + 8));
    v3 = (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 76 * *SF_DRAFT_PTR(__int16, (a1 + 8));
    if (v2 == 666)
        v4 = 666;
    else
        v4 = *SF_DRAFT_PTR(__int16, (20 * *SF_DRAFT_PTR(_DWORD, (76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u))));
    switch (*SF_DRAFT_PTR(_WORD, a1))
    {
        case 2:
            *SF_DRAFT_PTR(_WORD, (v3 + 36)) &= 0xFF9Fu;
            v33 = 104;
            goto LABEL_91;
        case 0x12:
            if (v4 == 104)
            {
                v14 = r_u32(SF_DRAFT_GP + 504u);
                v15 = -1;
                if (v14)
                {
                    uint32 args[1] = {(uint32)(sint32)(sint16)v2};
                    v15 = (sint32)sf_draft_call((uint32)v14, 1, args);
                }
                if (v15 >= 0)
                    sub_8006BC98(0, v15, (*SF_DRAFT_PTR(_DWORD, (v3 + 52))), 0);
                return;
            }
            if (v4 >= 105)
            {
                if (v4 == 116)
                {
                    v18 = *SF_DRAFT_PTR(_DWORD, (76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 40));
                    sub_8002D2F8(*SF_DRAFT_PTR(_DWORD, (a1 + 8)), 116);
                    if (v18 == 1)
                        sub_80022024(0);
                    else
                        sub_80022024(1u);
                    return;
                }
                if (v4 < 117)
                {
                    if (v4 != 105)
                    {
                        v5 = *SF_DRAFT_PTR(_DWORD, (a1 + 8));
                        if (v4 == 115)
                        {
                            sub_8002D2F8(v5, 115);
                            v17 = r_u32(SF_DRAFT_GP + 500u);
                            if (v17)
                                sf_draft_call(v17, 2, (const uint32[]){(uint32)(sint32)(sint16)v2, 115});
                        }
                    }
                    return;
                }
                if (v4 != 119)
                {
                    if (v4 == 127)
                    {
                        v26 = *SF_DRAFT_PTR(_WORD, (v3 + 36));
                        if ((v26 & 0x40) == 0)
                        {
                            v27 = r_u32(SF_DRAFT_GP + 508u);
                            *SF_DRAFT_PTR(_WORD, (v3 + 36)) = v26 | 0x40;
                            if (v27)
                            {
                                uint32 args[2] = {r_u32((uint32)a1 + 12u), 1};
                                sf_draft_call(v27, 2, args);
                            }
                        }
                    }
                    return;
                }
                v19 = SF_DRAFT_PTR(_DWORD, (76 * (__int16)v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu))));
                v20 = *SF_DRAFT_PTR(_DWORD, (76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 48));
                point.v37 = v19[6];
                point.v38 = v19[7];
                point.v39 = v19[8];
                sub_8001CC64(1u, 0, sf_draft_guest_address(&point), 0, 1);
                if (v20 == -1)
                    return;
                if (v20 == 666)
                    return;
                v21 = SF_DRAFT_PTR(_DWORD, (76 * v20 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu))));
                if (*(_WORD *)(20 * *v21 + (*SF_DRAFT_PTR(uint32, 0x80116B98u))) != 34)
                    return;
                v22 = v21[12];
                v23 = 1;
                if (v22 != -1)
                {
                    v24 = *SF_DRAFT_PTR(_DWORD, (76 * v22 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
                    v25 = 1;
                    if (*SF_DRAFT_PTR(_BYTE, (v24 + 34)) != 13)
                        goto LABEL_61;
                    v23 = *SF_DRAFT_PTR(_DWORD, (v24 + 4)) >= (unsigned int)(*SF_DRAFT_PTR(uint32, 0x80116A88u));
                }
                v25 = v23;
            LABEL_61:
                if (v25)
                    sub_8002CFAC(v20, -1);
                return;
            }
            if (v4 != 34)
            {
                if (v4 < 35)
                {
                    if (v4 == 14 && (*SF_DRAFT_PTR(_WORD, (v3 + 36)) & 0x20) == 0)
                    {
                        if ((uint8)sub_80017698(0))
                            *SF_DRAFT_PTR(_WORD, (v3 + 36)) |= 0x20u;
                    }
                    return;
                }
                if (v4 == 93)
                {
                    if ((*SF_DRAFT_PTR(_WORD, (v3 + 36)) & 0x20) == 0)
                    {
                        v6 = r_u32(SF_DRAFT_GP + 492u);
                        if (!v6 || (uint8)sf_draft_call(v6, 1, (const uint32[]){(uint32)(sint32)(sint16)v2}))
                        {
                            v7 = *SF_DRAFT_PTR(_WORD, (v3 + 36));
                            (*SF_DRAFT_PTR(uint8, 0x80116A91u)) = 0;
                            *SF_DRAFT_PTR(_WORD, (v3 + 36)) = v7 | 0x20;
                            sub_8002D224(v2);
                        }
                    }
                    return;
                }
                if (v4 != 95)
                    return;
            }
            v8 = *SF_DRAFT_PTR(_WORD, (v3 + 36));
            if ((v8 & 0x20) == 0)
            {
                v9 = 76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu));
                v10 = *SF_DRAFT_PTR(_DWORD, (v9 + 48));
                *SF_DRAFT_PTR(_WORD, (v3 + 36)) = v8 | 0x20;
                if (v4 == 95 && *SF_DRAFT_PTR(_DWORD, (v9 + 40)) == 99)
                {
                    if (!(*SF_DRAFT_PTR(uint8, 0x80116B24u)) && *SF_DRAFT_PTR(__int16, (*SF_DRAFT_PTR(_DWORD, ((*SF_DRAFT_PTR(uint32, 0x80116B9Cu)) + 24)) + 8)) > 0 && *SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, ((*SF_DRAFT_PTR(uint32, 0x80116B9Cu)) + 16)) + 8)) != 6)
                    {
                        v11 = sub_800EC8A4(SF_DRAFT_PTR(uint32, 0x801162E0u)[0]);
                        sub_80017530((int)SF_DRAFT_PTR(uint32, 0x801162E0u)[0], 2 * v11 + 24);
                        sub_80092808();
                    }
                }
                else
                {
                    if (v4 != 34 || v10 == -1)
                        v12 = 0;
                    else
                        v12 = *SF_DRAFT_PTR(_DWORD, (76 * v10 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
                    if (v12 && *SF_DRAFT_PTR(_BYTE, (v12 + 34)) == 13)
                    {
                        if (*SF_DRAFT_PTR(_DWORD, (v12 + 4)) >= (unsigned int)(*SF_DRAFT_PTR(uint32, 0x80116A88u)))
                        {
                            *SF_DRAFT_PTR(_WORD, (v3 + 36)) &= ~0x20u;
                            sub_8002CFAC(v2, -1);
                        }
                    }
                    else
                    {
                        v13 = r_u32(SF_DRAFT_GP + 496u);
                    LABEL_80:
                        if (v13)
                            sf_draft_call(v13, 1, (const uint32[]){(uint32)(sint32)(sint16)v2});
                    }
                }
            }
            return;
        case 0x13:
            if (v4 == 119)
            {
                v28 = SF_DRAFT_PTR(_DWORD, (76 * (__int16)v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu))));
                v41[0] = v28[6];
                v41[1] = v28[7];
                v41[2] = v28[8];
                if (sub_8001C960(4))
                    sub_80020210();
                sub_8001CC64(0, 0, sf_draft_guest_address(v41), 0, 1);
            }
            else if (v4 == 127)
            {
                v29 = *SF_DRAFT_PTR(_WORD, (v3 + 36));
                if ((v29 & 0x40) != 0)
                {
                    v30 = r_u32(SF_DRAFT_GP + 508u);
                    *SF_DRAFT_PTR(_WORD, (v3 + 36)) = v29 & 0xFFBF;
                    if (v30)
                    {
                        uint32 args[2] = {r_u32((uint32)a1 + 12u), 0};
                        sf_draft_call(v30, 2, args);
                    }
                }
            }
            return;
        case 0x29:
            **(_DWORD **)(a1 + 12) = *SF_DRAFT_PTR(__int16, (v3 + 36));
            return;
        case 0x2A:
            if (v2 == 666)
                v4 = 666;
            else
                v4 = *SF_DRAFT_PTR(__int16, (20 * *SF_DRAFT_PTR(_DWORD, (76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u))));
            v32 = **(uint8 **)(a1 + 12);
            *SF_DRAFT_PTR(_WORD, (v3 + 36)) = v32;
            if ((v32 & 0x20) != 0 && v4 == 116)
                goto LABEL_92;
            v33 = 127;
            if ((v32 & 0x40) != 0)
            {
            LABEL_91:
                if (v4 == v33)
                LABEL_92:
                    sub_80015364(0x12u, 3u, v2, v2, 0, 0, 0, 0);
            }
            return;
        case 0x2D:
            if (v2 == 666)
                v31 = 666;
            else
                v31 = *SF_DRAFT_PTR(__int16, (20 * *SF_DRAFT_PTR(_DWORD, (76 * v2 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u))));
            if (v31 != 95 && v31 != 34)
                return;
            v13 = r_u32(SF_DRAFT_GP + 512u);
            goto LABEL_80;
        default:
            return;
    }
}

static uint32 sf_2134c_event_read(uint32 address, uint32 width)
{
    uint32 value = 0u;
    const void *source = sf_draft_guest_ptr(address);
    if (!source || !xport_memory_readable(source, width))
    {
        fprintf(stderr, "Invalid 8002134C event header %08X/%u\n", address, width);
        abort();
    }
    memcpy(&value, source, width);
    return value;
}

void sub_8002134C(uint32 a1)
{
    uint32 index, owner_root, entity, event, row, model, model_root, other;
    uint32 parent_row, parent_index, camera, callback, fresh_entity, allocated;
    uint32 flags[4], coordinates[4][3], group, left, right;
    uint8 completion[2], final_mode = 1u, entity_flags;
    sint32 id, kind, target, mode;
    const uint32 flag_offset[4] = {0x580u, 0x580u, 0x43Cu, 0x43Cu};
    const uint32 vector_offset[4] = {0x588u, 0x5B8u, 0x444u, 0x474u};
    FUNCTION_MARKER(0x8002134Cu, "SCUS_942.40");
    /* Event headers may be guest records or synchronous native locals */
    index = sf_2134c_event_read(a1 + 8u, 4u);
    owner_root = r_u32(0x80115CCCu);
    entity = r_u32(owner_root + 76u * index + 52u);
    if (!entity)
        return;
    event = sf_2134c_event_read(a1, 2u);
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
        sf_draft_call(0x8015389Cu, 2u, (const uint32[]){entity, 1u});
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
                if (!(sf_debug_fast_path_enabled() && mode == 0))
                    sub_80028F3C(r_u32(0x80116AB0u), mode == 0 || mode == 7 ? 92 : 98);
            }
        }
        sub_8001D1F0(1u, entity, other, 1);
    }
    if (sf_debug_fast_path_enabled() && r_s16(0x80130C88u) == 0 && r_u32(0x801169E0u))
    {
        fprintf(stderr, "SF Debug fast path: first-level camera cleanup\n");
        w_u16(r_u32(entity + 24u) + 8u, 0u);
        goto finish_camera_comparison;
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
            sf_draft_call(0x80023130u, 5u, (const uint32[]){entity, 0u, 1u, sf_draft_guest_address(&completion[0]), sf_draft_guest_address(&completion[1])});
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
    }
    if (completion[0] && !(uint8)sub_8006C180() && coordinates[0][0] - coordinates[1][0] + 3u < 7u)
    {
        left = flags[0] ? coordinates[0][1] : sf_native_intro_camera_input(entity, 0u, 1u);
        right = flags[1] ? coordinates[1][1] : sf_native_intro_camera_input(entity, 1u, 1u);
        if (left - right + 3u >= 7u)
            goto finish_camera_comparison;
        left = flags[0] ? coordinates[0][2] : sf_native_intro_camera_input(entity, 0u, 2u);
        right = flags[1] ? coordinates[1][2] : sf_native_intro_camera_input(entity, 1u, 2u);
        if (left - right + 3u >= 7u || coordinates[2][0] - coordinates[3][0] + 3u >= 7u)
            goto finish_camera_comparison;
        left = flags[2] ? coordinates[2][1] : sf_native_intro_camera_input(entity, 2u, 1u);
        right = flags[3] ? coordinates[3][1] : sf_native_intro_camera_input(entity, 3u, 1u);
        if (left - right + 3u >= 7u)
            goto finish_camera_comparison;
        left = flags[2] ? coordinates[2][2] : sf_native_intro_camera_input(entity, 2u, 2u);
        right = flags[3] ? coordinates[3][2] : sf_native_intro_camera_input(entity, 3u, 2u);
        if (left - right + 3u < 7u)
            w_u16(r_u32(entity + 24u) + 8u, 0u);
    }
finish_camera_comparison:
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

sint32 sub_800BFC68(sint32 a1, sint32 a2, uint32 a3, uint32 a4)
{
    FUNCTION_MARKER(0x800BFC68u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */

    int v7;
    uint32 v9;
    int result;
    uint32 v12;
    int v13;
    int v14;
    uint32 v15;
    int v16;
    int v17;
    uint32 v18;
    int v19;
    __int16 v20;
    bool v21; // dc
    int v22;
    uint32 v23;
    int v24;
    uint32 v25;
    int v26;
    int v27;
    int v28;
    int v29;
    __int16 v30;
    int v31;
    __int16 v32;
    __int16 v33;
    int v34;
    uint32 v35;
    int v36;
    int v37;
    int v38;
    uint32 v39;
    uint32 v40;
    int v41;
    int v42;
    int v43;
    int v44;
    uint32 v45;
    uint32 v46;
    int v47;
    uint16 v48;
    __int16 v49[7];

    v7 = a2;
    v9 = *SF_DRAFT_PTR(_DWORD, (a1 + 4));
    if ((__int16)a2 == -1)
        return -1;
    result = -1;
    if (r_u8((uint32)(a1 + 12)) - 1 < (__int16)a2)
        return result;
    if (!SF_DRAFT_PTR(uint32, 0x801311B0u)[*SF_DRAFT_PTR(_DWORD, (a1 + 8))])
        return -1;
    v12 = 24 * (__int16)a2 + v9;
    if (!SF_DRAFT_PTR(uint32, 0x801311B0u)[r_u8((uint32)(v12 + 2))])
        return -1;
    if ((*SF_DRAFT_PTR(_WORD, v12) & 0x1F) == 11)
    {
        v13 = 0;
        if (*SF_DRAFT_PTR(_BYTE, (v12 + 5)))
        {
            v14 = (__int16)a2;
            v15 = 24 * (__int16)a2 + v9;
            v16 = 0;
            while (1)
            {
                v17 = v16 >> 16;
                v18 = 24 * ((v16 >> 16) + v14) + v9;
                if (*SF_DRAFT_PTR(char, (v18 + 40)) == -1)
                    break;
                v19 = v13 + 1;
                if ((*SF_DRAFT_PTR(_WORD, (v18 + 24)) & 0x1F) == 14)
                {
                    v20 = sub_800C3470((*SF_DRAFT_PTR(_DWORD, (v15 + 20))), v17);
                    if ((sint16)sub_800FED54(v20, (r_u8((uint32)(v15 + 2)) << 8) | r_u8((uint32)(v15 + 5)), r_u8((uint32)(v15 + 7))) != 0)
                        break;
                    v19 = v13 + 1;
                }
                v13 = v19;
                v21 = (__int16)v19 < (int)r_u8((uint32)(v15 + 5));
                v16 = (sint32)((uint32)v19 << 16);
                if (!v21)
                    return -1;
            }
            v24 = (sint32)((uint32)sub_800BFC68(a1, (__int16)((uint32)a2 + (uint32)v13 + 1u), (uint32)(sint32)(sint16)a3, (uint32)(sint32)(sint16)a4) << 16);
            return v24 >> 16;
        }
        return -1;
    }
    if ((sint16)a3 != -2)
    {
        if ((sint16)a3 == -1)
            *SF_DRAFT_PTR(_BYTE, (v12 + 9)) = *SF_DRAFT_PTR(_BYTE, (v12 + 12));
        else
            *SF_DRAFT_PTR(_BYTE, (v12 + 9)) = a3;
    }
    if ((sint16)a4 != -2)
    {
        if ((sint16)a4 == -1)
            *SF_DRAFT_PTR(_WORD, (24 * (__int16)a2 + v9 + 10)) = *SF_DRAFT_PTR(_WORD, (24 * (__int16)a2 + v9 + 14));
        else
            *SF_DRAFT_PTR(_WORD, (24 * (__int16)a2 + v9 + 10)) = a4;
    }
    v22 = (sint32)((uint32)a2 << 16);
    if (*SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 1944)))
    {
        sub_800C2C38();
        v22 = (sint32)((uint32)a2 << 16);
    }
    switch (*SF_DRAFT_PTR(_WORD, (24 * (v22 >> 16) + v9)) & 0x1F)
    {
        case 0:
            v23 = 24 * (__int16)a2 + v9;
            sub_800C34C0(r_u8((uint32)(v23 + 9)), (*SF_DRAFT_PTR(__int16, (v23 + 10))), sf_draft_guest_address(&v48), sf_draft_guest_address(v49), (sint16)r_u8(v23 + 18u));
            if (v48 || (v24 = (sint32)((uint32)v7 << 16), v49[0]))
            {
                sub_800E3F34();
                sub_800F79B4((r_u8((uint32)(v23 + 2)) << 8) | r_u8((uint32)(v23 + 5)), (r_u8((uint32)(v23 + 7)) << 8) | r_u8((uint32)(v23 + 8)), v48, (uint16)v49[0]);
                sub_800E3F44();
                v24 = (sint32)((uint32)v7 << 16);
            }
            return v24 >> 16;
        case 1:
            v40 = 24 * (__int16)a2 + v9;
            *SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 1904)) = 0;
            result = -1;
            if (*SF_DRAFT_PTR(char, (v40 + 16)) != -1)
                return result;
            sub_800C34C0(r_u8((uint32)(v40 + 9)), (*SF_DRAFT_PTR(__int16, (v40 + 10))), sf_draft_guest_address(&v48), sf_draft_guest_address(v49), (sint16)r_u8(v40 + 18u));
            v41 = 0;
            sub_800E3F34();
            *SF_DRAFT_PTR(_DWORD, (v40 + 20)) = sub_800F79B4((r_u8((uint32)(v40 + 2)) << 8) | r_u8((uint32)(v40 + 5)), (r_u8((uint32)(v40 + 7)) << 8) | r_u8((uint32)(v40 + 8)), 1, 1);
            sub_800E3F44();
            v43 = r_u8(v40 + 7u);
            *SF_DRAFT_PTR(_BYTE, (v40 + 16)) = 0;
            *SF_DRAFT_PTR(_BYTE, (v40 + 17)) = v43;
            v42 = *SF_DRAFT_PTR(_DWORD, (v40 + 20));
            v43 = v42;
            do
            {
                v21 = (v43 & 1) == 0;
                v44 = v41 + 1;
                if (!v21)
                {
                    ++*SF_DRAFT_PTR(_BYTE, (v40 + 16));
                    v44 = v41 + 1;
                }
                v41 = v44;
                v21 = (__int16)v44 < 24;
                v43 = v42 >> v44;
            } while (v21);
            v45 = 24 * (__int16)a2 + v9;
            if (!*SF_DRAFT_PTR(_BYTE, (v45 + 16)))
                *SF_DRAFT_PTR(_BYTE, (v45 + 16)) = -1;
            sub_800C30EC(v45, (sint16)v48, v49[0]);
            v24 = (sint32)((uint32)v7 << 16);
            return v24 >> 16;
        case 2:
            v46 = 24 * (__int16)a2 + v9;
            if (*SF_DRAFT_PTR(_BYTE, (v46 + 3)) == 99)
                goto LABEL_59;
            sub_800C34C0(r_u8((uint32)(v46 + 9)), (*SF_DRAFT_PTR(__int16, (v46 + 10))), sf_draft_guest_address(&v48), sf_draft_guest_address(v49), (sint16)r_u8(v46 + 18u));
            if (!v48 && !v49[0])
                goto LABEL_59;
            sub_800C2900(a1, (__int16)a2);
            v47 = *SF_DRAFT_PTR(char, (v46 + 4));
            if (v47 == -1)
            {
                sub_800F7A94(r_u8((uint32)(v46 + 3)), (__int16)v48, v49[0]);
                sub_800F5914(r_u8((uint32)(v46 + 3)), 1, r_u8((uint32)(v46 + 5)));
            }
            else
            {
                sub_800F7AFC(r_u8((uint32)(v46 + 3)), v47, (__int16)v48, v49[0]);
                sub_800F594C(r_u8((uint32)(v46 + 3)), *SF_DRAFT_PTR(char, (v46 + 4)), 1, r_u8((uint32)(v46 + 5)));
            }
            v24 = (sint32)((uint32)v7 << 16);
            return v24 >> 16;
        case 7:
        case 8:
        case 9:
        case 0xA:
        LABEL_59:
            v7 = -1;
            goto LABEL_60;
        case 0xE:
            v25 = 24 * (__int16)a2 + v9;
            sub_800C34C0(r_u8((uint32)(v25 + 9)), (*SF_DRAFT_PTR(__int16, (v25 + 10))), sf_draft_guest_address(&v48), sf_draft_guest_address(v49), (sint16)r_u8(v25 + 18u));
            if (!v48)
            {
                v24 = (sint32)((uint32)v7 << 16);
                if (!v49[0])
                    return v24 >> 16;
            }
            v26 = *SF_DRAFT_PTR(char, (v25 + 16));
            if (v26 != -1)
            {
                v27 = 0;
                if (v26 > 0)
                {
                    v28 = 0;
                    do
                    {
                        v29 = v28 >> 16;
                        v30 = sub_800C3470((*SF_DRAFT_PTR(_DWORD, (v25 + 20))), v28 >> 16);
                        v21 = (sint16)sub_800FED54(v30, (r_u8((uint32)(v25 + 2)) << 8) | r_u8((uint32)(v25 + 5)), r_u8((uint32)(v25 + 7))) != 0;
                        v31 = v27 + 1;
                        if (!v21)
                        {
                            v32 = sub_800C3470((*SF_DRAFT_PTR(_DWORD, (v25 + 20))), v29);
                            sub_800F8794(v32, r_u8((uint32)(v25 + 2)), r_u8((uint32)(v25 + 5)), r_u8((uint32)(v25 + 7)), 0, 0);
                            v33 = sub_800C3470((*SF_DRAFT_PTR(_DWORD, (v25 + 20))), v29);
                            sub_800F903C(v33);
                            v31 = v27 + 1;
                        }
                        v27 = v31;
                        v21 = (__int16)v31 < *SF_DRAFT_PTR(char, (v25 + 16));
                        v28 = (sint32)((uint32)v31 << 16);
                    } while (v21);
                }
            }
            v34 = 0;
            sub_800E3F34();
            v35 = 24 * (__int16)a2 + v9;
            *SF_DRAFT_PTR(_DWORD, (v35 + 20)) = sub_800F79B4((r_u8((uint32)(v35 + 2)) << 8) | r_u8((uint32)(v35 + 5)), (r_u8((uint32)(v35 + 7)) << 8) | r_u8((uint32)(v35 + 8)), v48, (uint16)v49[0]);
            sub_800E3F44();
            *SF_DRAFT_PTR(_BYTE, (v35 + 16)) = 0;
            v36 = *SF_DRAFT_PTR(_DWORD, (v35 + 20));
            v37 = v36;
            do
            {
                v21 = (v37 & 1) == 0;
                v38 = v34 + 1;
                if (!v21)
                {
                    ++*SF_DRAFT_PTR(_BYTE, (v35 + 16));
                    v38 = v34 + 1;
                }
                v34 = v38;
                v21 = (__int16)v38 < 24;
                v37 = v36 >> v38;
            } while (v21);
            v39 = 24 * (__int16)a2 + v9;
            v24 = (sint32)((uint32)v7 << 16);
            if (*SF_DRAFT_PTR(_BYTE, (v39 + 16)))
                return v24 >> 16;
            *SF_DRAFT_PTR(_BYTE, (v39 + 16)) = -1;
            goto LABEL_60;
        default:
        LABEL_60:
            v24 = (sint32)((uint32)v7 << 16);
            break;
    }
    return v24 >> 16;
}
