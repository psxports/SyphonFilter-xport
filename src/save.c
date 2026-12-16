#include "level.h"
#include "collision.h"
#include "runtime.h"
#include "camera.h"
#include "game.h"
#include "graphics.h"
#include "save.h"
#include "events.h"

static uint32 SaveReturnToSOL(void);

SAVE_RECORD save_record;
MISSION_CHECKPOINT mission_checkpoint;

static uint8 object_snapshot_has_state(const OBJECT_SNAPSHOT *snapshot)
{
    return snapshot->flags || snapshot->mode || snapshot->height || snapshot->npc_flags || snapshot->pos.u[0] || snapshot->pos.u[1] || snapshot->pos.u[2] || snapshot->persistent || snapshot->path_point || snapshot->actor_flags || snapshot->secondary_flags || snapshot->path_index || snapshot->awareness || snapshot->path_node;
}

static uint32 save_payload_word(const uint8 *bytes)
{
    return bytes[0] | (uint32)bytes[1] << 8 | (uint32)bytes[2] << 16 | (uint32)bytes[3] << 24;
}

static void save_payload_put_word(uint8 *bytes, uint32 value)
{
    bytes[0] = (uint8)value;
    bytes[1] = (uint8)(value >> 8);
    bytes[2] = (uint8)(value >> 16);
    bytes[3] = (uint8)(value >> 24);
}

static void save_record_encode(uint8 bytes[SAVE_PAYLOAD_BYTES])
{
    save_payload_put_word(bytes, save_record.health | (uint32)save_record.energy << 16);
    save_payload_put_word(bytes + 4, save_record.level | (uint32)save_record.weapon_kind << 8 | (uint32)save_record.radar_enabled << 16 | (uint32)save_record.flight_controls << 17 | (uint32)save_record.highest_level << 18 | (uint32)save_record.stereo_mode << 23 | (uint32)save_record.brightness << 24 | (uint32)save_record.hard_mode << 30 | (uint32)save_record.reserved_flag << 31);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        bytes[8 + idx] = save_record.volume[idx];
    }
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        bytes[11 + idx] = save_record.bindings[idx];
    }
    bytes[19] = save_record.reserved_byte;
    save_payload_put_word(bytes + 20, save_record.weapon_mask);
    for (uint32 idx = 0; idx < SAVE_AMMO_COUNT; ++idx)
    {
        PLAYER_AMMO ammo = save_record.ammo[idx];
        save_payload_put_word(bytes + 24 + 4 * idx, ammo.reserve | (uint32)ammo.loaded << 16);
    }
    save_payload_put_word(bytes + 124, ((uint16)save_record.screen_x) | (uint32)(uint16)save_record.screen_y << 16);
    save_payload_put_word(bytes + 128, save_record.update_count);
    memcpy(bytes + 132, save_record.reserved_tail, sizeof(save_record.reserved_tail));
    save_payload_put_word(bytes + 248, save_record.checksum_xor);
    save_payload_put_word(bytes + 252, save_record.checksum_sum);
}

static void save_record_decode(const uint8 bytes[SAVE_PAYLOAD_BYTES], SAVE_RECORD *record)
{
    uint32 word = save_payload_word(bytes);
    record->health = (uint16)word;
    record->energy = (uint16)(word >> 16);
    word = save_payload_word(bytes + 4);
    record->level = (uint8)word;
    record->weapon_kind = (uint8)(word >> 8);
    record->radar_enabled = (uint8)(word >> 16 & 1);
    record->flight_controls = (uint8)(word >> 17 & 1);
    record->highest_level = (uint8)(word >> 18 & 31);
    record->stereo_mode = (uint8)(word >> 23 & 1);
    record->brightness = (uint8)(word >> 24 & 63);
    record->hard_mode = (uint8)(word >> 30 & 1);
    record->reserved_flag = (uint8)(word >> 31);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        record->volume[idx] = bytes[8 + idx];
    }
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        record->bindings[idx] = bytes[11 + idx];
    }
    record->reserved_byte = bytes[19];
    record->weapon_mask = save_payload_word(bytes + 20);
    for (uint32 idx = 0; idx < SAVE_AMMO_COUNT; ++idx)
    {
        word = save_payload_word(bytes + 24 + 4 * idx);
        record->ammo[idx] = (PLAYER_AMMO){(uint16)word, (uint16)(word >> 16)};
    }
    word = save_payload_word(bytes + 124);
    record->screen_x = (sint16)(uint16)word;
    record->screen_y = (sint16)(uint16)(word >> 16);
    record->update_count = save_payload_word(bytes + 128);
    memcpy(record->reserved_tail, bytes + 132, sizeof(record->reserved_tail));
    record->checksum_xor = save_payload_word(bytes + 248);
    record->checksum_sum = save_payload_word(bytes + 252);
}

