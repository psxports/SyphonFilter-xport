#include "game.h"

#include "object.h"

#include "events.h"
#include "sound.h"
#include "midi.h"
#include "park.h"

#include "player.h"
#include "audio.h"

#include "timer.h"
#include "camera.h"
#include "animation.h"
#include "emd.h"
#include "render.h"

static sint32 SoundProcessThreat(GAME_OBJECT *subject);

typedef struct
{
    uint32 state;
    uint16 event, actor_identity, track;
} XA_REQUEST;

static struct
{
    XA_REQUEST active;
    XA_REQUEST queued;
} xa_requests;

static const sint16 radio_tracks_subway[] = {
    0, 96, 97, 98, 99, 100, 0, 101, 102, 103, 104, 105, 106, 107, 108, 0, 0, 109, 110, 0, 0, 111, 0, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 0, 122, 0, 123, 124,
};

static const sint16 radio_tracks_park[] = {
    0, 62, 63, 64, 65, 0, 66, 67, 68, 69, 70, 0, 71, 72, 73, 0, 74, 75, 76, 0, 0, 0, 0, 77, 0, 78, 79,
};

static const sint16 radio_tracks_museum[] = {
    79,
    43,
    44,
    45,
    46,
    0,
    0,
    0,
    0,
    0,
    0,
    47,
    48,
    49,
};

static const sint16 radio_tracks_baseext[] = {
    57, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42,
};

static const sint16 radio_tracks_church[] = {
    42,
    12,
    13,
    14,
    15,
    0,
    16,
};

static const sint16 radio_tracks_catacomb[] = {
    16,
    0,
};

static const sint16 radio_tracks_whouse[] = {
    4,
    125,
    0,
    126,
    127,
};

static const sint16 radio_tracks_inwhouse[] = {
    0,
    133,
    134,
};

static const sint16 radio_tracks_cave[] = {
    136,
    0,
    0,
    0,
    0,
    5,
    6,
    7,
    8,
    0,
    9,
    10,
    11,
};

static const sint16 radio_tracks_silo[] = {
    11,
    80,
    81,
};

typedef struct
{
    const sint16 *tracks;
    uint32 count;
} RADIO_TRACK_GROUPS;

static const RADIO_TRACK_GROUPS radio_track_groups[] = {
    {radio_tracks_subway,   sizeof(radio_tracks_subway) / sizeof(radio_tracks_subway[0])    },
    {radio_tracks_park,     sizeof(radio_tracks_park) / sizeof(radio_tracks_park[0])        },
    {radio_tracks_museum,   sizeof(radio_tracks_museum) / sizeof(radio_tracks_museum[0])    },
    {radio_tracks_baseext,  sizeof(radio_tracks_baseext) / sizeof(radio_tracks_baseext[0])  },
    {radio_tracks_church,   sizeof(radio_tracks_church) / sizeof(radio_tracks_church[0])    },
    {radio_tracks_catacomb, sizeof(radio_tracks_catacomb) / sizeof(radio_tracks_catacomb[0])},
    {radio_tracks_whouse,   sizeof(radio_tracks_whouse) / sizeof(radio_tracks_whouse[0])    },
    {radio_tracks_inwhouse, sizeof(radio_tracks_inwhouse) / sizeof(radio_tracks_inwhouse[0])},
    {radio_tracks_cave,     sizeof(radio_tracks_cave) / sizeof(radio_tracks_cave[0])        },
    {radio_tracks_silo,     sizeof(radio_tracks_silo) / sizeof(radio_tracks_silo[0])        },
};

static sint32 dequeue(void);
static sint32 cycle(sint32 unused);

static sint32 spatial(SOUND_BANK *bank, sint16 idx);

static sint32 radio_track_for_group(uint32 group)
{
    FUNCTION_MARKER(0x8006C874, "SCUS_942.40");
    const RADIO_TRACK_GROUPS *level_tracks;
    switch (((sint16)level_metadata.selected_level))
    {
        case 0:
        case 1:
        case 2:
            level_tracks = &radio_track_groups[0];
            break;
        case 3:
        case 4:
            level_tracks = &radio_track_groups[1];
            break;
        case 5:
        case 6:
            level_tracks = &radio_track_groups[2];
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            level_tracks = &radio_track_groups[3];
            break;
        case 11:
        case 12:
            level_tracks = &radio_track_groups[4];
            break;
        case 13:
            level_tracks = &radio_track_groups[5];
            break;
        case 14:
        case 15:
            level_tracks = &radio_track_groups[6];
            break;
        case 16:
            level_tracks = &radio_track_groups[7];
            break;
        case 17:
        case 18:
            level_tracks = &radio_track_groups[8];
            break;
        case 19:
            level_tracks = &radio_track_groups[9];
            break;
        default:
            return 177;
    }
    XASSERT(group < level_tracks->count);
    if (group >= level_tracks->count)
    {
        DEBUG_OUTPUT(fputs("SF: radio group exceeds native level table\n", stderr));
        abort();
    }
    return level_tracks->tracks[group];
}

uint32 radio_group_uses_track(uint32 track, uint32 group)
{
    FUNCTION_MARKER(0x8006C9A0, "SCUS_942.40");
    return radio_track_for_group(group) == track;
}

sint32 pickup_play_delayed_sound(void)
{
    VEC4 pos;
    FUNCTION_MARKER(0x8008CF34, "SCUS_942.40");
    pos = player_actor->movement->translation.cur[0];
    return SysPlaySong(1, 20, 0, &pos.xyz);
}

const TIMER_CALLBACK pickup_delayed_sound_timer = {
    .kind = TIMER_CALLBACK_SINT32,
    .function.sint32_function = pickup_play_delayed_sound,
};

uintptr pickup_play_sound_and_schedule(uint32 event)
{
    VEC4 pos;
    uint32 sound = 42, played_sound;
    FUNCTION_MARKER(0x80090CDC, "SCUS_942.40");
    pos = player_actor->movement->translation.cur[0];
    if (event != 36)
    {
        if ((uint32)level_metadata.selected_level - 5 < 2 || (uint32)level_metadata.selected_level - 7 < 2)
            sound = 43;
    }
    played_sound = SysPlaySong(2, sound, 0, &pos.xyz);
    return SysExeTickQueueTimer(&pickup_delayed_sound_timer, 8, 0, played_sound);
}

OBJECT_SOUND_QUEUE object_sound_queues[OBJECT_SOUND_QUEUE_COUNT];
uint8 object_loop_sound_suppressed;

OBJECT_SOUND_TRACKING object_sound_tracking;
SOUND_EXCITEMENT_STATE sound_excitement;
uint32 footstep_effect_mode;
static uint8 footstep_sounds[FOOTSTEP_MATERIAL_COUNT];

static const struct
{
    sint8 weight[5];
    sint8 base[5];
    sint8 shooting;
} sound_threat_tuning = {
    {10, 6, 6,  6,  10},
    {0,  1, 25, 25, 75},
    25
};

static void object_sound_queue_tick(OBJECT_SOUND_QUEUE *queue);

static const TIMER_CALLBACK object_sound_queue_timer = {.kind = TIMER_CALLBACK_OBJECT_SOUND, .function.object_sound = object_sound_queue_tick};

sint32 object_sound_queue_reset(OBJECT_SOUND_QUEUE *queue)
{
    FUNCTION_MARKER(0x80029E48, "SCUS_942.40");
    sint32 idx;
    queue->count = 0;
    for (idx = 11; idx >= 0; --idx)
    {
        queue->actor_ids[idx] = 0xFFFFFFFF;
    }
    return -1;
}

uintptr object_sound_queue_add(OBJECT_SOUND_QUEUE *queue, uint32 channel, uint32 sound, GAME_OBJECT *actor)
{
    uint32 count;
    sint32 actor_id;
    FUNCTION_MARKER(0x80029F74, "SCUS_942.40");
    count = queue->count;
    queue->channel = channel;
    queue->sound = sound;
    if (count != 12)
    {
        actor_id = actor->identity;
        queue->actor_ids[count] = actor_id;
        count = queue->count + 1;
        queue->count = count;
        return SysExeTickQueueTimer(&object_sound_queue_timer, 1, (uintptr)queue, count);
    }
    return 12;
}

sint32 object_sound_queue_remove(OBJECT_SOUND_QUEUE *queue, sint32 channel, sint32 unused, GAME_OBJECT *actor)
{
    uint32 count, idx = 0, moved_id;
    uint32 *scan, *src, *dst;
    sint32 target_id;
    FUNCTION_MARKER(0x80029FD4, "SCUS_942.40");
    count = queue->count - 1;
    queue->count = count;
    if ((sint32)count < 0)
        queue->count = 0;
    count = queue->count;
    if ((sint32)count > 0)
    {
        target_id = actor->identity;
        scan = queue->actor_ids;
        while ((sint32)idx < (sint32)count)
        {
            if (*scan == (uint32)target_id)
                break;
            ++idx;
            ++scan;
        }
    }
    if ((sint32)idx < (sint32)count)
    {
        src = &queue->actor_ids[idx + 1];
        dst = &queue->actor_ids[idx];
        do
        {
            ++idx;
            moved_id = *src;
            ++src;
            *dst = moved_id;
            ++dst;
        } while ((sint32)idx < (sint32)count);
    }
    queue->actor_ids[count] = 0xFFFFFFFF;
    if ((actor->flags[1] & 127u) != 0)
        return object_sound_stop(channel, actor);
    return 0;
}

static void object_sound_queue_tick(OBJECT_SOUND_QUEUE *queue)
{
    FUNCTION_MARKER(0x8002A0A4, "SCUS_942.40");
    if (queue->count)
    {
        VEC4 listener;
        VEC4 sound_pos;
        sint32 count;
        sint32 idx;
        listener = player_actor->movement->translation.cur[0];
        count = queue->count;
        for (idx = 0; idx < count; ++idx)
        {
            uint32 actor_id = queue->actor_ids[idx];
            LEVEL_OBJECT_TABLE objects = level_object_table();
            GAME_OBJECT *actor = level_object_from(objects, actor_id)->actor;
            LEVEL_OBJECT_DESCRIPTOR *object = level_object_from(objects, (uint32)(sint32)(sint16)actor_id);
            uint32 distance;
            sound_pos.u[0] = object->frame.world.t[0];
            sound_pos.u[1] = object->frame.world.t[1];
            sound_pos.u[2] = object->frame.world.t[2];
            EGSGeometry_GetFuzzyXZDistancePoint2Point(&listener.xyz, &sound_pos.xyz, &distance);
            if (actor->flags[0] & 0x40 && (sint32)distance < 960 && !(actor->flags[1] & 0x7F))
            {
                object_sound_start(((sint32)queue->channel), queue->sound, actor);
            }
            if ((sint32)distance >= 961 && actor->flags[1] & 0x7F)
            {
                object_sound_stop(((sint32)queue->channel), actor);
            }
        }
        SysExeTickQueueTimer(&object_sound_queue_timer, 5, (uintptr)queue, 0);
    }
}

sint32 object_sound_start(sint32 channel, uint32 sound, GAME_OBJECT *actor)
{
    uint32 sound_idx;
    FUNCTION_MARKER(0x80029EF4, "SCUS_942.40");
    sound_idx = SysPlaySong(channel, sound, actor, 0);
    sound_idx &= 0x7F;
    actor->flags[1] = (uint8)(actor->flags[1] & 0x80 | sound_idx);
    return (sint32)sound_idx;
}

sint32 object_sound_stop(sint32 channel, GAME_OBJECT *actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x80029F34, "SCUS_942.40");
    SysStopSong(channel, actor->flags[1] & 0x7F);
    flags = actor->flags[1] & 0x80;
    actor->flags[1] = (uint8)flags;
    return (sint32)flags;
}

uintptr object_sound_queue_loop(GAME_OBJECT *actor)
{
    uint32 suppressed;
    FUNCTION_MARKER(0x8002AF78, "SCUS_942.40");
    suppressed = object_loop_sound_suppressed;
    if (suppressed == 0)
        return object_sound_queue_add(&object_sound_queues[OBJECT_SOUND_GENERAL], 2, 29, actor);
    return suppressed;
}

sint32 LevelGameOver(GAME_OBJECT *actor)
{
    uint32 status;
    FUNCTION_MARKER(0x8002AFB4, "SCUS_942.40");
    status = object_loop_sound_suppressed;
    if (!status)
        status = object_sound_queue_remove(&object_sound_queues[OBJECT_SOUND_GENERAL], 2, 29, actor);
    return (sint32)status;
}

sint32 iSndCalcVolPan(sint32 channel, uint32 sound, GAME_OBJECT *actor, const VEC3 *pos, sint16 *out_volume, sint16 *out_pan)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    ANIMATION *model;
    FRAME *camera_frame;
    uint32 scaled_pan, volume, pan, abi_result;
    VEC3 sound_pos, camera_pos, t;
    sint32 distance, base_volume, range;
    sint32 spatial = pos != NULL;
    FUNCTION_MARKER(0x8006B90C, "SCUS_942.40");
    if (actor)
    {
        if (actor->identity != (sint32)player_actor_index)
            spatial = 1;
    }
    if (!spatial)
    {
        volume = 0xFFFF;
        pan = 0xFFFF;
        abi_result = 4;
        if (channel == 4)
        {
            volume = audio_mix.user_volume[AUDIO_BUS_VOICE];
            abi_result = volume << 24;
            volume = (sint32)(sint8)volume;
        }
        *out_volume = (sint16)(uint16)volume;
        *out_pan = (sint16)(uint16)pan;
        return (sint32)abi_result;
    }
    if (actor)
    {
        model = actor->animation;
        if (!model)
        {
            object = level_object_at(actor->identity);
            sound_pos.v[0] = object->frame.world.t[0];
            sound_pos.v[1] = object->frame.world.t[1];
            sound_pos.v[2] = object->frame.world.t[2];
        }
        else
        {
            sound_pos.v[0] = model->frame->world.t[0];
            sound_pos.v[1] = actor->animation->frame->world.t[1];
            sound_pos.v[2] = actor->animation->frame->world.t[2];
            sound_pos.v[1] = 0 - (uint32)sound_pos.v[1];
        }
    }
    else
    {
        sound_pos.v[0] = pos->u[0];
        sound_pos.v[1] = pos->u[1];
        sound_pos.v[2] = pos->u[2];
    }
    camera_pos.v[0] = game_camera.view->frame->world.t[0];
    camera_pos.v[1] = game_camera.view->frame->world.t[1];
    camera_pos.v[2] = game_camera.view->frame->world.t[2];
    camera_pos.v[1] = 0 - (uint32)camera_pos.v[1];
    EGSGeometryINT_GetDistancePointToPoint(&camera_pos, &sound_pos, &distance);
    if (channel == 4)
        base_volume = 127;
    else
        base_volume = GetSoundVol(sound_channels[channel], (sint16)sound, -1);
    distance = (uint32)distance - 640;
    if (distance < 0)
        distance = 0;
    if (channel == 2 && sound - 29 < 4 && ((sint16)level_metadata.selected_level) != 18)
        range = 1600;
    else if (channel == 1 && sound - 38 < 4 && ((sint16)level_metadata.selected_level) == 0)
        range = 1600;
    else if (channel == 0 && sound == 11)
        range = 1600;
    else
        range = channel == 4 ? 1920 : 3840;
    volume = (uint32)base_volume - (uint32)((sint32)((uint32)(sint32)(sint16)base_volume * (uint32)distance) / range);
    if ((sint16)volume <= 0)
        volume = channel == 0 && sound < 2 ? 30 : 0;
    camera_frame = game_camera.view->frame;
    frame_transform_point(&sound_pos, NULL, &camera_frame->world, &t);
    scaled_pan = (uint32)ratan2(t.v[0], t.v[2]) * 360;
    if ((sint32)scaled_pan < 0)
        pan = 0 - (uint32)((sint32)(0 - scaled_pan) >> 12);
    else
        pan = scaled_pan >> 12;
    abi_result = pan << 16;
    if ((sint16)pan < 0)
        pan += 360;
    *out_volume = (sint16)(uint16)volume;
    *out_pan = (sint16)(uint16)pan;
    return (sint32)abi_result;
}

uint32 SysSoundIsXAQueued(void)
{
    FUNCTION_MARKER(0x8006CB3C, "SCUS_942.40");
    return xa_requests.queued.state == 0xFFFFFFFD;
}

sint32 SysPlayXA(uint32 track, GAME_OBJECT *actor, sint32 allow_wait)
{
    sint32 result;
    FUNCTION_MARKER(0x8006C620, "SCUS_942.40");
    if ((uint8)StreamLock() == 0)
    {
        result = GetXAPos();
        if (result == 0)
        {
            if (allow_wait == 0)
                return -2;
            xa_requests.active.state = 0xFFFFFFFE;
            xa_requests.active.track = (uint16)track;
            xa_requests.active.event = 0xFFFF;
            xa_requests.active.actor_identity = 0xFFFF;
            if (actor != 0)
                xa_requests.active.actor_identity = actor->identity;
            return EGSDisplayQueueInterrupt(&iSndXACB_timer, 5, 0xE0C00000);
        }
        if (allow_wait == 0)
            return result;
    }
    {
        sint16 volume;
        sint16 pan;
        sint32 ducking_mode = 1;
        uint16 actor_id = 0xFFFF;
        iSndCalcVolPan(4, 0xFFFFFFFF, actor, 0, &volume, &pan);
        if (actor != 0)
        {
            ducking_mode = actor->identity == ((sint32)player_actor_index);
        }
        if (PlayXADirect(menu_xa, (sint16)track, volume, pan, 1, 1, ducking_mode) == 0)
            return -1;
        xa_requests.active.state = 0xFFFFFFFF;
        xa_requests.active.track = (uint16)track;
        xa_requests.active.event = 0xFFFF;
        if (actor != 0)
            actor_id = actor->identity;
        xa_requests.active.actor_identity = actor_id;
        if ((sint32)xa_requests.queued.state == -4)
        {
            uint16 event;
            uint16 saved_actor_id;
            xa_requests.queued.state = 0xFFFFFFFF;
            event = xa_requests.queued.event;
            saved_actor_id = xa_requests.queued.actor_identity;
            xa_requests.queued.track = 0xFFFF;
            xa_requests.queued.event = 0xFFFF;
            xa_requests.queued.actor_identity = 0xFFFF;
            xa_requests.active.event = event;
            xa_requests.active.actor_identity = saved_actor_id;
        }
    }
    return EGSDisplayQueueInterrupt(&iSndXACB_timer, 5, 0xE0C00000);
}

sint32 voice_reset(void)
{
    FUNCTION_MARKER(0x8006C824, "SCUS_942.40");
    xa_requests.active.state = 0xFFFFFFFF;
    xa_requests.active.track = 0xFFFF;
    xa_requests.active.event = 0xFFFF;
    xa_requests.active.actor_identity = 0xFFFF;
    xa_requests.queued.state = 0xFFFFFFFF;
    xa_requests.queued.track = 0xFFFF;
    xa_requests.queued.event = 0xFFFF;
    xa_requests.queued.actor_identity = 0xFFFF;
    return -1;
}

static sint32 iSndXACB(void)
{
    sint32 actor_id;
    FUNCTION_MARKER(0x8006C440, "SCUS_942.40");
    if ((sint32)xa_requests.active.state == -1)
    {
        if (GetXAPos() == 0)
        {
            sint32 event = (sint16)xa_requests.active.event;
            if (event != -1)
            {
                actor_id = (sint16)xa_requests.active.actor_identity;
                if (actor_id != -1)
                    SysPostMessage((uint8)event, 4, 0xFFFF, actor_id, 0, 0, 0, 0);
            }
            UnprepareXA();
            UnpauseTerrainStream();
            xa_requests.active.event = 0xFFFF;
            xa_requests.active.actor_identity = 0xFFFF;
            xa_requests.active.track = 0xFFFF;
            return -1;
        }
        actor_id = (sint16)xa_requests.active.actor_identity;
        if (actor_id != -1 && (sint16)xa_requests.active.track != -1)
        {
            sint16 volume;
            sint16 pan;
            LEVEL_OBJECT_TABLE actors = level_object_table();
            GAME_OBJECT *actor = level_object_from(actors, actor_id)->actor;
            iSndCalcVolPan(4, 0xFFFFFFFF, actor, 0, &volume, &pan);
            xa_volume(menu_xa, (sint32)((sint16)xa_requests.active.track), volume, pan);
        }
        xa_requests.active.state = 0xFFFFFFFF;
        return EGSDisplayQueueInterrupt(&iSndXACB_timer, 1, 0xE0C00000);
    }
    if ((sint32)xa_requests.active.state == -2)
    {
        GAME_OBJECT *actor = NULL;
        actor_id = (sint16)xa_requests.active.actor_identity;
        if (actor_id != -1)
        {
            LEVEL_OBJECT_TABLE actors = level_object_table();
            actor = level_object_from(actors, actor_id)->actor;
        }
        return SysPlayXA((uint32)(sint16)xa_requests.active.track, actor, 1);
    }
    return -2;
}

sint32 SysStopXA(void)
{
    FUNCTION_MARKER(0x8006C7CC, "SCUS_942.40");
    StopXA();
    UnprepareXA();
    UnpauseTerrainStream();
    xa_requests.active.state = 0xFFFFFFFF;
    xa_requests.active.track = 0xFFFF;
    xa_requests.active.event = 0xFFFF;
    xa_requests.active.actor_identity = 0xFFFF;
    return -1;
}

sint32 SysSoundPlayQueuedXA(sint32 event, sint32 actor_id)
{
    LEVEL_OBJECT_DESCRIPTOR *object;
    sint32 track;
    FUNCTION_MARKER(0x8006CA74, "SCUS_942.40");
    if ((sint32)xa_requests.queued.state != -3)
    {
        if (event != -1)
            SysPostMessage((uint8)event, 4, 65535, actor_id, 0, 0, 0, 0);
        xa_requests.queued.event = 0xFFFF;
        xa_requests.queued.actor_identity = 0xFFFF;
        return 0;
    }
    track = (sint16)xa_requests.queued.track;
    xa_requests.queued.state = 0xFFFFFFFC;
    object = level_object_at(actor_id);
    xa_requests.queued.event = (uint16)event;
    xa_requests.queued.actor_identity = (uint16)actor_id;
    SysPlayXA(track, object->actor, 1);
    return 1;
}

sint32 voice_cancel(sint32 group)
{
    static const sint16 ranges[12][2] = {
        {386, 475},
        {386, 475},
        {316, 381},
        {206, 217},
        {277, 296},
        {244, 276},
        {137, 149},
        {234, 243},
        {218, 233},
        {297, 315},
        {482, 495},
        {476, 481},
    };
    sint32 min_track = 0, max_track = 0, status, track;
    FUNCTION_MARKER(0x8006C328, "SCUS_942.40");
    if ((uint32)group < 12)
    {
        min_track = ranges[group][0];
        max_track = ranges[group][1];
    }
    status = GetXAPos();
    if (!status)
        return status;
    track = (sint16)xa_requests.active.track;
    status = max_track < track;
    if (track >= min_track && track <= max_track)
        return SysStopXA();
    return status;
}

static sint32 dequeue(void)
{
    FUNCTION_MARKER(0x8006C5F0, "SCUS_942.40");
    xa_requests.queued.state = 0xFFFFFFFF;
    xa_requests.queued.track = 0xFFFF;
    xa_requests.queued.event = 0xFFFF;
    xa_requests.queued.actor_identity = 0xFFFF;
    return -1;
}

uint32 SysSoundQueueXA(sint32 mapping_mode, sint32 group_or_track)
{
    FUNCTION_MARKER(0x8006C9D4, "SCUS_942.40");
    if (mapping_mode == -1)
        xa_requests.queued.track = (uint16)group_or_track;
    else
        xa_requests.queued.track = (uint16)radio_track_for_group(group_or_track);
    xa_requests.queued.state = 0xFFFFFFFD;
    xa_requests.queued.event = 0xFFFF;
    xa_requests.queued.actor_identity = 0xFFFF;
    return EGSDisplayQueueInterrupt(&voice_dequeue_timer, 100, 0);
}

const TIMER_CALLBACK iSndXACB_timer = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = iSndXACB};

const TIMER_CALLBACK voice_dequeue_timer = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = dequeue};

