#include "game_draft.h"
#include "batch.h"
#include "psx_spu.h"
#include "../../xport/src/psx_stream.h"
extern sint32 CdRead(sint32 count, uint32 *destination, sint32 mode);
extern sint32 CdReadSync(sint32 mode, uint8 *result);

extern sint32 cd_read_sector_native(uint8 output[2352]);
extern void cd_stream_consumer_native(sint32 enabled);
void sf_native_continuation_enter(void);
void sf_native_continuation_leave(void);
static uint8 sf_cd_sector[2352];
static uint32 sf_cd_mode, sf_cd_streaming, sf_cd_polling;
static uint32 sf_cd_stream_owner;
void sf_native_cd_set_stream_owner(uint32 enabled);
static uint32 sf_cd_fifo_offset, sf_cd_sector_ready;
static uint64 sf_cd_last_us, sf_cd_fraction;

typedef struct
{
    const char *path;
    uint32 first, sectors, frames;
    uint8 channel;
    const uint8 *metadata;
} SF_XA_CUE;

#include "game_xa_catalog.h"

static const SF_XA_CUE *sf_cd_music;
static uint32 sf_cd_music_sent, sf_cd_music_saved_elapsed, sf_cd_music_lba;
static uint32 sf_cd_music_generation;
static uint64 sf_cd_music_eof_us;
static uint8 sf_cd_music_paused;

static void sf_cd_publish_ready_native(void)
{
    uint32 index, arguments[2], callback;
    uint32 status = 0x22u | (r_u8(0x80114CCCu) & 0x18u);
    w_u32(0x80114CCCu, status);
    w_u32(0x80114CD0u, 0u);
    for (index = 0u; index < 8u; ++index)
        w_u8(0x80125450u + index, index ? 0u : status);
    w_u8(0x80114F9Du, 1u);
    callback = r_u32(0x80114CC4u);
    if (callback)
    {
        arguments[0] = 1u;
        arguments[1] = 0x80125450u;
        sf_draft_call(callback, 2u, arguments);
    }
}

static void sf_cd_music_poll_native(void)
{
    const SF_XA_CUE *cue = sf_cd_music;
    CdlLOC location;
    uint32 frames = 0, target;
    uint32 generation = sf_cd_music_generation;
    uint64 now;
    if (!cue || sf_cd_music_paused)
        return;
    if (!xport_xa_file_position(&location, &frames))
        return;
    sf_cd_music_lba = (uint32)CdPosToInt(&location);
    target = frames / 294u;
    if (frames >= cue->frames)
    {
        now = xport_timer_get();
        if (!sf_cd_music_eof_us)
            sf_cd_music_eof_us = now;
        target += (uint32)((now - sf_cd_music_eof_us) / 1000000u * 150u + (now - sf_cd_music_eof_us) % 1000000u * 150u / 1000000u);
    }
    while (sf_cd_music_generation == generation && sf_cd_music == cue && !sf_cd_music_paused && target >= sf_cd_music_sent && target - sf_cd_music_sent >= 32u)
    {
        sf_cd_music_sent += 32u;
        memcpy(sf_cd_sector + 24u, cue->metadata, 64u);
        sf_cd_fifo_offset = 24u;
        sf_cd_sector_ready = 1u;
        sf_cd_publish_ready_native();
    }
}

static sint32 sf_cd_music_start_native(const uint8 position[4])
{
    CdlLOC location;
    uint32 sector, channel, index;
    memcpy(&location, position, sizeof(location));
    sector = (uint32)CdPosToInt(&location);
    channel = r_u32(0x80116880u);
    if (sf_cd_music && sf_cd_music_paused && r_u32(0x80116430u))
    {
        if (xport_xa_file_position(NULL, NULL))
            CdControl(CdlPlay, NULL, NULL);
        else if (!xport_xa_play_file_at(sf_cd_music->path, 0, (sint32)sf_cd_music_lba))
        {
            SF_DEBUG_OUTPUT(fputs("SF: cannot resume extracted XA cue\n", stderr));
            abort();
        }
        w_u32(0x80116424u, sf_cd_music_saved_elapsed);
        sf_cd_music_paused = 0u;
        sf_cd_music_eof_us = 0u;
        return 1;
    }
    for (index = 0u; index < sizeof(sf_xa_cues) / sizeof(sf_xa_cues[0]); ++index)
    {
        const SF_XA_CUE *cue = &sf_xa_cues[index];
        if (cue->first != sector || cue->channel != channel)
            continue;
        if (!xport_xa_play_file(cue->path, 0))
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "SF: cannot play extracted XA cue %s\n", cue->path));
            abort();
        }
        sf_cd_music = cue;
        ++sf_cd_music_generation;
        sf_cd_music_sent = sf_cd_music_saved_elapsed = 0u;
        sf_cd_music_lba = sector;
        sf_cd_music_eof_us = 0u;
        sf_cd_music_paused = 0u;
        sf_cd_streaming = 0u;
        return 1;
    }
    return 0;
}

