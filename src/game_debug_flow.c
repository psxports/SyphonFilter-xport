#include "game_draft.h"
#include "batch.h"

uint32 sub_80148770(void);

uint32 sf_debug_fast_path_enabled(void)
{
#ifdef _DEBUG
    static sint32 enabled = -1;
    if (enabled < 0)
    {
        const char *value = getenv("SF_DEBUG_FAST_PATH");
        enabled = value != NULL && strcmp(value, "1") == 0;
    }
    return (uint32)enabled;
#else
    return 0u;
#endif
}

void sf_debug_flow_update(void)
{
#ifdef _DEBUG
    static uint32 new_game_requested;
    static uint32 briefing_input_owned;
    static uint32 first_scene_skipped;
    uint32 phase;
    if (!sf_debug_fast_path_enabled())
        return;
    phase = r_u32(0x80115C78u);
    if (phase == 4u && r_u32(0x8014A8B0u) == 0u && r_u32(0x8014B468u) == 0u && r_u32(0x8014B5A0u) != 0u && r_u8(0x80141A20u) == 0u && !new_game_requested)
    {
        new_game_requested = 1u;
        w_u32(0x8014A8F0u, 0u);
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF Debug fast path: initialized New Game\n"));
        sub_80148770();
    }
    if (phase == 0u && r_s16(0x80130C88u) == 0 && r_u8(0x80116944u) && !first_scene_skipped)
    {
        first_scene_skipped = 1u;
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF Debug fast path: ready player scene skipped\n"));
        sub_80027D3C();
    }
    /* Briefing confirmation runs the existing level-loader branch */
    if (phase == 8u)
    {
        xport_input_override(1, 0x40u);
        briefing_input_owned = 1u;
    }
    else if (briefing_input_owned)
    {
        xport_input_override(0, 0u);
        briefing_input_owned = 0u;
    }
#endif
}