sint32 SysPlaySong(sint32 channel, uint32 sound, GAME_OBJECT *actor, const VEC3 *pos)
{
    sint16 volume, pan;
    SOUND_BANK **bank_slot;
    uint32 count, idx;
    OBJECT_SOUND_FOLLOW *slot;
    sint32 sound_idx;
    FUNCTION_MARKER(0x8006BC98, "SCUS_942.40");
    if (channel == 3)
    {
        PlayMusicUnderscoreVolPan(sound_channels[3], (sint16)sound, -2, -2);
        return -1;
    }
    iSndCalcVolPan(channel, sound, actor, pos, &volume, &pan);
    bank_slot = &sound_channels[channel];
    sound_idx = PlaySoundVolPan((*bank_slot), (sint16)sound, volume, pan);
    if ((sint16)sound_idx == -1)
        sound_idx = sound;
    if (actor && spatial((*bank_slot), (sint16)sound_idx))
    {
        for (idx = 0; idx < OBJECT_SOUND_FOLLOW_COUNT; ++idx)
        {
            slot = &object_sound_tracking.sounds[idx];
            if (slot->channel == -1)
            {
                count = object_sound_tracking.count;
                slot->channel = channel;
                slot->sound = (sint16)sound_idx;
                slot->actor = actor;
                object_sound_tracking.count = count + 1;
                break;
            }
        }
    }
    return (sint16)sound_idx;
}

sint32 SysStopSong(sint32 channel, sint32 sound_idx)
{
    SOUND_BANK **bank_slot;
    uint32 count, idx;
    OBJECT_SOUND_FOLLOW *slot;
    FUNCTION_MARKER(0x8006BE10, "SCUS_942.40");
    if (channel == 3)
        return music_clear(3);
    bank_slot = &sound_channels[channel];
    if (!*bank_slot)
        return 0;
    StopSound((*bank_slot), (sint16)sound_idx);
    if (!spatial((*bank_slot), (sint16)sound_idx))
        return 0;
    for (idx = 0; idx < OBJECT_SOUND_FOLLOW_COUNT; ++idx)
    {
        slot = &object_sound_tracking.sounds[idx];
        if (slot->channel == channel && slot->sound == sound_idx)
        {
            count = object_sound_tracking.count;
            slot->channel = -1;
            slot->sound = -1;
            slot->actor = NULL;
            object_sound_tracking.count = count - 1;
            return -1;
        }
    }
    return 0;
}

sint32 SysStopAllSongs(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x8006BF1C, "SCUS_942.40");
    if (!sound_banks_loaded)
        return 0;
    for (idx = 0; idx < 6; ++idx)
    {
        if (idx == 3)
            StopMusicUnderscore();
        else if (idx != 4)
            StopAllSoundsInBlock(sound_channels[idx]);
    }
    for (idx = 0; idx < OBJECT_SOUND_FOLLOW_COUNT; ++idx)
    {
        object_sound_tracking.sounds[idx].channel = -1;
        object_sound_tracking.sounds[idx].sound = -1;
        object_sound_tracking.sounds[idx].actor = NULL;
    }
    object_sound_tracking.count = 0;
    return 0;
}

void SysSetSongVolPan(sint32 channel, uint32 sound, GAME_OBJECT *actor, sint32 volume_override, sint16 pan_override)
{
    sint16 volume;
    sint16 pan;
    SOUND_BANK **bank_slot = &sound_channels[channel];
    SOUND_BANK *bank;
    FUNCTION_MARKER(0x8006BFF0, "SCUS_942.40");
    iSndCalcVolPan(channel, sound, actor, NULL, &volume, &pan);
    if (volume_override != -1)
        volume = (sint16)volume_override;
    if (pan != -1)
        pan = pan_override;
    bank = (*bank_slot);
    SetSoundPan(bank, (sint16)sound, pan, 0, 0);
    bank = (*bank_slot);
    SetSoundVol(bank, (sint16)sound, volume, 0, 0);
}

intptr SysPlayWpnSnd(sint32 channel, sint32 sound, GAME_OBJECT *actor, sint32 variant)
{
    uint32 sound_idx = sound + (uint32)variant;
    SOUND_BANK **slot = &sound_channels[channel];
    SOUND_BANK *bank;
    sint16 idx = (sint16)sound_idx, base_note;
    sint32 random, result;
    FUNCTION_MARKER(0x8006CE48, "SCUS_942.40");
    bank = (*slot);
    base_note = (sint16)GetSoundNote(bank, idx, -1);
    random = randPSX();
    bank = (*slot);
    SetSoundNote(bank, idx, ((sint16)((uint32)(sint32)base_note + (uint32)(random % 3) - 1)), 0, 0);
    result = SysPlaySong(channel, sound_idx, actor, NULL);
    bank = (*slot);
    return sound_restore(bank, idx, result);
}

sint32 sound_tick(GAME_OBJECT *actor)
{
    uint32 interval;
    FUNCTION_MARKER(0x8006D610, "SCUS_942.40");
    SoundProcessThreat(actor);
    if (object_sound_tracking.count != 0)
    {
        uint32 idx;
        for (idx = 0; idx < OBJECT_SOUND_FOLLOW_COUNT; ++idx)
        {
            OBJECT_SOUND_FOLLOW *slot = &object_sound_tracking.sounds[idx];
            sint32 channel = slot->channel;
            if (channel != -1)
            {
                SysSetSongVolPan(channel, slot->sound, slot->actor, -1, -1);
            }
        }
    }
    interval = sound_excitement.interval;
    if (interval != 0xFFFFFFFF)
    {
        if (interval < game_update_clock - sound_excitement.start_tick)
            return cycle((sint32)interval);
        return 0;
    }
    return -1;
}

static sint32 SoundProcessThreat(GAME_OBJECT *subject)
{
    VEC3 pos;
    uint32 distances[6];
    uint32 distance_count = 0;
    sint32 nearest = 21312;
    sint32 max_threat = 0;
    FRAME *subject_frame;
    sint32 actor_id = -1;
    uint32 slot_idx;
    sint32 base_level = 0;
    uint32 proximity = 0;
    FUNCTION_MARKER(0x8006CFBC, "SCUS_942.40");
    subject_frame = subject->animation->frame;
    pos.u[0] = subject_frame->world.t[0];
    npc_slot_cursor.next = (uint16)0;
    pos.u[1] = subject_frame->world.t[1];
    pos.u[2] = subject_frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    for (slot_idx = 0; slot_idx < 6; ++slot_idx)
    {
        actor_id = npc_movement_slots[slot_idx].identity;
        if (actor_id >= 0)
        {
            npc_slot_cursor.next = ((uint16)(slot_idx + 1));
            break;
        }
    }
    while (actor_id >= 0)
    {
        VEC3 npc_pos;
        LEVEL_OBJECT_TABLE actors = level_object_table();
        GAME_OBJECT *npc = level_object_from(actors, actor_id)->actor;
        sint32 threat;
        FRAME *npc_frame = npc->animation->frame;
        npc_pos.u[0] = npc_frame->world.t[0];
        npc_pos.u[1] = npc_frame->world.t[1];
        npc_pos.u[2] = npc_frame->world.t[2];
        npc_pos.u[1] = 0 - npc_pos.u[1];
        threat = npc->target->threat & 0xFFFF3FFF;
        if ((npc->state->flags & 2) != 0)
            threat = 2744;
        if (max_threat < threat)
            max_threat = threat;
        if (threat > 0)
        {
            if ((sint16)npc->parameters->health > 0)
            {
                uint32 distance;
                EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &npc_pos, &distance);
                if ((sint32)distance < nearest)
                {
                    nearest = distance;
                    if (distance_count != 0)
                        distances[distance_count] = distances[0];
                    distances[0] = distance;
                }
                else
                    distances[distance_count] = distance;
                if (distance_count < 5)
                    ++distance_count;
            }
        }
        {
            sint32 cursor = (sint16)npc_slot_cursor.next;
            actor_id = -1;
            while (cursor < 6)
            {
                actor_id = npc_movement_slots[(uint32)cursor].identity;
                if (actor_id >= 0)
                {
                    npc_slot_cursor.next = (uint16)((uint16)(cursor + 1));
                    break;
                }
                ++cursor;
            }
        }
    }
    if (max_threat == 0)
        base_level = sound_threat_tuning.base[0];
    else if (max_threat == 1)
        base_level = sound_threat_tuning.base[1];
    else if (max_threat - 1351u < 0x571)
        base_level = sound_threat_tuning.base[2];
    else if (max_threat - 2744u < 0x548)
        base_level = sound_threat_tuning.base[3];
    else if (max_threat == 4096)
        base_level = sound_threat_tuning.base[4];
    if (distance_count != 0)
    {
        sint32 divisor = sound_threat_tuning.weight[4];
        uint32 idx;
        for (idx = 0; idx < distance_count; ++idx)
        {
            sint32 proximity_step = (sint32)(3200 - distances[idx]) >> 5;
            sint32 falloff;
            sint32 weighted_falloff;
            if (divisor == 0)
                xport_mips_break(7);
            falloff = proximity_step / divisor;
            if (falloff < 0)
                falloff = 0;
            weighted_falloff = (uint32)(sint32)sound_threat_tuning.weight[idx] * (uint32)falloff;
            if (divisor == -1 && weighted_falloff == (sint32)0x80000000)
                xport_mips_break(6);
            proximity += (uint32)(weighted_falloff / divisor);
        }
    }
    {
        sint32 excitement = base_level + proximity + sound_excitement.bias;
        if (sound_excitement.shooting != 0)
            excitement = (uint32)excitement + (uint32)(sint32)sound_threat_tuning.shooting;
        if (excitement >= 101)
            excitement = 100;
        else if (excitement <= 0)
            excitement = 1;
        return SysUpdateMusicExciteLevel(excitement);
    }
}

static sint32 cycle(sint32 unused)
{
    uint8 stop_next;
    sint32 random;
    sint32 interval;
    uint32 tick;
    uint32 next_stop;
    FUNCTION_MARKER(0x8006D408, "SCUS_942.40");
    stop_next = sound_excitement.stop_next;
    random = randPSX();
    interval = (stop_next != 0 ? random % 360 : random % 40) + (sound_excitement.stop_next != 0 ? 180 : 60);
    if (sound_excitement.stop_next == 1)
    {
        SysStopSong(((sint32)sound_excitement.channel), ((sint32)sound_excitement.sound));
    }
    else
    {
        if (((sint16)level_metadata.selected_level) == 3 && scene_update_clock >= 151)
        {
            render_frame.fog_flash_pending = 1;
            randPSX();
            random = randPSX();
            EGSDisplayQueueInterrupt(&SysSoundSetChaseExciteLevel_timer, random % 40 + 2, 0);
        }
        else
        {
            SysPlaySong(((sint32)sound_excitement.channel), sound_excitement.sound, 0, 0);
        }
        random = randPSX();
        if (random % 10 >= 6)
        {
            random = randPSX();
            sound_excitement.stop_next = 1;
            interval = random % 20 + 5;
        }
    }
    tick = game_update_clock;
    stop_next = sound_excitement.stop_next;
    sound_excitement.interval = interval;
    next_stop = stop_next ^ 1;
    sound_excitement.start_tick = tick;
    sound_excitement.stop_next = (uint8)next_stop;
    return (sint32)next_stop;
}

static sint32 SysSoundSetChaseExciteLevel(void)
{
    FUNCTION_MARKER(0x8006D3C8, "SCUS_942.40");
    return SysPlaySong(((sint32)sound_excitement.channel), sound_excitement.sound, 0, 0);
}

uint32 SysSoundPlayPeriodicSong(uint32 channel, uint32 sound)
{
    uint32 tick;
    FUNCTION_MARKER(0x8006D6E0, "SCUS_942.40");
    tick = game_update_clock;
    sound_excitement.channel = channel;
    sound_excitement.sound = sound;
    sound_excitement.stop_next = 0;
    sound_excitement.interval = 60;
    sound_excitement.start_tick = tick;
    return 60;
}

static void iSndExciteShootCB(void)
{
    FUNCTION_MARKER(0x8006D37C, "SCUS_942.40");
    sound_excitement.shooting = 0;
}

sint32 SysSoundSetShootingExciteLevel(void)
{
    FUNCTION_MARKER(0x8006D388, "SCUS_942.40");
    sound_excitement.shooting = 1;
    return EGSDisplayQueueInterrupt(&iSndExciteShootCB_timer, 10, 0);
}

sint32 sound_pause(uint8 paused)
{
    FUNCTION_MARKER(0x8006C12C, "SCUS_942.40");
    if (sound_excitement.interval != 0xFFFFFFFF)
    {
        SysStopSong(((sint32)sound_excitement.channel), ((sint32)sound_excitement.sound));
    }
    PauseMusicUnderscore(paused);
    return PauseAllLoops(paused);
}

void sound_set_offset(uint32 bias)
{
    FUNCTION_MARKER(0x8006D3BC, "SCUS_942.40");
    sound_excitement.bias = bias;
}

const TIMER_CALLBACK iSndExciteShootCB_timer = {.kind = TIMER_CALLBACK_VOID, .function.void_function = iSndExciteShootCB};

const TIMER_CALLBACK SysSoundSetChaseExciteLevel_timer = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = SysSoundSetChaseExciteLevel};

sint32 door_audio_start(GAME_OBJECT *actor)
{
    uint32 sound;
    FUNCTION_MARKER(0x8008E3F0, "SCUS_942.40");
    if (actor->flags[0] & 64)
    {
        if (actor->flags[1] & 128)
        {
            if (((sint16)level_metadata.selected_level) == 8)
            {
                SysPlaySong(0, 19, actor, 0);
                sound = 21;
            }
            else
            {
                SysPlaySong(0, 8, actor, 0);
                sound = 9;
            }
        }
        else if (((sint16)level_metadata.selected_level) == 8)
        {
            SysPlaySong(0, 30, actor, 0);
            sound = 21;
        }
        else
        {
            SysPlaySong(0, 27, actor, 0);
            sound = 28;
        }
    }
    else if (actor->flags[1] & 128)
        sound = ((sint16)level_metadata.selected_level) == 5 ? 27 : 19;
    else
        sound = 30;
    return SysPlaySong(0, sound, actor, 0);
}

sint32 door_audio_stop(GAME_OBJECT *actor)
{
    uint32 sound;
    FUNCTION_MARKER(0x8008E51C, "SCUS_942.40");
    if (!(actor->flags[0] & 64))
        return 0;
    if (actor->flags[1] & 128)
    {
        if (((sint16)level_metadata.selected_level) == 8)
            return SysStopSong(0, 21);
        SysStopSong(0, 9);
        sound = 6;
    }
    else
    {
        if (((sint16)level_metadata.selected_level) == 8)
            return SysStopSong(0, 21);
        SysStopSong(0, 28);
        sound = 29;
    }
    return SysPlaySong(0, sound, actor, 0);
}

sint32 WeaponPlayReloadSndCASAnimCB(sint16 actor_id, sint32 unused, sint32 suppressed)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *object;
    GAME_OBJECT *actor;
    uint32 weapon, weapon_flags;
    sint32 owner_id;
    FUNCTION_MARKER(0x80046468, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, actor_id)->actor;
    owner_id = actor->identity;
    if ((uint32)owner_id == player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        object = level_object_from(objects, owner_id);
        weapon = (uint8)object->flags;
        if (!weapon)
        {
            weapon_flags = object->flags & 0x3000;
            weapon = weapon_flags == 0x1000 ? 19 : weapon_flags == 0x2000 ? 20 : 0;
        }
    }
    if (weapon - 6 < 2)
    {
        if (suppressed)
            return 1;
        return SysPlaySong(1, 14, actor, NULL);
    }
    return SysPlaySong(1, 19, actor, NULL);
}

void SoundSetupFootsteps(void)
{
    sint32 level, material;
    uint32 sound;
    FUNCTION_MARKER(0x8006AFD8, "SCUS_942.40");
    level = ((sint16)level_metadata.selected_level);
    if ((uint32)level >= 21)
        return;
    switch (level)
    {
        case 3:
            sound = 52;
            break;
        case 7:
        case 9:
        case 10:
            sound = 55;
            break;
        case 14:
        case 15:
        case 17:
        case 18:
            sound = 40;
            break;
        default:
            sound = 43;
            break;
    }
    for (material = 25; material >= 0; --material)
    {
        footstep_sounds[material] = sound;
    }
    switch (level)
    {
        case 0:
        case 1:
        case 2:
        case 20:
            footstep_sounds[14] = 40;
            footstep_sounds[2] = 46;
            footstep_sounds[15] = 46;
            break;
        case 3:
            footstep_sounds[12] = 52;
            footstep_sounds[11] = 43;
            footstep_sounds[14] = 43;
            break;
        case 5:
        case 6:
            footstep_sounds[20] = 58;
            footstep_sounds[13] = 58;
            footstep_sounds[2] = 61;
            footstep_sounds[3] = 40;
            footstep_sounds[19] = 40;
            footstep_sounds[14] = 40;
            footstep_sounds[15] = 46;
            break;
        case 7:
        case 9:
        case 10:
            footstep_sounds[11] = 43;
            footstep_sounds[15] = 61;
            break;
        case 11:
        case 12:
        case 13:
            footstep_sounds[20] = 58;
            footstep_sounds[13] = 58;
            footstep_sounds[12] = 40;
            break;
        case 14:
        case 15:
            footstep_sounds[20] = 58;
            footstep_sounds[13] = 58;
            footstep_sounds[2] = 61;
            break;
        case 16:
            footstep_sounds[20] = 58;
            footstep_sounds[13] = 58;
            footstep_sounds[2] = 61;
            footstep_sounds[15] = 46;
            break;
        case 17:
        case 18:
            footstep_sounds[2] = 46;
            footstep_sounds[15] = 46;
            footstep_sounds[20] = 58;
            footstep_sounds[13] = 58;
            break;
        case 19:
            footstep_sounds[15] = 46;
            break;
    }
}

sint32 EGSDisplayRegisterFootprint(const MATRIX *matrix, const TEXTURE_RESOURCE *tex, const VEC3 *axis)
{
    VEC3 pos;
    FUNCTION_MARKER(0x800CD15C, "SCUS_942.40");
    pos.u[0] = matrix->t[0];
    pos.u[2] = matrix->t[2];
    pos.u[1] = 0 - ((uint32)matrix->t[1]);
    VEC3 n;
    n.u[0] = -matrix->m[0][2];
    n.u[1] = matrix->m[1][2];
    n.u[2] = -matrix->m[2][2];
    return EGSDisplayRegisterDamage(&pos, axis, &n, tex, NULL, 1);
}

static sint32 PlayerFootCB(sint16 actor_id, uint8 right)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 player_idx;
    GAME_OBJECT *actor;
    COLLISION_FACE *contact;
    uint32 material;
    uint32 sound;
    FRAME *foot;
    VEC4 n;
    const TEXTURE_RESOURCE *tex;
    sint16 volume, pan;
    FUNCTION_MARKER(0x800243FC, "SCUS_942.40");
    objects = level_object_table();
    player_idx = player_actor_index;
    actor = level_object_from(objects, actor_id)->actor;
    if ((uint32)actor_id == player_idx)
    {
        if (!(actor->character_animation->flags[0] & 0x100000))
        {
            contact = actor->movement->collision->ground;
            if (contact)
            {
                material = contact->metadata.present ? contact->metadata.descriptor >> 16 & 31 : 0;
                /* sf-footstep-material-domain repair */
                XASSERT(material < FOOTSTEP_MATERIAL_COUNT);
                if (material < FOOTSTEP_MATERIAL_COUNT)
                {
                    sound = footstep_sounds[material] + (right != 0);
                    SysPlaySong(0, sound, actor, NULL);
                }
            }
        }
        if (footstep_effect_mode == 1)
        {
            ParticleFootSplash(right);
        }
    }
    else
    {
        if (!(actor->character_animation->flags[0] & 0x100000))
        {
            sound = footstep_sounds[0] + (right != 0);
            if (actor->character_animation->flags[0] & 4)
            {
                iSndCalcVolPan(0, sound, actor, 0, &volume, &pan);
                volume = (sint16)(volume >> 1);
                channel_play(0, sound, volume, pan);
            }
            else
                SysPlaySong(0, sound, actor, 0);
        }
    }
    if (footstep_effect_mode != 2)
        return 2;
    foot = actor->animation->parts[right ? 7 : 1];
    tex = SpriteFootFxTextureGet(right == 0);
    n = actor->movement->contact_normal;
    return EGSDisplayRegisterFootprint(&foot->world, tex, &n.xyz);
}

uint32 PlayerLandCASAnimCB(sint16 actor_id)
{
    GAME_OBJECT *actor;
    COLLISION_FACE *contact;
    VEC4 n;
    uint32 material, sound;
    const TEXTURE_RESOURCE *tex;
    FUNCTION_MARKER(0x80024284, "SCUS_942.40");
    actor = level_object_at(actor_id)->actor;
    n = actor->movement->contact_normal;
    if ((uint32)actor_id == player_actor_index)
    {
        contact = actor->movement->collision->ground;
        if (contact)
        {
            material = contact->metadata.present ? contact->metadata.descriptor >> 16 & 31 : 0;
            /* sf-footstep-material-domain repair */
            XASSERT(material < FOOTSTEP_MATERIAL_COUNT);
            if (material < FOOTSTEP_MATERIAL_COUNT)
            {
                sound = footstep_sounds[material] + 2;
                SysPlaySong(0, sound, actor, NULL);
            }
        }
        EGSDeviceControllerVibrate(0, 1, 3);
        EGSDeviceControllerVibrate(1, 200, 3);
    }
    else
    {
        sound = footstep_sounds[0] + 2;
        SysPlaySong(0, sound, actor, NULL);
    }
    if (footstep_effect_mode != 2)
        return 2;
    tex = SpriteFootFxTextureGet(0);
    EGSDisplayRegisterFootprint(&actor->animation->parts[7]->world, tex, &n.xyz);
    tex = SpriteFootFxTextureGet(1);
    return EGSDisplayRegisterFootprint(&actor->animation->parts[1]->world, tex, &n.xyz);
}

static uint32 scus_942_40_iElectronicStopShockSnd_variant2(sint32 sound)
{
    FUNCTION_MARKER(0x8002DD98, "SCUS_942.40");
    return SysStopSong(1, sound);
}

const TIMER_CALLBACK scus_942_40_iElectronicStopShockSnd_variant2_timer = {.kind = TIMER_CALLBACK_SINT32_UINT32, .function.sint32_uint32 = scus_942_40_iElectronicStopShockSnd_variant2};

uintptr object_shock_sound_start(GAME_OBJECT *actor)
{
    sint16 handle;
    FUNCTION_MARKER(0x8002DDBC, "SCUS_942.40");
    handle = SysPlaySong(1, 24, actor, NULL);
    return SysExeTickQueueTimer(&scus_942_40_iElectronicStopShockSnd_variant2_timer, 10, (uint32)handle, (uint32)handle << 16);
}

sint32 PlayerRightFootCASAnimCB(sint16 actor_id)
{
    FUNCTION_MARKER(0x80024604, "SCUS_942.40");
    return PlayerFootCB(actor_id, 1);
}

uint32 ObjectDoQuip(sint32 actor_id)
{
    LEVEL_OBJECT_TABLE objects;
    sint32 quip;
    FUNCTION_MARKER(0x8002D224, "SCUS_942.40");
    objects = level_object_table();
    quip = level_object_from(objects, actor_id)->setting;
    if (quip >= 101)
    {
        SysSoundQueueXA((sint32)((sint16)level_metadata.selected_level), quip - 100);
        SysSoundPlayQueuedXA(-1, (sint32)player_actor_index);
        return 0xFFFF;
    }
    if (quip <= 0)
        return 0xFFFF;
    SysSoundQueueXA((sint32)((sint16)level_metadata.selected_level), quip);
    return (uint16)StringContactMeiXingMsg();
}

static sint32 spatial(SOUND_BANK *bank, sint16 idx)
{
    FUNCTION_MARKER(0x800C2B84, "SCUS_942.40");
    if (idx == -1)
        return -1;
    if (bank->count - 1 < idx)
        return 0;
    SOUND_ENTRY *sounds = bank->sounds;
    if (((sounds + idx)->flags & 31) == 11)
        ++idx;
    SOUND_ENTRY *sound = sounds + idx;
    uint16 kind = sound->flags & 31;
    if (kind == 1)
        return 1;
    if (kind == 2)
        return sound->program_or_count == 0;
    return 0;
}

sint32 PlayerLeftFootCASAnimCB(sint16 actor_id)
{
    FUNCTION_MARKER(0x8002462C, "SCUS_942.40");
    return PlayerFootCB(actor_id, 0);
}

#include "weapon.h"
#include "init.h"
#include "character.h"
#include "particle.h"
#include "render.h"
#include "damage.h"
#include "level.h"
#include "voice.h"
#include "geometry.h"
#include "collision.h"
#include "pickup.h"
#include "path.h"
#include "park2.h"
#include "cave.h"
#include "baseext.h"

