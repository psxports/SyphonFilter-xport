#include "game_draft.h"
#include <stdio.h>
#include <stdlib.h>
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);
#include "game_draft.h"
/* TODO Resolve exact missing SDK declarations and adapters */

extern uint32 sub_8005DC08(uint32 entity, uint32 direction);

extern sint32 sub_800E95D4(sint32 light, uint32 descriptor);

extern uint32 sub_800E9CA4(uint32 source_ot, uint32 destination_ot);

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x80080930u 0x80080930
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
uint32 sub_80080930(uint8 a1)
{
    FUNCTION_MARKER(0x80080930u, "SCUS_942.40");
    int v3 = SF_DRAFT_GP;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    int i;
    int v15 = SF_DRAFT_GP;
    int j;
    int v17;
    int v18;
    int v19;
    _DWORD *v20;
    _DWORD *v21;
    bool v22;
    bool v23;
    BOOL v24;
    int result;
    uint8 v26;
    int v27;
    uint8 *v28;
    uint8 *v29;
    int v30;
    int v31;
    int v32;
    int v33;
    _DWORD *v34;
    int k;
    int v36;
    int v37;
    int v38;
    int v39;
    _DWORD *v40;
    int v41;
    int v42;
    int v43;
    uint8 *m;
    int v45;
    int v46;
    int v47;
    _DWORD *v48;
    int v49;
    int n;
    int v51;
    _DWORD *v52;
    int v53;
    int v54;
    int v55;
    int v56;
    int v57;
    _DWORD *v58;
    __int16 v64;
    bool v65;
    int v66;
    int v67;
    int v68;
    int ii;
    int *v70;
    int v71;
    int v72;
    _DWORD *v73;
    char v74;
    int v75;
    int v76 = SF_DRAFT_GP;

    sint32 player_position[3];
    sint32 vector[3];
    sint16 camera_rotation[9];
    uint32 camera_translation[3];
    uint32 camera_slot;
    uint32 element;

    struct
    {
        sint16 m[9];
        uint16 padding;
        sint32 translation[3];
    } full_matrix = {0}, horizontal_matrix = {0};

    int v120;
    char v121;

    v5 = -1;
    v6 = 0;
    v7 = -1;
    v8 = 0;
    v121 = 0;
    v120 = (*SF_DRAFT_PTR(uint32, r_u32(0x80115D84u)));
    if (a1)
        *SF_DRAFT_PTR(_BYTE, (v3 + 1056)) = 1;
    v9 = *SF_DRAFT_PTR(_DWORD, (76 * (*SF_DRAFT_PTR(uint32, 0x80116AB0u)) + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
    player_position[0] = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v9 + 8)) + 12)) + 20));
    player_position[1] = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v9 + 8)) + 12)) + 24));
    v10 = player_position[1];
    v11 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v9 + 8)) + 12));
    ++*SF_DRAFT_PTR(_DWORD, (v3 + 1052));
    v12 = *SF_DRAFT_PTR(_DWORD, (v11 + 28));
    v13 = *SF_DRAFT_PTR(uint8, (v3 + 1056));
    player_position[1] = (sint32)(0u - (uint32)v10);
    player_position[2] = v12;
    if (v13)
    {
        for (i = 0; i < *SF_DRAFT_PTR(sint32, (v3 + 3400)); ++i)
            SF_DRAFT_PTR(uint8, 0x8012C7D8u)[i] = 0;
        sub_800C831C(0x8012C7D8u);
        v5 = (*SF_DRAFT_PTR(sint16, 0x80116946u));
        sub_80081A30((*SF_DRAFT_PTR(sint16, 0x80116946u)), *SF_DRAFT_PTR(uint8, (v15 + 1056)));
        (*SF_DRAFT_PTR(sint16, 0x80116946u)) = -1;
        goto LABEL_31;
    }
    for (j = 0; j < *SF_DRAFT_PTR(sint32, (v3 + 3400)); ++j)
    {
        v17 = (uint8)SF_DRAFT_PTR(uint8, 0x8012C7D8u)[j];
        if (v6 >= v17)
        {
            if (v8 < v17 && v7 != v5)
            {
                v8 = (uint8)SF_DRAFT_PTR(uint8, 0x8012C7D8u)[j];
                v7 = j;
            }
        }
        else
        {
            v8 = v6;
            v7 = v5;
            v6 = (uint8)SF_DRAFT_PTR(uint8, 0x8012C7D8u)[j];
            v5 = j;
        }
    }
    if (v8 >= 2 && v7 >= 0)
    {
        v18 = *SF_DRAFT_PTR(_DWORD, (v3 + 3372));
        v19 = 60 * v7 + v18;
        v20 = SF_DRAFT_PTR(_DWORD, r_u32((*SF_DRAFT_PTR(_DWORD, (60 * v5 + v18)) + 16)));
        v21 = SF_DRAFT_PTR(_DWORD, r_u32((*SF_DRAFT_PTR(_DWORD, v19) + 16)));
        v22 = 0;
        if (player_position[0] >= (sint32)*v20 && player_position[0] < (sint32)v20[4] && player_position[2] >= (sint32)v20[2])
            v22 = player_position[2] < (sint32)v20[6];
        v23 = 0;
        if (player_position[0] >= (sint32)*v21)
        {
            v24 = v22;
            if (player_position[0] >= (sint32)v21[4] || (v24 = v22, player_position[2] < (sint32)v21[2]))
            {
            LABEL_25:
                if (!v24)
                {
                    if (SF_DRAFT_PTR(uint8, 0x8012C7D8u)[(*SF_DRAFT_PTR(sint16, 0x80116946u))])
                    {
                        v5 = (*SF_DRAFT_PTR(sint16, 0x80116946u));
                    }
                    else if (v23 || v7 == (*SF_DRAFT_PTR(sint16, 0x80116946u)))
                    {
                        v5 = v7;
                    }
                }
                goto LABEL_31;
            }
            v23 = player_position[2] < (sint32)v21[6];
        }
        v24 = v22;
        goto LABEL_25;
    }
