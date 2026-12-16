#ifndef TITLE_H
#define TITLE_H

#include "xport.h"

typedef struct
{
    uint16 sel;
    uint16 mode;
} TITLE_HISTORY_ENTRY;

typedef struct
{
    uint32 mode;
    uint32 sel;
    uint32 redraw;
    uint32 movie_due;
    uint32 save_status;
    uint32 depth;
    uint32 prev_buttons;
    uint8 windows[2];
    uint16 markers[8];
    TITLE_HISTORY_ENTRY history[10];
} TITLE_CONTROL;

extern TITLE_CONTROL title_control;

sint32 title_animate_frame(uint8 opening, sint32 tick);
void title_module_reset(void);

uint32 title_packet_area_active(void);

uint32 title_confirm(void);

sint32 title_save(void);

sint32 TitleExecute(void);

#endif
