#include "game.h"

#include "fog.h"

#include "file.h"

typedef struct
{
    char name[16];
    uint32 sector;
    uint32 sectors;
} FOG_ENTRY;

/* serialized prefix and sixteen fixed-size virtual file records */
typedef struct
{
    uint32 prefix[2];
    uint32 source_sector;
    uint32 reserved;
    FOG_ENTRY entries[16];
} FOG_DIRECTORY;

static FOG_DIRECTORY directory;
static FOG_DIRECTORY *active_directory;

CdlFILE *EGSFileSearchCD(CdlFILE *file_ret, const char *path)
{
    FUNCTION_MARKER(0x800DEB50, "SCUS_942.40");
    const char *separator, *tail;
    char name[16], *version;
    size_t len;
    uint32 sector;
    if (active_directory)
    {
        separator = strrchr(path, '\\');
        tail = separator ? separator + 1 : path;
        len = strlen(tail);
        if (len >= sizeof(name))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF 800DEB50: archive filename exceeds the private 16-byte buffer\n"));
            abort();
        }
        memcpy(name, tail, len + 1);
        version = strchr(name, ';');
        if (version)
            *version = 0;
        for (sint32 idx = 0; idx < 16; ++idx)
        {
            const FOG_ENTRY *entry = &active_directory->entries[idx];
            if (!strncmp(entry->name, name, sizeof(entry->name)))
            {
                sector = entry->sector;
                sector += active_directory->source_sector;
                CdIntToPos((sint32)sector, &file_ret->pos);
                if (!entry->sectors)
                    return NULL;
                file_ret->size = entry->sectors << 11;
                return file_ret;
            }
        }
    }
    if (!file_ret || !path)
        return NULL;
    return data_file_info(path, file_ret) ? file_ret : NULL;
}

static sint32 FileCloseFog(void)
{
    FUNCTION_MARKER(0x800DEC48, "SCUS_942.40");
    sint32 close_status = 0;
    if (active_directory)
    {
        close_status = game_file_close(&fog_file);
        active_directory = NULL;
    }
    return close_status;
}

sint32 EGSFileOpenFog(const char *path)
{
    FUNCTION_MARKER(0x800DEC7C, "SCUS_942.40");
    uint32 header[512], transferred;
    GAME_FILE *handle;
    FileCloseFog();
    if (game_file_open(path, &fog_file) != 0)
        return 0;
    game_file_read(fog_file, header, 2048, &transferred);
    if (transferred != 2048)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_egsfile, 132);
        DEBUG_OUTPUT(fprintf(stderr, "SF 800DEC7C: archive header read is incomplete\n"));
        abort();
    }
    memcpy(&directory, header, sizeof(directory));
    handle = fog_file;
    active_directory = &directory;
    active_directory->source_sector = CdPosToInt(&handle->start);
    return 1;
}

sint32 WhereIsThisFilePlease(const char *path)
{
    CdlFILE file;
    FUNCTION_MARKER(0x8006AF74, "SCUS_942.40");
    if ((EGSFileSearchCD(&file, path) != NULL))
        return CdPosToInt(&file.pos);
    DEBUG_OUTPUT(printf("WhereIsThisFilePlease: Error finding file ->%s\n", path));
    return 0;
}

#include "render.h"

FOG_SCRIM fog_scrim;

