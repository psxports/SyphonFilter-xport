#include "game_draft.h"
#include "batch.h"

/* original sha256: 30357deea0938e2df2c699d0686608de0739c012a959b821fad98f72532046c3 */
static void sf_actor_random_impulse_values(uint32 actor, sint16 type, sint32 source, uint32 dispose, uint8 *native_dispose)
{
    uint32 position[3], model, y, z, body, impulse, pitch, roll;
    sint32 identity;
    model = r_u32(r_u32(actor + 8) + 12);
    position[0] = r_u32(model + 20);
    model = r_u32(r_u32(actor + 8) + 12);
    y = r_u32(model + 24);
    model = r_u32(r_u32(actor + 8) + 12);
    z = r_u32(model + 28);
    position[1] = 0u - y;
    position[2] = z;
    sf_explosion_native(source, position, 0);
    if (type != 61 && type != 102)
        return;
    w_u8(actor, r_u8(actor) | 8);
    sub_800489F8((sint32)actor);
    impulse = 32u * (327u * (uint32)(randPSX() % 10) + 3276u);
    body = r_u32(actor + 12);
    w_u32(body + 112, r_u32(body + 112));
    body = r_u32(actor + 12);
    w_u32(body + 116, r_u32(body + 116) + impulse);
    body = r_u32(actor + 12);
    w_u32(body + 120, r_u32(body + 120));
    pitch = ((uint32)(randPSX() % 15) * 4096u / 360u) * 4096u;
    roll = ((uint32)(randPSX() % 15) * 4096u / 360u) * 4096u;
    body = r_u32(actor + 12);
    w_u32(body + 240, r_u32(body + 240) + pitch);
    body = r_u32(actor + 12);
    w_u32(body + 244, r_u32(body + 244));
    body = r_u32(actor + 12);
    w_u32(body + 248, r_u32(body + 248) + roll);
    sub_8002A404(actor);
    if (native_dispose)
        *native_dispose = 0;
    else
        w_u8(dispose, 0);
    identity = r_s16(actor + 2);
    sub_80015364(10, 4, identity, identity, 0, 0, 0, 0);
}

void sub_8002DEB8(uint32 actor, sint16 type, sint32 source, uint32 dispose)
{
    FUNCTION_MARKER(0x8002DEB8u, "SCUS_942.40");
    sf_actor_random_impulse_values(actor, type, source, dispose, NULL);
}

void sf_actor_random_impulse_native(uint32 actor, sint16 type, sint32 source, uint8 *dispose)
{
    sf_actor_random_impulse_values(actor, type, source, 0, dispose);
}
