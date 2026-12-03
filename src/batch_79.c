#include "game_draft.h"

/* original sha256: e33c5ae3a7e66d94c9f0c02da21b953ce14c239c883238c1aad96d7c4fad9b88 */
uint32 sub_8002A9A8(sint16 object_index, uint32 position[3], sint32 scale, sint32 priority, uint32 duration)
{
    uint32 row, actor, model, z, y;
    FUNCTION_MARKER(0x8002A9A8, "SCUS_942.40");
    if (position != 0)
    {
        row = r_u32(0x80115CCC) + (uint32)object_index * 76u;
        actor = r_u32(row + 52);
        model = r_u32(r_u32(actor + 8) + 12);
        position[0] = r_u32(model + 20);
        actor = r_u32(row + 52);
        model = r_u32(r_u32(actor + 8) + 12);
        position[1] = r_u32(model + 24);
        actor = r_u32(row + 52);
        model = r_u32(r_u32(actor + 8) + 12);
        y = position[1];
        z = r_u32(model + 28);
        position[1] = 0u - y;
        position[2] = z;
        sf_effect_trail_native(-1, position, scale, 1);
    }
    sf_task_enqueue_position_native(0, priority, 1, 0x8010B770, 0, position);
    return sub_800CC790(duration);
}