#include "text.h"
#include "interface.h"
#include "save.h"

#include "system.h"
#include "runtime.h"

static uint32 EFFECTSObjInit(GAME_OBJECT *actor, sint32 kind);
static uint32 EFFECTS2ObjInit(GAME_OBJECT *actor);
static uint32 FIREObjInit(GAME_OBJECT *actor, sint32 kind);
static uint32 GENObjInit(GAME_OBJECT *actor);
static void GLASSObjInit(GAME_OBJECT *actor, sint32 kind);
static uint32 INTERACTObjInit(GAME_OBJECT *actor, sint32 kind);
static uint32 SWITCHObjInit(GAME_OBJECT *actor, sint32 kind);
static uint32 TGTObjInit(GAME_OBJECT *actor, sint32 kind);
static uintptr object_impact_start(GAME_OBJECT *actor);
static uint32 object_impact_stop(GAME_OBJECT *actor);
static uintptr object_sync_linked_health(GAME_OBJECT *actor, sint16 kind);
static void object_pair_explode(GAME_OBJECT *actor, sint16 kind, sint32 source_id);
static uint32 object_pair_update(GAME_OBJECT *actor, uint32 stage);

static uint32 iKeyRestore(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    GAME_OBJECT *linked;
    uint32 reply;
    sint32 id;
    FUNCTION_MARKER(0x8008D8F0, "SCUS_942.40");
    id = actor->identity;
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    linked = level_object_from(objects, linked_id)->actor;
    if (linked->flags[0] & 16)
    {
        reply = actor->flags[0] & 0xDF;
        actor->flags[0] = (uint8)reply;
    }
    else
    {
        actor->flags[0] = (uint8)(actor->flags[0] | 32);
        reply = level_pickup_progress.recovered + 1;
        level_pickup_progress.recovered = reply;
    }
    return reply;
}

static const TIMER_CALLBACK key_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_UINT32, .function.game_object_uint32 = iKeyRestore};

static void iSwitchReactivate(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80091230, "SCUS_942.40");
    if (!actor)
        return;
    if (!(actor->flags[0] & 64))
        return;
    actor->flags[0] = (uint8)(actor->flags[0] & 0xDF);
    use_message_add(actor->identity, 4);
    SysPostMessage(20, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
}

static const TIMER_CALLBACK reactivate_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_VOID, .function.game_object_void = iSwitchReactivate};

static uint32 side(GAME_OBJECT *actor, sint32 id);
static uint32 reveal(GAME_OBJECT *actor);

static const uint32 impulses[8][2] = {
    {125824, 569344    },
    {125824, 4294397952},
    {209696, 356352    },
    {209696, 4294610944},
    {209696, 712704    },
    {209696, 4294254592},
    {209696, 1069056   },
    {209696, 4293898240},
};

uint32 character_effect_scrim_count;

/* alternating effect parameters from MAIN 8010b754..8010b75b */
static const sint32 tick_effects[2] = {0xFFFF, 0x80FFC0};

uint8 object_fire_contact_enabled = 0;
static OBJECT_USE_CALLBACK object_use_callback;
static SWITCH_DECISION_CALLBACK switch_decision_callback;

static uint32 goal(GAME_OBJECT *actor);
static void explode(GAME_OBJECT *actor, sint16 kind, sint32 source_id, uint8 *dispose);
static uint32 advance(GAME_OBJECT *actor, sint32 kind);

static const VEC4 door_rotation_stop = {
    .u = {0, 0, 0, 0}
};

void object_use_notification_send(sint16 id)
{
    OBJECT_USE_CALLBACK callback = object_use_callback;
    if (!callback)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: missing object use callback\n"));
        abort();
    }
    callback(id);
}

static sint32 object_flatten_rotation(GAME_OBJECT *actor)
{
    MATRIX *matrix;
    FUNCTION_MARKER(0x8002EAF8, "SCUS_942.40");
    matrix = &actor->animation->frame->world;
    matrix->m[0][1] = 0;
    matrix->m[2][1] = 0;
    matrix->m[1][0] = 0;
    matrix->m[1][2] = 0;
    MatrixNormal(matrix, matrix);
    return (uint16)matrix->m[2][2];
}

void EFFECTSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002AB34, "SCUS_942.40");
    uint32 owner_id = event->owner;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    sint32 id = actor->identity;
    sint32 kind = 666;
    if (id != 666)
    {
        uint32 def_idx = level_object_from(objects, id)->definition_index;
        LEVEL_DEFINITION_TABLE defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    switch ((uint32)event->kind)
    {
        case 2:
            EFFECTSObjInit(actor, kind);
            break;
        case 5:
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            if (kind == 117)
            {
                uint32 count = character_effect_scrim_count - 1;
                character_effect_scrim_count = count;
                if ((sint32)count <= 0)
                {
                    GameCameraSetScrimScrollRate(0);
                    character_effect_scrim_count = 0;
                }
            }
            else
                ParticleFireHide(actor->identity);
            break;
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            if (kind == 117)
            {
                uint32 count = character_effect_scrim_count;
                if (!count)
                {
                    GameCameraSetScrimScrollRate(actor->flags[1]);
                    count = character_effect_scrim_count;
                }
                character_effect_scrim_count = count + 1;
            }
            else
            {
                VEC3 pos;
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                if (kind == 54)
                    ParticleFireShow(actor->identity, &pos, 3072, 1);
                else if (kind == 83)
                    ParticleFireShow(actor->identity, &pos, 4096, 2);
            }
            break;
        default:
            break;
    }
}

static void effect_event(const LOCAL_EVENT *event, uint32 *reply_ret, OBJECT_SNAPSHOT *snapshot)
{
    uint32 owner_id = event->owner;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    sint32 id = actor->identity;
    sint32 class_id = 666;
    uint32 code;
    if (id != 666)
    {
        uint32 def_idx = level_object_from(objects, id)->definition_index;
        LEVEL_DEFINITION_TABLE defs = level_definition_table();
        class_id = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    code = event->kind;
    if (reply_ret && code != 5 && code != 6 && code != 10)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: effect tick result requested for event %u\n", code));
        abort();
    }
    switch (code)
    {
        case 2:
            EFFECTS2ObjInit(actor);
            break;
        case 5:
        {
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            uint32 sound_reply = object_sound_stop(1, actor);
            if (reply_ret)
                *reply_ret = sound_reply;
            break;
        }
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            object_sound_start(1, class_id == 47 ? 38 : 24, actor);
            goto notify;
        case 10:
            if (!(actor->flags[0] & 0x40))
            {
                if (reply_ret)
                    *reply_ret = 0;
                break;
            }
            {
                VEC3 pos;
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                if (randPSX() & 1)
                {
                    ParticleSparkShower(&pos, 16, tick_effects[(scene_update_clock ^ 1) & 1]);
                }
            }
        notify:
            id = actor->identity;
            {
                uint32 queue_reply = SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
                if (reply_ret)
                    *reply_ret = queue_reply;
            }
            break;
        case 41:
        {
            snapshot->mode = actor->mode;
        }
        break;
        case 42:
        {
            actor->mode = snapshot->mode;
        }
        break;
        default:
            break;
    }
}

void EFFECTS2ObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002AD54, "SCUS_942.40");
    effect_event(event, NULL, snapshot);
}

static uint32 effect_tick(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    uint32 reply;
    effect_event(event, &reply, snapshot);
    return reply;
}

void FIREObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002AFF0, "SCUS_942.40");
    uint32 owner_id = event->owner;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    sint32 id = actor->identity;
    sint32 kind = 666;
    if (id != 666)
    {
        uint32 def_idx = level_object_from(objects, id)->definition_index;
        LEVEL_DEFINITION_TABLE defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    switch ((uint32)event->kind)
    {
        case 2:
            FIREObjInit(actor, kind);
            break;
        case 5:
            CobjRemoveCollisionBoxGobj(actor);
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            if (kind == 48 || kind == 37 || kind == 39 || kind == 90)
            {
                ParticleFireHide(actor->identity);
                LevelGameOver(actor);
            }
            break;
        case 6:
        {
            VEC3 pos;
            sint32 scale;
            sint32 mode = 0;
            CobjAddCollisionBoxGobj(actor, 1, 0, 0, 1);
            pos.u[0] = actor->animation->frame->world.t[0];
            pos.u[1] = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            actor->flags[0] = (uint8)(actor->flags[0] & 0x7F | 0x40);
            if (kind == 48)
                scale = 2457;
            else if (kind == 37)
                scale = 2048;
            else if (kind == 39)
                scale = 1228;
            else if (kind == 90)
            {
                scale = 300;
                mode = 3;
            }
            else
                break;
            ParticleFireShow(actor->identity, &pos, scale, mode);
            object_sound_queue_loop(actor);
        }
        break;
        case 26:
            if ((sint16)player_actor->parameters->health > 0 && !player_burning_phase)
            {
                SysPostMessage(13, 4, 666, ((sint32)player_actor_index), 0, 0, 0, 0);
            }
            break;
        case 42:
            if ((sint16)actor->parameters->health > 0)
                break;
        case 20:
        {
            OBJECT_PARAMETERS *params = actor->parameters;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            params->health = 0xFFFF;
        }
        break;
        default:
            break;
    }
}

uint32 GENObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002B2C0, "SCUS_942.40");
    uint32 owner_id = event->owner;
    uint32 code = event->kind;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    if (code == 5)
    {
        CobjRemoveBulletCollisionBoxGobj(actor);
        return CobjRemoveCollisionBoxGobj(actor);
    }
    if (code >= 6)
    {
        if (code != 6)
            return 6;
        CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
        return CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
    }
    if (code == 2)
        return GENObjInit(actor);
    return 2;
}

void GLASSObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002B38C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 owner_id;
    ANIMATION *anim;
    GAME_OBJECT *player;
    VEC3 pos;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 actor_y, player_y;
    sint32 id, kind;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    if (id == 666)
        kind = 666;
    else
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    switch ((uint32)event->kind)
    {
        case 2:
            GLASSObjInit(actor, kind);
            return;
        case 5:
            if (kind == 86)
                return;
            if ((actor->animation->flags[2] & 8u) != 0)
                CobjRemoveBulletCollisionBoxGobj(actor);
            else
                CobjRemoveWindowGobj(actor);
            if ((actor->flags[0] & 1u) == 0)
                CobjRemoveCollisionBoxGobj(actor);
            return;
        case 6:
            if (kind == 86)
                return;
            if ((actor->animation->flags[2] & 8u) != 0)
                CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            else
                CobjAddWindowGobj(actor, 1, 0, 0);
            if ((actor->flags[0] & 1u) == 0)
                CobjAddCollisionBoxGobj(actor, 1, 0, kind == 86 && ((sint16)level_metadata.selected_level) == 6 ? 0 : 1, 1);
            return;
        case 26:
            if ((sint16)actor->parameters->health <= 0)
                return;
            if (kind == 32)
            {
                SysPostMessage(26, 4, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
                return;
            }
            if (kind == 85)
                return;
            /* retain all three coordinate reads in original order */
            pos.u[0] = actor->animation->frame->world.t[0];
            actor_y = actor->animation->frame->world.t[1];
            player = player_actor;
            pos.u[2] = actor->animation->frame->world.t[2];
            actor_y = 0 - actor_y;
            pos.u[0] = player->animation->frame->world.t[0];
            player_y = player->animation->frame->world.t[1];
            pos.u[2] = player->animation->frame->world.t[2];
            player_y = 0 - player_y;
            if (kind != 45)
            {
                if (kind != 55 && (sint32)actor_y >= (sint32)(player_y + 105))
                    return;
                if ((player->character_animation->flags[0] & 8) == 0 && player->character_animation->mode.kind != 8 && (player->character_animation->flags[0] & 0x400) == 0)
                    return;
            }
            DamageGOBJ(-1, (sint32)((sint16)(uint16)(uint32)event->subject), actor->identity, (sint32)((sint16)actor->parameters->health), 15);
            return;
        case 42:
            if ((sint16)actor->parameters->health > 0)
                return;
            actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
            /* fall through to the death-state update */
        case 13:
            if ((sint16)actor->parameters->health > 0)
                return;
            if ((actor->flags[0] & 0x80u) != 0)
                return;
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
            if ((anim->flags[2] & 8u) != 0)
                animation_show_detail(anim);
            else
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            if (kind == 112 && event->kind == 13)
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                DamageGasCloud(((sint32)(uint32)event->subject), &pos, 0);
            }
            return;
    }
}

void TGTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002EB38, "SCUS_942.40");
    LEVEL_DEFINITION_TABLE defs;
    uint32 owner_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 class_code;
    uint32 def_idx;
    ACTOR_MOVEMENT *motion;
    ANIMATION *anim;
    uint32 burn_phase;
    VEC3 pos, effect_pos;
    VEC4 vel, player_pos;
    uint32 dist;
    GAME_OBJECT *parent, *replacement;
    sint32 id, kind, parent_id;
    uint32 source_id;
    sint16 left, right;
    uint8 dispose[1];
    sint32 finished, settled;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    class_code = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        class_code = ((uint16)level_definition_read_from(defs, def_idx).classification);
    }
    kind = (sint16)class_code;
    switch ((uint32)event->kind)
    {
        case 2:
            TGTObjInit(actor, kind);
            return;
        case 5:
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            if ((actor->flags[0] & 0x88u) == 0x80 && kind == 44)
                object_impact_stop(actor);
            CobjRemoveBulletCollisionBoxGobj(actor);
            CobjRemoveCollisionBoxGobj(actor);
            return;
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            if ((actor->flags[0] & 0x88u) == 0x80 && kind == 44)
            {
                object_impact_start(actor);
                id = actor->identity;
                SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
            }
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            CobjAddCollisionBoxGobj(actor, 1, 0, 1, kind == 44);
            return;
        case 10:
            if (actor->movement == 0 || (actor->flags[0] & 8u) == 0)
                return;
            finished = 0;
            if (kind == 61 || kind == 102)
            {
                if ((scene_update_clock & 3) == ((uint16)actor->identity & 3u))
                {
                    pos.u[0] = actor->animation->frame->world.t[0];
                    pos.u[1] = actor->animation->frame->world.t[1];
                    pos.u[2] = actor->animation->frame->world.t[2];
                    pos.u[1] = 0 - pos.u[1];
                    ParticleExplosion(-1, &pos, 2048, 0);
                }
                motion = actor->movement;
                vel.u[0] = motion->translation.cur[2].u[0];
                vel.u[1] = motion->translation.cur[2].u[1];
                vel.u[2] = motion->translation.cur[2].u[2];
                vel.u[3] = motion->translation.cur[2].u[3];
                if ((sint32)vel.u[1] <= 0)
                {
                    effect_pos.u[0] = actor->animation->frame->world.t[0];
                    effect_pos.u[1] = actor->animation->frame->world.t[1];
                    effect_pos.u[2] = actor->animation->frame->world.t[2];
                    effect_pos.u[1] = 0 - effect_pos.u[1];
                    ParticleExplosion(-1, &effect_pos, 4096, 0);
                    MovementRemoveGobj(actor);
                    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
                    actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
                    finished = 1;
                }
            }
            else if (kind == 44)
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                if ((scene_update_clock & 3) == ((uint16)actor->identity & 3u))
                    ParticleExplosion(-1, &pos, 4096, 0);
                motion = actor->movement;
                if ((motion->flags & 4) != 0)
                {
                    sint32 vertical_vel = motion->translation.cur[2].u[1];
                    iSndCalcVolPan(0, 1, actor, 0, &left, &right);
                    left = (sint16)((sint32)((uint32)(sint32)left * (uint32)(vertical_vel >> 9)) >> 7);
                    channel_play(0, 1, left, right);
                }
                if (object_fire_contact_enabled != 0)
                {
                    motion = player_actor->movement;
                    player_pos.u[0] = motion->translation.cur[0].u[0];
                    player_pos.u[1] = motion->translation.cur[0].u[1];
                    player_pos.u[2] = motion->translation.cur[0].u[2];
                    player_pos.u[3] = motion->translation.cur[0].u[3];
                    EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &player_pos.xyz, &dist);
                    if (dist < 256 && (sint16)player_actor->parameters->health > 0 && player_burning_phase == 0)
                        SysPostMessage(13, 4, 666, (sint32)player_actor_index, 0, 0, 0, 0);
                }
                motion = actor->movement;
                settled = 0;
                if (motion->contact_updated != 0 && (motion->flags & 0x100000) != 0 || motion->physics_enabled == 0)
                {
                    settled = motion->translation.cur[2].u[0] + 0x2000 < 0x4001 && motion->translation.cur[2].u[1] + 0x2000 < 0x4001 && motion->translation.cur[2].u[2] + 0x2000 < 0x4001 && motion->rotation.cur[2].u[0] + 0x2000 < 0x4001 && motion->rotation.cur[2].u[1] + 0x2000 < 0x4001 && motion->rotation.cur[2].u[2] + 0x2000 < 0x4001;
                }
                if (settled)
                {
                    replacement = ObjectMatchToRefID(actor->identity, 56);
                    actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
                    actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
                    replacement->runtime_flags[0] = (uint8)(replacement->runtime_flags[0] | 0x80);
                    id = actor->identity;
                    objects = level_object_table();
                    parent_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
                    parent = NULL;
                    if (parent_id != -1)
                    {
                        parent = level_object_from(objects, parent_id)->actor;
                        parent->runtime_flags[0] = (uint8)(parent->runtime_flags[0] | 0x80);
                    }
                    MovementRemoveGobj(actor);
                    actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
                    object_impact_start(actor);
                    object_flatten_rotation(actor);
                    if (replacement->identity != actor->identity)
                        object_flatten_rotation(replacement);
                    if (parent != NULL)
                        object_flatten_rotation(parent);
                    finished = 1;
                }
            }
            if (!finished)
            {
                id = actor->identity;
                SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
            }
            return;
        case 13:
            if ((sint16)actor->parameters->health > 0)
            {
                if (kind == 44 || kind == 56)
                    object_sync_linked_health(actor, (sint16)kind);
                else if (kind != 33 && class_code - 102 >= 2)
                {
                    DamageGOBJHierarchy(actor->identity, (sint16)(sint32)((sint16)(uint16)(uint32)event->subject));
                }
                if (kind == 66 && (sint16)actor->parameters->health != 0x7FFF)
                    park2_damage(actor, (uint16)event->subject);
                return;
            }
            if ((actor->flags[0] & 0x80u) != 0)
                return;
            dispose[0] = 1;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
            if (kind == 69)
            {
                dispose[0] = 0;
                source_id = event->subject;
                ObjectElectronicDestruction(actor);
            }
            else if (kind == 33 || kind == 61 || class_code - 102 < 2)
            {
                explode(actor, (sint16)kind, (sint32)((uint32)event->subject), dispose);
            }
            else if (kind == 44 || kind == 56)
            {
                dispose[0] = 0;
                object_pair_explode(actor, (sint16)kind, (sint32)((uint32)event->subject));
            }
            else
            {
                if (kind == 66)
                {
                    id = actor->identity;
                    objects = level_object_table();
                    parent_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
                    parent = level_object_from(objects, parent_id)->actor;
                    parent->parameters->health = 1;
                    SysPostMessage(13, 4, actor->identity, parent_id, 0, 0, 0, 0);
                    park2_actor_explosion(actor);
                }
                DamageGOBJHierarchy(actor->identity, (sint16)(sint32)((sint16)(uint16)(uint32)event->subject));
            }
            if (dispose[0] == 0)
                return;
            anim = actor->animation;
            break;
        case 26:
            if ((actor->flags[0] & 8u) != 0 && kind == 44 && object_fire_contact_enabled != 0)
            {
                burn_phase = player_burning_phase;
                object_fire_contact_enabled = 0;
                if (burn_phase != 0)
                    player_burning_phase = 2;
                damage_lethal(player_actor, actor, 17);
            }
            return;
        case 42:
            if ((sint16)actor->parameters->health > 0)
                return;
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
            break;
        default:
            return;
    }
    if ((anim->flags[2] & 8u) != 0)
        animation_show_detail(anim);
    else
    {
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        ObjectRemoveAndIgnoreBulletHoles(actor);
    }
}

OBJECT_USE_CALLBACK UseSetLevSpecObjCallback(OBJECT_USE_CALLBACK callback)
{
    OBJECT_USE_CALLBACK prev;
    FUNCTION_MARKER(0x80090614, "SCUS_942.40");
    prev = object_use_callback;
    object_use_callback = callback;
    return prev;
}

void INTERACTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80090624, "SCUS_942.40");
    LEVEL_DEFINITION_TABLE defs;
    LEVEL_OBJECT_TABLE objects;
    uint32 owner_id;
    GAME_OBJECT *actor;
    uint32 flags;
    ANIMATION *anim;
    ACTOR_MOVEMENT *motion, *player_motion;
    GAME_OBJECT *player;
    VEC4 player_pos;
    uint32 idx, y, def_idx, path_points;
    VEC3 pos;
    sint32 id, kind;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    switch ((uint32)event->kind)
    {
        case 2:
            INTERACTObjInit(actor, kind);
            return;
        case 5:
            if (kind == 88 && (actor->flags[0] & 0x20) == 0)
                return;
            CobjRemoveBulletCollisionBoxGobj(actor);
            CobjRemoveCollisionBoxGobj(actor);
            return;
        case 6:
            if (kind == 88 && (actor->flags[0] & 0x20) == 0)
                return;
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, kind == 88 || kind == 100 ? 1 : 0);
            CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
            return;
        case 10:
            if (actor->movement != NULL)
            {
                if (kind == 100)
                    BunkerMissileAction(actor);
                else
                    SiloMissileAction(actor);
            }
            return;
        case 18:
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags | 0x40);
            if ((flags & 0x20) != 0)
                return;
            if ((flags & 0x10) == 0 || kind != 100 && kind != 108)
                use_message_add(actor->identity, 3);
            if ((actor->flags[0] & 0x10) == 0)
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                y = actor->animation->frame->world.t[1];
                player = player_actor;
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - y;
                player_motion = player->movement;
                for (idx = 0; idx < 4; ++idx)
                {
                    player_pos.u[idx] = player_motion->bounds[0].u[idx];
                }
                SysPostMessage((uint32)((sint32)pos.u[1] < (sint32)(player_pos.u[1] + 105) && kind != 108 ? 36 : 20), 4, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
            }
            else
            {
                const INTERACTION_TEXT_CALLBACK *text_callback = interaction_text.locked;
                if (text_callback && kind == 88)
                {
                    const char *text = interaction_text_invoke(text_callback, actor->identity, 88);
                    if (text)
                        TextStatusMessage(text, 0);
                }
            }
            return;
        case 19:
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags & 0xBF);
            if ((flags & 0x20) != 0)
                return;
            if ((flags & 0x10) == 0 || kind != 100 && kind != 108)
                PickupRemoveUseMsg(actor->identity);
            if ((actor->flags[0] & 0x10) == 0)
                SysPostMessage(25, 3, actor->identity, (sint32)player_actor_index, 0, 0, 0, 0);
            return;
        case 20:
        case 36:
        case 39:
            if ((actor->flags[0] & 0x30) != 0)
                return;
            actor->flags[0] = (uint8)(actor->flags[0] | 0x20);
            object_use_notification_send(actor->identity);
            pos.u[0] = actor->animation->frame->world.t[0];
            y = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - y;
            SysPlaySong(1, 20, 0, &pos);
            if (kind == 88)
            {
                anim = actor->animation;
                anim->flags[0] = (uint8)(anim->flags[0] & 0xF7);
                CobjAddBulletCollisionBoxGobj(actor, 1, 0, 1);
                CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
            }
            else
            {
                anim = actor->animation;
                if ((anim->flags[2] & 8) != 0)
                    animation_show_detail(anim);
                EGSDisplayRemoveDamage(actor);
            }
            UseObject(actor->identity);
            return;
        case 41:
            y = 0;
            if (actor->movement != 0 && (kind == 100 || kind == 108))
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                y = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                y = 0 - y;
            }
            snapshot->height = y;
            snapshot->actor_flags = actor->flags[0];
            return;
        case 42:
            flags = snapshot->actor_flags;
            motion = actor->movement;
            actor->flags[0] = (uint8)flags;
            if (motion != NULL)
            {
                if (kind == 100)
                {
                    if ((flags & 8) != 0)
                    {
                        path_points = PathGetNumPoints(actor);
                        actor->movement->path_point = path_points - 1;
                        actor->movement->path_reverse = 0;
                        baseext_missile_start(actor);
                    }
                }
                else if (kind == 108)
                {
                    if ((sint32)snapshot->height >= (sint32)actor->mode)
                        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFB | 2);
                }
                else
                    return;
                pos.u[0] = actor->animation->frame->world.t[0];
                y = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - y;
                pos.u[1] = snapshot->height;
                frame_set_position(actor->animation->frame, NULL, &pos);
            }
            if (kind != 88)
            {
                anim = actor->animation;
                if ((anim->flags[2] & 8) != 0 && (actor->flags[0] & 0x28) == 0x20)
                    animation_show_detail(anim);
            }
            return;
    }
}

