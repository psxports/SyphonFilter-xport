#ifndef MEMORY_H
#define MEMORY_H

#include "xport.h"

enum
{
    MEMORY_CAPACITY_BYTES = 0xB2F58
};

uint32 memory_init(uint32 bytes);
void memory_release(void);
uint32 memory_available(void);
void *memory_alloc(uint32 bytes);
void memory_rewind(void *mark);
void memory_set_heap(void *mark);
void *memory_get_heap(void);
uint32 memory_clear_below(void *end);

#endif