static const SVECTOR fog_baseext_vertices[123] = {
    {-34,   -4095, 60,    0    },
    {489,   -3809, -1423, 0    },
    {422,   -2940, -2820, 0    },
    {-124,  -1620, -3760, 0    },
    {-867,  -51,   -4003, 0    },
    {-1452, 1529,  -3513, 0    },
    {-1567, 2874,  -2464, 0    },
    {-1055, 3776,  -1187, 0    },
    {34,    4095,  -60,   0    },
    {-78,   -3805, -1512, 0    },
    {-638,  -2931, -2788, 0    },
    {-1478, -1605, -3467, 0    },
    {-2250, -31,   -3423, 0    },
    {-2609, 1549,  -2753, 0    },
    {-2331, 2891,  -1728, 0    },
    {-1389, 3786,  -720,  0    },
    {-639,  -3799, -1390, 0    },
    {-1615, -2917, -2379, 0    },
    {-2635, -1584, -2707, 0    },
    {-3331, -6,    -2384, 0    },
    {-3416, 1573,  -1627, 0    },
    {-2781, 2909,  -769,  0    },
    {-1533, 3795,  -165,  0    },
    {-1118, -3790, -1076, 0    },
    {-2379, -2900, -1644, 0    },
    {-3442, -1561, -1581, 0    },
    {-3966, 19,    -1027, 0    },
    {-3763, 1595,  -285,  0    },
    {-2854, 2925,  289,   0    },
    {-1467, 3803,  405,   0    },
    {-1452, -3780, -609,  0    },
    {-2829, -2882, -684,  0    },
    {-3789, -1538, -239,  0    },
    {-4069, 42,    469,   0    },
    {-3603, 1614,  1090,  0    },
    {-2541, 2937,  1302,  0    },
    {-1200, 3808,  912,   0    },
    {-1596, -3771, -54,   0    },
    {-2902, -2866, 373,   0    },
    {-3630, -1519, 1136,  0    },
    {-3627, 59,    1902,  0    },
    {-2960, 1626,  2316,  0    },
    {-1884, 2944,  2134,  0    },
    {-769,  3810,  1291,  0    },
    {-1530, -3763, 516,   0    },
    {-2589, -2854, 1387,  0    },
    {-2986, -1507, 2362,  0    },
    {-2699, 68,    3079,  0    },
    {-1918, 1631,  3230,  0    },
    {-974,  2944,  2674,  0    },
    {-230,  3808,  1488,  0    },
    {-1262, -3758, 1023,  0    },
    {-1933, -2847, 2219,  0    },
    {-1944, -1502, 3276,  0    },
    {-1410, 68,    3844,  0    },
    {-617,  1627,  3706,  0    },
    {73,    2938,  2851,  0    },
    {343,   3803,  1478,  0    },
    {-832,  -3756, 1402,  0    },
    {-1022, -2847, 2759,  0    },
    {-643,  -1506, 3752,  0    },
    {69,    60,    4094,  0    },
    {768,   1615,  3682,  0    },
    {1111,  2926,  2640,  0    },
    {876,   3796,  1263,  0    },
    {-293,  -3758, 1598,  0    },
    {25,    -2853, 2936,  0    },
    {742,   -1518, 3728,  0    },
    {1538,  43,    3795,  0    },
    {2052,  1596,  3163,  0    },
    {2004,  2910,  2069,  0    },
    {1294,  3786,  871,   0    },
    {280,   -3763, 1589,  0    },
    {1063,  -2865, 2725,  0    },
    {2026,  -1537, 3209,  0    },
    {2801,  21,    2987,  0    },
    {3062,  1574,  2215,  0    },
    {2632,  2892,  1215,  0    },
    {1543,  3777,  354,   0    },
    {813,   -3770, 1374,  0    },
    {1956,  -2881, 2153,  0    },
    {3036,  -1559, 2261,  0    },
    {3688,  -5,    1779,  0    },
    {3664,  1551,  969,   0    },
    {2910,  2875,  192,   0    },
    {1590,  3768,  -217,  0    },
    {1231,  -3780, 982,   0    },
    {2583,  -2898, 1300,  0    },
    {3638,  -1582, 1015,  0    },
    {4082,  -29,   333,   0    },
    {3777,  1530,  -411,  0    },
    {2800,  2860,  -863,  0    },
    {1427,  3761,  -767,  0    },
    {1480,  -3789, 465,   0    },
    {2862,  -2916, 277,   0    },
    {3751,  -1603, -365,  0    },
    {3928,  -49,   -1159, 0    },
    {3384,  1514,  -1740, 0    },
    {2319,  2851,  -1807, 0    },
    {1077,  3758,  -1222, 0    },
    {1527,  -3798, -106,  0    },
    {2752,  -2930, -778,  0    },
    {3358,  -1620, -1694, 0    },
    {3247,  -63,   -2495, 0    },
    {2540,  1505,  -2838, 0    },
    {1532,  2847,  -2515, 0    },
    {588,   3757,  -1521, 0    },
    {1364,  -3805, -656,  0    },
    {2271,  -2940, -1722, 0    },
    {2514,  -1628, -2792, 0    },
    {2132,  -68,   -3496, 0    },
    {1357,  1504,  -3559, 0    },
    {541,   2850,  -2893, 0    },
    {24,    3761,  -1623, 0    },
    {1014,  -3808, -1111, 0    },
    {1484,  -2944, -2430, 0    },
    {1331,  -1629, -3514, 0    },
    {731,   -64,   -4030, 0    },
    {-4,    1512,  -3807, 0    },
    {-519,  2859,  -2888, 0    },
    {-540,  3767,  -1515, 0    },
    {30051, 14948, 29281, 14946},
    {29280, 14945, 22346, 14922},
};