static void sf_cd_command_complete(uint8 command, const uint8 *parameter)
{
    if (command == 14u && parameter)
        sf_cd_mode = parameter[0];
    if (command == 2u)
        sf_cd_sector_ready = 0u;
    if (command == 6u || command == 27u)
    {
        if (sf_cd_mode & 0x10u)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Unsupported original 582-word streaming CD mode %02X\n", sf_cd_mode));
            abort();
        }
        /* Native ReadN and ReadS consume the existing sector queue */
        if (!sf_cd_stream_owner)
            cd_stream_consumer_native(1);
        sf_cd_streaming = 1u;
        sf_cd_last_us = xport_timer_get();
        sf_cd_fraction = 0u;
    }
    if (command == 8u || command == 9u || command == 10u)
    {
        if (sf_cd_music)
        {
            if (command == 9u && r_u32(0x8011642Cu))
            {
                sf_cd_music_saved_elapsed = r_u32(0x80116424u);
                sf_cd_music_paused = 1u;
            }
            else
            {
                sf_cd_music = NULL;
                sf_cd_music_paused = 0u;
                CdControl(CdlStop, NULL, NULL);
            }
        }
        if (!sf_cd_stream_owner)
            cd_stream_consumer_native(0);
        sf_cd_streaming = 0u;
        sf_cd_sector_ready = 0u;
    }
}

static void sf_cd_ready_dispatch(uint8 status, uint8 *result)
{
    uint32 callback, index, arguments[2];
    if (status == 4u)
        w_u8(0x80114F9Eu, status);
    w_u8(0x80114F9Du, status);
    if (status == 5u)
        w_u8(0x80114F9Cu, status);
    if (result && (status == 4u || status == 5u))
        for (index = 0u; index < 8u; ++index)
            w_u8((status == 4u ? 0x80125458u : 0x80125448u) + index, result[index]);
    if (result)
        for (index = 0u; index < 8u; ++index)
            w_u8(0x80125450u + index, result[index]);
    callback = r_u32(0x80114CC4u);
    if (!callback)
        return;
    if (callback == 0x800C6298u)
    {
        arguments[0] = status;
        sf_draft_call(callback, 1u, arguments);
        return;
    }
    if (sf_cd_stream_owner && callback == 0x800F06D8u)
    {
        if (status == 1u)
            StCdInterrupt();
        return;
    }
    arguments[0] = status;
    arguments[1] = result ? 0x80125450u : 0u;
    sf_draft_call(callback, 2u, arguments);
}

void sf_native_cd_bind_ready_callback(void)
{
    CdReadyCallback(r_u32(0x80114CC4u) ? sf_cd_ready_dispatch : NULL);
}

void sf_native_cd_dma_dispatch(void)
{
    uint32 callback = r_u32(0x8010F398u);
    /* The original DMA channel callback receives no semantic arguments */
    if (sf_cd_stream_owner && callback == 0x800F07E4u)
    {
        /* Canonical frame completion already owns the SDK DMA completion effect */
        return;
    }
    if (callback)
        sf_draft_call(callback, 0u, NULL);
}

uint32 sub_800ED5AC(uint32 callback)
{
    uint32 previous = r_u32(0x80114CC4u);
    w_u32(0x80114CC4u, callback);
    sf_native_cd_bind_ready_callback();
    return previous;
}

uint32 sub_800ED9DC(uint32 callback)
{
    return sub_800E41E4(3u, callback);
}

void sf_native_cd_set_stream_owner(uint32 enabled)
{
    if (enabled)
    {
        sf_cd_stream_owner = 1u;
        sf_cd_sector_ready = 0u;
        return;
    }
    if (!sf_cd_stream_owner)
        return;
    StUnSetRing();
    sf_cd_stream_owner = 0u;
    sf_cd_sector_ready = 0u;
    sf_cd_last_us = xport_timer_get();
    sf_cd_fraction = 0u;
    sf_native_cd_bind_ready_callback();
    CdDataCallback(r_u32(0x8010F398u) ? sf_native_cd_dma_dispatch : NULL);
}