LABEL_31:
    result = a1;
    if (v5 >= 0)
    {
        v26 = 0;
        if (a1 || (v27 = 0, v5 != (*SF_DRAFT_PTR(sint16, 0x80116946u))))
        {
            v28 = SF_DRAFT_PTR(uint8, ((*SF_DRAFT_PTR(uint32, 0x80116A60u)) + 15 * (*SF_DRAFT_PTR(sint16, 0x80116946u)) + 144));
            v29 = SF_DRAFT_PTR(uint8, ((*SF_DRAFT_PTR(uint32, 0x80116A60u)) + 15 * v5 + 144));
            if ((*SF_DRAFT_PTR(sint16, 0x80116946u)) >= 0)
            {
                v30 = 0;
                sub_8008005C();
                do
                {
                    v31 = *v28;
                    if (v31 == 255 || (v32 = v31 << 16, v30 == 14))
                    {
                        LOWORD(v31) = (*SF_DRAFT_PTR(sint16, 0x80116946u));
                        v32 = (uint16)(*SF_DRAFT_PTR(sint16, 0x80116946u)) << 16;
                    }
                    v33 = v32 >> 16;
                    if (v32 >> 16 != 254)
                    {
                        if (!(uint8)sub_800808C4(SHIWORD(v32), sf_draft_guest_address(v29), 0) && v33 != v5)
                        {
                            v34 = SF_DRAFT_PTR(_DWORD, ((*SF_DRAFT_PTR(uint32, 0x80116A30u)) + 8 * v33));
                            sub_80081CB4(v33);
                            for (k = 0; k < (sint32)*v34; ++k)
                            {
                                v36 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (4 * k + v34[1])) + 52));
                                v37 = *SF_DRAFT_PTR(__int16, (v36 + 2));
                                if (v37 != (*SF_DRAFT_PTR(uint32, 0x80116AB0u)) && *SF_DRAFT_PTR(_DWORD, r_u32((v36 + 8))))
                                    sub_80081790(v37, 0);
                            }
                        }
                        SF_DRAFT_PTR(uint8, 0x8012C7D8u)[(__int16)v31] = 0;
                    }
                    ++v28;
                    ++v30;
                } while ((__int16)v31 != (*SF_DRAFT_PTR(sint16, 0x80116946u)));
            }
            v38 = 0;
            sub_80081A30(v5, *SF_DRAFT_PTR(uint8, (v3 + 1056)));
            do
            {
                v39 = *v29;
                if (v39 == 255)
                    break;
                if (v39 == 254)
                {
                    v26 = 1;
                }
                else
                {
                    v40 = SF_DRAFT_PTR(_DWORD, r_u32((60 * v39 + *SF_DRAFT_PTR(_DWORD, (v3 + 3372)))));
                    v41 = v26;
                    if (!*v40)
                    {
                        sub_80081A30(*v29, *SF_DRAFT_PTR(uint8, (v3 + 1056)));
                        v41 = v26;
                    }
                    if (v41 && *v40)
                        sub_80081CB4(v39);
                }
                ++v38;
                ++v29;
            } while (v38 < 14);
            v42 = *SF_DRAFT_PTR(_DWORD, (60 * v5 + *SF_DRAFT_PTR(_DWORD, (v3 + 3372))));
            (*SF_DRAFT_PTR(sint16, 0x80116946u)) = v5;
            *SF_DRAFT_PTR(_DWORD, (v3 + 1032)) = v42;
            v27 = 0;
        }
        v43 = *SF_DRAFT_PTR(_DWORD, (v3 + 1052));
        for (m = SF_DRAFT_PTR(uint8, ((*SF_DRAFT_PTR(uint32, 0x80116A60u)) + 15 * v5 + 144));; ++m)
        {
            v45 = *m;
            if ((unsigned int)(v45 - 254) < 2 || (v46 = v45 << 16, v27 == 14))
            {
                v121 = 1;
                v46 = v5 << 16;
            }
            v47 = v46 >> 16;
            v48 = SF_DRAFT_PTR(_DWORD, ((*SF_DRAFT_PTR(uint32, 0x80116A30u)) + 8 * v47));
            if (*SF_DRAFT_PTR(_DWORD, r_u32((60 * v47 + *SF_DRAFT_PTR(_DWORD, (v3 + 3372))))))
            {
                v49 = 0;
                for (n = *SF_DRAFT_PTR(sint32, (60 * v47 + *SF_DRAFT_PTR(sint32, (v3 + 3372)))); v49 < (sint32)*v48; ++v49)
                {
                    v51 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (4 * v49 + v48[1])) + 52));
                    if (!v51 || (*SF_DRAFT_PTR(_BYTE, (v51 + 35)) & 4) == 0 && *SF_DRAFT_PTR(_BYTE, (v51 + 34)) != 2 && (v49 & 1) == (v43 & 1))
                        continue;
                    v52 = SF_DRAFT_PTR(_DWORD, r_u32((v51 + 8)));
                    if (!v52)
                        continue;
                    vector[0] = *SF_DRAFT_PTR(_DWORD, (v52[3] + 20));
                    vector[1] = *SF_DRAFT_PTR(_DWORD, (v52[3] + 24));
                    v53 = *SF_DRAFT_PTR(_DWORD, (v52[3] + 28));
                    vector[1] = (sint32)(0u - (uint32)vector[1]);
                    vector[2] = v53;
                    v54 = sub_8007FFD0(sf_draft_guest_address(&player_position[0]), sf_draft_guest_address(&vector[0]));
                    if (*SF_DRAFT_PTR(_BYTE, (v51 + 33)))
                        v55 = 32 * *SF_DRAFT_PTR(uint8, (v51 + 33));
                    else
                        v55 = (*SF_DRAFT_PTR(uint32, 0x80116B54u));
                    if (!v52[1])
                        v52[1] = n;
                    if (v55 < v54 || (v56 = 1, (*SF_DRAFT_PTR(_BYTE, (v51 + 35)) & 2) != 0))
                    {
                        v57 = *SF_DRAFT_PTR(__int16, (v51 + 2));
                        if (v57 == (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
                            continue;
                        v56 = 0;
                        if (!*v52)
                            continue;
                    }
                    else
                    {
                        v57 = *SF_DRAFT_PTR(__int16, (v51 + 2));
                    }
                    sub_80081790(v57, v56);
                }
            }
            if (v121)
                break;
            ++v27;
        }
        v58 = SF_DRAFT_PTR(_DWORD, r_u32((v120 + 140)));
        if (v58)
        {
            camera_slot = r_u32(0x80115D84u);
            for (element = 0u; element < 9u; ++element)
            {
                uint32 value = r_u16(r_u32(r_u32(camera_slot)) + 2u * element);
                if (element & 1u)
                    value = 0u - value;
                camera_rotation[element] = (sint16)value;
            }
            camera_translation[0] = r_u32(r_u32(r_u32(camera_slot)) + 20u);
            camera_translation[1] = 0u - r_u32(r_u32(r_u32(camera_slot)) + 24u);
            camera_translation[2] = r_u32(r_u32(r_u32(camera_slot)) + 28u);
            for (element = 0u; element < 9u; ++element)
                full_matrix.m[element] = (sint16)((element % 3u == 1u) ? camera_rotation[element] : -camera_rotation[element]);
            vector[0] = -camera_rotation[0];
            vector[1] = -camera_rotation[3];
            vector[2] = -camera_rotation[6];
            if (vector[1])
            {
                vector[1] = 0;
                sub_800C720C(sf_draft_guest_address(vector), sf_draft_guest_address(vector));
            }
            horizontal_matrix.m[0] = (sint16)vector[0];
            horizontal_matrix.m[1] = 0;
            horizontal_matrix.m[2] = (sint16)(0u - (uint32)vector[2]);
            horizontal_matrix.m[3] = (sint16)vector[1];
            horizontal_matrix.m[4] = 4096;
            horizontal_matrix.m[5] = 0;
            horizontal_matrix.m[6] = (sint16)vector[2];
            horizontal_matrix.m[7] = 0;
            horizontal_matrix.m[8] = (sint16)vector[0];
            /* The callee toggles and restores the unused translation Y */
            do
            {
                v64 = *SF_DRAFT_PTR(_WORD, (*v58 + 20));
                v65 = (v64 & 0x2000) == 0;
                v66 = v64 & 0x3FF;
                if (!v65)
                {
                    v67 = *SF_DRAFT_PTR(_DWORD, (76 * v66 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
                    if ((*SF_DRAFT_PTR(_BYTE, (v67 + 32)) & 0x40) != 0)
                        sub_80015364(0xAu, 2u, 65534, *SF_DRAFT_PTR(__int16, (v67 + 2)), 0, 0, 0, 0);
                    if ((*SF_DRAFT_PTR(_BYTE, (v67 + 32)) & 8) != 0)
                    {
                        v68 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12));
                        if (*SF_DRAFT_PTR(_DWORD, (v68 + 32)))
                        {
                            sub_800DC0B8(v68, 0, sf_draft_guest_address(&full_matrix));
                            goto LABEL_99;
                        }
                        *SF_DRAFT_PTR(_WORD, v68) = full_matrix.m[0];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 2)) = -full_matrix.m[1];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 4)) = full_matrix.m[2];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 6)) = -full_matrix.m[3];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 8)) = full_matrix.m[4];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 10)) = -full_matrix.m[5];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 12)) = full_matrix.m[6];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 14)) = -full_matrix.m[7];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 16)) = full_matrix.m[8];
                    }
                    else if ((*SF_DRAFT_PTR(_BYTE, (v67 + 32)) & 0x20) != 0)
                    {
                        v68 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12));
                        if (*SF_DRAFT_PTR(_DWORD, (v68 + 32)))
                        {
                            sub_800DC0B8(v68, 0, sf_draft_guest_address(&horizontal_matrix));
                            goto LABEL_99;
                        }
                        *SF_DRAFT_PTR(_WORD, v68) = horizontal_matrix.m[0];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 2)) = -horizontal_matrix.m[1];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 4)) = horizontal_matrix.m[2];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 6)) = -horizontal_matrix.m[3];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 8)) = horizontal_matrix.m[4];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 10)) = -horizontal_matrix.m[5];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 12)) = horizontal_matrix.m[6];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 14)) = -horizontal_matrix.m[7];
                        *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v67 + 8)) + 12)) + 16)) = horizontal_matrix.m[8];
                    }
                }
            LABEL_99:
                v58 = SF_DRAFT_PTR(_DWORD, v58[2]);
            } while (v58);
        }
        for (ii = 0; ii < *SF_DRAFT_PTR(sint32, (v3 + 1028)); ++ii)
        {
            v70 = SF_DRAFT_PTR(int, 0x8012FD70u + 4u * (uint32)ii);
            v71 = *(__int16 *)v70;
            v72 = *SF_DRAFT_PTR(_DWORD, (76 * v71 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52));
            v73 = SF_DRAFT_PTR(_DWORD, r_u32((v72 + 8)));
            if (*((_BYTE *)v70 + 2))
            {
                if (!*v73)
                {
                    v74 = 0;
                    if (v71 != (*SF_DRAFT_PTR(sint32, 0x80116AB0u)) && v71 >= 0 && v71 < (*SF_DRAFT_PTR(sint32, 0x80116A5Cu)))
                    {
                        if (*SF_DRAFT_PTR(_BYTE, (v72 + 34)) == 2)
                            v74 = sub_80060500(*SF_DRAFT_PTR(__int16, (v72 + 2)));
                        if (*SF_DRAFT_PTR(__int16, (v72 + 2)) != (*SF_DRAFT_PTR(uint32, 0x80116AB0u)) && (*SF_DRAFT_PTR(_BYTE, (v72 + 34)) != 2 || v74))
                        {
                            if ((*SF_DRAFT_PTR(_BYTE, (v72 + 32)) & 2) != 0)
                                sub_80015364(6u, 1u, 65534, *(__int16 *)v70, 0, 0, 0, 0);
                            sub_800C818C(v120, sf_draft_guest_address(v73));
                        }
                    }
                }
            }
            else if (*v73)
            {
                if ((*SF_DRAFT_PTR(_BYTE, (v72 + 32)) & 4) != 0)
                    sub_80015364(5u, 4u, 65534, v71, 0, 0, 0, 0);
                v75 = *(__int16 *)v70;
                if (v75 != (*SF_DRAFT_PTR(sint32, 0x80116AB0u)) && v75 >= 0 && v75 < (*SF_DRAFT_PTR(sint32, 0x80116A5Cu)))
                {
                    sub_800C8218(v120, sf_draft_guest_address(v73));
                    if ((*SF_DRAFT_PTR(_BYTE, (v72 + 35)) & 8) != 0)
                        *SF_DRAFT_PTR(_BYTE, (v72 + 35)) = *SF_DRAFT_PTR(_BYTE, (v72 + 35)) & 0xF7 | 2;
                }
            }
        }
        result = *SF_DRAFT_PTR(uint8, (v3 + 1056));
        *SF_DRAFT_PTR(_DWORD, (v3 + 1028)) = 0;
        if (result)
        {
            result = sub_80082724();
            *SF_DRAFT_PTR(_BYTE, (v76 + 1056)) = 0;
        }
    }
    return result;
}