SWITCH_DECISION_CALLBACK switch_on_decision(SWITCH_DECISION_CALLBACK callback)
{
    SWITCH_DECISION_CALLBACK prev;
    FUNCTION_MARKER(0x80091220, "SCUS_942.40");
    prev = switch_decision_callback;
    switch_decision_callback = callback;
    return prev;
}

intptr SWITCHObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x800912A4, "SCUS_942.40");
    uint32 owner_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 def_idx;
    uint32 code;
    uint32 flags;
    OBJECT_PARAMETERS *params;
    ANIMATION *anim;
    SWITCH_DECISION_CALLBACK callback;
    VEC3 pos;
    uint32 decisions, source_id, follow_links, next_flags, player_id, roll;
    GAME_OBJECT *linked;
    sint32 linked_id;
    sint16 id, kind;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        kind = (sint16)((uint16)level_definition_read(def_idx).classification);
    }
    code = event->kind;
    if (code < 2 || code > 42)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return SWITCHObjInit(actor, kind);
        case 5:
            CobjRemoveBulletCollisionBoxGobj(actor);
            CobjRemoveCollisionBoxGobj(actor);
            goto CHECK_TYPE_65;
        case 6:
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 1);
            CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
            goto CHECK_TYPE_65;
        case 10:
        CHECK_TYPE_65:
            if (kind == 65)
                return effect_tick(event, snapshot);
            return (uint32)kind;
        case 18:
            if (kind == 65)
                return 65;
            flags = actor->flags[0] | 0x40;
            actor->flags[0] = (uint8)flags;
            if (flags & 0x20)
                return 0x20;
            SysPostMessage(20, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
            return (intptr)use_message_add(actor->identity, 4);
        case 19:
            if (kind == 65)
                return 65;
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags & 0xBF);
            if (flags & 0x20)
                return 0x20;
            SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
            return PickupRemoveUseMsg(actor->identity);
        case 21:
        case 27:
            flags = actor->flags[0];
            next_flags = flags & 0xEF;
            if (flags & 0x10)
                actor->flags[0] = (uint8)next_flags;
            return next_flags;
        case 13:
            if (kind == 28)
                return 122;
            if (kind == 122)
                return 36;
            if (kind == 36)
                return 123;
            if (kind == 123)
                return 121;
            if (kind == 121)
                return 124;
            if (kind == 124)
                return 106;
            if (kind == 106)
                return 58;
            if (kind != 58)
                goto STATE_EVENT;
            player_id = player_actor_index;
            if (((uint32)event->subject) != player_id)
                return player_id;
            linked_id = actor->identity;
            follow_links = 1;
            do
            {
                objects = level_object_table();
                linked_id = level_object_from(objects, linked_id)->reference_id;
                if (linked_id == -1)
                    break;
                linked = level_object_from(objects, linked_id)->actor;
                if (linked)
                {
                    if ((uint32)linked->runtime_flags[2] == 4)
                        follow_links = 0;
                    else if ((uint32)linked->runtime_flags[2] == 9)
                    {
                        anim = linked->animation;
                        if (anim->flags[2] & 8)
                            animation_show_detail(anim);
                    }
                }
                SysPostMessage(20, 3, actor->identity, linked_id, 0, 0, 0, 0);
            } while (follow_links);
            anim = actor->animation;
            if (anim->flags[2] & 8)
                return (uint32)animation_show_detail(anim);
            next_flags = actor->runtime_flags[3] | 2;
            actor->runtime_flags[3] = (uint8)next_flags;
            return next_flags;
        case 20:
        case 39:
        STATE_EVENT:
            flags = actor->flags[0];
            if (flags & 0x10)
                return locked_message_show(actor->identity, kind);
            if (flags & 0x20)
                return 0x20;
            actor->flags[0] = (uint8)(flags | 0x20);
            if (kind == 58)
                return 58;
            if (kind < 59)
            {
                if (kind < 27)
                    return 1;
                if (kind >= 30 && kind != 36)
                    return 36;
            }
            else if (kind == 106)
            {
                if (((uint32)event->subject) == player_actor_index)
                {
                    next_flags = (flags | 0x20) & 0xDF;
                    actor->flags[0] = (uint8)next_flags;
                    return next_flags;
                }
            }
            else if (kind >= 107)
            {
                if (kind >= 125)
                    return 0;
                if (kind < 121)
                    return 1;
            }
            else if (kind != 65)
                return 65;
            linked = ObjectMatchToRefID(actor->identity, 99);
            if (linked->identity != actor->identity && player_weapon_mask & 0x00800000)
                WeaponRemove(23);
            pos.u[0] = actor->animation->frame->world.t[0];
            pos.u[1] = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            if ((sint16)actor->parameters->impact_class != 4)
                SysPlaySong(0, 20, actor, 0);
            else if (event->kind != 13)
            {
                roll = randPSX();
                SysPlaySong(2, (roll & 1) ? 33 : 34, actor, 0);
            }
            else
            {
                source_id = event->subject;
                ObjectElectronicDestruction(actor);
            }
            decisions = kind == 29 || kind == 106 ? 1 : 3;
            callback = switch_decision_callback;
            if (callback)
            {
                decisions = callback(actor->identity);
            }
            if (actor->flags[0] & 0x40)
                UseObject(actor->identity);
            if (decisions & 1)
                ObjectRefMultiSYSPOSTMSG0(actor->identity, 20, 3);
            if (decisions & 2)
            {
                if (actor->flags[0] & 0x40 && kind != 65)
                    SysExeTickQueueTimer(&reactivate_timer, 20, (uintptr)actor, (uint32)kind);
                if (event->kind == 13)
                {
                    params = actor->parameters;
                    params->health = params->capacity;
                }
                actor->flags[0] = (uint8)(actor->flags[0] & 0xDF);
            }
            anim = actor->animation;
            flags = anim->flags[2];
            next_flags = flags ^ 4;
            if (flags & 8)
                anim->flags[2] = (uint8)next_flags;
            return next_flags;
        case 41:
            snapshot->persistent = (uint16)(actor->runtime_flags[3] >> 1 & 1);
            next_flags = actor->flags[0];
            snapshot->actor_flags = (uint8)next_flags;
            return next_flags;
        case 42:
            flags = snapshot->actor_flags;
            actor->flags[0] = (uint8)flags;
            if (flags & 0x20)
            {
                anim = actor->animation;
                if (anim->flags[2] & 8)
                    animation_show_detail(anim);
            }
            if (!snapshot->persistent)
                return 0;
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            if (kind != 58)
                return (uint32)kind;
            linked_id = actor->identity;
            for (;;)
            {
                objects = level_object_table();
                linked_id = level_object_from(objects, linked_id)->reference_id;
                if (linked_id == -1)
                    return (uint32)linked_id << 2;
                linked = level_object_from(objects, linked_id)->actor;
                if (linked)
                {
                    if ((uint32)linked->runtime_flags[2] == 4)
                        return (uint32)linked_id << 2;
                    if ((uint32)linked->runtime_flags[2] == 9)
                    {
                        anim = linked->animation;
                        if (anim->flags[2] & 8)
                            animation_show_detail(anim);
                    }
                }
            }
        default:
            return 0x80091ACC;
    }
}

static uint32 EFFECTSObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    uint32 scroll_rate;
    LEVEL_OBJECT_TABLE objects;
    sint16 id;
    FUNCTION_MARKER(0x8014F344, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    anim = actor->animation;
    anim->flags[0] = (uint8)(anim->flags[0] | 8);
    if (kind == 117)
    {
        id = actor->identity;
        objects = level_object_table();
        scroll_rate = level_object_from(objects, id)->setting;
        if (!scroll_rate)
            scroll_rate = 1;
        actor->flags[1] = (uint8)scroll_rate;
        return scroll_rate;
    }
    if (kind == 54)
        return PathSetupEX(actor, 1);
    return 54;
}

static uint32 EFFECTS2ObjInit(GAME_OBJECT *actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x8014F400, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    flags = actor->flags[0] & 0xBF;
    actor->flags[0] = (uint8)flags;
    return flags;
}

static uint32 FIREObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    FUNCTION_MARKER(0x8014F5CC, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    anim = actor->animation;
    actor->flags[0] = (uint8)(actor->flags[0] & 0x7F);
    anim->flags[3] = (uint8)(anim->flags[3] | 0x80);
    if (kind == 48 || kind == 37 || kind == 39 || kind == 90)
    {
        anim = actor->animation;
        anim->flags[3] = (uint8)(anim->flags[3] | 0x10);
        anim = actor->animation;
        anim->flags[0] = (uint8)(anim->flags[0] | 8);
        anim = actor->animation;
        anim->flags[3] = (uint8)(anim->flags[3] | 8);
    }
    actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
    actor->flags[1] = (uint8)(actor->flags[1] & 0x80);
    return PathSetupEX(actor, 1);
}

static uint32 GENObjInit(GAME_OBJECT *actor)
{
    LEVEL_DEFINITION_REF def;
    sint16 id, kind;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION *anim;
    uint32 runtime_flags;
    FUNCTION_MARKER(0x8014F6D0, "FULL.INIT.OVL");
    id = actor->identity;
    if (id == 666)
        kind = 666;
    else
    {
        desc = level_object_at(id);
        def = level_definition_ref(desc->definition_index);
        kind = ((sint16)(uint16)level_definition_read_ref(def).classification);
    }
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    if (kind == 17)
    {
        if (((sint16)level_metadata.selected_level) != 8)
        {
            anim = actor->animation;
            anim->flags[3] = (uint8)(anim->flags[3] | 1);
        }
        anim = actor->animation;
        anim->flags[1] = (uint8)64;
        runtime_flags = actor->runtime_flags[0] | 0x80;
    }
    else if (kind == 25)
    {
        anim = actor->animation;
        anim->parts = NULL;
        anim = actor->animation;
        anim->flags[1] = (uint8)24;
        runtime_flags = actor->runtime_flags[0] | 0x80;
    }
    else if (kind == 78)
    {
        anim = actor->animation;
        anim->flags[1] = (uint8)64;
        runtime_flags = actor->runtime_flags[0] | 0x20;
    }
    else
        return kind < 26 ? 8 : 64;
    actor->runtime_flags[0] = (uint8)runtime_flags;
    return runtime_flags;
}

static void GLASSObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8014F818, "FULL.INIT.OVL");
    LevelCreateGOBJ(actor->identity, 0);
    if (kind == 32 || kind == 45 || kind == 55 || kind == 81 || kind == 82)
    {
        animation_tex_filter(actor->animation->master->res);
    }
    actor->runtime_flags[2] = (uint8)10;
    actor->character_animation = NULL;
    actor->flags[0] = (uint8)(actor->flags[0] & 0x7D);
    actor->flags[1] = (uint8)(actor->flags[1] & 0x7F);
    if (kind == 32 || kind == 55 || kind == 45)
    {
        InitBxv(actor->animation->master);
        master = actor->animation->master;
        master->box.vertices[0].pad = 384;
        anim = actor->animation;
        anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
        master = actor->animation->master;
        master->flags |= 0x8000;
        anim = actor->animation;
        anim->flags[3] = (uint8)(anim->flags[3] | 8);
    }
    else if (kind == 86)
    {
        anim = actor->animation;
        actor->runtime_flags[1] = (uint8)0xA0;
        anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
        master = actor->animation->master;
        master->flags |= 0x8000;
    }
    if (kind == 77 || kind == 112)
    {
        anim = actor->animation;
        actor->flags[0] = (uint8)(actor->flags[0] | 1);
        anim->parts = NULL;
        anim = actor->animation;
        anim->flags[1] = (uint8)23;
        actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x20);
    }
    else
    {
        actor->flags[0] = (uint8)((uint32)kind - 81 < 2 ? (uint32)actor->flags[0] | 1 : (uint32)actor->flags[0] & 0xFE);
        actor->animation->parts = NULL;
        actor->animation->flags[1] = (uint8)21;
    }
    actor->runtime_flags[0] = (uint8)((uint32)(actor->animation->flags[2] & 8) != 0 ? (uint32)actor->runtime_flags[0] | 0x80 : (uint32)actor->runtime_flags[0] & 0x7F);
    if (kind != 86)
        TargetInitGobj(actor, &common_target_control, 0);
    else
    {
        if (((sint16)level_metadata.selected_level) != 6)
            actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
        params = actor->parameters;
        params->capacity = 0x7FFF;
        params->health = 0x7FFF;
    }
    ObjectMakeMinimumBox(actor, 32, 16, 32);
    return;
}

static uint32 INTERACTObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 flags;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8014FA84, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    UseObjectTeleportCameraSetup(actor);
    PathSetupEX(actor, 1);
    actor->flags[0] = (uint8)(actor->flags[0] & 0x87);
    switch (kind)
    {
        case 87:
            ObjectRaiseTopOfBoxIfTooShort(actor, 48);
            actor->animation->parts = NULL;
            actor->animation->flags[1] = (uint8)16;
            params = actor->parameters;
            params->capacity = 0x7FFF;
            params->health = 0x7FFF;
            return 0x7FFF;
        case 88:
            anim = actor->animation;
            anim->flags[0] = (uint8)(anim->flags[0] | 8);
            return TargetInitGobj(actor, &common_target_control, 0);
        case 100:
            TargetInitGobj(actor, &common_target_control, 0);
            if (!actor->movement)
            {
                anim = actor->animation;
                flags = anim->flags[0] | 8;
                anim->flags[0] = (uint8)flags;
                return flags;
            }
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            flags = actor->flags[0] | 0x10;
            actor->flags[0] = (uint8)flags;
            return flags;
        case 108:
            ObjectMakeMaximumBox(actor, 386, 3783, 389);
            TargetInitGobj(actor, &common_target_control, 0);
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            anim = actor->animation;
            flags = (uint16)anim->sort_mode | 0x1000;
            anim->sort_mode = (sint16)(uint16)flags;
            return flags;
        default:
            actor->animation->flags[1] = (uint8)64;
            params = actor->parameters;
            params->capacity = 0x7FFF;
            params->health = 0x7FFF;
            return 0x7FFF;
    }
}

static uint32 SWITCHObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    uint32 flags;
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8015037C, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)14;
    LevelCreateGOBJ(actor->identity, 0);
    if ((uint32)kind - 121 < 2 || (uint32)kind - 123 < 2)
    {
        anim = actor->animation;
        anim->parts = NULL;
        anim = actor->animation;
        anim->flags[1] = (uint8)16;
    }
    else
    {
        anim = actor->animation;
        anim->flags[1] = (uint8)64;
    }
    anim = actor->animation;
    anim->flags[3] = (uint8)(anim->flags[3] | 1);
    flags = actor->flags[0];
    actor->flags[0] = (uint8)(flags & 0x9F);
    if (kind == 28 || kind == 122)
        actor->flags[0] = (uint8)(actor->flags[0] | 0x10);
    else
        actor->flags[0] = (uint8)(flags & 0x8F);
    if (kind != 58)
    {
        params = actor->parameters;
        actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
        params->capacity = (uint16)0x7FFF;
        params->health = (uint16)0x7FFF;
    }
    if (!(kind == 28 || kind == 122 || kind == 36 || kind == 123 || kind == 121 || kind == 124 || kind == 106))
        TargetInitGobj(actor, &common_target_control, 0);
    ObjectMakeMinimumBox(actor, 32, 32, 16);
    if (kind == 65 || kind == 106 || kind == 58)
    {
        actor->mode = 0xFFFFFFFF;
        return 0xFFFFFFFF;
    }
    return UseObjectTeleportCameraSetup(actor);
}

static uint32 TGTObjInit(GAME_OBJECT *actor, sint32 kind)
{
    ANIMATION *anim;
    ANIMATION_MASTER *master;
    uint32 flags;
    FUNCTION_MARKER(0x80150C64, "FULL.INIT.OVL");
    LevelCreateGOBJ(actor->identity, 0);
    actor->runtime_flags[2] = (uint8)3;
    TargetInitGobj(actor, &common_target_control, 0);
    actor->character_animation = NULL;
    actor->flags[0] = (uint8)(actor->flags[0] & 0x37);
    ObjectMakeMinimumBox(actor, 16, 16, 16);
    switch (kind)
    {
        case 103:
            anim = actor->animation;
            flags = anim->flags[0] | 8;
            anim->flags[0] = (uint8)flags;
            return flags;
        case 61:
        case 102:
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x3000, 1);
            CollisionGobjBasicInit(actor, actor->movement->translation.cur[0].u[1], 0x666, 0x1000, 0x800, 0);
            break;
        case 44:
            actor->runtime_flags[1] = (uint8)0x8C;
            anim = actor->animation;
            actor->mode = 0;
            actor->flags[0] = (uint8)(actor->flags[0] & 0xDD);
            actor->flags[1] = (uint8)(actor->flags[1] & 0x80);
            anim->parts = NULL;
            actor->animation->flags[1] = (uint8)24;
            anim = actor->animation;
            anim->flags[2] = (uint8)(anim->flags[2] | 0x20);
            master = actor->animation->master;
            master->flags |= 0x8000;
            MovementGobjInit(actor, 0, NULL, NULL, 0);
            PhysicsGobjBasicInit(actor, 0x10000, 1);
            CollisionGobjBasicInit(actor, actor->movement->translation.cur[0].u[1], 0x666, 0x800, -1, 0xC00);
            flags = actor->runtime_flags[0] | 0x80;
            actor->runtime_flags[0] = (uint8)flags;
            return flags;
        case 56:
            anim = actor->animation;
            actor->mode = 0;
            actor->runtime_flags[1] = (uint8)0x8C;
            anim->flags[0] = (uint8)(anim->flags[0] | 8);
            flags = actor->runtime_flags[0] | 0x80;
            actor->runtime_flags[0] = (uint8)flags;
            return flags;
        case 68:
            actor->animation->flags[1] = (uint8)64;
            flags = actor->runtime_flags[0] | 0x20;
            actor->runtime_flags[0] = (uint8)flags;
            return flags;
        case 66:
            actor->animation->flags[1] = (uint8)64;
            return 64;
        default:
            break;
    }
    actor->animation->flags[1] = (uint8)64;
    flags = actor->runtime_flags[0] | 0x80;
    actor->runtime_flags[0] = (uint8)flags;
    return flags;
}

void LIGHTObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002C3E8, "SCUS_942.40");
    uint32 owner_id;
    const LEVEL_SECTOR_GROUP *grp;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    ANIMATION *anim;
    ACTOR_MOVEMENT *motion;
    OBJECT_PARAMETERS *params;
    uint32 flags;
    VEC4 origin, explosive;
    VEC3 pos;
    uint32 dist;
    uint32 idx, damage;
    GAME_OBJECT *candidate;
    sint32 id, kind, count, instigator, health, path_points;
    VEC3 path_pos;
    uint8 timer;
    sint32 stationary;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    switch ((event->kind))
    {
        case 2:
            LIGHTObjInit(actor, kind);
            return;
        case 5:
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            if (kind != 111)
            {
                if (kind == 52)
                    CobjRemoveBulletCollisionBoxGobj(actor);
                else
                    CobjRemoveWindowGobj(actor);
                if (kind == 94)
                    CobjRemoveCollisionBoxGobj(actor);
            }
            return;
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 0x40);
            if (kind != 111)
            {
                if (kind == 52)
                    CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
                else
                    CobjAddWindowGobj(actor, 1, 0, 0);
                if (kind == 94)
                    CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
            }
            if (kind == 107 || kind == 111)
            {
                object_light_apply(actor);
                if ((actor->flags[0] & 0xC8) == 0x48 && (sint16)actor->parameters->health > 0)
                    goto schedule;
            }
            return;
        case 10:
            if (kind == 107 || kind == 111)
            {
                if ((actor->flags[0] & 0xC8) != 0x48 || (sint16)actor->parameters->health <= 0)
                    return;
                timer = (uint8)(actor->flags[1] - 1);
                actor->flags[1] = timer;
                if (!timer)
                {
                    actor->flags[1] = (uint8)actor->mode;
                    ObjectSetLightState(actor, (actor->flags[0] >> 1 ^ 1) & 1);
                    anim = actor->animation;
                    if (anim->flags[2] & 8)
                    {
                        if (actor->flags[0] & 2)
                            animation_hide_detail(anim);
                        else
                            animation_show_detail(anim);
                    }
                }
                goto schedule;
            }
            if (kind != 109)
                return;
            motion = actor->movement;
            stationary = 0;
            if (motion->contact_updated && motion->flags & 0x100000 || !motion->physics_enabled)
            {
                if (motion->translation.cur[2].u[0] + 0x2000 < 0x4001 && motion->translation.cur[2].u[1] + 0x2000 < 0x4001 && motion->translation.cur[2].u[2] + 0x2000 < 0x4001)
                    stationary = 1;
            }
            motion = actor->movement;
            for (idx = 0; idx < 4; ++idx)
            {
                origin.u[idx] = motion->translation.cur[0].u[idx];
            }
            grp = level_sector_group(actor->mode);
            count = grp->object_count;
            idx = 0;
            if (count > 0)
            {
                do
                {
                    candidate = grp->objects[idx]->actor;
                    if ((sint16)candidate->parameters->health > 0)
                    {
                        pos.u[0] = candidate->animation->frame->world.t[0];
                        pos.u[1] = candidate->animation->frame->world.t[1];
                        pos.u[2] = candidate->animation->frame->world.t[2];
                        pos.u[1] = 0 - pos.u[1];
                        EGSGeometry_GetFuzzyDistancePoint2Point(&origin.xyz, &pos, &dist);
                        if ((sint32)dist < 96)
                        {
                            DamageGOBJ(-1, (sint32)((sint16)(uint16)(uint32)event->subject), candidate->identity, (sint32)((sint16)candidate->parameters->health), 17);
                        }
                    }
                    count = grp->object_count;
                    ++idx;
                } while ((sint32)idx < count);
            }
            if ((scene_update_clock & 3) == ((uint32)((uint16)actor->identity) & 3) || stationary)
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
                ParticleExplosion(-1, &pos, 2048, stationary);
                if (stationary)
                {
                    if (actor->flags[0] & 2)
                        ObjectSetLightState(actor, 0);
                    actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
                    MovementRemoveGobj(actor);
                    explosive.u[0] = actor->animation->frame->world.t[0];
                    explosive.u[1] = actor->animation->frame->world.t[1];
                    explosive.u[2] = actor->animation->frame->world.t[2];
                    explosive.u[1] = 0 - explosive.u[1];
                    // define the fourth word consumed by effect snapshots
                    explosive.u[3] = 0;
                    ParticleGlassPoint(-1, actor->identity, &explosive);
                    ParticleFire(&explosive.xyz, 4096, -1, 0, 10, 30);
                    damage = weapon_profile(19)->damage_flags >> 6 & 0x3FF;
                    DamageRadius(-1, &explosive.xyz, damage, 320, 320, 17, 1);
                    GameCameraShakeStart(NULL, 5, 1, &camera_explosion_shake_amplitude, NULL, &explosive.xyz, 0);
                    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
                    SysPlaySong(0, 1, actor, 0);
                    SysPlaySong(0, 4, actor, 0);
                    LevelGameOver(actor);
                    return;
                }
            }
            goto schedule;
        case 20:
        case 21:
            if ((sint16)actor->parameters->health <= 0)
                return;
            if (actor->flags[0] & 2)
                ObjectSetLightState(actor, 0);
            if (kind == 111)
            {
                flags = actor->flags[0] & 0xF7;
                anim = actor->animation;
                goto model_flags;
            }
            if (actor->flags[0] & 2)
                return;
            instigator = (sint16)(uint16)(uint32)event->subject;
            id = actor->identity;
            health = (sint16)actor->parameters->health;
            goto damage_actor;
        case 26:
            health = (sint16)actor->parameters->health;
            if (health <= 0 || kind != 94)
                return;
            instigator = (sint16)(uint16)(uint32)event->subject;
            id = actor->identity;
            goto damage_actor;
        case 41:
            if ((sint16)actor->parameters->health > 0 && kind == 107)
            {
                flags = actor->flags[0] & 8;
                XASSERT(snapshot);
                snapshot->flags = flags;
            }
            return;
        case 42:
            if ((sint16)actor->parameters->health > 0)
            {
                if (kind == 107)
                {
                    XASSERT(snapshot);
                    if (snapshot->flags)
                        actor->flags[0] = (uint8)(actor->flags[0] | 8);
                    else if (actor->animation->flags[2] & 8)
                    {
                        ObjectSetLightState(actor, 0);
                        animation_show_detail(actor->animation);
                    }
                }
                return;
            }
            actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
            // fall through to the death-state update
        case 13:
            if ((sint16)actor->parameters->health > 0)
                goto destroyed;
            flags = actor->flags[0];
            if (flags & 0x80)
                goto destroyed;
            if (kind == 52)
            {
                if (event->kind == 42)
                {
                    if (flags & 2)
                        ObjectSetLightState(actor, 0);
                    flags = actor->flags[0] | 0x80;
                    anim = actor->animation;
                    goto model_flags;
                }
                if (flags & 2)
                    ObjectSetLightState(actor, 0);
                if (!actor->mode)
                {
                    anim = actor->animation;
                    actor->mode = 1;
                    if (anim->flags[2] & 8)
                        animation_show_detail(anim);
                    if (actor->mode)
                        actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
                    else
                    {
                        params = actor->parameters;
                        params->health = params->capacity;
                    }
                }
                return;
            }
            flags |= 0x80;
            actor->flags[0] = (uint8)flags;
            if ((kind != 109 || event->kind != 13) && flags & 2)
                ObjectSetLightState(actor, 0);
            if (kind == 107)
                actor->flags[0] = (uint8)(actor->flags[0] & 0xF7);
            if (kind != 109 || event->kind == 42)
                goto destroyed;
            flags = actor->flags[0];
            if (flags & 8)
                return;
            actor->flags[0] = (uint8)(flags | 8);
            MovementAddGobj(actor);
            path_points = PathGetNumPoints(actor);
            PathGetPoint(actor, (uint32)path_points - 1, &path_pos);
            motion = actor->movement;
            motion->floor_height = path_pos.v[1];
            actor->mode = EGSDisplayGetAnimSector(actor->animation);
            SysPlaySong(0, 0, actor, 0);
            SysPlaySong(0, 4, actor, 0);
            object_sound_queue_loop(actor);
            goto schedule;
        default:
            return;
    }