static const uint32 fog_baseext_colours[123] = {
    0x3A647563, 0x3A627261, 0x3A617260, 0x3A4A574A, 0x3A131712, 0x3A070907, 0x3A040504, 0x3A030403, 0x3A030303, 0x3A627261, 0x3A5A6959, 0x3A475447, 0x3A121512, 0x3A070907, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A596858, 0x3A4B574B, 0x3A121512, 0x3A070907, 0x3A040504, 0x3A030403, 0x3A627261, 0x3A617260, 0x3A4B594B, 0x3A131612, 0x3A080908, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A586757, 0x3A485448, 0x3A131612, 0x3A080908, 0x3A040504, 0x3A030403, 0x3A627261, 0x3A607160, 0x3A475347, 0x3A121512, 0x3A080908, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5A695A, 0x3A455245, 0x3A131612, 0x3A080908, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5E6E5D, 0x3A475347, 0x3A131612, 0x3A070907, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5E6E5D, 0x3A455145, 0x3A121512,
    0x3A080908, 0x3A040504, 0x3A030403, 0x3A627261, 0x3A60705F, 0x3A4C5A4C, 0x3A121512, 0x3A070907, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5D6C5C, 0x3A475347, 0x3A121512, 0x3A080908, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A607060, 0x3A4B584B, 0x3A121512, 0x3A070907, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5A695A, 0x3A495649, 0x3A131612, 0x3A070907, 0x3A040504, 0x3A030403, 0x3A627261, 0x3A60705F, 0x3A4B584B, 0x3A141713, 0x3A080908, 0x3A040504, 0x3A030403, 0x3A627261, 0x3A5E6E5D, 0x3A4A574A, 0x3A131612, 0x3A070907, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5C6B5B, 0x3A465346, 0x3A121512, 0x3A080908, 0x3A050605, 0x3A030403, 0x3A627261, 0x3A5A695A, 0x3A4A574A, 0x3A131612, 0x3A080908, 0x3A040504, 0x3A030403, 0x3A007500, 0x3A007200,
};

static const uint32 fog_baseext_alternate_colours[123] = {
    0x3A007500, 0x3A007200, 0x3A007200, 0x3A005700, 0x3A001700, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A000300, 0x3A007200, 0x3A006900, 0x3A005400, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006800, 0x3A005700, 0x3A001500, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007200, 0x3A005900, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006700, 0x3A005400, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007100, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005200, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005300, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005100, 0x3A001500,
    0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005A00, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006C00, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005800, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005600, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005800, 0x3A001700, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005700, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006B00, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005700, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0x09010000, 0x0A020901,
};

static const uint32 fog_baseext_indices[136] = {
    0x09010000, 0x0A020901, 0x0B030A02, 0x0C040B03, 0x0D050C04, 0x0E060D05, 0x0F070E06, 0x08080F07, 0x10090000, 0x110A1009, 0x120B110A, 0x130C120B, 0x140D130C, 0x150E140D, 0x160F150E, 0x0808160F, 0x17100000, 0x18111710, 0x19121811, 0x1A131912, 0x1B141A13, 0x1C151B14, 0x1D161C15, 0x08081D16, 0x1E170000, 0x1F181E17, 0x20191F18, 0x211A2019, 0x221B211A, 0x231C221B, 0x241D231C, 0x0808241D, 0x251E0000, 0x261F251E, 0x2720261F, 0x28212720, 0x29222821, 0x2A232922, 0x2B242A23, 0x08082B24, 0x2C250000, 0x2D262C25, 0x2E272D26, 0x2F282E27, 0x30292F28, 0x312A3029, 0x322B312A, 0x0808322B, 0x332C0000, 0x342D332C, 0x352E342D, 0x362F352E, 0x3730362F, 0x38313730, 0x39323831, 0x08083932, 0x3A330000, 0x3B343A33, 0x3C353B34, 0x3D363C35, 0x3E373D36, 0x3F383E37, 0x40393F38, 0x08084039, 0x413A0000, 0x423B413A, 0x433C423B, 0x443D433C,
    0x453E443D, 0x463F453E, 0x4740463F, 0x08084740, 0x48410000, 0x49424841, 0x4A434942, 0x4B444A43, 0x4C454B44, 0x4D464C45, 0x4E474D46, 0x08084E47, 0x4F480000, 0x50494F48, 0x514A5049, 0x524B514A, 0x534C524B, 0x544D534C, 0x554E544D, 0x0808554E, 0x564F0000, 0x5750564F, 0x58515750, 0x59525851, 0x5A535952, 0x5B545A53, 0x5C555B54, 0x08085C55, 0x5D560000, 0x5E575D56, 0x5F585E57, 0x60595F58, 0x615A6059, 0x625B615A, 0x635C625B, 0x0808635C, 0x645D0000, 0x655E645D, 0x665F655E, 0x6760665F, 0x68616760, 0x69626861, 0x6A636962, 0x08086A63, 0x6B640000, 0x6C656B64, 0x6D666C65, 0x6E676D66, 0x6F686E67, 0x70696F68, 0x716A7069, 0x0808716A, 0x726B0000, 0x736C726B, 0x746D736C, 0x756E746D, 0x766F756E, 0x7770766F, 0x78717770, 0x08087871, 0x01720000, 0x02730172, 0x03740273, 0x04750374, 0x05760475, 0x06770576, 0x07780677, 0x08080778,
};

