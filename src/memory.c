#include "game.h"

#include "memory.h"
#include "hd.h"

#include <stdlib.h>
#include <string.h>

#include "voice.h"
#include "midi.h"

typedef union
{
    void *pointer;
    uint64 integer;
    long double real;
} MEMORY_ALIGNMENT;

typedef struct
{
    uint8 *base;
    uint32 capacity;
    uint32 free_bytes;
} MEMORY;

static MEMORY arena;

static uint32 mark_offset(const void *mark)
{
    uintptr base = (uintptr)arena.base;
    uintptr addr = (uintptr)mark;
    if (!arena.base || addr < base || addr - base > arena.capacity)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: memory checkpoint outside native arena\n"));
        abort();
    }
    return (uint32)(addr - base);
}

uint32 memory_init(uint32 bytes)
{
    hd_scene_release();
    hd_reset();
    FUNCTION_MARKER(0x800DE388, "SCUS_942.40");
    if (!bytes || bytes > 0x7FFFFFFF || arena.base && bytes != arena.capacity)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: invalid native arena capacity %u\n", bytes));
        abort();
    }
    if (!arena.base)
    {
        arena.base = malloc(bytes);
        if (!arena.base)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: native arena allocation failed\n"));
            abort();
        }
        arena.capacity = bytes;
    }
    /* retain bytes and pointer identity across level cursor resets */
    cas_release_all();
    arena.free_bytes = arena.capacity;
    return arena.capacity;
}

uint32 memory_available(void)
{
    FUNCTION_MARKER(0x800DE3FC, "SCUS_942.40");
    return arena.free_bytes;
}

void *memory_alloc(uint32 bytes)
{
    uint32 offset;
    uint32 align = sizeof(MEMORY_ALIGNMENT);
    FUNCTION_MARKER(0x800DE414, "SCUS_942.40");
    if (!bytes)
        return NULL;
    if (!arena.base || bytes > arena.free_bytes)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: native arena exhausted requesting %u bytes\n", bytes));
        abort();
    }
    offset = arena.free_bytes - bytes;
    offset -= offset % align;
    midi_resource_arena_release(arena.base + offset, arena.base + arena.free_bytes);
    xa_resource_arena_release(arena.base + offset, arena.base + arena.free_bytes);
    arena.free_bytes = offset;
    return arena.base + offset;
}

void memory_rewind(void *mark)
{
    FUNCTION_MARKER(0x800DE4A4, "SCUS_942.40");
    uint32 offset = mark_offset(mark);
    if (offset > arena.free_bytes)
    {
        cas_arena_release(arena.base + arena.free_bytes, arena.base + offset);
        midi_resource_arena_release(arena.base + arena.free_bytes, arena.base + offset);
        xa_resource_arena_release(arena.base + arena.free_bytes, arena.base + offset);
    }
    arena.free_bytes = offset;
}

void memory_set_heap(void *mark)
{
    FUNCTION_MARKER(0x800DE4EC, "SCUS_942.40");
    uint32 offset = mark_offset(mark);
    if (offset > arena.free_bytes)
    {
        cas_arena_release(arena.base + arena.free_bytes, arena.base + offset);
        midi_resource_arena_release(arena.base + arena.free_bytes, arena.base + offset);
        xa_resource_arena_release(arena.base + arena.free_bytes, arena.base + offset);
    }
    arena.free_bytes = offset;
}

void *memory_get_heap(void)
{
    FUNCTION_MARKER(0x800DE4F8, "SCUS_942.40");
    return arena.base ? arena.base + arena.free_bytes : NULL;
}

uint32 memory_clear_below(void *end)
{
    uint32 words, bytes, offset;
    FUNCTION_MARKER(0x8014D744, "FULL.INIT.OVL");
    words = ((sint32)memory_available() >> 2) - 9232u - 120000u;
    if ((sint32)words <= 0)
        return 0xFFFE2B40;
    offset = mark_offset(end);
    bytes = words * 4;
    if (offset & 3 || bytes > offset)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: clear span outside native arena\n"));
        abort();
    }
    cas_arena_release(arena.base + offset - bytes, arena.base + offset);
    midi_resource_arena_release(arena.base + offset - bytes, arena.base + offset);
    xa_resource_arena_release(arena.base + offset - bytes, arena.base + offset);
    memset(arena.base + offset - bytes, 0, bytes);
    return 0;
}

void memory_release(void)
{
    hd_free();
    cas_release_all();
    player_animation_res_release();
    if (arena.base)
    {
        midi_resource_arena_release(arena.base, arena.base + arena.capacity);
        xa_resource_arena_release(arena.base, arena.base + arena.capacity);
    }
    free(arena.base);
    arena.base = NULL;
    arena.capacity = 0;
    arena.free_bytes = 0;
}