damage_actor:
    DamageGOBJ(-1, instigator, id, health, 15);
    return;
model_flags:
    actor->flags[0] = (uint8)flags;
    if (anim->flags[2] & 8)
        animation_show_detail(anim);
    return;
destroyed:
    actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
    return;
schedule:
    id = actor->identity;
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

void SPECIALObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002D58C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects, initial_objects;
    LEVEL_OBJECT_DESCRIPTOR *desc, *target;
    uint32 owner_id, def_idx, linked_id;
    OBJECT_QUIP_CALLBACK quip;
    const OBJECT_AMBIENT_CALLBACK *ambient;
    const OBJECT_SETTING_CALLBACK *setting;
    OBJECT_TRIGGER_CALLBACK trigger;
    const OBJECT_RESULT_CALLBACK *movie;
    GAME_OBJECT *actor;
    uint32 scrim_mode, reference_id, len;
    VEC3 pos;
    sint32 kind, sound;
    sint16 id;
    uint16 flags, code;
    id = (sint16)(uint16)(uint32)event->owner;
    objects = level_object_table();
    owner_id = event->owner;
    initial_objects = objects;
    if (owner_id == 666)
        kind = 666;
    else
    {
        def_idx = level_object_from(objects, owner_id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
    }
    code = event->kind;
    switch (code)
    {
        case 2:
            flags = (uint16)level_object_from(initial_objects, id)->flags;
            level_object_set_flags(level_object_from(initial_objects, id), flags & 0xFF9F, 0xFFFF);
            if (kind == 104)
                goto notify;
            return;
        case 18:
            switch (kind)
            {
                case 14:
                    if (!((uint16)level_object_from(initial_objects, id)->flags & 0x20) && (uint8)LevelDoEOL(0))
                    {
                        flags = (uint16)level_object_from(initial_objects, id)->flags;
                        level_object_set_flags(level_object_from(initial_objects, id), flags | 0x20, 0xFFFF);
                    }
                    return;
                case 93:
                    if ((uint16)level_object_from(initial_objects, id)->flags & 0x20)
                        return;
                    quip = object_callbacks.quip;
                    if (quip && !(uint8)quip((sint16)owner_id))
                        return;
                    flags = (uint16)level_object_from(initial_objects, id)->flags;
                    mission_contact_notice.objective_pending = 0;
                    level_object_set_flags(level_object_from(initial_objects, id), flags | 0x20, 0xFFFF);
                    ObjectDoQuip((sint32)owner_id);
                    return;
                case 34:
                case 95:
                    flags = (uint16)level_object_from(initial_objects, id)->flags;
                    if (flags & 0x20)
                        return;
                    desc = level_object_at(owner_id);
                    linked_id = desc->reference_id;
                    level_object_set_flags(level_object_from(initial_objects, id), flags | 0x20, 0xFFFF);
                    if (kind == 95 && desc->setting == 99)
                    {
                        if (level_mission.failure_pending)
                            return;
                        actor = player_actor;
                        if ((sint16)actor->parameters->health <= 0)
                            return;
                        if (actor->character_animation->mode.kind == 6)
                            return;
                        len = (uint32)strlen(mission_checkpoint_text);
                        LevelMissionCtrMsg(mission_checkpoint_text, 2 * len + 24);
                        SaveCreateContinue();
                        return;
                    }
                    actor = NULL;
                    if (kind == 34 && linked_id != 0xFFFFFFFF)
                        actor = level_object_at(linked_id)->actor;
                    if (actor && actor->runtime_flags[2] == 13)
                    {
                        if (actor->mode >= scene_update_clock)
                        {
                            flags = (uint16)level_object_from(initial_objects, id)->flags;
                            level_object_set_flags(level_object_from(initial_objects, id), flags & 0xFFDF, 0xFFFF);
                            ObjectTeleportPlayer((sint16)owner_id, -1);
                        }
                        return;
                    }
                    level_object_notification_send((sint16)owner_id);
                    return;
                case 104:
                    ambient = object_callbacks.ambient;
                    sound = -1;
                    if (ambient)
                        sound = object_ambient_sound_index(ambient, (sint16)owner_id);
                    if (sound >= 0)
                        SysPlaySong(0, sound, level_object_from(initial_objects, id)->actor, 0);
                    return;
                case 115:
                    ObjectUpdateAmbientObjectSetting(owner_id, 115);
                    setting = object_callbacks.setting;
                    if (setting)
                        object_setting_invoke(setting, (sint16)owner_id);
                    return;
                case 116:
                    desc = level_object_at(owner_id);
                    scrim_mode = desc->setting;
                    ObjectUpdateAmbientObjectSetting(owner_id, 116);
                    GameCameraSetScrimOnFlag(scrim_mode != 1);
                    return;
                case 119:
                    objects = level_object_table();
                    desc = level_object_from(objects, owner_id);
                    target = level_object_from(objects, (uint32)(sint32)(sint16)owner_id);
                    linked_id = desc->reference_id;
                    pos.u[0] = target->frame.world.t[0];
                    pos.u[1] = target->frame.world.t[1];
                    pos.u[2] = target->frame.world.t[2];
                    camera_set_fixed_xyz(1, 0, &pos, 0, 1);
                    if (linked_id == 0xFFFFFFFF || linked_id == 666)
                        return;
                    objects = level_object_table();
                    target = level_object_from(objects, linked_id);
                    def_idx = target->definition_index;
                    if (((sint16)(uint16)level_definition_read(def_idx).classification) != 34)
                        return;
                    reference_id = target->reference_id;
                    if (reference_id != 0xFFFFFFFF)
                    {
                        actor = level_object_from(objects, reference_id)->actor;
                        if (actor->runtime_flags[2] == 13)
                        {
                            if (actor->mode < scene_update_clock)
                                return;
                        }
                    }
                    ObjectTeleportPlayer((sint16)linked_id, -1);
                    return;
                case 127:
                    flags = (uint16)level_object_from(initial_objects, id)->flags;
                    if (flags & 0x40)
                        return;
                    trigger = object_callbacks.trigger;
                    level_object_set_flags(level_object_from(initial_objects, id), flags | 0x40, 0xFFFF);
                    if (trigger)
                    {
                        trigger(1u);
                    }
                    return;
                default:
                    return;
            }
        case 19:
            if (kind == 119)
            {
                target = level_object_at((uint32)(sint32)(sint16)owner_id);
                pos.u[0] = target->frame.world.t[0];
                pos.u[1] = target->frame.world.t[1];
                pos.u[2] = target->frame.world.t[2];
                if ((uint8)GameCameraCheckAction(4))
                    GameCameraRequestGetBehind();
                camera_set_fixed_xyz(0, 0, &pos, 0, 1);
            }
            else if (kind == 127)
            {
                flags = (uint16)level_object_from(initial_objects, id)->flags;
                if (flags & 0x40)
                {
                    trigger = object_callbacks.trigger;
                    level_object_set_flags(level_object_from(initial_objects, id), flags & 0xFFBF, 0xFFFF);
                    if (trigger)
                    {
                        trigger(0u);
                    }
                }
            }
            return;
        case 41:
            XASSERT(snapshot);
            snapshot->flags = (sint32)(sint16)(uint16)level_object_from(initial_objects, id)->flags;
            return;
        case 42:
        case 45:
            if (owner_id == 666)
                kind = 666;
            else
            {
                def_idx = level_object_at(owner_id)->definition_index;
                kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
            }
            if (code == 45)
            {
                if (kind == 95 || kind == 34)
                {
                    movie = object_callbacks.movie;
                    goto invoke_identity;
                }
                return;
            }
            XASSERT(snapshot);
            flags = (uint8)snapshot->flags;
            level_object_set_flags(level_object_from(initial_objects, id), flags, 0xFFFF);
            if (flags & 0x20 && kind == 116)
                goto notify;
            if (flags & 0x40 && kind == 127)
                goto notify;
            return;
        default:
            return;
    }
invoke_identity:
    if (movie)
        object_result_invoke(movie, (sint16)owner_id);
    return;
notify:
    SysPostMessage(18, 3, (sint32)owner_id, (sint32)owner_id, 0, 0, 0, 0);
}

uint32 COMPUTERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8008DE28, "SCUS_942.40");
    uint32 owner_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 code;
    uint32 flags;
    uint32 mask, listed;
    ANIMATION *anim;
    const OBJECT_RESULT_CALLBACK *bomb;
    const OBJECT_RESULT_CALLBACK *movie;
    uint32 allowed, sound;
    sint32 id, kind, health;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    code = event->kind;
    if (code - 2 >= 44)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return COMPUTERObjInit(actor, kind);
        case 5:
            actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
            CobjRemoveBulletCollisionBoxGobj(actor);
            mask = actor->flags[0] & 1;
            if (mask)
                return mask;
            return CobjRemoveCollisionBoxGobj(actor);
        case 6:
            actor->flags[0] = (uint8)(actor->flags[0] | 64);
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            mask = actor->flags[0] & 1;
            if (mask)
                return mask;
            return CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
        case 13:
            goto health_update;
        case 18:
            mask = actor->flags[0] & 0xA0;
            if (mask)
                return mask;
            use_message_add(actor->identity, 1);
            mask = actor->flags[0] & 8;
            if (mask)
                return mask;
            return SysPostMessage(21, 4, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 19:
            mask = actor->flags[0] & 32;
            if (mask)
                return mask;
            goto remove_message;
        case 20:
        case 27:
            flags = actor->flags[0];
            mask = flags & 0xEF;
            if (flags & 16)
                actor->flags[0] = (uint8)mask;
            return mask;
        case 21:
        case 39:
            flags = actor->flags[0];
            if (flags & 16)
            {
                const INTERACTION_TEXT_CALLBACK *text_callback = interaction_text.locked;
                if (!text_callback)
                    return 0;
                const char *text = interaction_text_invoke(text_callback, actor->identity, (sint16)kind);
                if (!text)
                    return 0;
                return TextStatusMessage(text, 0);
            }
            if (flags & 32)
                return flags & 128;
            if (flags & 128 && ((sint16)level_metadata.selected_level) == 8)
                return 8;
            actor->flags[0] = (uint8)(flags | 32);
            bomb = object_callbacks.bomb;
            allowed = 1;
            if (bomb)
                allowed = object_result_invoke(bomb, actor->identity);
            sound = (((uint32)randPSX()) & 1) ? 33 : 34;
            SysPlaySong(2, sound, actor, 0);
            if ((allowed & 0xFF) == 1)
                ObjectRefMultiSYSPOSTMSG0(actor->identity, 21, 3);
            return UseObject(actor->identity);
        case 41:
            mask = actor->flags[0];
            XASSERT(snapshot);
            snapshot->flags = mask;
            return mask;
        case 42:
            XASSERT(snapshot);
            actor->flags[0] = (uint8)snapshot->flags;
        health_update:
            health = (sint16)actor->parameters->health;
            if (health > 0)
                return health;
            flags = actor->flags[0];
            if (flags & 128)
            {
                anim = actor->animation;
                mask = anim->flags[2] & 8;
                if (mask)
                    return animation_show_detail(anim);
                return mask;
            }
            actor->flags[0] = (uint8)(flags | 128);
            (void)event->subject;
            ObjectElectronicDestruction(actor);
            listed = UseObjectAlreadyInList(actor->identity) & 0xFF;
            if (!listed)
                return listed;
        remove_message:
            PickupRemoveUseMsg(actor->identity);
            mask = actor->flags[0] & 8;
            if (mask)
                return mask;
            return SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 45:
            movie = object_callbacks.movie;
            if (!movie)
                return 0x8008E1D0;
            mask = actor->flags[0] & 32;
            if (!mask)
                return mask;
            return object_result_invoke(movie, actor->identity);
        default:
            return 0x8008E214;
    }
}

uint32 AUTOPICKUPObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8008D990, "SCUS_942.40");
    uint32 owner_id, reference_id;
    uint32 code;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    GAME_OBJECT *linked;
    ANIMATION *anim;
    ACTOR_MOVEMENT *motion;
    uint32 flags, height;
    uint32 reply;
    const OBJECT_RESULT_CALLBACK *callback;
    VEC4 player_pos;
    VEC3 pos;
    uint32 dist;
    const VEC3 up = {
        .v = {0, 4096, 0}
    };
    sint32 id;
    VEC3 saved_pos;
    uint16 x, y, z;
    owner_id = event->owner;
    code = event->kind;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    if (code - 2 >= 41)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return AUTOPICKUPObjInit(actor);
        case 5:
            reply = actor->flags[0] & 0xBF;
            actor->flags[0] = (uint8)reply;
            return reply;
        case 6:
            goto enable;
        case 10:
            flags = actor->flags[0] & 0x62;
            if (flags != 0x42)
                return flags;
            motion = player_actor->movement;
            player_pos.u[0] = motion->translation.cur[0].u[0];
            player_pos.u[1] = motion->translation.cur[0].u[1];
            player_pos.u[2] = motion->translation.cur[0].u[2];
            player_pos.u[3] = motion->translation.cur[0].u[3];
            pos.u[0] = actor->animation->frame->world.t[0];
            pos.u[1] = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(&player_pos.xyz, &pos, &dist);
            if ((sint32)dist >= 193)
                goto retry;
            anim = actor->animation;
            actor->flags[0] = (uint8)(actor->flags[0] & 0xFD | 32);
            anim->flags[0] = (uint8)(anim->flags[0] | 8);
            PickupObjectSet(actor->identity, 2, 0, 0, 0);
            PickupObjectTake(0);
            reply = level_pickup_progress.recovered;
            callback = object_callbacks.key;
            ++reply;
            level_pickup_progress.recovered = reply;
            if (callback)
                reply = object_result_invoke(callback, actor->identity);
            return reply;
        case 41:
            id = actor->identity;
            objects = level_object_table();
            reference_id = level_object_from(objects, id)->reference_id;
            if (reference_id != 0xFFFFFFFF)
            {
                linked = ObjectMatchToRefIDByCatID(reference_id, 2);
                if (actor->identity != linked->identity && !(actor->flags[0] & 0x22) && (sint16)linked->parameters->health <= 0)
                    KeyDroppedByNPC(linked);
            }
            if ((actor->flags[0] & 0x22) == 2)
            {
                height = actor->animation->frame->world.t[1];
                height = 0 - height;
                x = actor->animation->frame->world.t[0];
                y = height;
                z = actor->animation->frame->world.t[2];
            }
            else
                x = y = z = 0x7FFF;
            XASSERT(snapshot);
            snapshot->pos.u[0] = x;
            snapshot->pos.u[1] = y;
            snapshot->pos.u[2] = z;
            return z;
        case 42:
            XASSERT(snapshot);
            x = snapshot->pos.u[0];
            y = snapshot->pos.u[1];
            z = snapshot->pos.u[2];
            if (x == 0x7FFF && y == 0x7FFF && z == 0x7FFF)
            {
                id = actor->identity;
                actor->flags[0] = (uint8)(actor->flags[0] & 0xFD);
                objects = level_object_table();
                reference_id = level_object_from(objects, id)->reference_id;
                if (reference_id != 0xFFFFFFFF)
                    SysExeTickQueueTimer(&key_timer, 1, (uintptr)actor, 0xFFFFFFFF);
                anim = actor->animation;
                reply = anim->flags[0] | 8;
                anim->flags[0] = (uint8)reply;
                return reply;
            }
            frame_set_orientation(actor->animation->frame, 0, &up, 0);
            saved_pos.v[0] = (sint16)x;
            saved_pos.v[1] = (sint16)y;
            saved_pos.v[2] = (sint16)z;
            frame_set_position(actor->animation->frame, 0, &saved_pos);
            anim = actor->animation;
            actor->flags[0] = (uint8)((actor->flags[0] | 2) & 0xDF);
            anim->flags[0] = (uint8)(anim->flags[0] & 0xF7);
        enable:
            actor->flags[0] = (uint8)(actor->flags[0] | 64);
            reply = actor->flags[0] & 0x22;
            if (reply != 2)
                return reply;
        retry:
            id = actor->identity;
            return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        default:
            return 0x8008DE00;
    }
}

uint32 BOMBObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80091D08, "SCUS_942.40");
    uint32 owner_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 def_idx;
    uint32 code;
    uint32 flags;
    uint32 state_flags;
    ANIMATION *anim;
    GAME_OBJECT *linked;
    VEC3 pos;
    uint32 is_player, enabled;
    const OBJECT_RESULT_CALLBACK *callback;
    sint16 id, kind, linked_id, health;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        kind = ((sint16)(uint16)level_definition_read(def_idx).classification);
    }
    code = event->kind;
    if (code < 2 || code > 42)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return init_bomb(actor, kind);
        case 5:
            flags = actor->flags[0];
            actor->flags[0] = (uint8)(flags & 0xBF);
            if (kind != 46)
            {
                if (flags & 0x20)
                    return 0x20;
                return InterfaceDeleteBomb();
            }
            CobjRemoveBulletCollisionBoxGobj(actor);
            CobjRemoveCollisionBoxGobj(actor);
            state_flags = actor->flags[1] & 0x80;
            if (state_flags)
                return state_flags;
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return health;
            return InterfaceDeleteBomb();
        case 6:
            flags = actor->flags[0] | 0x40;
            actor->flags[0] = (uint8)flags;
            if (kind != 46)
            {
                if (flags & 0x20)
                    return 0x20;
                return InterfaceAddBomb(actor->identity);
            }
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
            state_flags = actor->flags[1] & 0x80;
            if (state_flags)
                return state_flags;
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return health;
            return InterfaceAddBomb(actor->identity);
        case 13:
            state_flags = actor->flags[1] & 0x80;
            if (state_flags)
                return state_flags;
            if (((sint16)actor->parameters->health) > 0 || kind != 46)
                return 46;
            return ObjectDetonateBomb(actor);
        case 18:
            if (actor->flags[0] & 0x20)
                return 0x20;
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return health;
            use_message_add(actor->identity, 0);
            return SysPostMessage(36, 4, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 19:
            if (actor->flags[0] & 0x20)
                return 0x20;
            PickupRemoveUseMsg(actor->identity);
            return SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 20:
            if (kind != 46)
                goto ACTION_EVENT;
            state_flags = actor->flags[1] & 0x80;
            if (state_flags)
                return state_flags;
            id = actor->identity;
            objects = level_object_table();
            linked_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
            if (linked_id == -1)
                return (uint32)linked_id << 2;
            linked = level_object_from(objects, linked_id)->actor;
            linked->runtime_flags[3] = (uint8)(linked->runtime_flags[3] & 0xFE);
            return NPCEnableGenerator(linked_id);
        case 36:
        case 39:
        ACTION_EVENT:;
            is_player = (uint32)event->subject == player_actor_index;
            if (is_player)
                enabled = (actor->flags[0] >> 5 ^ 1) & 1;
            else
                enabled = actor->flags[1] >> 7 ^ 1;
            if (!enabled)
                return is_player;
            if (is_player)
            {
                actor->flags[0] = (uint8)(actor->flags[0] | 0x20);
                UseBeaconUpdate(actor);
                UseObject(actor->identity);
                if (kind != 46)
                    InterfaceDeleteBomb();
            }
            else
            {
                actor->flags[1] = (uint8)(actor->flags[1] | 0x80);
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 8);
                UseBeaconUpdate(actor);
                NPCHazmatStop((uint32)event->subject);
                InterfaceDeleteBomb();
                anim = actor->animation;
                if (anim->flags[2] & 8)
                    animation_show_detail(anim);
            }
            pos.u[0] = actor->animation->frame->world.t[0];
            pos.u[1] = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            SysPlaySong(1, 20, 0, &pos);
            health = (sint16)actor->parameters->health;
            if (health <= 0)
                return health;
            callback = object_callbacks.bomb_action;
            if (callback)
            {
                return object_action_invoke(callback, actor->identity, ((sint16)(uint16)(uint32)event->subject));
            }
            return 0;
        case 41:
            flags = actor->runtime_flags[3] >> 1 & 1;
            XASSERT(snapshot);
            snapshot->persistent = (uint16)flags;
            state_flags = actor->flags[0] | (uint32)actor->flags[1] << 8;
            snapshot->actor_flags = (uint8)state_flags;
            snapshot->secondary_flags = (uint8)(state_flags >> 8);
            return state_flags;
        case 42:
            XASSERT(snapshot);
            actor->flags[0] = snapshot->actor_flags;
            flags = snapshot->secondary_flags;
            actor->flags[1] = (uint8)flags;
            if (!(flags & 0x80))
                return 0;
            state_flags = actor->runtime_flags[3] | 2;
            actor->runtime_flags[3] = (uint8)state_flags;
            if (!(actor->flags[1] & 0x80))
                return state_flags;
            anim = actor->animation;
            state_flags = anim->flags[2] & 8;
            if (state_flags)
                return animation_show_detail(anim);
            return state_flags;
        default:
            return 0x8009229C;
    }
}

uint32 ObjectDetonateBomb(GAME_OBJECT *actor)
{
    ANIMATION *anim;
    OBJECT_PARAMETERS *params;
    VEC3 pos;
    uint32 detailed;
    FUNCTION_MARKER(0x80091C14, "SCUS_942.40");
    pos.u[0] = actor->animation->frame->world.t[0];
    pos.u[1] = actor->animation->frame->world.t[1];
    pos.u[2] = actor->animation->frame->world.t[2];
    pos.u[1] = 0 - pos.u[1];
    ParticleFire(&pos, 5120, 0x203C5A14, 100, 0, 100);
    InterfaceDeleteBomb();
    PickupRemoveUseMsg(actor->identity);
    params = actor->parameters;
    if ((sint16)params->health > 0)
        params->health = 0;
    anim = actor->animation;
    detailed = anim->flags[2] & 8;
    if (detailed)
        return animation_show_detail(anim);
    return detailed;
}

static uint8 pickup_has_resource(uint32 id, LEVEL_OBJECT_TABLE *objects_ret)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    *objects_ret = level_object_table();
    desc = level_object_from(*objects_ret, id);
    def_idx = desc->definition_index;
    return (uint8)level_definition_read(def_idx).model[0].name[0];
}