sint32 sub_800ED5C0(uint8 command, sint32 parameter, sint32 result)
{
    uint8 *parameters = parameter ? (uint8 *)sf_draft_guest_ptr((uint32)parameter) : NULL;
    sint32 completed = CdControl(command, parameters, result ? (uint8 *)sf_draft_guest_ptr((uint32)result) : NULL);
    if (completed)
        sf_cd_command_complete(command, parameters);
    return completed;
}

uint32 sub_800ED6FC(uint8 command, uint32 parameter)
{
    uint8 *parameters = parameter ? (uint8 *)sf_draft_guest_ptr(parameter) : NULL;
    uint32 completed = (uint32)CdControlF(command, parameters);
    if (completed)
        sf_cd_command_complete(command, parameters);
    return completed;
}

uint32 sub_800F0384(sint32 count, uint32 destination, sint32 mode)
{
    if (((uint32)mode & 0x30u) == 0x10u || ((uint32)mode & 0x30u) == 0x30u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Unsupported original 582-word CD read mode %08X\n", (uint32)mode));
        abort();
    }
    sf_native_cd_set_stream_owner(0u);
    cd_stream_consumer_native(0);
    sf_cd_streaming = 0u;
    sf_cd_sector_ready = 0u;
    return (uint32)CdRead(count, (uint32 *)sf_draft_guest_ptr(destination), mode);
}

sint32 sub_800F0520(sint32 mode, uint32 result)
{
    return CdReadSync(mode, result ? (uint8 *)sf_draft_guest_ptr(result) : NULL);
}

extern sint32 CD_getsector(uint32 destination, uint32 words);

void sf_native_cd_reset_data_fifo(void)
{
    /* Reset only the current private sector payload cursor */
    sf_cd_fifo_offset = (sf_cd_mode & 0x20u) ? 12u : 24u;
}

sint32 sf_native_cd_get_sector(uint32 destination, uint32 words)
{
    sint32 copied;
    uint32 address;
    void *output;
    PsxInterruptCallback callback;
    if (words > 585u)
        return 0;
    output = psx_addr(destination, (size_t)words * 4u);
    if (!output)
        return 0;
    if (sf_cd_sector_ready)
    {
        uint32 bytes = words * 4u;
        if (!output || bytes > sizeof(sf_cd_sector) - sf_cd_fifo_offset)
            return 0;
        memcpy(output, sf_cd_sector + sf_cd_fifo_offset, bytes);
        sf_cd_fifo_offset += bytes;
        copied = 1;
    }
    else
    {
        address = xport_guest_buffer_address(output, (size_t)words * 4u);
        if (!address)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Unbound native CD sector output buffer %08X (%u words)\n", destination, words));
            abort();
        }
        copied = CD_getsector(address, words);
    }
    callback = copied ? psx_dma_callback_native(3u) : NULL;
    if (callback)
    {
        sf_native_continuation_enter();
        callback();
        sf_native_continuation_leave();
    }
    return copied;
}

void sf_native_cd_poll(void)
{
    uint64 now, elapsed, due;
    uint32 rate;
    if (sf_cd_stream_owner || sf_cd_polling)
        return;
    if (sf_cd_music)
    {
        sf_native_continuation_enter();
        sf_cd_polling = 1u;
        sf_cd_music_poll_native();
        sf_cd_polling = 0u;
        sf_native_continuation_leave();
        return;
    }
    if (!sf_cd_streaming)
        return;
    sf_native_continuation_enter();
    sf_cd_polling = 1u;
    now = xport_timer_get();
    elapsed = now >= sf_cd_last_us ? now - sf_cd_last_us : 0u;
    sf_cd_last_us = now;
    rate = (sf_cd_mode & 0x80u) ? 150u : 75u;
    due = elapsed / 1000000u * rate;
    sf_cd_fraction += elapsed % 1000000u * rate;
    due += sf_cd_fraction / 1000000u;
    sf_cd_fraction %= 1000000u;
    while (due && sf_cd_streaming && !sf_cd_stream_owner)
    {
        --due;
        sint32 sector_result = cd_read_sector_native(sf_cd_sector);
        if (sector_result < 0)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Native streaming CD sector read failed\n"));
            abort();
        }
        if (sector_result == 0)
            break;
        sf_cd_sector_ready = 1u;
        sf_cd_fifo_offset = (sf_cd_mode & 0x20u) ? 12u : 24u;
        sf_cd_publish_ready_native();
    }
    sf_cd_polling = 0u;
    sf_native_continuation_leave();
}

