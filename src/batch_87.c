#include "batch.h"

/* original SCUS_942.40:80031858 sha256 c14116520d3b77922599256d3a34726c66b7ad42802457e4666eb42b1d961603 */
sint32 sub_80031858(uint32 actor)
{
    uint32 control, state, limit, now, timestamp;
    sint32 multiplier, product, cap, result;
    sint16 identity, owner;
    FUNCTION_MARKER(0x80031858u, "SCUS_942.40");
    control = r_u32(actor + 20u);
    state = r_u32(control + 48u);
    identity = r_s16(control + 188u);
    owner = r_s16(control);
    limit = (uint32)(sint32)r_s16(state + 12u);
    if (identity != owner)
        goto reset;
    now = r_u32(0x80116A88u);
    timestamp = r_u32(control + 192u);
    if (limit < now - timestamp)
        goto reset;
    if (limit < timestamp - r_u32(control + 196u))
        goto reset;
    multiplier = r_s8(control + 200u);
    product = r_u16(state + 8u) * multiplier;
    state = r_u32(control + 48u);
    w_u16(control + 60u, (uint16)product);
    product = (sint16)product;
    cap = r_s16(state + 10u);
    result = cap < product;
    if (result)
        w_u16(control + 60u, (uint16)cap);
    return result;
reset:
    w_u16(control + 188u, 0xFFFF);
    w_u8(control + 200u, 0);
    w_u32(control + 196u, 0);
    w_u32(control + 192u, 0);
    w_u16(control + 60u, 0);
    return -1;
}