// FUNCTION_MARKER 0x8005DE18u 0x8005de18
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
static sint32 sf_5de18_negative_shift12(sint32 value)
{
    sint32 magnitude = (sint32)(0u - (uint32)value);
    return (sint32)(0u - (uint32)(magnitude >> 12));
}

sint32 sub_8005DE18(sint32 a1)
{
    FUNCTION_MARKER(0x8005DE18u, "SCUS_942.40");
    int v1 = SF_DRAFT_GP;
    uint32 v3;
    int v4;
    int v5;
    bool v6;
    char v7;
    int v8;
    char v9;
    int v10;
    char v11;
    int v12;
    char v13;
    int v14;
    int v15;
    int v16;
    __int16 *v17;
    int v18;
    int v19;
    int v20;
    int v21;
    uint32 v22;
    unsigned int v23;
    int v24;
    int v25;
    int v26;
    uint32 v27;
    int v28;
    int v29;
    int v30;
    int v31;
    int v32;
    int v33;
    uint32 v34;
    int v35;
    int v36;
    char v37;
    uint32 v38;
    int v39;
    int v40 = SF_DRAFT_GP;
    uint32 v41;
    _DWORD *v42;
    _DWORD *v43;
    int v44;
    int v45 = SF_DRAFT_GP;
    int v46;
    int v47;
    int v48;
    uint32 v49;
    int v50;
    uint32 v51;
    int *v52;
    __int16 *v53;
    int v54;
    int v55;
    int v56;
    int v57;
    int v58;
    int v59;
    int v60;
    int v61;
    int v62;
    int result;
    int v64;
    int v65;
    int v66;
    int v67;
    int v69;
    int v70;
    int v71;
    int v73;

    v3 = *SF_DRAFT_PTR(_DWORD, (a1 + 28));
    v4 = *SF_DRAFT_PTR(uint8, (v3 + 83));
    v5 = *SF_DRAFT_PTR(uint8, (v3 + 70));
    v6 = v4 == 0;
    v7 = v4 - 1;
    if (!v6)
        *SF_DRAFT_PTR(_BYTE, (v3 + 83)) = v7;
    v8 = *SF_DRAFT_PTR(uint8, (v3 + 84));
    v6 = v8 == 0;
    v9 = v8 - 1;
    if (!v6)
        *SF_DRAFT_PTR(_BYTE, (v3 + 84)) = v9;
    v10 = *SF_DRAFT_PTR(uint8, (v3 + 76));
    v6 = v10 == 0;
    v11 = v10 - 1;
    if (!v6)
        *SF_DRAFT_PTR(_BYTE, (v3 + 76)) = v11;
    if (*SF_DRAFT_PTR(_DWORD, (v3 + 60)) == 62)
    {
        v12 = *SF_DRAFT_PTR(uint8, (v3 + 85));
        v6 = v12 == 0;
        v13 = v12 - 1;
        if (v6)
            *SF_DRAFT_PTR(_DWORD, (v3 + 60)) = 0;
        else
            *SF_DRAFT_PTR(_BYTE, (v3 + 85)) = v13;
    }
    if (*SF_DRAFT_PTR(_BYTE, (v3 + 80)))
    {
        if (((*SF_DRAFT_PTR(uint32, 0x80116A88u)) & 1) == (*SF_DRAFT_PTR(_WORD, (a1 + 2)) & 1))
            --*SF_DRAFT_PTR(_BYTE, (v3 + 80));
    }
    else if (*SF_DRAFT_PTR(uint8, (*SF_DRAFT_PTR(_DWORD, (a1 + 28)) + 82)) >= 3u && *SF_DRAFT_PTR(_BYTE, (v3 + 72)) == 2 && (*SF_DRAFT_PTR(_BYTE, (v3 + 82)) != 9 || (*SF_DRAFT_PTR(_DWORD, (v3 + 32)) & 0x100) == 0))
    {
        sub_80056740(a1, 5);
    }
    if (*SF_DRAFT_PTR(_BYTE, (v3 + 72)))
    {
        v14 = *SF_DRAFT_PTR(__int16, (a1 + 2));
        if ((((_BYTE)(*SF_DRAFT_PTR(uint32, 0x80116A88u)) + (_BYTE)v14) & 0x1F) == 0 && (v14 == 666 || *SF_DRAFT_PTR(_WORD, (20u * *SF_DRAFT_PTR(_DWORD, (76u * (uint32)v14 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u)))) != 92))
        {
            sub_80057BB4(5, *SF_DRAFT_PTR(_DWORD, (a1 + 12)), 960, v14);
        }
    }
    if ((*SF_DRAFT_PTR(_DWORD, (v3 + 32)) & 0x400) != 0)
    {
        v15 = *SF_DRAFT_PTR(uint8, (v3 + 66));
        v16 = *SF_DRAFT_PTR(__int16, (v3 + 48));
        v17 = SF_DRAFT_PTR(__int16, (10u * (uint32)v15 + *SF_DRAFT_PTR(_DWORD, (v3 + 40))));
        uint16 route_action = (uint16)v17[3];
        v18 = *v17;
        *SF_DRAFT_PTR(_WORD, (v1 + 3816)) = route_action;
        if (v16 == 0x7FFF)
            sub_8005C96C(a1, *SF_DRAFT_PTR(__int16, (10u * (uint32)v15 + *SF_DRAFT_PTR(_DWORD, (v3 + 40)))));
        else
            *SF_DRAFT_PTR(_WORD, (v3 + 48)) = v16 - 1;
        if (*SF_DRAFT_PTR(__int16, (v3 + 48)) <= 0)
        {
            v19 = v15 + 1;
            if (v18)
            {
                v21 = 10u * (uint32)v19;
                v22 = 10u * (uint32)v19 + *SF_DRAFT_PTR(_DWORD, (v3 + 40));
                *SF_DRAFT_PTR(_WORD, (v3 + 48)) = *SF_DRAFT_PTR(_WORD, (v22 + 2));
                if (*SF_DRAFT_PTR(_WORD, (v22 + 4)))
                {
                    uint32 random_bits = (uint32)sub_800EC8F4();
                    uint16 route_mask = r_u16((uint32)v21 + r_u32(v3 + 40u) + 4u);
                    uint16 remaining = r_u16(v3 + 48u);
                    w_u16(v3 + 48u, (uint16)((uint32)remaining + ((uint32)route_mask & random_bits)));
                }
                if (*SF_DRAFT_PTR(_WORD, (v21 + *SF_DRAFT_PTR(_DWORD, (v3 + 40)) + 8)))
                    v23 = *SF_DRAFT_PTR(_DWORD, (v3 + 32)) | 0x8000;
                else
                    v23 = *SF_DRAFT_PTR(_DWORD, (v3 + 32)) & 0xFFFF7FFF;
                *SF_DRAFT_PTR(_DWORD, (v3 + 32)) = v23;
                if ((*SF_DRAFT_PTR(_DWORD, (v3 + 32)) & 0x8000) != 0)
                    *SF_DRAFT_PTR(_BYTE, (v3 + 65)) = 0;
                sub_8005C96C(a1, *SF_DRAFT_PTR(__int16, (10u * (uint32)v19 + *SF_DRAFT_PTR(_DWORD, (v3 + 40)))));
                *SF_DRAFT_PTR(_BYTE, (v3 + 66)) = v19;
            }
            else
            {
                *SF_DRAFT_PTR(_DWORD, (v3 + 32)) &= ~0x400u;
                v20 = *SF_DRAFT_PTR(_DWORD, (v3 + 32));
                *SF_DRAFT_PTR(_WORD, (v3 + 48)) = 0;
                *SF_DRAFT_PTR(_BYTE, (v3 + 66)) = 0;
                *SF_DRAFT_PTR(_DWORD, (v3 + 32)) = v20 & 0xFFFF77FF | 0x800;
            }
        }
        uint32 direction_x = r_u32(v3);
        v24 = r_s32(v3 + 4u);
        v25 = r_s32(v3 + 8u);
        (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = direction_x;
        (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = v24;
        (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = v25;
        (*SF_DRAFT_PTR(uint32, 0x8011CF04u)) = *SF_DRAFT_PTR(_DWORD, (v3 + 12));
        v5 = *SF_DRAFT_PTR(__int16, (v1 + 3816));
    }
    v26 = *SF_DRAFT_PTR(_DWORD, (v3 + 32));
    if ((v26 & 0x400) != 0)
        goto LABEL_81;
    v27 = *SF_DRAFT_PTR(_DWORD, (v1 + 2864));
    if (v27)
    {
        if ((v26 & 0x40000) != 0 || (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 28)) + 32)) & 0x80000) != 0 || (v26 & 0x1000) != 0)
        {
            v5 = 5;
        }
        else if ((v26 & 0x800) == 0)
        {
            v66 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v27 + 4));
            v28 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 80));
            if (v28 < 0)
                v29 = sf_5de18_negative_shift12(v28);
            else
                v29 = v28 >> 12;
            v73 = v29;
            /* The original Y prediction feeds only an unused local */
            {
                sint32 motion_y = r_s32(r_u32((uint32)a1 + 12u) + 84u);
                sint32 predicted_y = motion_y < 0 ? sf_5de18_negative_shift12(motion_y) : motion_y >> 12;
                uint32 position_y = r_u32(r_u32((uint32)a1 + 12u) + 68u);
            }
            v30 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 88));
            v31 = v30 >> 12;
            if (v30 < 0)
                v31 = sf_5de18_negative_shift12(v30);
            v32 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 72));
            (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = (uint32)(sint32)*SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v27)) - (r_u32(r_u32((uint32)a1 + 12u) + 64u) + (uint32)v73);
            (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = 0;
            (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = ((uint32)v66 - ((uint32)v32 + (uint32)v31));
            sint32 direction_dot = (sint32)(r_u32(v3) * r_u32(0x8011CEF8u) + r_u32(v3 + 8u) * ((uint32)v66 - ((uint32)v32 + (uint32)v31)));
            if (direction_dot > 0)
            {
                if ((v26 & 0x200000) != 0)
                {
                    sub_80059EC0(a1, *SF_DRAFT_PTR(_DWORD, (v1 + 2864)));
                    *SF_DRAFT_PTR(_DWORD, (v3 + 32)) &= ~0x200000u;
                }
                v34 = *SF_DRAFT_PTR(_DWORD, (v1 + 2864));
                v35 = (uint16)(*SF_DRAFT_PTR(_WORD, (12u * r_u8(v3 + 67u) + v34 + 6)) & 0xF00) >> 8;
                if (v35 == (uint16)(*SF_DRAFT_PTR(_WORD, (12u * r_u8(v3 + 68u) + v34 + 6)) & 0xF00) >> 8)
                {
                    if (*SF_DRAFT_PTR(_BYTE, (v3 + 72)))
                    {
                        if (v35 == 2)
                        {
                            sub_80059108(a1);
                            v5 = 6;
                        }
                    }
                    else if (v35 == 3)
                    {
                        v5 = 7;
                    }
                }
            }
            else
            {
                v33 = *SF_DRAFT_PTR(_DWORD, (v3 + 32));
                *SF_DRAFT_PTR(_DWORD, (v3 + 32)) = v33 & 0xFFDFFFFF;
                if ((v33 & 0x4000) != 0 || *SF_DRAFT_PTR(_BYTE, (v3 + 72)) == 1)
                    sub_8005C9E4(*SF_DRAFT_PTR(_DWORD, (v1 + 2864)), a1, 6);
                else
                    sub_8005C9E4(*SF_DRAFT_PTR(_DWORD, (v1 + 2864)), a1, 0);
            }
        }
        v26 = *SF_DRAFT_PTR(_DWORD, (v3 + 32));
        if (v5 == 5)
            goto LABEL_81;
        v36 = *SF_DRAFT_PTR(_DWORD, (v3 + 32)) & 0x1000;
        if ((v26 & 0x800) == 0)
            goto LABEL_82;
        v37 = *SF_DRAFT_PTR(_BYTE, (v3 + 69)) + 1;
        if ((*SF_DRAFT_PTR(_BYTE, (v3 + 69)) & 0x1F) != 0)
        {
            v5 = 5;
        }
        else
        {
            v38 = *SF_DRAFT_PTR(_DWORD, (v1 + 2864));
            v64 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v38));
            v65 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v38 + 2));
            v67 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v38 + 4));
            v39 = *SF_DRAFT_PTR(uint8, (v3 + 67));
            *SF_DRAFT_PTR(_BYTE, (v3 + 75)) = r_u8(12u * (uint32)v39 + v38 + 6u) >> 4;
            if (sub_80059CF4(a1, *SF_DRAFT_PTR(_DWORD, (v1 + 2864)), v39))
            {
                v41 = *SF_DRAFT_PTR(_DWORD, (v40 + 2864));
                v69 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v41));
                v70 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v41 + 2));
                v71 = *SF_DRAFT_PTR(__int16, (12u * r_u8(v3 + 67u) + v41 + 4));
                *SF_DRAFT_PTR(_BYTE, (*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 408)) + 68)) = 1;
                v42 = SF_DRAFT_PTR(_DWORD, r_u32((*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 408)));
                v42[18] = v64;
                v42[19] = v65;
                v42[20] = v67;
                /* Route geometry consumes XYZ; preserve endpoint padding */
                v43 = SF_DRAFT_PTR(_DWORD, r_u32((*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 408)));
                v43[22] = v69;
                v43[23] = v70;
                v43[24] = v71;
                v44 = (*SF_DRAFT_PTR(uint32, 0x8011E660u));
                *SF_DRAFT_PTR(_DWORD, (v3 + 4)) = 0;
                *SF_DRAFT_PTR(_DWORD, v3) = (uint32)v69 - (uint32)v44;
                *SF_DRAFT_PTR(_DWORD, (v3 + 8)) = (uint32)v71 - r_u32(0x8011E668u);
                *SF_DRAFT_PTR(_WORD, (v3 + 50)) = v65;
                *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 300)) = v65;
                sub_800C720C(v3, v3);
                uint32 direction_x = r_u32(v3);
                v46 = r_s32(v3 + 4u);
                v47 = r_s32(v3 + 8u);
                (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = direction_x;
                (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = v46;
                (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = v47;
                (*SF_DRAFT_PTR(uint32, 0x8011CF04u)) = *SF_DRAFT_PTR(_DWORD, (v3 + 12));
                uint32 route_flags = r_u32(v3 + 32u);
                v48 = r_u8(v3 + 72u);
                w_u32(v3 + 32u, route_flags & ~0x800u);
                if (v48)
                {
                    v49 = *SF_DRAFT_PTR(_DWORD, (v45 + 2864));
                    v50 = (uint16)(*SF_DRAFT_PTR(_WORD, (12u * r_u8(v3 + 67u) + v49 + 6)) & 0xF00) >> 8;
                    if (v50 == (uint16)(*SF_DRAFT_PTR(_WORD, (12u * r_u8(v3 + 68u) + v49 + 6)) & 0xF00) >> 8)
                    {
                        *SF_DRAFT_PTR(_BYTE, (v3 + 65)) = 0;
                        if (v50 == 4)
                        {
                            sub_80058FC0(a1);
                        }
                        else if (v50 == 5)
                        {
                            sub_800E0C00(v3, *SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 192);
                            v5 = 7;
                            *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 196)) = sub_800EC124(*SF_DRAFT_PTR(_DWORD, v3), *SF_DRAFT_PTR(_DWORD, (v3 + 8)));
                            *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 12)) + 200)) = 0;
                            sub_80028F3C(*SF_DRAFT_PTR(__int16, (a1 + 2)), 46);
                        }
                    }
                }
                goto LABEL_80;
            }
            sub_8005C9E4(*SF_DRAFT_PTR(_DWORD, (v40 + 2864)), a1, 0);
            v5 = 5;
            v37 = *SF_DRAFT_PTR(_BYTE, (v3 + 69)) + 1;
        }
        *SF_DRAFT_PTR(_BYTE, (v3 + 69)) = v37;
    LABEL_80:
        v26 = *SF_DRAFT_PTR(_DWORD, (v3 + 32));
        goto LABEL_81;
    }
    v5 = 5;
