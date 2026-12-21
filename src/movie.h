#ifndef MOVIE_H
#define MOVIE_H

#include "psx.h"

typedef struct MOVIE_REQUEST
{
    char path[128];
    sint16 width, height, x, y;
    uint8 rgb24, event;
    uint32 subject, owner;
} MOVIE_REQUEST;

typedef struct
{
    MOVIE_REQUEST request;
    uint8 presenting;
} MOVIE_CONTROL;

typedef struct
{
    uint8 active;
    uint32 frame;
} MOVIE_PLAYBACK;

typedef struct
{
    PSX_RECT canvas, image;
    uint8 format;
} MOVIE_BACKGROUND;

uint8 movie_background(MOVIE_BACKGROUND *background);

extern MOVIE_PLAYBACK movie_playback;
void movie_reset(void);

extern MOVIE_CONTROL movie_control;
intptr SysPlayMovie(const MOVIE_REQUEST *request);

sint32 movie_exists(const char *filename);
uint32 movie_start(const char *filename, sint32 x, sint32 y, sint32 end_frame, uint8 autoclose);
uint32 movie_close(void);

sint32 movie_tick(void);

uint32 ObjectDoMovieEx(const char *name, sint32 event, uint32 owner, uint32 subject);

intptr LevelDoEOLMovie(void);

typedef enum
{
    MOVIE_RESUME_UNSIGNED,
    MOVIE_RESUME_SIGNED,
    MOVIE_RESUME_INTPTR
} MOVIE_RESUME_KIND;

typedef struct
{
    MOVIE_RESUME_KIND kind;

    union
    {
        uint32 (*unsigned_function)(void);
        sint32 (*signed_function)(void);
        intptr (*intptr_function)(void);
    } invoke;
} MOVIE_RESUME_CALLBACK;

extern const MOVIE_RESUME_CALLBACK *movie_resume_callback;
intptr movie_resume_callback_invoke(const MOVIE_RESUME_CALLBACK *callback);
intptr SysStopMovie(void);

#endif