static const SVECTOR fog_park_vertices[123] = {
    {-34,   -4095, 60,    0    },
    {489,   -3809, -1423, 0    },
    {422,   -2940, -2820, 0    },
    {-124,  -1620, -3760, 0    },
    {-867,  -51,   -4003, 0    },
    {-1452, 1529,  -3513, 0    },
    {-1567, 2874,  -2464, 0    },
    {-1055, 3776,  -1187, 0    },
    {34,    4095,  -60,   0    },
    {-78,   -3805, -1512, 0    },
    {-638,  -2931, -2788, 0    },
    {-1478, -1605, -3467, 0    },
    {-2250, -31,   -3423, 0    },
    {-2609, 1549,  -2753, 0    },
    {-2331, 2891,  -1728, 0    },
    {-1389, 3786,  -720,  0    },
    {-639,  -3799, -1390, 0    },
    {-1615, -2917, -2379, 0    },
    {-2635, -1584, -2707, 0    },
    {-3331, -6,    -2384, 0    },
    {-3416, 1573,  -1627, 0    },
    {-2781, 2909,  -769,  0    },
    {-1533, 3795,  -165,  0    },
    {-1118, -3790, -1076, 0    },
    {-2379, -2900, -1644, 0    },
    {-3442, -1561, -1581, 0    },
    {-3966, 19,    -1027, 0    },
    {-3763, 1595,  -285,  0    },
    {-2854, 2925,  289,   0    },
    {-1467, 3803,  405,   0    },
    {-1452, -3780, -609,  0    },
    {-2829, -2882, -684,  0    },
    {-3789, -1538, -239,  0    },
    {-4069, 42,    469,   0    },
    {-3603, 1614,  1090,  0    },
    {-2541, 2937,  1302,  0    },
    {-1200, 3808,  912,   0    },
    {-1596, -3771, -54,   0    },
    {-2902, -2866, 373,   0    },
    {-3630, -1519, 1136,  0    },
    {-3627, 59,    1902,  0    },
    {-2960, 1626,  2316,  0    },
    {-1884, 2944,  2134,  0    },
    {-769,  3810,  1291,  0    },
    {-1530, -3763, 516,   0    },
    {-2589, -2854, 1387,  0    },
    {-2986, -1507, 2362,  0    },
    {-2699, 68,    3079,  0    },
    {-1918, 1631,  3230,  0    },
    {-974,  2944,  2674,  0    },
    {-230,  3808,  1488,  0    },
    {-1262, -3758, 1023,  0    },
    {-1933, -2847, 2219,  0    },
    {-1944, -1502, 3276,  0    },
    {-1410, 68,    3844,  0    },
    {-617,  1627,  3706,  0    },
    {73,    2938,  2851,  0    },
    {343,   3803,  1478,  0    },
    {-832,  -3756, 1402,  0    },
    {-1022, -2847, 2759,  0    },
    {-643,  -1506, 3752,  0    },
    {69,    60,    4094,  0    },
    {768,   1615,  3682,  0    },
    {1111,  2926,  2640,  0    },
    {876,   3796,  1263,  0    },
    {-293,  -3758, 1598,  0    },
    {25,    -2853, 2936,  0    },
    {742,   -1518, 3728,  0    },
    {1538,  43,    3795,  0    },
    {2052,  1596,  3163,  0    },
    {2004,  2910,  2069,  0    },
    {1294,  3786,  871,   0    },
    {280,   -3763, 1589,  0    },
    {1063,  -2865, 2725,  0    },
    {2026,  -1537, 3209,  0    },
    {2801,  21,    2987,  0    },
    {3062,  1574,  2215,  0    },
    {2632,  2892,  1215,  0    },
    {1543,  3777,  354,   0    },
    {813,   -3770, 1374,  0    },
    {1956,  -2881, 2153,  0    },
    {3036,  -1559, 2261,  0    },
    {3688,  -5,    1779,  0    },
    {3664,  1551,  969,   0    },
    {2910,  2875,  192,   0    },
    {1590,  3768,  -217,  0    },
    {1231,  -3780, 982,   0    },
    {2583,  -2898, 1300,  0    },
    {3638,  -1582, 1015,  0    },
    {4082,  -29,   333,   0    },
    {3777,  1530,  -411,  0    },
    {2800,  2860,  -863,  0    },
    {1427,  3761,  -767,  0    },
    {1480,  -3789, 465,   0    },
    {2862,  -2916, 277,   0    },
    {3751,  -1603, -365,  0    },
    {3928,  -49,   -1159, 0    },
    {3384,  1514,  -1740, 0    },
    {2319,  2851,  -1807, 0    },
    {1077,  3758,  -1222, 0    },
    {1527,  -3798, -106,  0    },
    {2752,  -2930, -778,  0    },
    {3358,  -1620, -1694, 0    },
    {3247,  -63,   -2495, 0    },
    {2540,  1505,  -2838, 0    },
    {1532,  2847,  -2515, 0    },
    {588,   3757,  -1521, 0    },
    {1364,  -3805, -656,  0    },
    {2271,  -2940, -1722, 0    },
    {2514,  -1628, -2792, 0    },
    {2132,  -68,   -3496, 0    },
    {1357,  1504,  -3559, 0    },
    {541,   2850,  -2893, 0    },
    {24,    3761,  -1623, 0    },
    {1014,  -3808, -1111, 0    },
    {1484,  -2944, -2430, 0    },
    {1331,  -1629, -3514, 0    },
    {731,   -64,   -4030, 0    },
    {-4,    1512,  -3807, 0    },
    {-519,  2859,  -2888, 0    },
    {-540,  3767,  -1515, 0    },
    {19829, 14941, 19314, 14939},
    {19314, 14939, 14679, 14918},
};