static void save_payload_checksums(const uint8 bytes[SAVE_PAYLOAD_BYTES], uint32 *xor_value, uint32 *sum_value)
{
    uint32 sum = 0, parity = 0;
    for (uint32 idx = 0; idx < 62; ++idx)
    {
        uint32 word = save_payload_word(bytes + 4 * idx);
        sum += word;
        parity ^= word;
    }
    *xor_value = parity;
    *sum_value = sum;
}

static sint32 save_payload_valid(const uint8 bytes[SAVE_PAYLOAD_BYTES])
{
    uint32 parity, sum;
    save_payload_checksums(bytes, &parity, &sum);
    return save_payload_word(bytes + 248) == parity && save_payload_word(bytes + 252) == sum;
}

static uint32 SavePrepareMemoryCardSave(void)
{
    FUNCTION_MARKER(0x80092FF8, "SCUS_942.40");
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        save_record.bindings[idx] = (uint8)controller_bindings[idx];
    }
    save_record.weapon_mask = player_checkpoint.weapon_mask;
    for (uint32 idx = 0; idx < SAVE_AMMO_COUNT; ++idx)
    {
        save_record.ammo[idx] = player_checkpoint.ammo[idx + 1];
    }
    uint32 screen_x;
    uint32 energy = player_checkpoint.energy;
    uint32 weapon_kind = player_checkpoint.weapon_kind;
    save_record.health = player_checkpoint.health;
    save_record.energy = (uint16)energy;
    save_record.weapon_kind = (uint8)weapon_kind;
    save_record.flight_controls = (JoystickGetFlightControls() & 0xFF) != 0;
    save_record.radar_enabled = (InterfaceRadarIsOn() & 0xFF) != 0;
    save_record.brightness = (uint8)(screen_fade.brightness_colour & 63);
    for (uint32 idx = 0; idx < 3; ++idx)
    {
        save_record.volume[idx] = (uint8)SysSoundGetMasterVolume(idx);
    }
    uint32 stereo = SysSoundGetStereoFlag() & 1;
    uint32 hard_mode = game_session.hard;
    uint32 level = level_metadata.selected_level;
    save_record.stereo_mode = (uint8)stereo;
    save_record.hard_mode = (uint8)(hard_mode & 1);
    save_record.level = (uint8)level;
    level &= 0xFF;
    if (save_record.highest_level < level)
        save_record.highest_level = (uint8)(level & 31);
    screen_x = ((uint16)display_calibration.x);
    uint32 updates = game_session.updates;
    save_record.screen_y = (sint16)(uint16)(uint32)((uint16)display_calibration.y);
    save_record.screen_x = (sint16)(uint16)screen_x;
    save_record.update_count = updates;
    uint8 bytes[SAVE_PAYLOAD_BYTES];
    save_record_encode(bytes);
    uint32 parity, sum;
    save_payload_checksums(bytes, &parity, &sum);
    save_record.checksum_xor = parity;
    save_record.checksum_sum = sum;
    return 0;
}

uint32 SaveMemoryCardLoaded(void)
{
    FUNCTION_MARKER(0x800932DC, "SCUS_942.40");
    uint8 bytes[SAVE_PAYLOAD_BYTES];
    save_record_encode(bytes);
    if (!save_payload_valid(bytes))
        return 0;
    uint32 inventory = save_record.weapon_mask;
    player_checkpoint.weapon_kind = save_record.weapon_kind;
    player_checkpoint.weapon_mask = inventory;
    for (uint32 idx = 0; idx < SAVE_AMMO_COUNT; ++idx)
    {
        player_checkpoint.ammo[idx + 1] = save_record.ammo[idx];
    }
    uint32 screen_x, screen_y;
    uint32 energy = save_record.energy;
    player_checkpoint.health = save_record.health;
    player_checkpoint.energy = (uint16)energy;
    for (uint32 idx = 0; idx < 8; ++idx)
    {
        controller_bindings[idx] = save_record.bindings[idx];
    }
    JoystickSetFlightControls(save_record.flight_controls);
    uint32 volume = save_record.volume[0];
    screen_fade.brightness_colour = ((uint32)save_record.brightness << 16) + ((uint32)save_record.brightness << 8) + save_record.brightness;
    SysSoundSetMasterVolume(0, volume);
    SysSoundSetMasterVolume(1, save_record.volume[1]);
    SysSoundSetMasterVolume(2, save_record.volume[2]);
    SysSoundSetStereoFlag(save_record.stereo_mode);
    screen_x = (uint16)save_record.screen_x;
    screen_y = (uint16)save_record.screen_y;
    game_session.hard = save_record.hard_mode;
    display_calibration.x = (sint16)(uint16)screen_x;
    display_calibration.y = (sint16)(uint16)screen_y;
    SaveReturnToSOL();
    SysChangeLevel(save_record.level);
    game_session.updates = save_record.update_count;
    return 1;
}