intptr PICKUPObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x80090D88, "SCUS_942.40");
    uint32 owner_id, player_id, code, height_limit, saved_flags, mask, resource_tag;
    VEC3 pos;
    VEC4 player_pos;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *motion;
    ANIMATION *anim;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    sint32 id;
    owner_id = event->owner;
    code = event->kind;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    if (code - 2 >= 41)
        return (code - 2) << 2;
    switch (code)
    {
        case 2:
            return (uint32)PICKUPObjInit(actor);
        case 5:
            resource_tag = pickup_has_resource(event->owner, &objects);
            if (!resource_tag)
                return resource_tag;
            CobjRemoveBulletCollisionBoxGobj(actor);
            return (uint32)CobjRemoveCollisionBoxGobj(actor);
        case 6:
            resource_tag = pickup_has_resource(event->owner, &objects);
            if (!resource_tag)
                return resource_tag;
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            return (uint32)CobjAddCollisionBoxGobj(actor, 1, 0, 1, 0);
        case 18:
            mask = actor->flags[0] & 32;
            if (mask)
                return mask;
            if (pickup_has_resource(event->owner, &objects))
            {
                pos.u[0] = actor->animation->frame->world.t[0];
                pos.u[1] = actor->animation->frame->world.t[1];
                pos.u[2] = actor->animation->frame->world.t[2];
                pos.u[1] = 0 - pos.u[1];
            }
            else
            {
                desc = level_object_from(objects, actor->identity);
                pos.u[0] = desc->frame.world.t[0];
                pos.u[1] = desc->frame.world.t[1];
                pos.u[2] = desc->frame.world.t[2];
            }
            motion = player_actor->movement;
            player_pos.u[0] = motion->bounds[0].u[0];
            player_pos.u[1] = motion->bounds[0].u[1];
            player_pos.u[2] = motion->bounds[0].u[2];
            player_pos.u[3] = motion->bounds[0].u[3];
            height_limit = player_pos.u[1] + 105;
            id = actor->identity;
            player_id = player_actor_index;
            SysPostMessage((sint32)pos.u[1] < (sint32)height_limit ? 22 : 23, 4, id, player_id, 0, 0, 0, 0);
            return PickupObjectAddUseMsgs(actor, actor->flags[1]);
        case 19:
            mask = actor->flags[0] & 32;
            if (mask)
                return mask;
            PickupRemoveUseMsg(actor->identity);
            return SysPostMessage(25, 4, actor->identity, player_actor_index, 0, 0, 0, 0);
        case 22:
        case 23:
        case 39:
            mask = actor->flags[0] & 32;
            if (mask)
                return mask;
            player_id = player_actor_index;
            if (((uint32)event->subject) != player_id)
                return player_id;
            if (!(PickupObjectTake(1) & 0xFF))
                return 23;
            return (intptr)pickup_play_sound_and_schedule(event->kind == 23 ? 65 : 36);
        case 41:
            mask = actor->flags[0];
            XASSERT(snapshot);
            snapshot->flags = mask;
            return mask;
        case 42:
            XASSERT(snapshot);
            saved_flags = snapshot->flags;
            actor->flags[0] = (uint8)saved_flags;
            if (!(saved_flags & 32))
                return 0;
            resource_tag = pickup_has_resource(event->owner, &objects);
            if (!resource_tag)
                return resource_tag;
            anim = actor->animation;
            mask = anim->flags[2] & 8;
            if (mask)
                return (uint32)animation_show_detail(anim);
            return mask;
        default:
            return 0x80091208;
    }
}

void LASERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002B820, "SCUS_942.40");
    uint32 owner_id = event->owner;
    uint32 code = event->kind;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    switch (code)
    {
        case 2:
            LASERObjInit(actor);
            break;
        case 5:
            object_sound_queue_remove(&object_sound_queues[OBJECT_SOUND_LASER], 0, 31, actor);
            if ((sint16)actor->parameters->health > 0)
            {
                CobjRemoveCollisionBoxGobj(actor);
                actor->flags[0] &= 0xBF;
            }
            break;
        case 6:
            if ((sint16)actor->parameters->health > 0)
            {
                CobjAddCollisionBoxGobj(actor, 1, 0, 0, 1);
                actor->flags[0] = actor->flags[0] & 0x7F | 0x40;
                object_sound_queue_add(&object_sound_queues[OBJECT_SOUND_LASER], 0, 31, actor);
            }
            break;
        case 26:
            if ((sint16)actor->parameters->health > 0)
            {
                GAME_OBJECT *player = player_actor;
                if ((sint16)player->parameters->health > 0)
                {
                    object_shock_sound_start(player);
                    damage_lethal(player_actor, actor, 89);
                }
            }
            break;
        case 42:
            if ((sint16)actor->parameters->health > 0)
                break;
        case 20:
        case 21:
        {
            ANIMATION *anim = actor->animation;
            OBJECT_PARAMETERS *params;
            if (anim->flags[2] & 8)
                animation_show_detail(anim);
            else
                actor->runtime_flags[3] |= 2;
            params = actor->parameters;
            params->health = 0xFFFF;
        }
        break;
        default:
            break;
    }
}

sint32 NPCGenDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8005EC90, "SCUS_942.40");
    LEVEL_TERRAIN_GENERATOR *spawn;
    sint32 reply;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 id;
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    reply = (sint16)npc_population.spawn_base;
    id = event->owner;
    if (reply < 0)
        npc_population.spawn_base = id;
    spawn = level_terrain_generator_first();
    if (spawn)
    {
        desc = level_object_at(id);
        desc->path = 0;
        desc->definition_index = spawn->model_indices[0];
        memset(&desc->frame.world, 0, sizeof(desc->frame.world));
        desc->frame.world.m[0][0] = 4096;
        desc->frame.world.m[1][1] = 4096;
        desc->frame.world.m[2][2] = 4096;
        LevelCreateGOBJ((sint16)id, &player_animation_clips);
        actor = level_object_at(id)->actor;
        if (!actor->animation)
            EGSDebugAssert(1, NULL, diagnostic_file_npc, 4443);
        npc = memory_alloc(sizeof(NPC_STATE));
        if (!npc)
            EGSDebugAssert(1, NULL, diagnostic_file_npc, 4445);
        npc->target_pending = 0;
        actor->runtime_flags[1] = 0;
        actor->state = npc;
        actor->runtime_flags[0] |= 0x40;
        PlayerCASInit(actor, 0);
        reply = 32;
        npc->flags = 32;
    }
    level_generator_state.enabled_count = 0;
    return reply;
}

static const VEC4 death_pitch = {
    .u = {853, 0, 0, 0}
};
static const uint32 death_pitch_axes[4] = {1, 0, 0, 0};

static uint32 player_event_weapon_offset(sint32 id, uint32 player_id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 weapon;
    uint32 flags;
    if ((uint32)id == player_id)
        return player_weapon_kind << 5;
    desc = level_object_at(id);
    weapon = (uint8)desc->flags;
    if (weapon)
        return weapon << 5;
    flags = desc->flags & 0x3000;
    if (flags == 0x1000)
        return 608;
    return flags == 0x2000 ? 640 : 0;
}

void PLAYERObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002337C, "SCUS_942.40");
    GAME_OBJECT *actor;
    FRAME *created_frame;
    ANIMATION *anim;
    ANIMATION *weapon_anim;
    ACTOR_MOVEMENT *motion;
    uint32 code;
    uint32 owner_id, def_idx, idx;
    uint32 player_id;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 weapon_offset;
    uint32 flags;
    GAME_OBJECT *contact;
    CAMERA *camera, *target_camera;
    uint32 source_id, hang_addr, aim_mode, pitch_axes[4];
    VEC4 pitch;
    sint32 id, roll, strength;
    uint8 tag;
    char diagnostic[24];
    owner_id = event->owner;
    actor = level_object_at(owner_id)->actor;
    code = event->kind;
    motion = actor->movement;
    switch (code)
    {
        case 2:
            init_player(actor, &created_frame);
            TargetInitGobj(actor, 0, ((sint16)level_metadata.selected_level) == 9 ? 3 : 1);
            actor->target->enabled = 2;
            id = actor->identity;
            player_id = player_actor_index;
            target_tracking.locked = 0;
            player_interaction.captured = 0;
            weapon_offset = player_event_weapon_offset(id, player_id);
            PlayerCASInit(actor, weapon_profile(weapon_offset >> 5)->flags >> 3 & 7);
            player_input.actor_idx = actor->identity;
            SniperSetupCamera();
            CASRequestAction(actor->identity, 1);
            id = actor->identity;
            SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
            hang_addr = device_watchdog.hang_address;
            if (hang_addr)
            {
                snprintf(diagnostic, sizeof(diagnostic), "Hung at 0x%8lX", (unsigned long)hang_addr);
                TextAddMarker(actor->identity, diagnostic, 200, (TEXT_GLYPH_BUFFER){0});
                EGSDeviceUnhang();
            }
            return;
        case 7:
        case 8:
            iPlayerShoot(actor, code);
            return;
        case 10:
            sound_tick(actor);
            CASRequestAction(actor->identity, 2);
            if (player_interaction.captured)
            {
                if (particle_system.taser.phase)
                    WeaponTaser(actor, 0);
                player_interaction.captured = 1;
                EGSDeviceControllerVibrate(1, 80, 3);
            }
            if (player_aim.mode)
            {
                id = actor->identity;
                if ((uint32)id == player_actor_index)
                {
                    if (player_weapon_kind == 19)
                        goto update_actor_visibility;
                }
                else
                {
                    desc = level_object_at(id);
                    tag = (uint8)desc->flags;
                    if (tag)
                    {
                        if (tag == 19)
                            goto update_actor_visibility;
                    }
                    else if ((desc->flags & 0x3000) == 0x1000)
                        goto update_actor_visibility;
                }
                id = actor->identity;
                if ((uint32)id == player_actor_index)
                {
                    if (player_weapon_kind == 20)
                        goto update_actor_visibility;
                }
                else
                {
                    desc = level_object_at(id);
                    tag = (uint8)desc->flags;
                    if (tag)
                    {
                        if (tag == 20)
                            goto update_actor_visibility;
                    }
                    else if ((desc->flags & 0x3000) == 0x2000)
                        goto update_actor_visibility;
                }
                EGSDisplayAnimateHMD(actor->animation);
            }
        update_actor_visibility:
            AnimateGobj(actor, 1, 0);
            anim = actor->animation;
            tag = anim->flags[3];
            if ((actor->character_animation->flags[0] & 0x100002) == 0x100002)
                tag |= 1;
            else
                tag &= 0xFE;
            anim->flags[3] = tag;
            if (!(actor->character_animation->flags[1] & 0x100))
                goto clear_actor_marker;
            weapon_offset = player_event_weapon_offset(actor->identity, player_actor_index);
            if ((weapon_profile(weapon_offset >> 5)->flags >> 3 & 7) == 2 && GameCameraGetAction())
                goto clear_actor_marker;
            weapon_anim = weapon_player_animation(actor);
            tag = weapon_anim->flags[0] | 8;
            goto publish_actor_marker;
        clear_actor_marker:
            weapon_anim = weapon_player_animation(actor);
            tag = weapon_anim->flags[0] & 0xF7;
        publish_actor_marker:
            weapon_anim->flags[0] = tag;
            if (!player_interaction.contact)
            {
                motion = actor->movement;
                flags = motion->flags;
                if (flags & 0x40000)
                    motion->flags = flags & 0xFFFBFFFF;
            }
            id = actor->identity;
            player_interaction.contact = 0;
            SysPostMessage(10, 2, id, id, 0, 0, 0, 0);
            return;
        case 11:
            if (!(actor->character_animation->flags[0] & 0x10))
                goto stop_actor_action;
            if (!particle_system.taser.phase && !game_mode.cur && player_aim.allowed)
            {
                id = actor->identity;
                target_tracking.locked = 0;
                CASRequestAction(id, 12);
                CASRequestAction(actor->identity, 43);
                camera_target_lock(0, 0, 0, 0);
                SniperSetMode(1);
                return;
            }
            if (!(actor->character_animation->flags[0] & 0x10))
            {
            stop_actor_action:
                SniperSetMode(0);
                CASRequestAction(actor->identity, 45);
            }
            return;
        case 13:
            roll = (sint32)((uint32)randPSX()) % 5;
            strength = (sint16)actor->parameters->damage < 50 ? 127 : 225;
            EGSDeviceControllerVibrate(0, 1, (uint8)(roll + 5));
            EGSDeviceControllerVibrate(1, strength, (uint8)(roll + 10));
            if ((uint32)event->subject != 65534 && (uint32)event->subject == 666)
            {
                if (player_burning_phase == 2)
                {
                    NPCPutFireOnNPCMove(player_actor_index);
                    if (actor->character_animation->flags[0] & 0x400)
                    {
                        SysPostMessage(13, 4, ((uint32)event->subject), actor->identity, 0, 0, 0, 0);
                        DamageGOBJ(-1, -1, actor->identity, 30, (uint16)((sint16)actor->parameters->capacity ? 77 : 16));
                    }
                    else
                        player_burning_phase = 0;
                }
                else
                {
                    SysPostMessage(13, 4, ((uint32)event->subject), actor->identity, 0, 0, 0, 0);
                    if (!player_burning_phase)
                    {
                        NPCPutFireOnNPCShow(player_actor_index);
                        player_burning_phase = 1;
                    }
                    if (object_fire_contact_enabled)
                    {
                        if (actor->character_animation->flags[0] & 0x400)
                            player_burning_phase = 2;
                        else
                            DamageGOBJ(-1, -1, actor->identity, 60, 77);
                    }
                    NPCPutFireOnNPCMove(player_actor_index);
                }
            }
            if ((sint16)actor->parameters->health <= 0)
            {
                player_input_block_pause(1);
                InterfaceWeaponSelect(0, 0);
                WeaponTaser(actor, 0);
            }
            return;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 35:
        case 36:
            player_interaction.event = event->kind;
            player_interaction.target = (sint16)(uint16)(uint32)event->subject;
            return;
        case 25:
            player_interaction.event = 0;
            player_interaction.target = -1;
            return;
        case 26:
            source_id = event->subject;
            if (source_id != 666)
            {
                def_idx = level_object_at(source_id)->definition_index;
                if (((sint16)(uint16)level_definition_read(def_idx).classification) == 32)
                    goto mark_actor_contact;
            }
            contact = level_object_at(source_id)->actor;
            if (contact->runtime_flags[2] != 9)
                return;
        mark_actor_contact:
            motion = actor->movement;
            player_interaction.contact = 1;
            motion->flags |= 0x40000;
            return;
        case 30:
            if (!(actor->character_animation->flags[0] & 0x02000000))
                return;
            id = actor->identity;
            tag = (uint8)level_object_at(id)->flags;
            if (tag == 18 || tag == 21 && !player_flashlight.node)
                return;
            CASRequestAction(actor->identity, 43);
            return;
        case 32:
            failure_request();
            return;
        case 37:
            source_id = event->subject;
            contact = level_object_at(source_id)->actor;
            aim_mode = player_aim.mode;
            anim = contact->animation;
            anim->depth_bias = 16;
            if (aim_mode)
                CASRequestAction(actor->identity, 13);
            CASRequestAction(actor->identity, 5);
            JoystickDeactivate();
            GameCameraSetModeGetBehind(1, 0, 0);
            EGSDeviceControllerVibrate(0, 1, 3);
            player_interaction.captured = 1;
            player_interaction.capture_fire_blocked = 1;
            return;
        case 38:
            source_id = event->subject;
            contact = level_object_at(source_id)->actor;
            contact->animation->depth_bias = 0;
            GameCameraSetModeGetBehind(0, 0, 0);
            EGSDeviceControllerVibrate(1, 1, 3);
            JoystickActivate();
            player_interaction.captured = 0;
            player_interaction.capture_fire_blocked = 0;
            return;
        case 40:
            if (!player_aim.mode)
            {
                if (particle_system.taser.phase)
                    WeaponTaser(actor, 0);
                CASRequestAction(actor->identity, 46);
            }
            return;
        case 43:
            if (player_burning_phase)
                return;
            if (GameCameraGetAction() != 11)
            {
                if (player_aim.mode)
                    CASRequestAction(actor->identity, 13);
                target_tracking.locked = 0;
                camera_target_lock(0, 0, 0, 0);
                GameCameraSetModeDeath(1, 9, actor, 0, NULL, NULL, 0, 0);
                pitch.u[0] = death_pitch.u[0];
                pitch.u[1] = death_pitch.u[1];
                pitch.u[2] = death_pitch.u[2];
                pitch.u[3] = death_pitch.u[3];
                pitch_axes[0] = death_pitch_axes[0];
                pitch_axes[1] = death_pitch_axes[1];
                pitch_axes[2] = death_pitch_axes[2];
                pitch_axes[3] = death_pitch_axes[3];
                camera = &game_camera;
                for (idx = 0; idx < 4; ++idx)
                {
                    camera->property.value.u[idx] = pitch.u[idx];
                }
                camera = &game_camera;
                for (idx = 0; idx < 4; ++idx)
                {
                    camera->property.axis_enabled[idx] = pitch_axes[idx];
                }
                game_camera.property.copy_related = 1;
                CameraAccessMoveInfo(&game_camera, 1, 7, 1);
                camera = &game_camera;
                camera->property.copy_related = 1;
                target_camera = &game_camera;
                camera->property.value.u[0] = 288;
                CameraAccessMoveInfo(target_camera, 1, 5, 1);
            }
            SysSoundPlayQueuedXA(44, actor->identity);
            game_session.scripted = 1;
            player_fire.trigger_ready = 1;
            return;
        case 44:
            if (GameCameraGetAction() == 11)
            {
                GAME_OBJECT *camera_actor = GameCameraGetPrimaryGobj();
                id = camera_actor->identity;
                SysPostMessage(19, 4, id, id, 0, 0, 0, 0);
            }
            else
            {
                GameCameraSetModeDeath(0, 9, actor, 0, NULL, NULL, 0, 1);
                GameCameraRequestGetBehind();
                GameSysSetLetterBoxMode(0);
                JoystickActivate();
            }
            flags = actor->character_animation->flags[0];
            CASRequestAction(actor->identity, (sint32)flags < 0 ? 99 : 93);
            game_session.scripted = 0;
            return;
        default:
            return;
    }
}

uintptr ObjectElectronicDestruction(GAME_OBJECT *actor)
{
    VEC3 pos;
    uint32 z;
    ANIMATION *anim;
    FUNCTION_MARKER(0x8002DE00, "SCUS_942.40");
    pos.u[0] = actor->animation->frame->world.t[0];
    z = actor->animation->frame->world.t[2];
    pos.u[1] = 0u - actor->animation->frame->world.t[1];
    pos.u[2] = z;
    ParticleSmoke(&pos, 1433, 1);
    anim = actor->animation;
    if (anim->flags[2] & 8)
        animation_show_detail(anim);
    return object_shock_sound_start(actor);
}

static PARTICLE_EFFECT *object_emit_impact(GAME_OBJECT *actor)
{
    FRAME *frame;
    VEC3 pos;
    uint32 x, y, z, dx, dy, dz;
    sint32 axis_y, axis_z;
    FUNCTION_MARKER(0x8002E13C, "SCUS_942.40");
    frame = actor->animation->frame;
    x = frame->world.t[0];
    y = frame->world.t[1];
    z = frame->world.t[2];
    y = 0 - y;
    axis_y = frame->world.m[1][2];
    axis_z = frame->world.m[2][2];
    axis_y = -axis_y;
    dx = EGSMathFIXMul(frame->world.m[0][2], 192);
    dy = EGSMathFIXMul(axis_y, 192);
    dz = EGSMathFIXMul(axis_z, 192);
    pos.u[0] = x - dx;
    pos.u[1] = y - dy - 48;
    pos.u[2] = z - dz;
    return ParticleFireShow(actor->identity, &pos, 1024, 1);
}

static uintptr object_impact_start(GAME_OBJECT *actor)
{
    VEC3 pos;
    uint32 x, y, z, dx, dy, dz;
    FRAME *frame;
    sint32 axis_y, axis_z;
    FUNCTION_MARKER(0x8002E230, "SCUS_942.40");
    if (actor->flags[0] & 2)
        return 2;
    frame = actor->animation->frame;
    actor->flags[0] = (uint8)(actor->flags[0] | 2);
    x = frame->world.t[0];
    y = frame->world.t[1];
    z = frame->world.t[2];
    y = 0 - y;
    axis_y = frame->world.m[1][2];
    axis_z = frame->world.m[2][2];
    axis_y = -axis_y;
    dx = EGSMathFIXMul(frame->world.m[0][2], 192);
    dy = EGSMathFIXMul(axis_y, 192);
    dz = EGSMathFIXMul(axis_z, 192);
    pos.u[0] = x - dx;
    pos.u[1] = y - dy - 48;
    pos.u[2] = z - dz;
    ParticleFireShow(actor->identity, &pos, 1024, 0);
    return object_sound_queue_loop(actor);
}

static uint32 object_impact_stop(GAME_OBJECT *actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x8002E344, "SCUS_942.40");
    flags = actor->flags[0] & 0xFD;
    if (actor->flags[0] & 2)
    {
        actor->flags[0] = (uint8)flags;
        ParticleFireHide(actor->identity);
        return LevelGameOver(actor);
    }
    return flags;
}

static uintptr object_sync_linked_health(GAME_OBJECT *actor, sint16 kind)
{
    OBJECT_PARAMETERS *params;
    GAME_OBJECT *root;
    GAME_OBJECT *part = actor;
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    OBJECT_PARAMETERS *src;
    OBJECT_PARAMETERS *dst;
    uint32 prev_stage;
    FRAME *frame;
    uint32 reply;
    uint32 stage;
    sint16 health;
    FUNCTION_MARKER(0x8002E55C, "SCUS_942.40");
    params = actor->parameters;
    health = (sint16)params->health;
    stage = health < (sint16)params->capacity / 3 ? 2 : health < 2 * (sint16)params->capacity / 3;
    if (kind == 44)
    {
        root = actor;
        part = ObjectMatchToRefID(actor->identity, 56);
        src = root->parameters;
        dst = part->parameters;
    }
    else
    {
        sint16 id = actor->identity;
        objects = level_object_table();
        linked_id = level_object_from(objects, id)->reference_id;
        root = level_object_from(objects, linked_id)->actor;
        src = part->parameters;
        dst = root->parameters;
    }
    reply = src->health;
    dst->health = (uint16)reply;
    prev_stage = root->mode;
    if (stage != prev_stage)
    {
        frame = root->animation->frame;
        part->mode = stage;
        root->mode = stage;
        /* retain the original reads without reproducing guest local storage */
        (void)frame->world.t[0];
        (void)frame->world.t[1];
        (void)frame->world.t[2];
        (void)frame->world.m[0][2];
        reply = -frame->world.m[1][2];
        (void)frame->world.m[2][2];
        if (!prev_stage)
            return (uintptr)object_emit_impact(root);
    }
    return reply;
}

uint32 ObjectBigExplosionFX(sint16 id, VEC3 *pos, sint32 scale, sint32 priority, uint32 duration)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    FUNCTION_MARKER(0x8002A9A8, "SCUS_942.40");
    if (pos != 0)
    {
        desc = level_object_at(id);
        pos->u[0] = desc->actor->animation->frame->world.t[0];
        pos->u[1] = desc->actor->animation->frame->world.t[1];
        pos->u[2] = desc->actor->animation->frame->world.t[2];
        pos->u[1] = 0 - pos->u[1];
        ParticleExplosion(-1, pos, scale, 1);
    }
    GameCameraShakeStart(NULL, priority, 1, &camera_explosion_shake_amplitude, NULL, pos, 0);
    return EGSDisplaySetFlashTime(duration);
}

void DOORObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8008EDEC, "SCUS_942.40");
    uint32 owner_id, source_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    uint32 secondary_flags;
    uint32 mask;
    ANIMATION *anim;
    FRAME *frame;
    ACTOR_MOVEMENT *motion;
    OBJECT_PARAMETERS *params;
    GAME_OBJECT *linked, *contact;
    uint32 snapshot_flags, pitch;
    VEC3 contact_pos;
    VEC3 pos;
    VEC4 rotation;
    VEC3 angles;
    sint32 id, kind, linked_id, linked_kind;
    VEC3 path0, path1;
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    id = actor->identity;
    kind = 666;
    if (id != 666)
    {
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
    }
    if ((uint32)event->kind - 2 >= 41)
        return;
    switch ((uint32)event->kind)
    {
        case 2:
        {
            DOORObjInit(actor, kind);
            return;
        }
        case 5:
            if (!(actor->flags[1] & 128))
                CobjRemoveBulletCollisionBoxGobj(actor);
            {
                CobjRemoveCollisionBoxGobj(actor);
                return;
            }
        case 6:
            if (!(actor->flags[1] & 128))
                CobjAddBulletCollisionBoxGobj(actor, 1, 0, actor->runtime_flags[0] >> 4 & 1);
            {
                CobjAddCollisionBoxGobj(actor, 1, 0, 1, 1);
                return;
            }
        case 10:
            if (actor->flags[0] & 16)
                return;
            goto apply_type;
        case 13:
            if ((sint32)(uint32)((sint16)actor->parameters->health) > 0)
                return;
            if (!(actor->runtime_flags[0] & 16))
                return;
            anim = actor->animation;
            if (anim->flags[2] & 8)
            {
                animation_show_detail(anim);
                {
                    EGSDisplayRemoveDamage(actor);
                    return;
                }
            }
            actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            {
                ObjectRemoveAndIgnoreBulletHoles(actor);
                return;
            }
        case 18:;
            if (actor->flags[0] & 16)
            {
                use_message_add(actor->identity, 3);
                return;
            }
            if (actor->flags[0] & 32)
                return;
            if (kind == 97 || kind == 84)
                return;
            {
                SysPostMessage(24, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
                return;
            }
        case 19:;
            if (actor->flags[0] & 32)
                return;
            if (actor->flags[0] & 16)
            {
                PickupRemoveUseMsg(actor->identity);
                return;
            }
            if (kind == 97 || kind == 84)
                return;
            {
                SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
                return;
            }
        case 20:;
            if (actor->flags[0] & 8 && (kind == 7 || kind == 59))
                return;
            if (kind == 97 || kind == 84)
            {
                actor->flags[0] = (uint8)(actor->flags[0] & 0xEF);
                params = actor->parameters;
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
                params->health = 0xFFFF;
                return;
            }
            goto activate;
        case 21:
        activate:;
            actor->flags[0] = (uint8)(actor->flags[0] | 8);
            if (!(actor->flags[1] & 128))
                ObjectRemoveAndIgnoreBulletHoles(actor);
            if (kind == 62)
                goto activate_group;
            door_audio_start(actor);
            if (kind == 126)
                reveal(actor);
            goto apply_type;
        case 24:
        activate_group:
            mask = actor->flags[0] & 16;
            if (mask)
                return;
            door_audio_start(actor);
            switch (kind)
            {
                case 6:
                case 10:
                case 73:
                case 96:
                case 113:
                case 118:
                case 126:
                    side(actor, (uint32)event->subject);
                    id = actor->identity;
                    objects = level_object_table();
                    linked_id = level_object_from(objects, id)->reference_id;
                    while (linked_id != -1)
                    {
                        desc = level_object_from(objects, linked_id);
                        linked = desc->actor;
                        if (linked && linked->runtime_flags[2] == 9)
                        {
                            linked->flags[0] = (uint8)(linked->flags[0] | 0x28);
                            side(linked, (uint32)event->subject);
                            if (!(linked->flags[1] & 128))
                                ObjectRemoveAndIgnoreBulletHoles(linked);
                            if (kind == 126)
                                reveal(actor);
                            linked_kind = 666;
                            if (linked_id != 666)
                            {
                                def_idx = level_object_at(linked_id)->definition_index;
                                defs = level_definition_table();
                                linked_kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
                            }
                            advance(linked, linked_kind);
                        }
                        objects = level_object_table();
                        linked_id = level_object_from(objects, linked_id)->reference_id;
                    }
                    break;
                case 62:
                    if (actor->flags[0] & 32)
                        return;
                    actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 2);
                    MovementAddGobj(actor);
                    motion = actor->movement;
                    motion->rotation.next[3].u[0] += 279620;
                    motion = actor->movement;
                    motion->rotation.next[3].u[1] = motion->rotation.next[3].u[1];
                    motion = actor->movement;
                    motion->rotation.next[3].u[2] = motion->rotation.next[3].u[2];
                    SysPlaySong(0, 27, actor, 0);
                    break;
                default:
                    break;
            }
            actor->flags[0] = (uint8)(actor->flags[0] | 0x28);
            if (!(actor->flags[1] & 128))
                ObjectRemoveAndIgnoreBulletHoles(actor);
            if (event->kind == 24)
            {
                SysPostMessage(25, 3, actor->identity, player_actor_index, 0, 0, 0, 0);
            }
        apply_type:
        {
            advance(actor, kind);
            return;
        }
        case 26:
            if ((actor->flags[1] & 7) != 4)
            {
                SysPostMessage(26, 4, actor->identity, player_actor_index, 0, 0, 0, 0);
            }
            if (kind == 126)
                return;
            if (((actor->flags[0] | (uint32)actor->flags[1] << 8) & 0x8048) != 0x48)
                return;
            source_id = event->subject;
            objects = level_object_table();
            desc = level_object_from(objects, source_id);
            contact = desc->actor;
            if (!(actor->flags[0] & 128))
                return;
            motion = actor->movement;
            PathGetPoint(actor, 0, &path0);
            PathGetPoint(actor, 1, &path1);
            if (path0.v[1] < path1.v[1] && motion->path_reverse == 1)
                goto compare_height;
            if (path1.v[1] >= path0.v[1])
                return;
            if (motion->path_reverse)
                return;
        compare_height:
            pos.u[0] = actor->animation->frame->world.t[0];
            pos.u[1] = actor->animation->frame->world.t[1];
            pos.u[2] = actor->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            contact_pos.u[0] = contact->animation->frame->world.t[0];
            contact_pos.u[1] = contact->animation->frame->world.t[1];
            contact_pos.u[2] = contact->animation->frame->world.t[2];
            contact_pos.u[1] = 0 - contact_pos.u[1];
            if ((sint32)contact_pos.u[1] >= (sint32)pos.u[1])
                return;
            actor->flags[0] = (uint8)(actor->flags[0] & 0x7F);
            if (motion->path_reverse)
            {
                motion->path_point = 1;
                motion->path_reverse = 0;
            }
            else
            {
                motion->path_point = 0;
                motion->path_reverse = 1;
            }
            if (kind != 7)
                return;
            actor->flags[0] = (uint8)(actor->flags[0] ^ 5);
            return;
        case 27:;
            mask = actor->flags[0] & 0xEF;
            if (actor->flags[0] & 16)
                actor->flags[0] = (uint8)mask;
            return;
        case 41:
            snapshot_flags = actor->runtime_flags[3];
            snapshot_flags = snapshot_flags >> 1 & 1;
            if (actor->flags[0] & 64)
                snapshot_flags |= actor->movement->path_point << 16;
            snapshot->persistent = (uint16)snapshot_flags;
            snapshot->path_point = (sint16)(uint16)(snapshot_flags >> 16);
            if (actor->flags[0] & 1 && kind != 62)
                actor->flags[0] = (uint8)(actor->flags[0] ^ 2);
            secondary_flags = actor->flags[1];
            snapshot->actor_flags = actor->flags[0];
            snapshot->secondary_flags = (uint8)secondary_flags;
            if (!(actor->flags[0] & 1))
                return;
            mask = actor->flags[0] ^ 2;
            if (kind != 62)
                actor->flags[0] = (uint8)mask;
            return;
        case 42:
            if ((sint16)(uint16)snapshot->persistent)
                actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
            else if ((sint16)actor->parameters->health <= 0)
            {
                anim = actor->animation;
                if (anim->flags[2] & 8)
                    animation_show_detail(anim);
            }
            actor->flags[0] = snapshot->actor_flags;
            secondary_flags = snapshot->secondary_flags;
            actor->flags[1] = (uint8)secondary_flags;
            if (kind == 62)
            {
                if (!(actor->flags[0] & 1))
                    return;
                motion = actor->movement;
                actor->flags[1] = (uint8)(secondary_flags & 0xF8 | 4);
                rotation.u[0] = motion->rotation.cur[0].u[0];
                rotation.u[1] = motion->rotation.cur[0].u[1];
                rotation.u[2] = motion->rotation.cur[0].u[2];
                rotation.u[3] = motion->rotation.cur[0].u[3];
                pitch = rotation.u[0];
                rotation.u[0] += 1012;
                if ((sint32)rotation.u[0] >= 2049)
                    rotation.u[0] = pitch - 3084;
                else if ((sint32)rotation.u[0] < -2048)
                    rotation.u[0] = pitch + 5108;
                frame = actor->animation->frame;
                {
                    frame_set_rotation_yxz(frame, NULL, &rotation.xyz);
                    return;
                }
            }
            if (actor->flags[0] & 8)
            {
                actor->flags[0] = (uint8)(actor->flags[0] & 0xF7 ^ 1);
            }
            if (actor->flags[0] & 64)
            {
                motion = actor->movement;
                motion->path_point = ((uint32)((sint16)(uint16)snapshot->path_point));
                motion = actor->movement;
                motion->path_reverse = motion->path_point != 0;
                {
                    PathSetPositionToPoint(actor, actor->movement->path_point);
                    return;
                }
            }
            if (!(actor->flags[0] & 1))
                return;
            angles.u[0] = 0;
            angles.u[1] = (actor->flags[0] & 2) ? 1024 : -1024;
            angles.u[2] = 0;
            frame_rotate_local_yxz(actor->animation->frame, &angles);
            actor->flags[0] = (uint8)(actor->flags[0] ^ 2);
            return;
        default:
            return;
    }
}

static uint32 ROTATINGObjInit(GAME_OBJECT *actor)
{
    ANIMATION *anim;
    FUNCTION_MARKER(0x801502F0, "FULL.INIT.OVL");
    actor->runtime_flags[2] = (uint8)0;
    LevelCreateGOBJ(actor->identity, 0);
    anim = actor->animation;
    anim->flags[1] = (uint8)64;
    MovementGobjInit(actor, 0, NULL, NULL, 0);
    PhysicsGobjBasicInit(actor, 0x2000, 1);
    return CollisionGobjBasicInit(actor, actor->movement->translation.cur[0].u[1], 0x666, 0x1000, 0x800, 0);
}

uint32 ROTATINGObjDispatch(const LOCAL_EVENT *event, OBJECT_SNAPSHOT *snapshot)
{
    FUNCTION_MARKER(0x8002CE64, "SCUS_942.40");
    uint32 owner_id = event->owner;
    uint16 code = event->kind;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, owner_id)->actor;
    ACTOR_MOVEMENT *motion;
    uint32 flags;
    switch (code)
    {
        case 2:
            return ROTATINGObjInit(actor);
        case 5:
            CobjRemoveBulletCollisionBoxGobj(actor);
            MovementRemoveGobj(actor);
            object_sound_queue_remove(&object_sound_queues[OBJECT_SOUND_ROTATING], 0, 15, actor);
            flags = actor->flags[0] & 0xBF;
            actor->flags[0] = (uint8)flags;
            return flags;
        case 6:
            CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
            actor->flags[0] = (uint8)(actor->flags[0] & 0x7F);
            MovementAddGobj(actor);
            motion = actor->movement;
            motion->rotation.next[2].u[0] = 0;
            motion->rotation.next[2].u[1] = 0;
            motion->rotation.next[2].u[2] = 0x2AAAAA;
            // define the originally unproduced fourth word
            motion->rotation.next[2].u[3] = 0;
            object_sound_queue_add(&object_sound_queues[OBJECT_SOUND_ROTATING], 0, 15, actor);
            flags = actor->flags[0] | 0x40;
            actor->flags[0] = (uint8)flags;
            return flags;
        default:
            return code < 6 ? 2 : 6;
    }
}

void CAMERAObjDispatch(const LOCAL_EVENT *event)
{
    FUNCTION_MARKER(0x8002134C, "SCUS_942.40");
    uint32 owner_id, player_id;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    GAME_OBJECT *target_actor;
    LEVEL_OBJECT_DESCRIPTOR *linked_desc, *desc;
    GAME_OBJECT *player;
    ANIMATION *anim;
    FRAME *frame;
    CAMERA *camera;
    CAMERA_CHANNEL *channel;
    const VEC4 *sample;
    uint32 linked_id;
    uint32 formats[4], sample_idx;
    VEC3 samples[4];
    uint8 completion[2], final_mode = 1, actor_flags;
    sint32 id, kind, voice, level;
    const uint32 channel_index[4] = {
        3,
        3,
        2,
        2,
    };
    owner_id = event->owner;
    objects = level_object_table();
    actor = level_object_from(objects, owner_id)->actor;
    if (!actor)
        return;
    if ((uint32)event->kind == 2)
    {
        id = actor->identity;
        if (id == 666)
            return;
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
        if (kind != 8 && kind != 9)
            return;
        params = actor->parameters;
        actor->runtime_flags[2] = 0;
        params->health = 10;
        actor->flags[0] = 0;
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] | 2);
        anim = memory_alloc(sizeof(*anim));
        actor->animation = anim;
        anim->master = NULL;
        anim->lighting = NULL;
        anim->tracks = NULL;
        anim->rot = NULL;
        anim->faces = NULL;
        frame_create(&actor->animation->frame);
        id = actor->identity;
        objects = level_object_table();
        level_object_from(objects, id)->flags = 0;
        id = actor->identity;
        frame = actor->animation->frame;
        frame_set_matrix(frame, NULL, &level_object_from(objects, id)->frame.world);
        PathSetupEX(actor, 1);
        return;
    }
    if ((uint32)event->kind == 19)
    {
        actor->parameters->health = 0;
        return;
    }
    if ((uint32)event->kind != 10 && (uint32)event->kind != 18)
        return;
    if ((uint32)event->kind == 18)
    {
        id = actor->identity;
        if (id == 666)
            return;
        def_idx = level_object_from(objects, id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) != 8)
            return;
        if ((sint16)actor->parameters->health <= 0 || player_demo.active)
            return;
        script_camera_active = 1;
        use_messages_suspend();
        GameSysSetLetterBoxMode(2);
        if (player_aim.mode)
            CASRequestAction(player_actor_index, 13);
        id = actor->identity;
        objects = level_object_table();
        desc = level_object_from(objects, id);
        linked_id = desc->reference_id;
        if (linked_id == 0xFFFFFFFF)
            target_actor = actor;
        else
        {
            linked_desc = level_object_from(objects, linked_id);
            target_actor = linked_desc->actor;
            voice = -1;
            if (id != 666)
            {
                def_idx = desc->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
            }
            if (id != 666 && kind == 93)
            {
                voice = linked_desc->setting;
                target_actor = actor;
            }
            else
            {
                id = target_actor->identity;
                objects = level_object_table();
                linked_id = level_object_from(objects, id)->reference_id;
                if (linked_id != 0xFFFFFFFF && linked_id != 666)
                {
                    linked_desc = level_object_from(objects, linked_id);
                    def_idx = linked_desc->definition_index;
                    defs = level_definition_table();
                    if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 93)
                        voice = linked_desc->setting;
                }
            }
            if (voice == -1)
            {
                if (((sint16)level_metadata.selected_level) == 19)
                    actor->flags[0] = 1;
            }
            else
            {
                SysSoundQueueXA(((sint16)level_metadata.selected_level), voice);
                level = ((sint16)level_metadata.selected_level);
                CASRequestAction(player_actor_index, level == 0 || level == 7 ? 92 : 98);
            }
        }
        GameCameraSetModeScripted(1, actor, target_actor, 1);
    }
    completion[0] = 1;
    completion[1] = 0;
    if (!actor->flags[0])
    {
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
        camera_endpoints(actor);
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    }
    if ((sint16)actor->parameters->health > 0)
    {
        if (actor->movement)
            PathHandleOneWay(actor, 1, &completion[0], &completion[1]);
        id = actor->identity;
        objects = level_object_table();
        linked_id = level_object_from(objects, id)->reference_id;
        if (linked_id == 0xFFFFFFFF)
            final_mode = 0;
        else
        {
            target_actor = level_object_from(objects, linked_id)->actor;
            final_mode = 0;
            if (target_actor && target_actor->movement)
                path_sync(actor, target_actor);
        }
    }
    for (sample_idx = 0; sample_idx < 4; ++sample_idx)
    {
        camera = &game_camera;
        channel = &camera->channels[channel_index[sample_idx]];
        formats[sample_idx] = channel->format;
        sample = (sample_idx & 1) ? &channel->input.pos : &channel->value;
        samples[sample_idx].u[0] = sample->u[0];
        if (formats[sample_idx])
        {
            samples[sample_idx].u[1] = sample->u[1];
            samples[sample_idx].u[2] = sample->u[2];
            (void)sample->u[3];
        }
        else
        {
            samples[sample_idx].u[1] = 0;
            samples[sample_idx].u[2] = 0;
        }
    }
    if (completion[0] && !(uint8)SysSoundIsXAPlaying() && samples[0].u[0] - samples[1].u[0] + 3 < 7 && samples[0].u[1] - samples[1].u[1] + 3 < 7 && samples[0].u[2] - samples[1].u[2] + 3 < 7 && samples[2].u[0] - samples[3].u[0] + 3 < 7 && samples[2].u[1] - samples[3].u[1] + 3 < 7 && samples[2].u[2] - samples[3].u[2] + 3 < 7)
        actor->parameters->health = 0;
    if ((sint16)actor->parameters->health > 0)
    {
        id = actor->identity;
        SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        return;
    }
    player_id = player_input.actor_idx;
    objects = level_object_table();
    actor_flags = actor->flags[0];
    player = level_object_from(objects, player_id)->actor;
    if (actor_flags)
        final_mode = 1;
    GameCameraSetModeScripted(0, player, player, final_mode);
    GameCameraRequestGetBehind();
    GameSysSetLetterBoxMode(0);
    script_camera_active = 0;
    use_messages_resume();
    if (game_session.hard)
        TextStatusMessage("Playing on HARD difficulty", 80);
}

uint32 ObjectTeleportPlayer(sint16 id, sint32 sector)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    VEC3 dir;
    VEC4 player_pos;
    VEC3 pos;
    GAME_OBJECT *linked;
    ACTOR_MOVEMENT *motion;
    FRAME *frame;
    VEC3 n, origin;
    VEC3 local_pos;
    sint32 sector_id = sector;
    uint8 orient = 1;
    FUNCTION_MARKER(0x8002CFAC, "SCUS_942.40");
    desc = level_object_at(id);
    dir.u[0] = desc->frame.world.m[0][2];
    dir.u[1] = desc->frame.world.m[1][2];
    dir.u[2] = desc->frame.world.m[2][2];
    pos.u[0] = desc->frame.world.t[0];
    pos.u[1] = desc->frame.world.t[1];
    pos.u[2] = desc->frame.world.t[2];
    if (sector < 0)
    {
        motion = player_actor->movement;
        player_pos.u[0] = motion->translation.cur[0].u[0];
        player_pos.u[1] = motion->translation.cur[0].u[1];
        player_pos.u[2] = motion->translation.cur[0].u[2];
        player_pos.u[3] = motion->translation.cur[0].u[3];
        pos.u[1] = player_pos.u[1];
        if (sector < -1)
            orient = 0;
        else
        {
            linked = ObjectMatchToRefIDByCatID(id, 9);
            if (linked && id != linked->identity)
            {
                frame = linked->animation->frame;
                n.u[0] = frame->world.m[0][2];
                n.u[1] = -frame->world.m[1][2];
                n.u[2] = frame->world.m[2][2];
                origin.u[0] = frame->world.t[0];
                origin.u[1] = 0u - frame->world.t[1];
                origin.u[2] = frame->world.t[2];
                if ((sint32)((player_pos.u[0] - origin.u[0]) * n.u[0] + (player_pos.u[2] - origin.u[2]) * n.u[2]) > 0 != (sint32)((pos.u[0] - origin.u[0]) * n.u[0] + (pos.u[2] - origin.u[2]) * n.u[2]) > 0)
                {
                    frame = linked->animation->frame;
                    frame_transform_point(&pos, NULL, &frame->world, &local_pos);
                    local_pos.u[2] = 0 - local_pos.u[2];
                    frame = linked->animation->frame;
                    frame_transform_point(&local_pos, &frame->world, NULL, &pos);
                    dir.u[0] = 0 - dir.u[0];
                    dir.u[2] = 0 - dir.u[2];
                    dir.u[1] = 0 - dir.u[1];
                }
            }
        }
        sector_id = (sint16)level_current_sector;
    }
    if (orient)
        return TerrainZoomAndOrient(&pos, &dir, sector_id);
    return TerrainZoom(&pos, sector_id);
}

static void object_pair_explode(GAME_OBJECT *actor, sint16 kind, sint32 source_id)
{
    VEC3 origin;
    VEC3 pos;
    VEC3 offset;
    GAME_OBJECT *root;
    GAME_OBJECT *part;
    LEVEL_OBJECT_TABLE objects;
    uint32 accel_z;
    OBJECT_PARAMETERS *params;
    ACTOR_MOVEMENT *motion;
    uint32 sample, impulse, spin;
    VEC3 axis;
    sint32 id, linked_id;
    FUNCTION_MARKER(0x8002E6F4, "SCUS_942.40");
    origin.u[0] = actor->animation->frame->world.t[0];
    origin.u[1] = actor->animation->frame->world.t[1];
    origin.u[2] = actor->animation->frame->world.t[2];
    origin.u[1] = 0 - origin.u[1];
    if (kind == 44)
    {
        root = actor;
        part = ObjectMatchToRefID(root->identity, 56);
        params = part->parameters;
        params->health = root->parameters->health;
        part->flags[0] = (uint8)(part->flags[0] | 0x80);
    }
    else
    {
        part = actor;
        id = part->identity;
        objects = level_object_table();
        linked_id = level_object_from(objects, id)->reference_id;
        root = level_object_from(objects, linked_id)->actor;
        params = root->parameters;
        params->health = part->parameters->health;
        root->flags[0] = (uint8)(root->flags[0] | 0x80);
    }
    if (root->mode)
        ParticleFireHide(root->identity);
    part->mode = 3;
    object_pair_update(root, 3);
    axis.v[0] = root->animation->frame->world.m[0][2];
    axis.v[1] = root->animation->frame->world.m[1][2];
    axis.v[2] = root->animation->frame->world.m[2][2];
    axis.v[1] = -axis.v[1];
    offset.u[0] = EGSMathFIXMul(axis.v[0], 192);
    offset.u[1] = EGSMathFIXMul(axis.v[1], 192);
    offset.u[2] = EGSMathFIXMul(axis.v[2], 192);
    pos.u[0] = origin.u[0] + offset.u[0];
    pos.u[1] = origin.u[1] + offset.u[1];
    pos.u[2] = origin.u[2] + offset.u[2];
    ParticleExplosion(-1, &pos, 4096, 0);
    pos.u[0] = origin.u[0] - offset.u[0];
    pos.u[1] = origin.u[1] - offset.u[1];
    pos.u[2] = origin.u[2] - offset.u[2];
    ParticleExplosion(-1, &pos, 4096, 0);
    DamageExplosion(source_id, &origin, 0);
    MovementAddGobj(root);
    root->flags[0] = (uint8)(root->flags[0] | 8);
    ObjectRemoveAndIgnoreBulletHoles(root);
    ObjectRemoveAndIgnoreBulletHoles(part);
    id = root->identity;
    objects = level_object_table();
    linked_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
    if (linked_id != -1)
        ObjectRemoveAndIgnoreBulletHoles(level_object_from(objects, linked_id)->actor);
    sample = randPSX() & 7;
    impulse = impulses[sample][0];
    motion = root->movement;
    motion->translation.next[3].u[0] = motion->translation.next[3].u[0];
    motion = root->movement;
    motion->translation.next[3].u[1] += impulse;
    motion = root->movement;
    accel_z = motion->translation.next[3].u[2];
    spin = impulses[sample][1];
    motion->translation.next[3].u[2] = accel_z;
    motion = root->movement;
    motion->rotation.next[3].u[0] = motion->rotation.next[3].u[0];
    motion = root->movement;
    motion->rotation.next[3].u[1] = motion->rotation.next[3].u[1];
    motion = root->movement;
    motion->rotation.next[3].u[2] += spin;
    id = root->identity;
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

static uint32 object_pair_update(GAME_OBJECT *actor, uint32 stage)
{
    ANIMATION *anim;
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    GAME_OBJECT *linked;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    OBJECT_PARAMETERS *params;
    sint16 id;
    FUNCTION_MARKER(0x8002E390, "SCUS_942.40");
    id = actor->identity;
    anim = actor->animation;
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    actor->mode = stage;
    if (anim->flags[2] & 8)
        animation_show_detail(anim);
    if (linked_id == 0xFFFFFFFF)
        return linked_id * 4;
    objects = level_object_table();
    linked = level_object_from(objects, linked_id)->actor;
    if (linked->flags[0] & 2)
        SysPostMessage(20, 5, actor->identity, (sint32)linked_id, 0, 0, 0, 0);
    if (linked->mode >= stage)
        return 666;
    linked->mode = stage;
    if (linked_id != 666)
    {
        objects = level_object_table();
        def_idx = level_object_from(objects, linked_id)->definition_index;
        defs = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) == 52 && !stage)
        {
            anim = linked->animation;
            if (anim->flags[2] & 8)
                animation_show_detail(anim);
            params = linked->parameters;
            linked->flags[0] = (uint8)(linked->flags[0] | 0x80);
            params->health = 0;
        }
    }
    params = linked->parameters;
    params->damage = 0;
    params = linked->parameters;
    params->damage_source = actor->identity;
    return DamageGOBJ(-1, actor->identity, linked->identity, ((sint16)linked->parameters->health), 15);
}

