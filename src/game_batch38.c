#include "game_draft.h"

/* canonical implementation retained in game_batch35.c */







/* canonical implementation retained in game_batch35.c */





/* canonical implementation retained in game_batch35.c */

/* canonical implementation retained in game_batch35.c */

/* canonical implementation retained in game_batch35.c */













/* canonical implementation retained in game_batch35.c */






sint32 sub_800DF148(uint32 a1, uint32 a2)
{
    FUNCTION_MARKER(0x800DF148u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    unsigned int *a2_view = SF_DRAFT_PTR(unsigned int, a2);
    int result;
    unsigned int v3;
    result = 1;
    if (a1 && a2_view)
    {
        if (*SF_DRAFT_PTR(int, (a1 + 8)) >= 0)
            v3 = (unsigned int)(*SF_DRAFT_PTR(_DWORD, (a1 + 4)) + 2047) >> 11 << 11;
        else
            v3 = *SF_DRAFT_PTR(_DWORD, (a1 + 4));
        *a2_view = v3;
        return 0;
    }
    return result;
}

sint32 sub_8004C758(uint32 a1, sint32 a2, sint32 a3)
{
    FUNCTION_MARKER(0x8004C758u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    _DWORD *a1_view = SF_DRAFT_PTR(_DWORD, a1);
    int v4;
    int result;
    (*SF_DRAFT_PTR(uint32, 0x8011CE78u)) = -*a1_view - (a2 >> 1);
    (*SF_DRAFT_PTR(uint32, 0x8011CE7Cu)) = -a1_view[1] - (a2 >> 1);
    v4 = a1_view[2];
    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2748)) = a2 >> 8;
    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2752)) = a3;
    result = -v4 - (a2 >> 1);
    (*SF_DRAFT_PTR(uint32, 0x8011CE80u)) = result;
    return result;
}









/* canonical implementation retained in game_batch35.c */




sint32 sub_8004BE10(sint32 a1)
{
    FUNCTION_MARKER(0x8004BE10u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int result;
    __int16 v3;
    *SF_DRAFT_PTR(_BYTE, (*(_DWORD *))(SF_DRAFT_GP + 3272) + *SF_DRAFT_PTR(__int16, (SF_DRAFT_GP + 2688))) = *SF_DRAFT_PTR(_BYTE, (a1 + 40));
    *SF_DRAFT_PTR(_BYTE, (a1 + 41)) = *SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 2688));
    result = *SF_DRAFT_PTR(uint16, (SF_DRAFT_GP + 2688)) + 1;
    v3 = *SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 2696)) + 1;
    *SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 2688)) = result;
    *SF_DRAFT_PTR(_WORD, (SF_DRAFT_GP + 2696)) = v3;
    return result;
}

sint32 sub_800DBF98(sint32 a1, sint32 a2)
{
    FUNCTION_MARKER(0x800DBF98u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int v2;
    int v4;
    v2 = *SF_DRAFT_PTR(_DWORD, (a1 + 32));
    if (v2)
        v4 = *SF_DRAFT_PTR(_DWORD, (v2 + 32));
    else
        v4 = 0;
    return sub_800DBFD4(a1, v4, a2);
}












sint32 sub_800DEC48(void)
{
    FUNCTION_MARKER(0x800DEC48u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    int result;
    result = *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2484));
    if (result)
    {
        result = sub_800DF3B0(sf_draft_guest_address((*SF_DRAFT_PTR(uint32, 0x80116618u))));
        *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2484)) = 0;
    }
    return result;
}










/* canonical implementation retained in game_batch35.c */


















/* canonical sub_800456AC is retained in game_batch35.c */

sint32 sub_8013E258(sint32 a1)
{
    FUNCTION_MARKER(0x8013E258u, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    return sub_8013E27C(a1);
}


















sint32 sub_8013E27C(sint32 a1, sint32 a2, sint32 a3, sint32 a4)
{
    FUNCTION_MARKER(0x8013E27Cu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    return sub_8013E28C(a1, a2, a3, a4);
}

/* canonical implementation retained in game_batch35.c */



void sub_800DE4EC(sint32 a1)
{
    FUNCTION_MARKER(0x800DE4ECu, "SCUS_942.40");
    /* TODO Unverified draft; resolve guest adapters and inferred layouts */
    *SF_DRAFT_PTR(_DWORD, (SF_DRAFT_GP + 2436)) = a1;
}

