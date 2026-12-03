#include "game_draft.h"
#include "xport_trace.h"
#include "psx_gpu.h"

static uint32 sf_software_gpu_bound;
static uint32 sf_software_gpu_active;

void sub_800E82B4(uint32 source, uint32 ordering_table, uint16 depth)
{
    const GsSpriteGuestBinding binding = {0x80130110u, 0x8012F9F8u, 0x8012C8A0u};
    FUNCTION_MARKER(0x800E82B4u, "SCUS_942.40");
    GsSortSpriteGuest(&binding, source, ordering_table, depth);
}

static uint32 sf_graphics_device_read(uint32 address)
{
    uint32 value = r_u32(address);
    if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound graphics device read at %08X\n", address));
        abort();
    }
    return value;
}

uint32 sub_800E7CA4(void)
{
    uint32 control_address;
    if (sf_software_gpu_bound)
    {
        if (sf_software_gpu_active)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: BreakDraw cannot interrupt an active synchronous raster call\n"));
            abort();
        }
        return 0u;
    }
    control_address = r_u32(0x8010F570u);
    uint32 control = sf_graphics_device_read(control_address);
    uint32 address;
    if (!(control & 0x01000000u))
        return 0u;
    control = sf_graphics_device_read(control_address);
    if (((control & 0x700u) >> 8) != 4u)
        return 0xFFFFFFFFu;
    control = sf_graphics_device_read(control_address);
    w_u32(control_address, control & ~0x01000000u);
    if (xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound BreakDraw DMA control at %08X\n", control_address));
        abort();
    }
    (void)sf_graphics_device_read(r_u32(0x8010F570u));
    address = sf_graphics_device_read(r_u32(0x8010F568u));
    return (address & 0x00FFFFFFu) == 0x00FFFFFFu ? 0u : address;
}

void sub_800EB714(uint32 matrix)
{
    FUNCTION_MARKER(0x800EB714u, "SCUS_942.40");
    SetRotMatrix((MATRIX *)psx_addr(matrix, 20u));
}

void sub_800EB7A4(uint32 matrix)
{
    FUNCTION_MARKER(0x800EB7A4u, "SCUS_942.40");
    SetTransMatrix((MATRIX *)psx_addr(matrix, 32u));
}

void sf_native_graphics_bind_software_gpu(void)
{
    if (sf_software_gpu_active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Cannot rebind an active software GPU\n"));
        abort();
    }
    sf_software_gpu_bound = 1u;
}

void sf_native_draw_otag(uint32 ordering_table)
{
    if (!sf_software_gpu_bound || sf_software_gpu_active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Invalid synchronous GPU submission state\n"));
        abort();
    }
    sf_software_gpu_active = 1u;
    DrawOTag((uint32 *)sf_draft_guest_ptr(ordering_table));
    if (gpu_transfer_observation_failed() || gpu_linked_submit_failed() || xport_memory_error() != XPORT_MEMORY_ERROR_NONE)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Native ordering table submission failed at %08X\n", ordering_table));
        abort();
    }
    sf_software_gpu_active = 0u;
}

uint32 sub_800E55F4(uint32 ordering_table)
{
    /* The synchronous owner completes the original direct-dispatch operation */
    sf_native_draw_otag(ordering_table);
    return 0u;
}

void sf_native_graphics_require_idle(void)
{
    if (!sf_software_gpu_bound || sf_software_gpu_active)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: GPU SDK operation requires an idle synchronous owner\n"));
        abort();
    }
}

void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);

uint32 sub_800EA904(sint32 value)
{
    uint32 leading, even, normalized, shift, table_offset, root;
    sf_gte_write_data(30u, (uint32)value);
    leading = sf_gte_read_data(31u);
    if (leading == 32u)
        return 0u;
    even = leading & ~1u;
    shift = (31u - even) >> 1;
    if (even >= 24u)
        normalized = (uint32)value << ((even - 24u) & 31u);
    else
        normalized = (uint32)(value >> ((24u - even) & 31u));
    table_offset = (normalized - 64u) << 1;
    root = (uint32)(sint32)(sint16)r_u16(0x8010FDB8u + table_offset);
    return (root << (shift & 31u)) >> 12;
}