uint32 SaveGetHighestLevel(void)
{
    FUNCTION_MARKER(0x800934DC, "SCUS_942.40");
    sint32 level = (sint16)level_metadata.selected_level;
    if (save_record.highest_level < level)
        save_record.highest_level = (uint8)(level & 31);
    return save_record.highest_level;
}

sint32 save_store(void)
{
    uint8 bytes[SAVE_PAYLOAD_BYTES];
    SavePrepareMemoryCardSave();
    save_record_encode(bytes);
    return xport_save(bytes, SAVE_PAYLOAD_BYTES);
}

sint32 save_load(void)
{
    uint8 bytes[SAVE_PAYLOAD_BYTES];
    sint32 size = xport_load(bytes, SAVE_PAYLOAD_BYTES);
    if (size == 0)
        return 0;
    if (size != SAVE_PAYLOAD_BYTES)
        return -1;
    if (!save_payload_valid(bytes))
        return -1;
    SAVE_RECORD incoming = {0};
    save_record_decode(bytes, &incoming);
    save_record = incoming;
    return 1;
}

uint32 SaveCreateContinue(void)
{
    FUNCTION_MARKER(0x80092808, "SCUS_942.40");
    EGSDisplayQueueInterrupt(&save_capture_continue_timer, 2, 0xE0C00000);
    return 1;
}

