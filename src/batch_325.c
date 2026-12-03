#include "game_draft.h"
#include "batch.h"

static sint32 sf_park_particle_shift(uint32 value, uint32 amount)
{
    amount &= 31u;
    if (!amount)
        return (sint32)value;
    return (sint32)((value >> amount) | ((value & 0x80000000u) ? (~0u << (32u - amount)) : 0u));
}

static sint32 sf_park_particle_divide(uint32 dividend, sint32 divisor, uint32 site)
{
    if (!divisor || (divisor == -1 && dividend == 0x80000000u))
    {
        sf_native_arithmetic_exception(0x801480E4u, site);
        abort();
    }
    return (sint32)dividend / divisor;
}

static void sf_park_particle_hide(uint32 particle)
{
    w_u32(particle + 64u, 0x04000400u);
    w_u32(particle + 56u, 0x04000400u);
}

static void sf_park_particle_fade(uint32 particle, uint32 request, uint32 depth)
{
    sint32 fade = (sint32)(depth >> 2) - (sint32)(depth >> 4) + r_s8(request + 38u) - 16;
    w_u32(particle + 44u, fade < 0 ? 0u : (uint32)fade);
}

/* original: FULL.PARK.OVL 801480E4..80148804, complete MIPS and pseudocode */
uint32 sub_801480E4(uint32 request)
{
    FUNCTION_MARKER(0x801480E4u, "FULL.PARK.OVL");
    uint32 selected = r_u32(0x80116AB0u);
    uint32 resource = r_u32(0x80115D84u);
    uint32 table = r_u32(0x80115CCCu);
    uint32 actor = r_u32(table + 76u * selected + 52u);
    uint32 camera;
    uint32 have_camera = sf_model_object_native(resource, &camera);
    sint32 index = r_s16(request + 30u);
    sf_park_batch_60.sub_80147EFC(request);

    uint32 bounds = r_u32(r_u32(actor + 8u) + 28u);
    sint32 size_x = r_s16(bounds + 4u);
    sint32 size_y = r_s16(bounds + 6u);
    sint32 size_z = r_s16(bounds + 8u);
    sint32 size = sf_park_particle_shift((uint32)(size_x + size_y + size_z), 1u);
    uint32 wind_x_bits = r_u32(0x8012FA20u);
    uint16 velocity_bits = r_u16(request + 26u);
    sint32 wind_x = sf_park_particle_shift(wind_x_bits, 3u);
    sint32 velocity = (sint8)(velocity_bits >> 8);
    sint32 wind_z = sf_park_particle_shift(r_u32(0x8012FA28u), 3u);
    if (size >= 4097)
        size = 4096;
    sint32 tint = sf_park_particle_shift((uint32)size, 6u) + 16;
    uint32 rgb = (uint32)tint * 0x00010101u;
    uint32 bright = (rgb & 0xFF000000u) ? ((rgb & 0x00FFFFFFu) | 0x50000000u) : (rgb | 0x50000000u);
    uint32 dim = (uint32)sf_park_particle_shift((uint32)tint, 1u) * 0x00010101u;
    if (r_u32(0x80115E80u) && r_u32(0x80115FB8u) == 12u)
    {
        bright &= 0xFF00FF00u;
        dim &= 0x0000FF00u;
    }

    (void)r_u32(r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u) + 20u);
    uint32 actor_y = r_u32(r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u) + 24u);
    uint32 actor_transform = r_u32(r_u32(r_u32(actor + 8u) + 24u) + 52u);
    sint32 ground_index = r_s16(0x80116B58u);
    (void)r_u32(actor_transform + 28u);
    uint32 origin_y = 0u - actor_y;
    uint32 ground = (uint32)sub_800511A0(ground_index);
    if (!have_camera)
    {
        /* authorized repair: reject an unproduced required model pointer */
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF PARK 801480E4: missing required particle camera resource\n"));
        abort();
    }

    uint32 anchor_x = r_u32(r_u32(camera) + 20u);
    uint32 camera_y = 0u - r_u32(r_u32(camera) + 24u);
    uint32 anchor_z = r_u32(r_u32(camera) + 28u);
    uint16 coefficient_x = r_u16(r_u32(camera) + 4u);
    (void)r_s16(r_u32(camera) + 10u);
    uint16 coefficient_z = r_u16(r_u32(camera) + 16u);
    anchor_x += (uint32)sf_park_particle_shift((uint32)(sint32)(sint16)coefficient_x, 3u);
    anchor_z += (uint32)sf_park_particle_shift((uint32)(sint32)(sint16)coefficient_z, 3u);
    if (index < 0)
        return ground;

    uint32 result;
    do
    {
        uint32 particle = 0x80137740u + 104u * (uint32)index;
        sint32 life = r_s16(particle + 36u);
        uint32 parity = (uint32)index & 1u;
        if ((sint32)parity >= life)
        {
            uint32 random_x = (uint32)randPSX();
            w_u32(particle + 4u, origin_y - (((uint32)index & 31u) - 260u));
            w_u32(particle, anchor_x + (random_x & 1023u) - 511u);
            uint32 random_z = (uint32)randPSX();
            w_u16(particle + 36u, 3u);
            w_u32(particle + 52u, bright);
            w_u32(particle + 60u, dim);
            w_u32(particle + 8u, anchor_z + (random_z & 1023u) - 511u);
        }

        uint32 x = r_u32(particle);
        if ((sint32)x < (sint32)(anchor_x - 511u))
            w_u32(particle, x + 1023u);
        x = r_u32(particle);
        if ((sint32)(anchor_x + 511u) < (sint32)x)
            w_u32(particle, x - 1023u);
        uint32 z = r_u32(particle + 8u);
        if ((sint32)z < (sint32)(anchor_z - 511u))
            w_u32(particle + 8u, z + 1023u);
        z = r_u32(particle + 8u);
        if ((sint32)(anchor_z + 511u) < (sint32)z)
            w_u32(particle + 8u, z - 1023u);

        uint32 before[3];
        before[0] = r_u32(particle);
        before[1] = r_u32(particle + 4u);
        before[2] = r_u32(particle + 8u);
        (void)r_u32(particle + 12u);
        uint32 new_y = r_u32(particle + 4u) + (uint32)velocity;
        w_u32(particle + 4u, new_y);
        uint32 projected[3];
        if ((sint32)ground < (sint32)new_y)
        {
            x = r_u32(particle);
            z = r_u32(particle + 8u);
            w_u32(particle, x + (uint32)wind_x);
            w_u32(particle + 8u, z + (uint32)wind_z);
            sf_project_world_native(before, projected);
            if ((sint32)projected[2] <= 0)
                sf_park_particle_hide(particle);
            else
            {
                uint32 first_x = projected[0];
                w_u32(particle + 64u, (projected[0] & 0xFFFFu) - (projected[1] << 16));
                sf_project_world_guest_native(particle, projected);
                if ((sint32)projected[2] <= 0)
                    sf_park_particle_hide(particle);
                else
                {
                    uint32 delta = projected[0] - first_x;
                    if ((sint32)delta < 0)
                        delta = 0u - delta;
                    if ((sint32)delta >= 64)
                        sf_park_particle_hide(particle);
                    else
                    {
                        w_u32(particle + 56u, (projected[0] & 0xFFFFu) - (projected[1] << 16));
                        sf_park_particle_fade(particle, request, projected[2]);
                    }
                }
            }
        }
        else
        {
            if (r_u8(0x80116ACEu))
            {
                sf_park_particle_hide(particle);
                w_u16(particle + 36u, 1u);
            }
            else
            {
                life = r_s16(particle + 36u);
                sint32 width = 2 * (4 - life);
                if (life == 3)
                {
                    uint32 product = (uint32)wind_x * (ground - before[1]);
                    sint32 quotient = sf_park_particle_divide(product, velocity, 0x80148538u);
                    w_u32(particle, before[0] + (uint32)quotient);
                    product = (uint32)wind_z * (ground - before[1]);
                    quotient = sf_park_particle_divide(product, velocity, 0x80148590u);
                    w_u32(particle + 8u, before[2] + (uint32)quotient);
                    if (!parity)
                    {
                        w_u32(particle + 60u, bright & 0x00FFFFFFu);
                        w_u32(particle + 52u, (dim & 0xFF000000u) ? ((dim & 0x00FFFFFFu) | 0x50000000u) : (dim | 0x50000000u));
                    }
                }
                w_u32(particle + 4u, ground);
                sf_project_world_guest_native(particle, projected);
                if ((sint32)projected[2] <= 0)
                    sf_park_particle_hide(particle);
                else
                {
                    uint32 shift = (uint32)sf_park_particle_shift(camera_y - ground, 8u);
                    uint32 half_width = (uint32)sf_park_particle_shift((uint32)width, shift);
                    w_u32(particle + 56u, ((projected[0] - half_width) & 0xFFFFu) - (projected[1] << 16));
                    w_u32(particle + 64u, ((projected[0] + half_width) & 0xFFFFu) - (projected[1] << 16));
                    sf_park_particle_fade(particle, request, projected[2]);
                }
            }
            w_u16(particle + 36u, (uint16)(r_u16(particle + 36u) - 1u));
        }
        uint8 flags = r_u8(particle + 55u);
        w_u8(particle + 55u, flags | 2u);
        index = r_s16(particle + 38u);
        result = (uint32)index << 1;
    } while (index >= 0);
    return result;
}
