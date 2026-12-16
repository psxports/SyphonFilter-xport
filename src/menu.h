#ifndef MENU_H
#define MENU_H

#include "xport.h"

uint32 menu_tick(void);
void menu_texture(uint32 region);

void menu_rows_reset(void);
uint32 menu_weapon_stream_update(uint32 row);

#include "render.h"

enum
{
    MENU_FRAME_QUADS = 31,
    MENU_FRAME_LINES = 136,
    MENU_FRAME_FIRST_CORNER = 112
};

typedef struct
{
    RENDER_PRIMITIVE quads[MENU_FRAME_QUADS];
    RENDER_PRIMITIVE lines[MENU_FRAME_LINES];
    uint8 enabled;
} MENU_FRAME;

extern MENU_FRAME menu_frame;

sint32 menu_frame_animate(uint8 opening);

#endif