void sf_native_video_poll(void);

sint32 sub_800ED578(sint32 mode, uint32 result)
{
    uint32 status, cache, flag, index;
    uint8 *output = result ? (uint8 *)sf_draft_guest_ptr(result) : NULL;
    for (;;)
    {
        sf_native_cd_poll();
        status = r_u8(0x80114F9Eu);
        flag = 0x80114F9Eu;
        cache = 0x80125458u;
        if (!status)
        {
            status = r_u8(0x80114F9Du);
            flag = 0x80114F9Du;
            cache = 0x80125450u;
        }
        if (status || mode || !sf_cd_streaming)
            break;
        if (sf_cd_polling)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Blocking CD-ready request inside its active CD interrupt dispatch\n"));
            abort();
        }
        xport_poll();
        if (xport_isquit())
            return -1;
        sf_native_video_poll();
    }
    if (status)
    {
        w_u8(flag, 0u);
        if (result && !output)
        {
            SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid native CD-ready response output %08X\n", result));
            abort();
        }
        if (output)
            for (index = 0u; index < 8u; ++index)
                output[index] = r_u8(cache + index);
    }
    return (sint32)status;
}

void sf_audio_transport_command_native(uint8 command, const uint8 position[4])
{
    uint8 parameter[4];
    if (!position || command != 6u)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported native positioned audio command %u\n", command));
        abort();
    }
    memcpy(parameter, position, sizeof(parameter));
    if (sf_cd_music_start_native(parameter))
        return;
    if (CdControlF(command, parameter))
        sf_cd_command_complete(command, parameter);
}

void sf_file_stream_poll_native(uint8 *status)
{
    uint8 response[8];
    sint32 completion = CdSync(1, response);
    if (completion == 2 || completion == 5)
        *status = response[0];
}

sint32 sf_file_stream_begin_native(uint32 descriptor, uint32 mode_address)
{
    CdlLOC location;
    uint8 mode;
    if (!descriptor)
        return 1;
    location.minute = r_u8(descriptor + 12u);
    location.second = r_u8(descriptor + 13u);
    location.sector = r_u8(descriptor + 14u);
    location.track = 0;
    if (!CdControl(2u, (uint8 *)&location, NULL))
        return 1;
    sf_cd_command_complete(2u, (const uint8 *)&location);
    // callbacks during seek may change the selected mode
    mode = r_u8(mode_address);
    if (mode != 1u)
        sf_native_cd_set_stream_owner(1u);
    if (!CdRead2(0xC0))
        return 1;
    stream_set_read_mode(0xC0u);
    mode = 0xC0u;
    sf_cd_command_complete(14u, &mode);
    sf_cd_command_complete(27u, NULL);
    return 0;
}

sint32 sf_file_stream_position_native(sint32 *sector)
{
    uint8 response[8];
    CdlLOC location;
    sint32 status = CdControl(16u, NULL, response);
    if (status == 1)
    {
        memcpy(&location, response, 3u);
        location.track = 0;
        *sector = CdPosToInt(&location);
    }
    return status;
}

sint32 sf_file_stream_cancel_native(uint32 descriptor, uint8 mode, uint8 position[3])
{
    uint8 response[8], parameter = 0x80u;
    uint8 command = mode == 1u ? 9u : 14u;
    // getlocp includes the actual requested cursor before the first sector arrives
    if (!CdControl(17u, NULL, response))
        return 1;
    if (!CdControl(command, mode == 1u ? NULL : &parameter, NULL))
        return 1;
    sf_cd_command_complete(command, mode == 1u ? NULL : &parameter);
    memcpy(position, response + 5u, 3u);
    return 0;
}

static void sf_stream_complete_dispatch_native(void)
{
    uint32 target = r_u32(0x8012C8A4u);
    if (target)
        sf_draft_call(target, 0u, NULL);
}

static void sf_stream_limit_dispatch_native(void)
{
    uint32 target = r_u32(0x8012C8ACu);
    if (target)
        sf_draft_call(target, 0u, NULL);
}

SF_STREAM_CALLBACK sf_stream_complete_callback_native(uint32 target)
{
    w_u32(0x8012C8A4u, target);
    return target ? sf_stream_complete_dispatch_native : NULL;
}

SF_STREAM_CALLBACK sf_stream_limit_callback_native(uint32 target)
{
    w_u32(0x8012C8ACu, target);
    return target ? sf_stream_limit_dispatch_native : NULL;
}