LABEL_81:
    v36 = v26 & 0x1000;
LABEL_82:
    if (v36)
    {
        sub_8005DC08(sf_draft_guest_address(SF_DRAFT_PTR(_DWORD, a1)), sf_draft_guest_address(SF_DRAFT_PTR(_DWORD, v3)));
        goto LABEL_124;
    }
    if (v5 == 5)
    {
        v51 = a1;
        if (*SF_DRAFT_PTR(_BYTE, (v3 + 72)) == 2)
        {
            v52 = 0;
            if ((*SF_DRAFT_PTR(_DWORD, r_u32((a1 + 16))) & 0x20000000) == 0)
            {
                v53 = SF_DRAFT_PTR(__int16, r_u32((a1 + 20)));
                v54 = *((_DWORD *)v53 + 1);
                v55 = 0;
                if ((v54 & 8) != 0)
                {
                    v56 = *v53;
                    if (v56 >= 0)
                        v52 = SF_DRAFT_PTR(int, r_u32((76u * (uint32)v56 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)) + 52)));
                    if (v52 && (v54 & 0xA) != 0)
                    {
                        if (v56 != (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
                        {
                            (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = *SF_DRAFT_PTR(_DWORD, v52[3]) - (*SF_DRAFT_PTR(uint32, 0x8011E660u));
                            (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = *SF_DRAFT_PTR(_DWORD, ((uint32)v52[3] + 4u)) - (*SF_DRAFT_PTR(uint32, 0x8011E664u));
                            v61 = *SF_DRAFT_PTR(_DWORD, ((uint32)v52[3] + 8u));
                            (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = 0;
                            (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = (uint32)v61 - r_u32(0x8011E668u);
                            sub_800C720C(sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)), sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)));
                            goto LABEL_106;
                        }
                    }
                    else
                    {
                        v57 = *SF_DRAFT_PTR(__int16, (a1 + 2));
                        if (v57 == 666)
                            v58 = 666;
                        else
                            v58 = *SF_DRAFT_PTR(__int16, (20u * *SF_DRAFT_PTR(_DWORD, (76u * (uint32)v57 + (*SF_DRAFT_PTR(uint32, 0x80115CCCu)))) + (*SF_DRAFT_PTR(uint32, 0x80116B98u))));
                        if (v58 != 53)
                            goto LABEL_102;
                        if (r_s16(sf_draft_guest_address(v52) + 2u) != r_s32(0x80116AB0u))
                        {
                            if (!(*SF_DRAFT_PTR(uint16, 0x80130C88u)))
                            {
                                v59 = (*SF_DRAFT_PTR(uint32, 0x8011E668u));
                                (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = 3559u - r_u32(0x8011E660u);
                                v60 = 7143;
                            LABEL_101:
                                (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = (uint32)v60 - (uint32)v59;
                            LABEL_106:
                                if (v55)
                                {
                                    (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = *SF_DRAFT_PTR(_DWORD, (v3 + 16)) - (*SF_DRAFT_PTR(uint32, 0x8011E660u));
                                    (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = *SF_DRAFT_PTR(_DWORD, (v3 + 20)) - (*SF_DRAFT_PTR(uint32, 0x8011E664u));
                                    v62 = *SF_DRAFT_PTR(_DWORD, (v3 + 24));
                                    (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = 0;
                                    (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = (uint32)v62 - r_u32(0x8011E668u);
                                    sub_800C720C(sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)), sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)));
                                }
                                (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = 0;
                                v51 = a1;
                                v52 = SF_DRAFT_PTR(uint32, 0x8011CEF8u);
                                goto LABEL_110;
                            }
                            if ((*SF_DRAFT_PTR(uint16, 0x80130C88u)) == 3)
                            {
                                v59 = (*SF_DRAFT_PTR(uint32, 0x8011E668u));
                                (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = 712u - r_u32(0x8011E660u);
                                v60 = -8796;
                                goto LABEL_101;
                            }
                        LABEL_102:
                            (*SF_DRAFT_PTR(uint32, 0x8011CEF8u)) = 0;
                            (*SF_DRAFT_PTR(uint32, 0x8011CF00u)) = 0;
                            goto LABEL_106;
                        }
                    }
                    v55 = 1;
                    goto LABEL_106;
                }
            }
        }
        else
        {
            v52 = 0;
        }
    LABEL_110:
        sub_8004A18C(v51, sf_draft_guest_address(v52), 5);
        if (*SF_DRAFT_PTR(_BYTE, (v3 + 72)) == 2 && (v26 & 0x400) == 0 && !*SF_DRAFT_PTR(_DWORD, (v3 + 60)))
            sub_8005D088(a1);
        goto LABEL_124;
    }
    *SF_DRAFT_PTR(_BYTE, (v3 + 74)) = 0;
    /* These original matrix reads feed only dead local copies */
    {
        volatile sint16 unused_x = r_s16(r_u32(r_u32((uint32)a1 + 8u) + 12u) + 4u);
        volatile sint16 unused_y = r_s16(r_u32(r_u32((uint32)a1 + 8u) + 12u) + 10u);
        volatile sint16 unused_z = r_s16(r_u32(r_u32((uint32)a1 + 8u) + 12u) + 16u);
    }
    if (v5 == 7 && (*SF_DRAFT_PTR(_DWORD, r_u32((a1 + 16))) & 2) != 0 && (v26 & 0x400) == 0 && !*SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (a1 + 28)) + 60)))
    {
        sub_80028F3C(*SF_DRAFT_PTR(__int16, (a1 + 2)), 72);
        *SF_DRAFT_PTR(_DWORD, (v3 + 60)) = 72;
    }
    (*SF_DRAFT_PTR(uint32, 0x8011CEFCu)) = 0;
    sub_800C720C(sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)), sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)));
    if (*SF_DRAFT_PTR(_BYTE, (v3 + 82)) == 9)
        v5 = 7;
    sub_8004A18C(a1, sf_draft_guest_address(SF_DRAFT_PTR(uint32, 0x8011CEF8u)), v5);
    if ((*SF_DRAFT_PTR(_DWORD, (v3 + 80)) & 0xFF00FF) == 0x20000 && *SF_DRAFT_PTR(__int16, r_u32((a1 + 20))) != (*SF_DRAFT_PTR(uint32, 0x80116AB0u)))
    {
        sub_80056740(a1, 3);
        *SF_DRAFT_PTR(_BYTE, (v3 + 80)) = -1;
    }
