#ifndef FOG_H
#define FOG_H

#include "file.h"

CdlFILE *EGSFileSearchCD(CdlFILE *file_ret, const char *path);
sint32 EGSFileOpenFog(const char *path);

sint32 WhereIsThisFilePlease(const char *path);

#include "psx.h"

enum
{
    FOG_PROJECTION_CAPACITY = 123
};

typedef struct
{
    const SVECTOR *vertices;
    const uint32 *colours;
    const uint32 *indices;
    uint16 vertex_count;
    sint16 polygon_count;
    sint32 depth;
    sint32 blend;
    uint8 tint[3];
    const SVECTOR *base_vertices;
    const SVECTOR *effect_vertices;
    const uint32 *base_colours;
    const uint32 *alternate_colours;
    const uint32 *effect_colours;
    const uint32 *alternate_effect_colours;
    uint32 origin_y;
    uint32 scale_y;
} FOG_SCRIM;

extern FOG_SCRIM fog_scrim;
extern const FOG_SCRIM fog_scrim_baseext;
extern const FOG_SCRIM fog_scrim_chopper;
extern const FOG_SCRIM fog_scrim_park;

uint32 EGSDisplayRegisterFogScrim(const FOG_SCRIM *cfg);
uint32 EGSDisplaySortFogScrim(const SVECTOR *vertices, const uint32 *colours, sint32 pass, sint32 depth, const GsNativeOT *ordering, uint8 unscaled);

#endif