static const SVECTOR fog_park_effect_vertices[123] = {
    {-34,    -3320, 60,     0    },
    {489,    -3468, -1423,  0    },
    {422,    -2981, -2820,  0    },
    {-124,   -2243, -3760,  0    },
    {-867,   -1379, -4003,  0    },
    {-1452,  -529,  -3513,  0    },
    {-1567,  168,   -2464,  0    },
    {-1055,  608,   -1187,  0    },
    {34,     473,   -60,    0    },
    {-78,    -3327, -1512,  0    },
    {-638,   -2814, -2788,  0    },
    {-1478,  -2094, -3467,  0    },
    {-2250,  -1284, -3423,  0    },
    {-2609,  -511,  -2753,  0    },
    {-2331,  113,   -1728,  0    },
    {-1389,  503,   -720,   0    },
    {-639,   -3185, -1390,  0    },
    {-1615,  -2727, -2379,  0    },
    {-2635,  -2080, -2707,  0    },
    {-3331,  -1341, -2384,  0    },
    {-3416,  -614,  -1627,  0    },
    {-2781,  -4,    -769,   0    },
    {-1533,  406,   -165,   0    },
    {-1118,  -3191, -1076,  0    },
    {-2379,  -2794, -1644,  0    },
    {-3442,  -2186, -1581,  0    },
    {-3966,  -1453, -1027,  0    },
    {-3763,  -697,  -285,   0    },
    {-2854,  -30,   289,    0    },
    {-1467,  443,   405,    0    },
    {-1452,  -3308, -609,   0    },
    {-2829,  -2908, -684,   0    },
    {-3789,  -2265, -239,   0    },
    {-4069,  -1470, 469,    0    },
    {-3603,  -645,  1090,   0    },
    {-2541,  78,    1302,   0    },
    {-1200,  575,   912,    0    },
    {-1596,  -3383, -54,    0    },
    {-2902,  -2922, 373,    0    },
    {-3630,  -2208, 1136,   0    },
    {-3627,  -1358, 1902,   0    },
    {-2960,  -511,  2316,   0    },
    {-1884,  192,   2134,   0    },
    {-769,   634,   1291,   0    },
    {-1530,  -3323, 516,    0    },
    {-2589,  -2812, 1387,   0    },
    {-2986,  -2076, 2362,   0    },
    {-2699,  -1245, 3079,   0    },
    {-1918,  -455,  3230,   0    },
    {-974,   166,   2674,   0    },
    {-230,   525,   1488,   0    },
    {-1262,  -3198, 1023,   0    },
    {-1933,  -2701, 2219,   0    },
    {-1944,  -2022, 3276,   0    },
    {-1410,  -1271, 3844,   0    },
    {-617,   -561,  3706,   0    },
    {73,     9,     2851,   0    },
    {343,    364,   1478,   0    },
    {-832,   -3149, 1402,   0    },
    {-1022,  -2727, 2759,   0    },
    {-643,   -2125, 3752,   0    },
    {69,     -1426, 4094,   0    },
    {768,    -724,  3682,   0    },
    {1111,   -111,  2640,   0    },
    {876,    336,   1263,   0    },
    {-293,   -3246, 1598,   0    },
    {25,     -2878, 2936,   0    },
    {742,    -2288, 3728,   0    },
    {1538,   -1551, 3795,   0    },
    {2052,   -770,  3163,   0    },
    {2004,   -57,   2069,   0    },
    {1294,   484,   871,    0    },
    {280,    -3402, 1589,   0    },
    {1063,   -3003, 2725,   0    },
    {2026,   -2338, 3209,   0    },
    {2801,   -1507, 2987,   0    },
    {3062,   -640,  2215,   0    },
    {2632,   121,   1215,   0    },
    {1543,   654,   354,    0    },
    {813,    -3459, 1374,   0    },
    {1956,   -2964, 2153,   0    },
    {3036,   -2214, 2261,   0    },
    {3688,   -1336, 1779,   0    },
    {3664,   -470,  969,    0    },
    {2910,   238,   192,    0    },
    {1590,   674,   -217,   0    },
    {1231,   -3342, 982,    0    },
    {2583,   -2791, 1300,   0    },
    {3638,   -2042, 1015,   0    },
    {4082,   -1215, 333,    0    },
    {3777,   -440,  -411,   0    },
    {2800,   168,   -863,   0    },
    {1427,   524,   -767,   0    },
    {1480,   -3158, 465,    0    },
    {2862,   -2661, 277,    0    },
    {3751,   -2004, -365,   0    },
    {3928,   -1281, -1159,  0    },
    {3384,   -590,  -1740,  0    },
    {2319,   -20,   -1807,  0    },
    {1077,   350,   -1222,  0    },
    {1527,   -3099, -106,   0    },
    {2752,   -2718, -778,   0    },
    {3358,   -2152, -1694,  0    },
    {3247,   -1474, -2495,  0    },
    {2540,   -774,  -2838,  0    },
    {1532,   -148,  -2515,  0    },
    {588,    309,   -1521,  0    },
    {1364,   -3235, -656,   0    },
    {2271,   -2910, -1722,  0    },
    {2514,   -2339, -2792,  0    },
    {2132,   -1606, -3496,  0    },
    {1357,   -818,  -3559,  0    },
    {541,    -99,   -2893,  0    },
    {24,     426,   -1623,  0    },
    {1014,   -3427, -1111,  0    },
    {1484,   -3044, -2430,  0    },
    {1331,   -2384, -3514,  0    },
    {731,    -1555, -4030,  0    },
    {-4,     -691,  -3807,  0    },
    {-519,   61,    -2888,  0    },
    {-540,   576,   -1515,  0    },
    {-2057,  15095, -10024, 15064},
    {-18505, 15031, -26729, 14999},
};