static uint32 side(GAME_OBJECT *actor, sint32 id)
{
    FRAME *frame;
    ACTOR_MOVEMENT *motion;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *target;
    VEC4 pos;
    uint32 flags;
    uint32 dot;
    uint32 dir_x, dir_z, ox, oz;
    FUNCTION_MARKER(0x8008E280, "SCUS_942.40");
    frame = actor->animation->frame;
    dir_x = frame->world.m[0][2];
    (void)(uint32)frame->world.m[1][2];
    dir_z = frame->world.m[2][2];
    ox = frame->world.t[0];
    (void)(uint32)frame->world.t[1];
    oz = frame->world.t[2];
    objects = level_object_table();
    target = level_object_from(objects, id)->actor;
    if ((uint32)target->runtime_flags[2] - 1 >= 2)
        target = player_actor;
    motion = target->movement;
    pos.u[0] = motion->translation.cur[0].u[0];
    pos.u[1] = motion->translation.cur[0].u[1];
    pos.u[2] = motion->translation.cur[0].u[2];
    pos.u[3] = motion->translation.cur[0].u[3];
    dot = (pos.u[0] - ox) * dir_x;
    dot += (pos.u[2] - oz) * dir_z;
    flags = actor->flags[0];
    if ((sint32)dot > 0)
        flags &= 0xFD;
    else
        flags |= 2;
    actor->flags[0] = (uint8)flags;
    return flags;
}

static uint32 reveal(GAME_OBJECT *actor)
{
    uint32 flags;
    ANIMATION *anim;
    FUNCTION_MARKER(0x8008E3BC, "SCUS_942.40");
    flags = actor->flags[0] & 1;
    if (flags)
    {
        anim = actor->animation;
        flags = anim->flags[0] & 0xF7;
        anim->flags[0] = (uint8)flags;
    }
    return flags;
}

static uint32 goal(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_TABLE initial_objects;
    LEVEL_DEFINITION_TABLE defs;
    uint32 linked_id;
    uint32 actors = 1;
    uint32 def_idx;
    GAME_OBJECT *linked;
    sint32 id, kind;
    FUNCTION_MARKER(0x8008E5D4, "SCUS_942.40");
    id = actor->identity;
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    if ((sint16)linked_id == -1)
        return 0;
    defs = level_definition_table();
    initial_objects = objects;
    for (;;)
    {
        id = (sint16)linked_id;
        kind = 666;
        if (id != 666)
        {
            def_idx = level_object_from(objects, id)->definition_index;
            kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
        }
        if (kind == 14)
        {
            LevelDoEOL(0);
            return 1;
        }
        if (kind != 34)
        {
            ++actors;
            if ((sint16)actors >= 3)
                return 0;
            linked = level_object_from(initial_objects, id)->actor;
            if (!linked || (uint32)linked->runtime_flags[2] != (uint32)actor->runtime_flags[2])
                return 0;
        }
        objects = level_object_table();
        linked_id = level_object_from(objects, id)->reference_id;
        if ((sint16)linked_id == -1)
            return 0;
    }
}

static void explode(GAME_OBJECT *actor, sint16 kind, sint32 source_id, uint8 *dispose)
{
    FUNCTION_MARKER(0x8002DEB8, "SCUS_942.40");
    VEC3 pos;
    uint32 z, impulse, pitch_impulse, roll_impulse;
    ACTOR_MOVEMENT *motion;
    sint32 id;
    pos.u[0] = actor->animation->frame->world.t[0];
    z = actor->animation->frame->world.t[2];
    pos.u[1] = 0u - actor->animation->frame->world.t[1];
    pos.u[2] = z;
    DamageExplosion(source_id, &pos, 0);
    if (kind != 61 && kind != 102)
        return;
    actor->flags[0] = (uint8)(actor->flags[0] | 8);
    MovementAddGobj(actor);
    impulse = 32 * (327 * (randPSX() % 10) + 3276);
    motion = actor->movement;
    motion->translation.next[3].u[0] = motion->translation.next[3].u[0];
    motion = actor->movement;
    motion->translation.next[3].u[1] += impulse;
    motion = actor->movement;
    motion->translation.next[3].u[2] = motion->translation.next[3].u[2];
    pitch_impulse = randPSX() % 15 * 4096u / 360 * 4096;
    roll_impulse = randPSX() % 15 * 4096u / 360 * 4096;
    motion = actor->movement;
    motion->rotation.next[3].u[0] += pitch_impulse;
    motion = actor->movement;
    motion->rotation.next[3].u[1] = motion->rotation.next[3].u[1];
    motion = actor->movement;
    motion->rotation.next[3].u[2] += roll_impulse;
    ObjectRemoveAndIgnoreBulletHoles(actor);
    *dispose = 0;
    id = actor->identity;
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

static uint32 advance(GAME_OBJECT *actor, sint32 kind)
{
    FUNCTION_MARKER(0x8008E764, "SCUS_942.40");
    ACTOR_MOVEMENT *motion;
    ANIMATION *anim;
    uint32 flags, secondary_flags, actor_flags, stop_w, phase, idx;
    VEC4 angles, vel;
    VEC3 impulse;
    uint32 stop_x, stop_y, stop_z;
    sint32 id;
    uint8 changed, wide;
    if (kind == 62)
    {
        motion = actor->movement;
        for (idx = 0; idx < 4; ++idx)
        {
            angles.u[idx] = motion->rotation.cur[0].u[idx];
        }
        phase = actor->flags[1] & 7;
        if (phase == 2)
        {
            impulse.u[1] = 0;
            impulse.u[2] = 0;
            if ((sint32)angles.u[0] > 0)
                impulse.u[0] = 699050;
            else
            {
                impulse.u[0] = -279620;
                actor->movement->collision_response.u[3] = 2662;
                motion = actor->movement;
                stop_x = door_rotation_stop.u[0];
                stop_y = door_rotation_stop.u[1];
                stop_z = door_rotation_stop.u[2];
                motion->rotation.next[2].u[0] = stop_x;
                motion->rotation.next[2].u[1] = stop_y;
                motion->rotation.next[2].u[2] = stop_z;
                stop_w = door_rotation_stop.u[3];
                motion->rotation.next[2].u[3] = stop_w;
                actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 3);
            }
            motion = actor->movement;
            motion->rotation.next[3].u[0] += impulse.u[0];
            motion = actor->movement;
            motion->rotation.next[3].u[1] += impulse.u[1];
            motion = actor->movement;
            motion->rotation.next[3].u[2] += impulse.u[2];
        }
        else if (phase == 3)
        {
            if ((sint32)angles.u[0] >= 228)
            {
                motion = actor->movement;
                for (idx = 0; idx < 4; ++idx)
                {
                    vel.u[idx] = motion->rotation.cur[2].u[idx];
                }
                vel.u[0] = 0 - vel.u[0];
                motion = actor->movement;
                for (idx = 0; idx < 4; ++idx)
                {
                    motion->rotation.next[2].u[idx] = vel.u[idx];
                }
                actor->flags[1] = (uint8)(actor->flags[1] & 0xF8 | 4);
            }
        }
        else
        {
            if ((sint32)angles.u[0] <= 0)
            {
                motion = actor->movement;
                for (idx = 0; idx < 4; ++idx)
                {
                    vel.u[idx] = motion->rotation.cur[2].u[idx];
                }
                vel.u[0] = 0 - vel.u[0];
                motion = actor->movement;
                for (idx = 0; idx < 4; ++idx)
                {
                    motion->rotation.next[2].u[idx] = vel.u[idx];
                }
                actor->movement->collision_response.u[3] = 4096;
            }
            motion = actor->movement;
            for (idx = 0; idx < 4; ++idx)
            {
                vel.u[idx] = motion->rotation.cur[2].u[idx];
            }
            if ((sint32)vel.u[0] > 0 && (sint32)angles.u[0] > 0)
            {
                actor->flags[0] = (uint8)(actor->flags[0] ^ 1);
                MovementRemoveGobj(actor);
                goal(actor);
                return 1;
            }
        }
        goto retry;
    }
    if (kind == 7 || kind == 59)
    {
        if (!actor->movement)
            return 0;
        secondary_flags = actor->flags[1];
        if (secondary_flags & 0x7F)
        {
            secondary_flags = secondary_flags & 0x80 | (secondary_flags & 0x7F) - 1 & 0x7F;
            actor->flags[1] = (uint8)secondary_flags;
            if (!(secondary_flags & 0x7F))
                door_audio_start(actor);
            changed = 0;
        }
        else
        {
            if ((uint8)PathHandleEx(actor, 1, 1, -1, -1, &changed) != 1)
            {
                DEBUG_OUTPUT(fprintf(stderr, "SF 8008E764: countdown motion did not produce changed\n"));
                abort();
            }
            if (!changed)
                goto retry;
            if (!(actor->flags[1] & 0x80))
            {
                actor->flags[0] = (uint8)(actor->flags[0] | 0x80);
            }
            flags = actor->flags[0] ^ 5;
            actor->flags[0] = (uint8)flags;
            if (flags & 1)
            {
                changed = 0;
                actor->flags[1] = (uint8)(actor->flags[1] & 0x80 | 72);
            }
            else
            {
                actor->flags[0] = (uint8)(flags & 0xF7);
                if (!(actor->flags[1] & 0x80))
                {
                    actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
                }
                goal(actor);
            }
            door_audio_stop(actor);
        }
        if (changed)
            return changed;
        goto retry;
    }
    if (kind != 6 && kind != 10 && kind != 73 && kind != 96 && kind != 113 && kind != 118 && kind != 126)
        return kind < 63 ? (kind < 8 ? 6 : 59) : (kind < 114 ? 96 : 126);
    if (actor->movement)
    {
        if ((uint8)PathHandleEx(actor, 1, 1, -1, -1, &changed) != 1)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF 8008E764: motion did not produce changed\n"));
            abort();
        }
        if (!changed)
            goto retry;
        flags = actor->flags[0];
        flags = (flags ^ 1) & 0xF7;
        actor->flags[0] = (uint8)flags;
        if (!(actor->flags[1] & 0x80))
        {
            actor->flags[0] = (uint8)(flags | 0x80);
            actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
            if (kind == 126)
            {
                actor_flags = actor->flags[0] ^ 4;
                actor->flags[0] = (uint8)actor_flags;
                if (actor_flags & 1)
                {
                    anim = actor->animation;
                    anim->flags[0] = (uint8)(anim->flags[0] | 8);
                }
            }
        }
    }
    else
    {
        VEC4 rotation = {.u = {0}};
        rotation.u[1] = actor->flags[0] & 2 ? 170 : -170;
        wide = (uint8)IsWideDoor(actor);
        if (wide)
            rotation.u[1] = actor->flags[0] & 2 ? 68 : -68;
        frame_rotate_local_yxz(actor->animation->frame, &rotation.xyz);
        secondary_flags = actor->flags[1];
        secondary_flags = secondary_flags & 0x80 | (secondary_flags & 0x7F) - 1 & 0x7F;
        actor->flags[1] = (uint8)secondary_flags;
        if (secondary_flags & 0x7F)
            goto retry;
        secondary_flags = actor->flags[1] & 0x80;
        actor->flags[0] = (uint8)((actor->flags[0] ^ 3) & 0xF7);
        actor->flags[1] = (uint8)secondary_flags;
        actor->flags[1] = (uint8)(secondary_flags | (wide ? 15 : 6));
        if (!(actor->flags[1] & 0x80))
        {
            actor->runtime_flags[0] = (uint8)(actor->runtime_flags[0] | 0x80);
        }
    }
    door_audio_stop(actor);
    return goal(actor);
retry:
    id = actor->identity;
    return SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

sint32 ObjectInitData(void)
{
    FUNCTION_MARKER(0x80029E70, "SCUS_942.40");
    ObjectSetMovieDoneCallback(NULL);
    ObjectSetQuipObjectCallback(NULL);
    level_object_notification_set(NULL);
    object_on_setting(NULL);
    ObjectSetAmbientSndIdxCallback(NULL);
    object_on_trigger(NULL);
    object_fire_contact_enabled = 1;
    character_effect_scrim_count = 0;
    object_sound_queue_reset(&object_sound_queues[OBJECT_SOUND_GENERAL]);
    object_sound_queue_reset(&object_sound_queues[OBJECT_SOUND_LASER]);
    return object_sound_queue_reset(&object_sound_queues[OBJECT_SOUND_ROTATING]);
}

uint32 ObjectRefMultiSYSPOSTMSG0(sint16 id, sint32 event, sint32 mode)
{
    FUNCTION_MARKER(0x8002A890, "SCUS_942.40");
    sint16 cur_id = id;
    for (;;)
    {
        LEVEL_OBJECT_TABLE objects = level_object_table();
        uint32 reference_id = level_object_from(objects, cur_id)->reference_id;
        sint16 linked_id = (sint16)reference_id;
        GAME_OBJECT *actor;
        uint32 stop;
        if (linked_id == -1)
            return 0;
        actor = level_object_from(objects, linked_id)->actor;
        stop = actor && actor->runtime_flags[2] == 4;
        SysPostMessage(event & 255, mode & 255, id, linked_id, 0, 0, 0, 0);
        if (stop)
            return 0;
        cur_id = linked_id;
    }
}

uint32 IsWideDoor(GAME_OBJECT *actor)
{
    ANIMATION_MASTER *master;
    FUNCTION_MARKER(0x8008E22C, "SCUS_942.40");
    master = actor->animation->master;
    if ((sint32)(((uint32)master->bounds[1].vx) - ((uint32)master->bounds[0].vx)) >= 225)
        return 1;
    return (sint32)(((uint32)master->bounds[1].vz) - ((uint32)master->bounds[0].vz)) >= 225;
}

void ObjectSetSectorLighting(sint32 sector_id)
{
    FUNCTION_MARKER(0x8002BDC0, "SCUS_942.40");
    sint32 sector_count = level_terrain.sector_count;
    XASSERT(sector_id >= 0 && sector_id < sector_count);
    if (sector_id < 0 || sector_id >= sector_count)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: lighting sector index exceeds native terrain\n"));
        abort();
    }
    ANIMATION_RESOURCE *res = level_terrain.sectors[sector_id].animation->master->res;
    if (EGSDisplayGetSectorLightArray(res))
    {
        sint32 count = level_metadata.object_count;
        if (count > 0)
        {
            sint32 id = 0;
            do
            {
                LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(id);
                GAME_OBJECT *actor = desc->actor;
                if (actor && actor->runtime_flags[2] == 4 && !(actor->flags[0] & 2))
                {
                    sint32 kind = 666;
                    sint32 actor_id;
                    LEVEL_OBJECT_TABLE objects;
                    sint32 linked_id;
                    if (id != 666)
                    {
                        uint32 def_idx = desc->definition_index;
                        LEVEL_DEFINITION_TABLE defs = level_definition_table();
                        kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
                    }
                    actor_id = actor->identity;
                    objects = level_object_table();
                    linked_id = (sint16)level_object_from(objects, actor_id)->reference_id;
                    if (kind == 20 || kind == 40 || kind == 109 || kind == 52)
                        EGSDisplayKillAnimatedLight(res, linked_id, 0);
                    else
                        EGSDisplaySectorLight(res, linked_id, 0);
                }
                count = level_metadata.object_count;
                ++id;
            } while (id < count);
        }
    }
}

GAME_OBJECT *iObjectFindNearbyLight(GAME_OBJECT *actor, sint32 kind)
{
    LEVEL_DEFINITION_TABLE defs;
    FUNCTION_MARKER(0x8002BF74, "SCUS_942.40");
    VEC3 origin, pos;
    uint32 dist;
    FRAME *frame;
    VIEW *view;
    LIST_NODE *node;
    ANIMATION *anim;
    GAME_OBJECT *target;
    uint32 id;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    sint32 count;
    origin.u[0] = actor->animation->frame->world.t[0];
    origin.u[1] = actor->animation->frame->world.t[1];
    view = game_camera.view;
    origin.u[2] = actor->animation->frame->world.t[2];
    origin.u[1] = 0 - origin.u[1];
    if (!view)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF 8002BF74: missing required camera source\n"));
        abort();
    }
    node = view->scene;
    while (node)
    {
        anim = node->value;
        frame = anim->frame;
        if (!((uint16)anim->sort_mode & 0x2000))
            goto next_visible;
        id = (uint16)anim->sort_mode & 0x3FF;
        if (actor->identity == (sint32)id)
            goto next_visible;
        if (id == 666)
        {
            if (kind != 666)
                goto next_visible;
        }
        else
        {
            desc = level_object_at(id);
            def_idx = desc->definition_index;
            defs = level_definition_table();
            if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) != kind)
                goto next_visible;
        }
        desc = level_object_at(id);
        target = desc->actor;
        pos.u[0] = frame->world.t[0];
        pos.u[1] = frame->world.t[1];
        pos.u[2] = frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
        EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &origin, &dist);
        if ((sint32)dist < 128)
            return target;
    next_visible:
        node = node->next;
    }
    count = level_metadata.object_count;
    id = 0;
    if (count > 0)
    {
        do
        {
            desc = level_object_at(id);
            target = desc->actor;
            if (!target || (sint32)id == actor->identity)
                goto next_actor;
            if (id == 666)
            {
                if (kind != 666)
                    goto next_actor;
            }
            else
            {
                def_idx = desc->definition_index;
                defs = level_definition_table();
                if (((sint16)(uint16)level_definition_read_from(defs, def_idx).classification) != kind)
                    goto next_actor;
            }
            pos.u[0] = target->animation->frame->world.t[0];
            pos.u[1] = target->animation->frame->world.t[1];
            pos.u[2] = target->animation->frame->world.t[2];
            pos.u[1] = 0 - pos.u[1];
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &origin, &dist);
            if ((sint32)dist < 128)
                return target;
        next_actor:
            count = level_metadata.object_count;
            ++id;
        } while ((sint32)id < count);
    }
    return 0;
}

void ObjectSetLightState(GAME_OBJECT *actor, sint32 mode)
{
    LEVEL_OBJECT_TABLE objects;
    uint32 linked_id;
    const uint8 *cursor;
    uint32 neighbour_idx = 0xFFFFFFFF;
    ANIMATION *anim;
    LEVEL_TERRAIN_SECTOR *sector;
    ANIMATION *sector_anim;
    uint32 def_idx;
    LEVEL_DEFINITION_TABLE defs;
    ANIMATION_RESOURCE *res;
    uint32 flags;
    sint32 id, sector_id, kind;
    FUNCTION_MARKER(0x8002BA08, "SCUS_942.40");
    id = actor->identity;
    sector_id = ((sint16)level_current_sector);
    objects = level_object_table();
    linked_id = level_object_from(objects, id)->reference_id;
    cursor = level_sector_neighbours(sector_id);
    if (mode)
    {
        if (actor->flags[0] & 2)
            return;
        anim = actor->animation;
        actor->flags[0] = (uint8)(actor->flags[0] | 2);
        anim->parts = NULL;
        anim = actor->animation;
        anim->flags[1] = 23;
        anim = actor->animation;
        if (anim->flags[2] & 8)
            animation_hide_detail(anim);
    }
    else
    {
        flags = actor->flags[0] & 0xFD;
        if (!(actor->flags[0] & 2))
            return;
        anim = actor->animation;
        actor->flags[0] = (uint8)flags;
        anim->flags[1] = 64;
        anim = actor->animation;
        if (anim->flags[2] & 8)
            animation_show_detail(anim);
    }
    for (;;)
    {
        if (neighbour_idx == 0xFFFFFFFF)
            sector_id = ((sint16)level_current_sector);
        else
            sector_id = *cursor;
        sector = NULL;
        if (sector_id < level_terrain.sector_count)
        {
            if (sector_id >= 0)
            {
                sector = &level_terrain.sectors[sector_id];
            }
        }
        if (!sector)
            return;
        sector_anim = sector->animation;
        if (!EGSDisplayFindSectorWithLight(sector_anim, (sint32)linked_id))
        {
            id = actor->identity;
            kind = 666;
            if (id != 666)
            {
                objects = level_object_table();
                def_idx = level_object_from(objects, id)->definition_index;
                defs = level_definition_table();
                kind = ((sint16)(uint16)level_definition_read_from(defs, def_idx).classification);
            }
            res = sector_anim->master->res;
            if (kind == 20 || kind == 40 || kind == 109 || kind == 52)
                EGSDisplayKillAnimatedLight(res, (sint32)linked_id, mode);
            else
                EGSDisplaySectorLight(res, (sint32)linked_id, (uint8)mode);
        }
        if (neighbour_idx != 0xFFFFFFFF)
            cursor += 1u;
        neighbour_idx += 1;
    }
}

uint32 object_light_apply(GAME_OBJECT *actor)
{
    uint32 flags;
    FUNCTION_MARKER(0x8002C264, "SCUS_942.40");
    if (actor->flags[0] & 8)
    {
        actor->runtime_flags[3] = (uint8)(actor->runtime_flags[3] & 0xFD);
        ObjectSetLightState(actor, 1);
        flags = actor->flags[0] | 0x40;
        actor->flags[0] = (uint8)flags;
    }
    else
    {
        actor->flags[0] = (uint8)(actor->flags[0] & 0xBF);
        ObjectSetLightState(actor, 0);
        flags = actor->runtime_flags[3] | 2;
        actor->runtime_flags[3] = (uint8)flags;
    }
    return flags;
}

uint32 object_light_set_link(GAME_OBJECT *actor, GAME_OBJECT *src, uint8 enabled)
{
    OBJECT_PARAMETERS *params;
    FUNCTION_MARKER(0x8002C2E8, "SCUS_942.40");
    params = actor->parameters;
    if (enabled)
    {
        actor->flags[0] = (uint8)((actor->flags[0] | 8) & 0x7F);
        params->health = params->capacity;
    }
    else
    {
        actor->flags[0] = (uint8)(actor->flags[0] & 0xF7 | 0x80);
        params->health = 0xFFFF;
    }
    if ((src->flags[0] & 0x40) == 0)
    {
        ANIMATION *anim = src->animation;
        if (anim->scene_node == NULL)
            return 0;
    }
    return object_light_apply(actor);
}

uint32 UseBeaconUpdate(GAME_OBJECT *actor)
{
    GAME_OBJECT *linked;
    uint8 enabled = 0;
    FUNCTION_MARKER(0x8002C378, "SCUS_942.40");
    linked = iObjectFindNearbyLight(actor, 111);
    if (linked == 0)
        return 0;
    if ((actor->runtime_flags[3] & 0x0A) == 0)
        enabled = (actor->flags[0] & 0x20) != 0;
    return object_light_set_link(linked, actor, enabled);
}

const TIMER_CALLBACK object_light_link_timer = {.kind = TIMER_CALLBACK_GAME_OBJECT_UINT32, .function.game_object_uint32 = UseBeaconUpdate};

static uint32 ObjectSetLights(sint32 mode, uint32 gate)
{
    uint32 id = 0;
    FUNCTION_MARKER(0x8002BCC4, "SCUS_942.40");
    if ((sint32)gate <= 0)
        return gate;
    do
    {
        LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(id);
        GAME_OBJECT *actor = desc->actor;
        uint16 class_code = 666;
        if (id != 666)
        {
            uint32 def_idx = desc->definition_index;
            LEVEL_DEFINITION_TABLE defs = level_definition_table();
            class_code = ((uint16)level_definition_read_from(defs, def_idx).classification);
        }
        if (actor != 0)
        {
            if ((sint16)actor->parameters->health > 0 && actor->runtime_flags[2] == 4)
            {
                if ((sint16)class_code != 20 && (sint16)class_code != 40 && (sint16)class_code != 109 && (sint16)class_code != 52)
                    ObjectSetLightState(actor, mode);
            }
        }
        {
            id += 1;
            if ((sint32)id >= ((sint32)level_metadata.object_count))
                return 0;
        }
    } while (1);
}