static uint32 save_capture_continue(void)
{
    const LEVEL_TERRAIN_GENERATOR *generator;
    GAME_OBJECT *actor, *player;
    const VEC4 *translation;
    uint32 failure;
    VEC3 pos;
    MISSION_OBJECTIVE_STATE *objectives;
    LEVEL_OBJECT_TABLE table;
    uint32 object_idx, generator_idx, saved_count;
    sint32 health;
    FUNCTION_MARKER(0x80092834, "SCUS_942.40");
    failure = level_mission.failure_pending;
    if (failure)
        return failure;
    health = (sint16)player_actor->parameters->health;
    if (health <= 0)
        return health;
    SavePlayerPreserve();
    if (((sint32)level_metadata.object_count) >= 640)
        EGSDebugAssert(1, NULL, diagnostic_file_save, 351);
    if (((sint32)level_metadata.terrain_generator_count) >= 100)
        EGSDebugAssert(1, NULL, diagnostic_file_save, 352);
    uint32 sector = ((uint8)level_current_sector);
    actor = player_actor;
    mission_checkpoint.sector = (uint8)sector;
    level_settings.current_sector = sector;
    mission_checkpoint.direction.u[0] = actor->animation->frame->world.m[0][2];
    mission_checkpoint.direction.u[1] = actor->animation->frame->world.m[1][2];
    uint32 dir_z = actor->animation->frame->world.m[2][2];
    mission_checkpoint.direction.u[1] = 0 - mission_checkpoint.direction.u[1];
    mission_checkpoint.direction.u[2] = dir_z;
    translation = &actor->movement->translation.cur[0];
    player = player_actor;
    pos.u[0] = translation->u[0];
    pos.u[1] = translation->u[1];
    pos.u[2] = translation->u[2];
    mission_checkpoint.position.u[0] = pos.u[0];
    mission_checkpoint.position.u[1] = pos.u[1];
    mission_checkpoint.position.u[2] = pos.u[2];
    mission_checkpoint.position.u[3] = translation->u[3];
    uint32 ground_y = FriendlyGobjGetReferenceY(player, 1);
    objectives = mission_objectives_active;
    mission_checkpoint.position.u[1] = ground_y + 105;
    if (!objectives)
        EGSDebugAssert(1, NULL, diagnostic_file_save, 366);
    objectives = mission_objectives_active;
    mission_checkpoint.objectives_completed = objectives->objectives_completed;
    mission_checkpoint.objectives_failed = objectives->objectives_failed;
    mission_checkpoint.objectives_active = objectives->objectives_active;
    mission_checkpoint.objectives_new = objectives->objectives_new;
    mission_checkpoint.conditions_failed = objectives->conditions_failed;
    mission_checkpoint.conditions_active = objectives->conditions_active;
    sint32 countdown = GetStereoMode();
    mission_checkpoint.countdown = countdown;
    if (countdown && countdown < 600)
        mission_checkpoint.countdown = 600;
    saved_count = 0;
    sint32 object_count = level_metadata.object_count;
    object_idx = 0;
    if (object_count > 0)
    {
        do
        {
            XASSERT(object_idx < CHECKPOINT_OBJECT_COUNT);
            if (object_idx >= CHECKPOINT_OBJECT_COUNT)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: checkpoint index outside CHECKPOINT_OBJECT_COUNT\n"));
                abort();
            }
            table = level_object_table();
            actor = level_object_from(table, object_idx)->actor;
            if (actor)
            {
                health = (sint16)actor->parameters->health;
                mission_checkpoint.object_alive[object_idx] = health > 0;
            }
            OBJECT_SNAPSHOT *snapshot = &mission_checkpoint.objects[object_idx];
            *snapshot = (OBJECT_SNAPSHOT){0};
            checkpoint_event(41, (sint32)object_idx, snapshot);
            mission_checkpoint.object_saved[object_idx] = object_snapshot_has_state(snapshot);
            if (mission_checkpoint.object_saved[object_idx])
                ++saved_count;
            object_count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < object_count);
    }
    for (uint32 trailing = object_idx; trailing < CHECKPOINT_OBJECT_COUNT; ++trailing)
    {
        mission_checkpoint.object_saved[trailing] = 0;
    }
    sint32 generator_count = level_metadata.terrain_generator_count;
    if (generator_count > 0)
    {
        generator = level_terrain_generator_first();
        generator_idx = 0;
        do
        {
            XASSERT(generator_idx < CHECKPOINT_GENERATOR_COUNT);
            if (generator_idx >= CHECKPOINT_GENERATOR_COUNT)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: checkpoint index outside CHECKPOINT_GENERATOR_COUNT\n"));
                abort();
            }
            uint32 flags = generator->flags;
            ++generator;
            mission_checkpoint.generator_flags[generator_idx] = (uint16)flags;
            ++generator_idx;
        } while ((sint32)generator_idx < generator_count);
    }
    WeaponGetSaveInfo(mission_checkpoint.weapons);
    uint32 object_total = level_metadata.object_count;
    uint32 generator_total = level_metadata.terrain_generator_count;
    mission_checkpoint.event_count = (sint16)(uint16)saved_count;
    mission_checkpoint.object_count = (sint16)(uint16)object_total;
    mission_checkpoint.generator_count = (sint16)(uint16)generator_total;
    mission_checkpoint.valid = (uint8)1;
    return 1;
}

const TIMER_CALLBACK save_capture_continue_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = save_capture_continue};