static const uint32 fog_park_colours[123] = {
    0x3A5D4D75, 0x3A5B4B72, 0x3A5B4B72, 0x3A463957, 0x3A120E17, 0x3A070509, 0x3A040305, 0x3A030204, 0x3A020203, 0x3A5B4B72, 0x3A544569, 0x3A433754, 0x3A100E15, 0x3A070509, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A534468, 0x3A463A57, 0x3A110E15, 0x3A070509, 0x3A040305, 0x3A030204, 0x3A5B4B72, 0x3A5B4B72, 0x3A473A59, 0x3A120E16, 0x3A070609, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A524467, 0x3A433854, 0x3A120E16, 0x3A070609, 0x3A040305, 0x3A030204, 0x3A5B4B72, 0x3A5A4A71, 0x3A423753, 0x3A110E15, 0x3A070609, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A544669, 0x3A423652, 0x3A120E16, 0x3A070609, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A58486E, 0x3A423753, 0x3A120E16, 0x3A070509, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A58486E, 0x3A413651, 0x3A110E15,
    0x3A070609, 0x3A040305, 0x3A030204, 0x3A5B4B72, 0x3A5A4A70, 0x3A483B5A, 0x3A110E15, 0x3A070509, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A57476C, 0x3A423753, 0x3A110E15, 0x3A070609, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A5A4A70, 0x3A463A58, 0x3A100E15, 0x3A070509, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A544669, 0x3A453956, 0x3A120E16, 0x3A070509, 0x3A040305, 0x3A030204, 0x3A5B4B72, 0x3A5A4A70, 0x3A463A58, 0x3A120F17, 0x3A070609, 0x3A040305, 0x3A030204, 0x3A5B4B72, 0x3A58486E, 0x3A453957, 0x3A120E16, 0x3A070509, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A55476B, 0x3A423653, 0x3A110E15, 0x3A070609, 0x3A040406, 0x3A030204, 0x3A5B4B72, 0x3A544669, 0x3A453957, 0x3A120E16, 0x3A070609, 0x3A040305, 0x3A030204, 0x3A007500, 0x3A007200,
};

static const uint32 fog_park_alternate_colours[123] = {
    0x3A007500, 0x3A007200, 0x3A007200, 0x3A005700, 0x3A001700, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A000300, 0x3A007200, 0x3A006900, 0x3A005400, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006800, 0x3A005700, 0x3A001500, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007200, 0x3A005900, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006700, 0x3A005400, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007100, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005200, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005300, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005100, 0x3A001500,
    0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005A00, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006C00, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005800, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005600, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A007000, 0x3A005800, 0x3A001700, 0x3A000900, 0x3A000500, 0x3A000400, 0x3A007200, 0x3A006E00, 0x3A005700, 0x3A001600, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006B00, 0x3A005300, 0x3A001500, 0x3A000900, 0x3A000600, 0x3A000400, 0x3A007200, 0x3A006900, 0x3A005700, 0x3A001600, 0x3A000900, 0x3A000500, 0x3A000400, 0xF308FFDE, 0x0000003C,
};

static const uint32 fog_park_effect_colours[123] = {
    0x3AF7F7F7, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878,
    0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3AD8D8D8, 0x3AB7B7B7, 0x3A979797, 0x3A787878, 0x3A575757, 0x3A000000, 0x3A000000, 0x3A00F700, 0x3A00D800,
};

static const uint32 fog_park_alternate_effect_colours[123] = {
    0x3A00F700, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800,
    0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x3A00D800, 0x3A00B700, 0x3A009700, 0x3A007800, 0x3A005700, 0x3A000000, 0x3A000000, 0x09010000, 0x0A020901,
};

const FOG_SCRIM fog_scrim_baseext = {
    .vertices = fog_baseext_vertices,
    .colours = fog_baseext_colours,
    .indices = fog_baseext_indices,
    .vertex_count = 121,
    .polygon_count = 136,
    .depth = -1,
    .blend = 0,
    .tint = {47, 77, 112},
    .base_vertices = fog_baseext_vertices,
    .effect_vertices = NULL,
    .base_colours = fog_baseext_colours,
    .alternate_colours = fog_baseext_alternate_colours,
    .effect_colours = NULL,
    .alternate_effect_colours = NULL,
    .origin_y = 0xFFFFFF40,
    .scale_y = 0xFFFFF000
};

