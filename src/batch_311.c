#include "game_draft.h"
#include "batch.h"

sint32 sub_800E1650(uint32 point, uint32 plane, uint32 output)
{
    uint32 distance, dx, dy, dz, coordinate;
    sint32 normal;
    FUNCTION_MARKER(0x800E1650, "SCUS_942.40");
    sf_plane_signed_distance_guest_native(point, plane, &distance);
    normal = r_s32(plane + 16);
    dx = sub_800C6D4C(normal, (sint32)distance);
    normal = r_s32(plane + 20);
    dy = sub_800C6D4C(normal, (sint32)distance);
    normal = r_s32(plane + 24);
    dz = sub_800C6D4C(normal, (sint32)distance);
    coordinate = r_u32(point);
    w_u32(output, coordinate - dx);
    coordinate = r_u32(point + 4);
    w_u32(output + 4, coordinate - dy);
    coordinate = r_u32(point + 8);
    w_u32(output + 8, coordinate - dz);
    return 0;
}