sint32 SaveRestoreContinue(void)
{
    LEVEL_TERRAIN_GENERATOR *generator;
    OBJECT_SNAPSHOT empty = {0};
    uint32 restored = 0, object_idx = 0, generator_idx;
    LEVEL_OBJECT_TABLE table;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    uint32 sector;
    sint32 object_count, generator_count;
    FUNCTION_MARKER(0x80092D3C, "SCUS_942.40");
    if (!mission_checkpoint.valid)
        return 0;
    SavePlayerRestore();
    if (mission_checkpoint.object_count != ((sint32)level_metadata.object_count))
        EGSDebugAssert(1, NULL, diagnostic_file_save, 513);
    if (mission_checkpoint.generator_count != ((sint32)level_metadata.terrain_generator_count))
        EGSDebugAssert(1, NULL, diagnostic_file_save, 514);
    level_settings.current_sector = mission_checkpoint.sector;
    sector = mission_checkpoint.sector;
    level_current_sector = ((uint16)level_settings.current_sector);
    TerrainZoomAndOrient(&mission_checkpoint.position.xyz, &mission_checkpoint.direction, (sint32)sector);
    GameCameraRequestCutToBehind();
    WeaponRestoreSaveInfo(mission_checkpoint.weapons);
    object_count = level_metadata.object_count;
    scene_update_clock = mission_checkpoint.update_count;
    if (object_count > 0)
    {
        do
        {
            XASSERT(object_idx < CHECKPOINT_OBJECT_COUNT);
            if (object_idx >= CHECKPOINT_OBJECT_COUNT)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: checkpoint index outside CHECKPOINT_OBJECT_COUNT\n"));
                abort();
            }
            table = level_object_table();
            actor = level_object_from(table, object_idx)->actor;
            if (actor && !mission_checkpoint.object_alive[object_idx])
            {
                params = actor->parameters;
                params->health = (uint16)0xFFFF;
            }
            if (mission_checkpoint.object_saved[object_idx])
            {
                if ((sint32)restored >= mission_checkpoint.event_count)
                    EGSDebugAssert(1, NULL, diagnostic_file_save, 547);
                ++restored;
                checkpoint_event(42, (sint32)object_idx, &mission_checkpoint.objects[object_idx]);
            }
            else
                checkpoint_event(42, (sint32)object_idx, &empty);
            object_count = level_metadata.object_count;
            ++object_idx;
        } while ((sint32)object_idx < object_count);
    }
    generator_count = level_metadata.terrain_generator_count;
    if (generator_count > 0)
    {
        generator_idx = 0;
        generator = level_terrain_generator_first();
        do
        {
            XASSERT(generator_idx < CHECKPOINT_GENERATOR_COUNT);
            if (generator_idx >= CHECKPOINT_GENERATOR_COUNT)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF: checkpoint index outside CHECKPOINT_GENERATOR_COUNT\n"));
                abort();
            }
            uint16 flags = mission_checkpoint.generator_flags[generator_idx];
            ++generator_idx;
            generator->flags = flags;
            ++generator;
        } while ((sint32)generator_idx < generator_count);
    }
    return 1;
}

static uint32 SaveReturnToSOL(void)
{
    uint32 energy, weapon_kind, inventory, idx;
    FUNCTION_MARKER(0x800924D0, "SCUS_942.40");
    if (save_record.highest_level < (uint32)save_record.level)
        save_record.highest_level = (uint8)(save_record.level & 31);
    energy = player_checkpoint.energy;
    weapon_kind = player_checkpoint.weapon_kind;
    inventory = player_checkpoint.weapon_mask;
    player_level_start.health = player_checkpoint.health;
    player_level_start.energy = (uint16)energy;
    player_level_start.weapon_kind = weapon_kind;
    player_level_start.weapon_mask = inventory;
    for (idx = 0; idx < 26; ++idx)
    {
        player_level_start.ammo[idx] = player_checkpoint.ammo[idx];
    }
    return 0;
}

uint32 SaveObjectivesNTimersClear(void)
{
    FUNCTION_MARKER(0x800922B8, "SCUS_942.40");
    mission_checkpoint.objectives_completed = 0;
    mission_checkpoint.objectives_failed = 0;
    mission_checkpoint.objectives_active = 0;
    mission_checkpoint.objectives_new = 0;
    mission_checkpoint.conditions_failed = 0;
    mission_checkpoint.conditions_active = 0;
    mission_checkpoint.countdown = 0x7FFFFFFF;
    mission_checkpoint.internal_timer = 0;
    return 0x7FFFFFFF;
}

uint32 SaveIsPlayerVirginal(void)
{
    FUNCTION_MARKER(0x80093530, "SCUS_942.40");
    return player_checkpoint.weapon_kind == 0;
}

sint32 SavePlayerPreserve(void)
{
    FUNCTION_MARKER(0x80092590, "SCUS_942.40");
    GAME_OBJECT *player;
    OBJECT_PARAMETERS *params;
    uint32 energy, weapon, idx;
    sint16 level;
    params = player_actor->parameters;
    if ((sint16)params->health < 10)
        params->health = (uint16)10;
    player = player_actor;
    player_checkpoint.health = player->parameters->health;
    energy = player->parameters->capacity;
    weapon = player_weapon_kind;
    player_checkpoint.weapon_mask = player_weapon_mask;
    player_checkpoint.weapon_kind = weapon;
    player_checkpoint.energy = (uint16)energy;
    for (idx = 0; idx < 26; ++idx)
    {
        player_checkpoint.ammo[idx] = player_ammo[idx];
    }
    level = ((sint16)level_metadata.selected_level);
    mission_checkpoint.update_count = scene_update_clock;
    if (save_record.level != level)
    {
        save_record.level = (uint8)level;
        SaveReturnToSOL();
    }
    return 1;
}

void SaveInternalTimer(uint32 deadline)
{
    FUNCTION_MARKER(0x800923E8, "SCUS_942.40");
    mission_checkpoint.internal_timer = deadline;
}