const FOG_SCRIM fog_scrim_chopper = {
    .vertices = fog_baseext_vertices,
    .colours = fog_baseext_colours,
    .indices = fog_baseext_indices,
    .vertex_count = 121,
    .polygon_count = 136,
    .depth = -1,
    .blend = 0,
    .tint = {47, 77, 112},
    .base_vertices = fog_baseext_vertices,
    .effect_vertices = NULL,
    .base_colours = fog_baseext_colours,
    .alternate_colours = fog_baseext_alternate_colours,
    .effect_colours = NULL,
    .alternate_effect_colours = NULL,
    .origin_y = 0xFFFFFF40,
    .scale_y = 0xFFFFF000
};

const FOG_SCRIM fog_scrim_park = {
    .vertices = fog_park_vertices,
    .colours = fog_park_colours,
    .indices = fog_baseext_indices,
    .vertex_count = 121,
    .polygon_count = 136,
    .depth = -1,
    .blend = 0,
    .tint = {47, 112, 77},
    .base_vertices = fog_park_vertices,
    .effect_vertices = fog_park_effect_vertices,
    .base_colours = fog_park_colours,
    .alternate_colours = fog_park_alternate_colours,
    .effect_colours = fog_park_effect_colours,
    .alternate_effect_colours = fog_park_alternate_effect_colours,
    .origin_y = 0xFFFFFFE0,
    .scale_y = 0xFFFFF000
};

static uint32 shift12(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> 12);
    return (uint32)((sint32)value >> 12);
}

uint32 EGSDisplayRegisterFogScrim(const FOG_SCRIM *cfg)
{
    FUNCTION_MARKER(0x800CDB34, "SCUS_942.40");
    hd_fog_reset();
    fog_scrim = *cfg;
    render_frame.fog_scrim_enabled = 1;
    return 1;
}

static sint32 EGSDisplaySortFog(const FOG_SCRIM *scrim, uint32 *ot_head)
{
    FUNCTION_MARKER(0x800D6F50, "SCUS_942.40");
    if (hd_native())
    {
        hd_fog(scrim->vertices, scrim->colours, scrim->indices, scrim->vertex_count, scrim->polygon_count, ot_head);
        return 0;
    }
    uint32 *packet = GsGetWorkBase();
    const uint32 *colours = scrim->colours;
    const SVECTOR *vertices = scrim->vertices;

    struct
    {
        uint32 sxy, colour;
    } projected[FOG_PROJECTION_CAPACITY], *cache = projected;

    sint32 triplets = (scrim->vertex_count + 2) / 3;
    if (triplets <= 0 || (uint32)triplets * 3 > FOG_PROJECTION_CAPACITY)
        abort();
    do
    {
        uint32 coords[6];
        memcpy(coords, vertices, sizeof(coords));
        for (uint32 reg = 0; reg != 6; ++reg)
        {
            xport_gte_write_data(reg, coords[reg]);
        }
        xport_gte_execute(0x280030);
        vertices += 3;
        triplets = polygon_checked_add(triplets, 0xFFFFFFFF, 0x800D6FD8);
        uint32 colour0 = colours[0];
        uint32 colour1 = colours[1];
        uint32 colour2 = colours[2];
        cache[0].sxy = xport_gte_read_data(12);
        cache[0].colour = colour0;
        cache[1].sxy = xport_gte_read_data(13);
        cache[1].colour = colour1;
        cache[2].sxy = xport_gte_read_data(14);
        cache[2].colour = colour2;
        colours += 3;
        cache += 3;
    } while (triplets != 0);
    sint32 quads = scrim->polygon_count;
    const uint32 *indices = scrim->indices;
    do
    {
        uint32 packed_indices = *indices;
        SVECTOR render_points[4];
        uint32 render_colors[4];
        render_packet_require_output(packet, 36);
        for (uint32 vertex = 0; vertex != 4; ++vertex)
        {
            uint32 idx = packed_indices >> (vertex * 8) & 255;
            XASSERT(idx < scrim->vertex_count);
            uint32 colour = projected[idx].colour;
            render_points[vertex] = scrim->vertices[idx];
            render_colors[vertex] = colour;
            uint32 sxy = projected[idx].sxy;
            packet[1 + vertex * 2] = colour;
            packet[2 + vertex * 2] = sxy;
        }
        uint32 prev = *ot_head;
        hd_fog_quad((uint32)(scrim->polygon_count - quads), render_points, render_colors, packet);
        packet[0] = prev & 0x00FFFFFF | 0x08000000;
        *ot_head = gpu_packet_link((uintptr)packet);
        packet += 9;
        --quads;
        ++indices;
    } while (quads > 0);
    GsSetWorkBase(packet);
    return 0;
}

