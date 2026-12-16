#ifndef SAVE_H
#define SAVE_H

#include "common.h"
#include "player.h"
#include "weapon.h"
#include "object.h"

enum
{
    SAVE_PAYLOAD_BYTES = 256,
    SAVE_AMMO_COUNT = WEAPON_PROFILE_COUNT - 1
};

typedef struct
{
    uint16 health, energy;
    uint8 level, weapon_kind, highest_level;
    uint8 radar_enabled, flight_controls, stereo_mode, brightness;
    uint8 hard_mode, reserved_flag;
    uint8 volume[3], bindings[8], reserved_byte;
    uint32 weapon_mask;
    PLAYER_AMMO ammo[SAVE_AMMO_COUNT];
    sint16 screen_x, screen_y;
    uint32 update_count;
    uint8 reserved_tail[116];
    uint32 checksum_xor, checksum_sum;
} SAVE_RECORD;

typedef struct
{
    uint8 valid, sector;
    sint16 object_count, event_count, generator_count;
    uint32 objectives_completed, objectives_failed, objectives_active, objectives_new;
    uint32 conditions_failed, conditions_active;
    uint32 countdown, internal_timer, update_count;
    VEC3 direction;
    VEC4 position;
    WEAPON_SNAPSHOT weapons[WEAPON_RING_COUNT];
    OBJECT_SNAPSHOT objects[CHECKPOINT_OBJECT_COUNT];
    uint8 object_saved[CHECKPOINT_OBJECT_COUNT], object_alive[CHECKPOINT_OBJECT_COUNT];
    uint16 generator_flags[CHECKPOINT_GENERATOR_COUNT];
} MISSION_CHECKPOINT;

extern MISSION_CHECKPOINT mission_checkpoint;
uint32 SaveCreateContinue(void);

sint32 SaveRestoreContinue(void);

extern SAVE_RECORD save_record;

uint32 SaveMemoryCardLoaded(void);
uint32 SaveGetHighestLevel(void);
sint32 save_store(void);
sint32 save_load(void);

uint32 SaveObjectivesNTimersClear(void);

uint32 SaveIsPlayerVirginal(void);

sint32 SavePlayerPreserve(void);

void SaveInternalTimer(uint32 deadline);

#endif