LABEL_124:
    sub_80028F3C(*SF_DRAFT_PTR(__int16, (a1 + 2)), 4);
    result = r_s16(0x80116A9Cu);
    if (result)
    {
        result = 9;
        if ((((_BYTE)(*SF_DRAFT_PTR(uint32, 0x80116A88u)) + 4 * (uint8)*SF_DRAFT_PTR(_WORD, (a1 + 2))) & 0x1F) == 0)
        {
            if ((*SF_DRAFT_PTR(uint16, 0x80130C88u)) == 9)
                return (sint32)sf_draft_call(0x8014AC70u, 1u, (const uint32[]){(uint32)(sint32)r_s16((uint32)a1 + 2u)});
            else
                return (sint32)sf_draft_call(0x8014AB64u, 1u, (const uint32[]){(uint32)(sint32)r_s16((uint32)a1 + 2u)});
        }
    }
    return result;
}

/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D0058_stage1(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D0058_stage2(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D0058_stage3(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D0058_stage4(sint32 input1, sint32 input2, sint32 input3);
/* Geometry operation preserves canonical SDK state */
extern void sf_draft_geometry_800D0058_stage5(sint32 input1, sint32 input2, sint32 input3);

// FUNCTION_MARKER 0x800D0058u 0x800d0058
/* TODO Unverified semantic draft; resolve SDK and guest object adapters */
typedef struct SfModelRenderCandidateView
{
    void *words[29];
    uint8 sizes[29];
    uint8 *written;
    uint8 *alternate_light;
    char *target_light;
    int **ring;
    uint32 *depth_cursor;
    uint32 *object_cursor;
} SfModelRenderCandidateView;

static uint32 sf_d0058_candidate_cursor_input(uint32 kind, uint32 index, uint16 value)
{
    /* TODO Resolve corrupted local cursor or caller control storage in native ABI */
    fprintf(stderr, "TODO 800D0058 candidate cursor adapter, kind %u, index %u, value %u\n",
        kind, index, (uint32)value);
    abort();
}

static uint32 sf_d0058_candidate_word_input(uint32 index)
{
    /* TODO Bind an unwritten working-data word consumed after candidate overflow */
    fprintf(stderr, "TODO 800D0058 candidate working-data input, index %u\n", index);
    abort();
}

static void sf_d0058_store_depth(SfModelRenderCandidateView *view,
    uint16 *depths, uint32 index, uint16 value)
{
    uint32 field, part, word;
    if (index < 116u)
    {
        depths[index] = value;
        view->written[index] = 1u;
    }
    if (index < 6u)
    {
        depths[index] = value;
        return;
    }
    field = index / 4u;
    part = index & 3u;
    if (field >= 29u)
    {
        sf_d0058_candidate_cursor_input(2u, index, value);
        return;
    }
    if (part >= 2u)
        return;
    if (field == 12u || field == 13u)
    {
        if (part == 0u)
        {
            if (field == 12u)
                *view->alternate_light = (uint8)value;
            else
                *view->target_light = (char)value;
        }
        return;
    }
    if (field == 15u)
    {
        word = sf_draft_guest_address(*view->ring);
        word = (word & ~(0xFFFFu << (16u * part))) | ((uint32)value << (16u * part));
        *view->ring = SF_DRAFT_PTR(int, word);
        return;
    }
    if (field == 25u || field == 27u)
    {
        uint32 cursor = sf_d0058_candidate_cursor_input(field == 25u ? 0u : 1u, index, value);
        if (field == 25u)
            *view->depth_cursor = cursor;
        else
            *view->object_cursor = cursor;
        return;
    }
    if (view->words[field] != NULL && 2u * part < view->sizes[field])
    {
        uint32 size = view->sizes[field] - 2u * part;
        if (size > 2u)
            size = 2u;
        memcpy((uint8 *)view->words[field] + 2u * part, &value, size);
    }
}

static uint16 sf_d0058_read_depth(SfModelRenderCandidateView *view,
    uint16 *depths, uint32 index)
{
    uint32 field = index / 4u, part = index & 3u;
    uint16 value;
    if (index >= 116u)
        return (uint16)sf_d0058_candidate_word_input(index);
    if (field == 15u && part < 2u)
        return (uint16)(sf_draft_guest_address(*view->ring) >> (16u * part));
    if (field < 29u && part < 2u && view->words[field] != NULL
        && 2u * part < view->sizes[field])
    {
        uint32 size = view->sizes[field] - 2u * part;
        if (size >= 2u)
        {
            memcpy(&value, (uint8 *)view->words[field] + 2u * part, 2u);
            return value;
        }
        if (!view->written[index])
            return (uint16)sf_d0058_candidate_word_input(index);
        value = depths[index];
        memcpy(&value, (uint8 *)view->words[field] + 2u * part, size);
        return value;
    }
    if (!view->written[index])
        return (uint16)sf_d0058_candidate_word_input(index);
    return depths[index];
}

static uint32 sf_d0058_read_candidate(SfModelRenderCandidateView *view,
    uint32 *objects, uint16 *depths, uint32 index)
{
    uint32 depth_index;
    uint16 first, second;
    if (index < 6u)
        return objects[index];
    depth_index = 2u * (index - 6u);
    first = sf_d0058_read_depth(view, depths, depth_index);
    second = sf_d0058_read_depth(view, depths, depth_index + 1u);
    return (uint32)first | ((uint32)second << 16);
}

sint32 sub_800D0058(sint32 a1, uint32 a2, sint32 a3)
{
    int *native_a2 = SF_DRAFT_PTR(int, a2);
    FUNCTION_MARKER(0x800D0058u, "SCUS_942.40");
    sint32 temporary_v0;
    sint32 temporary_s7;
    sint32 temporary_s5;
    sint32 temporary_s3;
    sint32 temporary_s2;
    sint32 temporary_s1;
    sint32 temporary_a3;
    sint32 temporary_a2;
    int v3 = SF_DRAFT_GP;
    int *v4;
    int v5;
    uint32 v6;
    int result;
    __int16 v8;
    int v9;
    int v10;
    uint32 v11;
    bool v12;
    int v13;
    int v14;

    int v16;
    int v17;
    int v18;
    int v19;
    char v22;
    uint32 v23;
    uint32 v24;
    __int16 *v25;
    int v26;
    _DWORD *v27;
    int v28;
    int v29;
    int v30;
    int v31;
    __int16 v34;
    int v35;
    uint32 v36;
    int v40;
    int v41;
    int v42;
    int v43;
    int v44;
    int v45;
    int v46;
    int v47;
    int v49;
    int v51;
    int v53;
    int v54;
    int v55;
    int v56;
    int v57;
    uint16 v58;
    int v59;
    int v60;
    uint32 v63;
    int v64;
    int *v65;
    int v66;
    int v67;
    int *v68;
    int v69;
    int v70;
    BOOL v71;
    char v72;
    int *v73;
    int v77;
    int v78;
    int v79;
    int v80;
    int v81;
    int v82;
    uint32 v83;
    int v84;
    int *v85;
    int v86;
    int v87;
    int v88;
    int v89;
    uint32 candidates[6];
    uint16 candidate_depths[116];
    uint8 candidate_depth_written[116] = {0};
    uint32 depth_count = 0u;
    uint32 object_cursor = 0u;
    SfModelRenderCandidateView candidate_view = {0};
    uint32 v93;
    uint32 v94;
    int v95;
    int v96;
    int v97;
    int v98;
    int v99;
    int v100;
    int v101;
    int v102;
    uint8 v103;
    char v104;
    uint32 v105;
    int *v106;
    __int16 v107;
    uint8 v108;
    uint8 v109;
    unsigned int v110;
    int v111;
    uint32 v112;
    uint16 v113;
    uint16 v115;
    int v117;

    candidate_view.words[2] = &v93;
    candidate_view.sizes[2] = sizeof(v93);
    candidate_view.words[3] = &v94;
    candidate_view.sizes[3] = sizeof(v94);
    candidate_view.words[4] = &v95;
    candidate_view.sizes[4] = sizeof(v95);
    candidate_view.words[5] = &v96;
    candidate_view.sizes[5] = sizeof(v96);
    candidate_view.words[6] = &v97;
    candidate_view.sizes[6] = sizeof(v97);
    candidate_view.words[7] = &v98;
    candidate_view.sizes[7] = sizeof(v98);
    candidate_view.words[8] = &v99;
    candidate_view.sizes[8] = sizeof(v99);
    candidate_view.words[9] = &v100;
    candidate_view.sizes[9] = sizeof(v100);
    candidate_view.words[10] = &v101;
    candidate_view.sizes[10] = sizeof(v101);
    candidate_view.words[11] = &v102;
    candidate_view.sizes[11] = sizeof(v102);
    candidate_view.words[12] = &v103;
    candidate_view.sizes[12] = sizeof(v103);
    candidate_view.words[13] = &v104;
    candidate_view.sizes[13] = sizeof(v104);
    candidate_view.words[14] = &v105;
    candidate_view.sizes[14] = sizeof(v105);
    candidate_view.words[16] = &v107;
    candidate_view.sizes[16] = sizeof(v107);
    candidate_view.words[17] = &v108;
    candidate_view.sizes[17] = sizeof(v108);
    candidate_view.words[18] = &v109;
    candidate_view.sizes[18] = sizeof(v109);
    candidate_view.words[19] = &v110;
    candidate_view.sizes[19] = sizeof(v110);
    candidate_view.words[22] = &v111;
    candidate_view.sizes[22] = sizeof(v111);
    candidate_view.words[23] = &v112;
    candidate_view.sizes[23] = sizeof(v112);
    candidate_view.words[24] = &v113;
    candidate_view.sizes[24] = sizeof(v113);
    candidate_view.words[26] = &v115;
    candidate_view.sizes[26] = sizeof(v115);
    candidate_view.words[28] = &v117;
    candidate_view.sizes[28] = sizeof(v117);
    candidate_view.written = candidate_depth_written;
    candidate_view.alternate_light = &v103;
    candidate_view.target_light = &v104;
    candidate_view.ring = &v106;
    candidate_view.depth_cursor = &depth_count;
    candidate_view.object_cursor = &object_cursor;

    uint32 render_scale = r_u32(0x80116458u);
    v97 = (uint16)render_scale;
    v4 = native_a2;
    v93 = a1;
    v117 = a3;
    v95 = 0;
    v98 = (uint16)render_scale;
    v5 = *SF_DRAFT_PTR(uint8, (a1 + 9));
    v94 = SF_DRAFT_PTR(uint32, 0x8012FA40u)[0];
    v96 = v5;
    if (v5)
        v98 = (uint16)render_scale + ((uint16)render_scale >> 3);
    v6 = *SF_DRAFT_PTR(_DWORD, (v3 + 2236));
    v102 = 0;
    v103 = 0;
    v104 = 0;
    v106 = 0;
    uint32 scale_shift = ((render_scale >> 16) - 1u) & 31u;
    v100 = (4096 - v98) >> scale_shift;
    v99 = v98 + v100;
    v101 = (*SF_DRAFT_PTR(uint32, 0x80116450u));
    v105 = *SF_DRAFT_PTR(_DWORD, (v6 + 16));
    if (v96 || (result = (*SF_DRAFT_PTR(uint16, 0x8012D97Au)) & 1, ((*SF_DRAFT_PTR(uint16, 0x8012D97Au)) & 1) == 0))
    {
        v8 = *SF_DRAFT_PTR(_WORD, (v93 + 6));
        *SF_DRAFT_PTR(_DWORD, (v3 + 2276)) = 0;
        *SF_DRAFT_PTR(_DWORD, (v3 + 2228)) = 0x8010E02Cu;
        if ((v8 & 0x10) != 0)
        {
            if (*SF_DRAFT_PTR(_DWORD, (v3 + 3776)) == *SF_DRAFT_PTR(_DWORD, (v3 + 2264)))
                v104 = 1;
            else
                v103 = 1;
        }
        if (native_a2 && *SF_DRAFT_PTR(_BYTE, (v93 + 9)))
            v4 = SF_DRAFT_PTR(int, (*SF_DRAFT_PTR(uint32, 0x8012D724u)));
        if (*SF_DRAFT_PTR(_BYTE, (v3 + 2280)))
        {
            *SF_DRAFT_PTR(_BYTE, (v3 + 2280)) = 0;
            sub_800D0000();
        }
        if ((*SF_DRAFT_PTR(_WORD, (v93 + 6)) & 0x10) != 0)
        {
            v10 = r_s32(SF_DRAFT_GP + 2256u);
            v9 = (sint32)((uint32)v10 + 1u);
            *SF_DRAFT_PTR(_DWORD, (v3 + 2256)) = v9;
            if (v9 == 5)
                *SF_DRAFT_PTR(_DWORD, (v3 + 2256)) = 0;
            v106 = SF_DRAFT_PTR(int, 0x8012DFD8u + 68u * (uint32)v10);
            v106[16] = 0;
        }
        result = 0;
        if (v4)
        {
            do
            {
                v11 = *v4;
                v12 = 0;
                if (v104)
                    v12 = *SF_DRAFT_PTR(_DWORD, (v11 + 16)) == v105;
                v13 = *SF_DRAFT_PTR(_DWORD, (*SF_DRAFT_PTR(_DWORD, (v11 + 16)) + 40));
                if ((v13 & 0x400000) != 0 && *SF_DRAFT_PTR(_DWORD, (v11 + 24)) && *SF_DRAFT_PTR(_DWORD, (v11 + 36)) && ((*SF_DRAFT_PTR(_BYTE, (v11 + 8)) & 8) == 0 || v12) && ((v13 & 0x2000000) == 0 || v12))
                {
                    v14 = 4500;
                    if ((*SF_DRAFT_PTR(_BYTE, (v11 + 10)) & 0x40) != 0)
                        v14 = 20000;
                    sub_800C6F44(r_u32(v11 + 12));
                    v16 = v14;
                    if (!v12)
                    {
                        sub_800D0DA8(v11);
                        v16 = v14;
                    }
                    v17 = sub_800D1898(v16, 240);
                    if ((__int16)v17 >= 1001 && !v96)
                        v17 = sub_800D1898(v14, 205);
                    v18 = (sint32)((uint32)v17 << 16);
                    if (v11 != v94 || (v19 = v96, *SF_DRAFT_PTR(_DWORD, (v3 + 2240)) = (__int16)v17, !v19) && (*SF_DRAFT_PTR(_WORD, (v93 + 6)) & 0x10) == 0 && (v18 = (sint32)((uint32)v17 << 16), ((*SF_DRAFT_PTR(uint16, 0x8012D97Au)) & 1) == 0))
                    {
                        if (v18)
                        {
                            if (v95 >= 6)
                            {
                                v95 = 5;
                                object_cursor = 5u;
                            }
                            if (object_cursor < 6u)
                                candidates[object_cursor] = v11;
                            else
                            {
                                uint32 alias = 2u * (object_cursor - 6u);
                                sf_d0058_store_depth(&candidate_view, candidate_depths, alias, (uint16)v11);
                                sf_d0058_store_depth(&candidate_view, candidate_depths, alias + 1u, (uint16)(v11 >> 16));
                            }
                            ++object_cursor;
                            v95 = (sint32)((uint32)v95 + 1u);
                            {
                                uint32 written_index = depth_count++;
                                sf_d0058_store_depth(&candidate_view, candidate_depths,
                                    written_index, v12 ? 200u : (uint16)v17);
                            }
                        }
                        else
                        {
                            *SF_DRAFT_PTR(_WORD, (*SF_DRAFT_PTR(_DWORD, (v11 + 28)) + 18)) = 100;
                        }
                    }
                }
                uint8 flags8 = r_u8(v11 + 8u);
                uint8 flags9 = r_u8(v11 + 9u);
                result = flags8 & 0xBF;
                v22 = flags9 & 0xDF;
                *SF_DRAFT_PTR(_BYTE, (v11 + 8)) = result;
                *SF_DRAFT_PTR(_BYTE, (v11 + 9)) = v22;
                v4 = SF_DRAFT_PTR(int, v4[2]);
            } while (v4);
        }
        v97 = 0;
        if (v95 > 0)
        {
            v110 = 20u * (uint32)v117;
            v111 = 0;
            do
            {
                v23 = sf_d0058_read_candidate(&candidate_view, candidates, candidate_depths, (uint32)v97);
                v24 = *SF_DRAFT_PTR(_DWORD, (v23 + 16));
                v25 = SF_DRAFT_PTR(__int16, r_u32((v23 + 28)));
                if (v96)
                    v26 = (sint32)((uint32)v111 + (uint32)(sint32)r_s16(0x80116460u) + 2u);
                else
                    v26 = (sint32)((uint32)v111 + (uint32)(sint32)r_s16(0x80116460u));
                v117 = v26;
                v108 = 0;
                v27 = SF_DRAFT_PTR(_DWORD, r_u32((v24 + 32)));
                v28 = sf_d0058_read_depth(&candidate_view, candidate_depths, (uint32)v97);
                if (v104)
                    v108 = v24 == v105;
                v113 = *SF_DRAFT_PTR(_WORD, (v93 + 6));
                v29 = v25[2];
                v109 = v23 == v94;
                if (v29 >= 4096)
                    v29 = 4095;
                v30 = v25[3];
                v115 = v29;
                if (v30 >= 4096)
                    v30 = 4095;
                v31 = v25[4];
                temporary_s2 = v30;
                if (v31 >= 4096)
                    v31 = 4095;
                temporary_s1 = v31;
                v112 = v24;
                v34 = sub_800D0028(v23);
                v25[9] = 0;
                v107 = v34;
                v35 = v103;
                v36 = v112;
                *SF_DRAFT_PTR(_DWORD, (v3 + 2248)) = 1536;
                temporary_s5 = 0;
                if (v35)
                {
                    temporary_s7 = 3000;
                    temporary_s3 = 0;
                    /* Geometry operation uses the project SDK bridge */
                    sf_draft_geometry_800D0058_stage1(temporary_s5, temporary_s7, temporary_s3);
                    goto LABEL_102;
                }
                if (v101)
                {
                    if (v99 < (__int16)v28 && !v96 && (*SF_DRAFT_PTR(_BYTE, (v23 + 10)) & 0x10) == 0)
                    {
                        v25[9] = 100;
                        goto LABEL_141;
                    }
                    v40 = (sint32)((uint32)v28 << 16);
                    if (v98 < (__int16)v28)
                    {
                        v41 = (sint32)((uint32)v99 - (uint32)(sint32)(sint16)v28);
                        v42 = (sint32)(100u * (uint32)v41);
                        if (!v100)
                            _break(7u, 0);
                        if (v100 == -1 && v42 == 0x80000000)
                            _break(6u, 0);
                        v43 = v42 / v100;
                        v44 = (sint32)(1536u * (uint32)v41);
                        if (v100 == -1 && v44 == 0x80000000)
                            _break(6u, 0);
                        v45 = v44 / v100;
                        v46 = (sint32)((uint32)(sint32)(sint16)v115 * (uint32)v41);
                        v47 = v100;
                        if (v100 == -1 && v46 == 0x80000000)
                            _break(6u, 0);
                        temporary_a3 = v46 / v100;
                        v49 = (sint32)((uint32)(sint32)(sint16)temporary_s2 * (uint32)v41);
                        if (v100 == -1 && v49 == 0x80000000)
                            _break(6u, 0);
                        temporary_a2 = v49 / v100;
                        v51 = (sint32)((uint32)(sint32)(sint16)temporary_s1 * (uint32)v41);
                        v25[9] = (uint16)(100u - (uint32)v43);
                        *SF_DRAFT_PTR(_DWORD, (v3 + 2248)) = v45;
                        if (v47 == -1 && v51 == 0x80000000)
                            _break(6u, 0);
                        temporary_v0 = v51 / v47;
                        /* Geometry operation uses the project SDK bridge */
                        sf_draft_geometry_800D0058_stage2(temporary_a3, temporary_a2, temporary_v0);
                        goto LABEL_102;
                    }
                }
                else
                {
                    v40 = (sint32)((uint32)v28 << 16);
                }
                v53 = v40 >> 16;
                if (v40 >> 16 >= 512 && *SF_DRAFT_PTR(_DWORD, (v36 + 36)))
                {
                    v54 = 1024 - v53;
                    v55 = 2 * (1024 - v53);
                    if (v54 < 0)
                    {
                        v54 = 0;
                        v55 = 0;
                    }
                    v56 = v55 + v54;
                    *SF_DRAFT_PTR(_DWORD, (v3 + 2248)) = v56;
                    v57 = 1536 - v56;
                    if (v57 > 0)
                    {
                        v58 = v115 + v57;
                        if ((__int16)v115 + v57 >= 4096)
                            v58 = 4095;
                        v115 = v58;
                        v59 = temporary_s2 + v57;
                        if ((__int16)temporary_s2 + v57 >= 4096)
                            v59 = 4095;
                        temporary_s2 = v59;
                        v60 = temporary_s1 + v57;
                        if ((__int16)temporary_s1 + v57 >= 4096)
                            v60 = 4095;
                        temporary_s1 = v60;
                    }
                    temporary_s5 = v115;
                    /* Geometry operation uses the project SDK bridge */
                    sf_draft_geometry_800D0058_stage3(temporary_s5, temporary_s2, temporary_s1);
                }
                else
                {
                    temporary_s7 = v115;
                    /* Geometry operation uses the project SDK bridge */
                    sf_draft_geometry_800D0058_stage4(temporary_s7, temporary_s2, temporary_s1);
                }
            LABEL_102:
                v112 = v36;
                sub_800E9C44(0, 0, 0x8012EE58u + 20u * (uint32)v117);
                v63 = v112;
                if (*SF_DRAFT_PTR(_DWORD, (v112 + 36)) && !v96 && (__int16)v28 >= 1024)
                    v27 = SF_DRAFT_PTR(_DWORD, r_u32((v112 + 36)));
                v64 = (sint32)((uint32)v28 << 16);
                if ((v113 & 0x10) != 0)
                {
                    if (!v103 && !v108)
                    {
                        v113 = v113 & 0x7FEF | 0x8000;
                    LABEL_116:
                        v64 = (sint32)((uint32)v28 << 16);
                        goto LABEL_117;
                    }
                    v65 = v106;
                    v102 = (*SF_DRAFT_PTR(uint32, 0x8012C8A0u));
                    v66 = v106[16];
                    *SF_DRAFT_PTR(_DWORD, (v3 + 2244)) = (uint32)v106[3] + 8000u;
                    if (v66)
                    {
                        (*SF_DRAFT_PTR(uint32, 0x8012C8A0u)) = v106[2];
                    }
                    else
                    {
                        v67 = v65[3];
                        uint32 ring_cursor = (uint32)v65[3];
                        v65[1] = v67;
                        (*SF_DRAFT_PTR(uint32, 0x8012C8A0u)) = ring_cursor;
                    }
                    v68 = v106;
                    v106[v106[16] + 4] = (*SF_DRAFT_PTR(uint32, 0x8012C8A0u));
                    v69 = v68[16];
                    v68[16] = (sint32)((uint32)v69 + 1u);
                    v68[v69 + 10] = (sint32)((uint32)v28 << 16) >> 18;
                    if (v63 == v105)
                        goto LABEL_116;
                    v27 = SF_DRAFT_PTR(_DWORD, r_u32((v3 + 2232)));
                    v64 = (sint32)((uint32)v28 << 16);
                    if (!v27)
                    {
                        sub_800DDC34(1, 0, 0x800138D0u, 638);
                        v64 = (sint32)((uint32)v28 << 16);
                    }
                }
            LABEL_117:
                v70 = v64 >> 16;
                if (v64 >> 16 >= 70)
                    goto LABEL_122;
                v71 = v109;
                if (!v109)
                    goto LABEL_123;
                if ((*SF_DRAFT_PTR(_BYTE, (v23 + 11)) & 0x20) != 0)
                    goto LABEL_122;
                if (v70 >= 37)
                {
                    v72 = *SF_DRAFT_PTR(_BYTE, (v23 + 9)) | 0x20;
                    v113 |= 0x8000u;
                    *SF_DRAFT_PTR(_BYTE, (v23 + 9)) = v72;
                LABEL_122:
                    v71 = v109;
                LABEL_123:
                    v73 = SF_DRAFT_PTR(int, 0x8010E01Cu);
                    if (v71)
                        v73 = SF_DRAFT_PTR(int, 0x8013C628u);
                    sub_800E95D4(1, sf_draft_guest_address(v73));
                    temporary_s5 = 0;
                    if (v108)
                    {
                        temporary_s7 = 0;
                        temporary_s3 = 3072;
                        /* Geometry operation uses the project SDK bridge */
                        sf_draft_geometry_800D0058_stage5(temporary_s5, temporary_s7, temporary_s3);
                        sub_800CFE64(sf_draft_guest_address(v27), 0x100000, SF_DRAFT_PTR(uint32, 0x8013D564u)[v110 / 4], v23);
                    }
                    else if ((*v27 & 1) != 0)
                    {
                        sub_800CFE64(sf_draft_guest_address(v27), (sint32)(((uint32)v113 << 16) + (uint32)(sint32)(sint16)v28), SF_DRAFT_PTR(uint32, 0x8012EE5Cu)[5 * v117] + 512, v23);
                    }
                    else
                    {
                        v77 = SF_DRAFT_PTR(uint32, 0x8012EE5Cu)[5 * v117] + 512;
                        /* Renderer arguments use the ordinary C ABI */
                        sub_800CFE64(sf_draft_guest_address(v27), (sint32)(((uint32)v113 << 16) + (uint32)(sint32)(sint16)v28), v77, v23);
                    }
                    if (!v103 && !v108)
                        goto LABEL_135;
                    v78 = (*SF_DRAFT_PTR(uint32, 0x8012C8A0u));
                    v79 = v106[1];
                    v106[2] = (*SF_DRAFT_PTR(uint32, 0x8012C8A0u));
                    if ((sint32)((uint32)v78 - (uint32)v79) >= 8001)
                    {
                        uint32 message = r_u32(0x80116554u);
                        uint8 fourth = r_u8(0x80116558u);
                        w_u32(0x80116A28u, message);
                        w_u8(0x80116A2Cu, fourth);
                        uint8 fifth = r_u8(0x80116559u);
                        uint8 sixth = r_u8(0x8011655Au);
                        w_u8(0x80116A2Du, fifth);
                        w_u8(0x80116A2Eu, sixth);
                    }
                    (*SF_DRAFT_PTR(uint32, 0x8012C8A0u)) = v102;
                    if (!v108)
                    {
                    LABEL_135:
                        v80 = (sint32)((uint32)v28 << 16);
                        if (!v96 && !v109)
                        {
                            v81 = *SF_DRAFT_PTR(_DWORD, (v3 + 2276));
                            *SF_DRAFT_PTR(_DWORD, (v3 + 2276)) = (uint32)v81 + 1u;
                            SF_DRAFT_PTR(uint32, 0x8012FCA8u)[v81] = v23;
                            v80 = (sint32)((uint32)v28 << 16);
                        }
                        v82 = (v80 >> 18) + v107;
                        if (v82 <= 0)
                            v82 = 1;
                        v83 = 5u * (uint32)v117;
                        SF_DRAFT_PTR(uint32, 0x8012EE64u)[v83] = v82;
                        sub_800E9CA4(0x8012EE58u + 4u * v83, 0x8013D560u + v110);
                    }
                }
            LABEL_141:
                result = (sint32)((uint32)v97 + 1u) < v95;
                v111 = (sint32)((uint32)v111 + 4u);
                v97 = (sint32)((uint32)v97 + 1u);
            } while (v97 < v95);
        }
        v84 = *SF_DRAFT_PTR(_DWORD, (v3 + 2276));
        v97 = 0;
        if (v84 > 0)
        {
            v85 = SF_DRAFT_PTR(int, 0x8012FCA8u);
            do
            {
                v86 = (*SF_DRAFT_PTR(uint32, 0x801164C4u));
                result = 2 * (*SF_DRAFT_PTR(uint32, 0x801164C4u));
                if (r_s32(0x801164C4u) >= 10)
                    break;
                v87 = (sint32)(11u * r_u32(0x801164C4u));
                SF_DRAFT_PTR(uint32, 0x8012FA40u)[v87] = 0;
                v88 = *v85;
                (*SF_DRAFT_PTR(uint32, 0x801164C4u)) = (uint32)v86 + 1u;
                v89 = ++v97;
                SF_DRAFT_PTR(uint32, 0x8012FA60u)[v87] = v88;
                result = v89 < v84;
                ++v85;
            } while (v89 < v84);
        }
    }
    return result;
}