uint32 EGSDisplaySortFogScrim(const SVECTOR *vertices, const uint32 *colours, sint32 pass, sint32 depth, const GsNativeOT *ordering, uint8 unscaled)
{
    MATRIX matrix;
    FOG_SCRIM *scrim;
    uint32 tx, ty, tz, reply;
    uint32 *packets, *packet, *head;
    if (depth < 0 || !ordering || !ordering->org || (uint32)depth >= ordering->count)
        abort();
    sint32 idx;
    uint8 green_only, r, g, b, brightest;
    uint16 tpage, projection;
    DR_MODE draw_page, draw_mode;
    uint32 tile[4];
    FUNCTION_MARKER(0x800C9140, "SCUS_942.40");
    matrix = psx_identity_matrix;
    green_only = (uint8)view_at(0)->flags & 0x10;
    projection = view_at(0)->projection;
    SetGeomScreen(projection);
    view_at(0)->coordinate.flg = 0;
    view_at(0)->coordinate.coord = view_at(0)->frame->world;
    GsSetView2(&view_at(0)->sdk_view);
    tx = view_at(0)->frame->world.t[0];
    ty = view_at(0)->frame->world.t[1];
    tz = view_at(0)->frame->world.t[2];
    ty = 0 - ty;
    if (!unscaled)
    {
        scrim = &fog_scrim;
        ty -= scrim->origin_y;
        ty = shift12(ty * scrim->scale_y);
        scrim = &fog_scrim;
        ty += scrim->origin_y;
    }
    scrim = &fog_scrim;
    matrix.t[0] = tx;
    matrix.t[1] = 0 - ty;
    matrix.t[2] = tz;
    scrim->vertices = vertices;
    scrim->colours = colours;
    scrim->depth = depth;
    for (idx = 0; idx < 4; ++idx)
    {
        uint32 component = 2 * (uint32)idx + 1;
        matrix.m[component / 3][component % 3] = (sint16)(0u - (uint16)matrix.m[component / 3][component % 3]);
    }
    render_set_matrix(&matrix);
    VIEW *render_view = NULL;
    if (unscaled)
    {
        for (VIEW *view = views.first; view; view = view->pool_next)
        {
            if (render_view_ordering(render_frame.build_index + 2 * view->ordinal) == ordering)
            {
                render_view = view;
                break;
            }
        }
        if (!render_view)
        {
            abort();
        }
    }
    hd_fog_begin(render_view, &matrix, fog_scrim.polygon_count, unscaled);
    scrim = &fog_scrim;
    EGSDisplaySortFog(scrim, (ordering->org + (uint32)depth));
    packets = GsGetWorkBase();
    tpage = GetTPage(2, 1, 0, 0);
    draw_page.tag = 0;
    setDrawMode1(&draw_page, 0, 1, tpage);
    render_packet_require_output(packets, 8);
    packets[0] = draw_page.tag;
    packets[1] = draw_page.code[0];
    packet = packets;
    packets += 2;
    AddPrim((ordering->org + (uint32)depth), packet);
    reply = 4;
    if (pass != 4)
    {
        scrim = &fog_scrim;
        if (scrim->tint[0] < (scrim->tint[1] < scrim->tint[2] ? scrim->tint[2] : scrim->tint[1]))
        {
            scrim = &fog_scrim;
            brightest = scrim->tint[1] < scrim->tint[2] ? scrim->tint[2] : scrim->tint[1];
        }
        else
        {
            scrim = &fog_scrim;
            brightest = scrim->tint[0];
        }
        render_packet_require_output(packets, 28);
        tile[0] = 0x03000000;
        tile[2] = ((uint16)-208) | (uint32)(uint16)-136 << 16;
        tile[3] = 416 | 272 << 16;
        if (green_only)
            r = 0;
        else
        {
            scrim = &fog_scrim;
            r = scrim->tint[0];
        }
        if (green_only)
            g = brightest;
        else
        {
            scrim = &fog_scrim;
            g = scrim->tint[1];
        }
        if (green_only)
            b = 0;
        else
        {
            scrim = &fog_scrim;
            b = scrim->tint[2];
        }
        tile[1] = r | (uint32)g << 8 | (uint32)b << 16 | 0x62000000;
        for (idx = 0; idx < 4; ++idx)
        {
            packets[idx] = tile[idx];
        }
        packet = packets;
        packets += 4;
        AddPrim((ordering->org + (uint32)depth), packet);
        hd_frame_span(packet, packet + 4);
        scrim = &fog_scrim;
        tpage = GetTPage(2, scrim->blend, 0, 0);
        draw_mode.tag = 0;
        setDrawMode(&draw_mode, 0, 1, tpage, (PSX_RECT *)NULL);
        packets[0] = draw_mode.tag;
        packets[1] = draw_mode.code[0];
        packets[2] = draw_mode.code[1];
        packet = packets;
        packets += 3;
        head = ordering->org + (uint32)depth;
        AddPrim(head, packet);
        reply = *head;
    }
    GsSetWorkBase(packets);
    return reply;
}
