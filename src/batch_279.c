#include "game_draft.h"
#include "batch.h"

sint32 sub_80148A54(void)
{
    FUNCTION_MARKER(0x80148A54u, "FULL.TITLE.OVL");
    sub_8006BC98(5, 1, 0, 0);
    return sf_title_save_and_leave_native();
}

sint32 sub_8014A430(void)
{
    FUNCTION_MARKER(0x8014A430u, "FULL.TITLE.OVL");
    sub_80147924();
    sub_8003B030();
    sub_80044848(7);
    return sf_title_save_and_leave_native();
}
