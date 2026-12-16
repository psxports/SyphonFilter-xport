#include "game.h"

#include "stream.h"

#include <stdio.h>
#include <string.h>

#include "level.h"
#include "runtime.h"

#include "file.h"
#include "player.h"

static void FlushedStreamCallback(STREAM_REQUEST *request);
static void TerrainPartCallback(STREAM_REQUEST *request);
static void DataStreamCallback(STREAM_REQUEST *request);
static void FlushStreamReqList(LIST_NODE **head);

typedef struct
{
    uint32 deadline;
    uint32 last_sector;
    uint32 retry_ticks;
    uint32 previous_mode;
    uint8 paused;
} STREAM_SCHEDULER;

STREAM_DIAGNOSTICS stream_diagnostics;

static STREAM_SCHEDULER scheduler = {0, 0xFFFFFFFF, 0, 2, 0};
static STREAM_REQUEST requests[STREAM_REQUEST_COUNT];
static LIST_NODE *queues[2];
static LIST_NODE *active;

typedef struct
{
    STREAM_REQUEST *request;
    LIST_NODE *node;
    LIST_NODE **head;
} STREAM_COMPLETION_LOAN;

static STREAM_COMPLETION_LOAN loan;

static void detach(LIST_NODE **head, LIST_NODE *node)
{
    STREAM_REQUEST *request = node->value;
    if (node == active)
        active = NULL;
    if (node == loan.node)
        loan.node = NULL;
    EGSListRemove(head, node);
    if (request != loan.request)
        request->allocation_state = 0xFFFFFFFF;
}

static void dispatch(STREAM_COMPLETION callback, STREAM_REQUEST *request)
{
    switch (callback)
    {
        case STREAM_COMPLETE_FLUSHED:
            FlushedStreamCallback(request);
            return;
        case STREAM_COMPLETE_PART:
            TerrainPartCallback(request);
            return;
        case STREAM_COMPLETE_TERRAIN:
            TerrainStreamCallback(request);
            return;
        case STREAM_COMPLETE_VRAM:
            VramSwap(request);
            return;
        case STREAM_COMPLETE_DATA:
            DataStreamCallback(request);
            return;
        default:
            DEBUG_OUTPUT(fprintf(stderr, "SF: Unsupported file request callback %08X\n", (uint32)callback));
            abort();
    }
}

static void FlushedStreamCallback(STREAM_REQUEST *request)
{
    FUNCTION_MARKER(0x80080748, "SCUS_942.40");
    request->payload = 0;
}

static void TerrainPartCallback(STREAM_REQUEST *request)
{
    FUNCTION_MARKER(0x80080750, "SCUS_942.40");
    request->payload = 0;
}

uint32 InitStreamRequests(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x80082358, "SCUS_942.40.DEP");
    if (active)
        file_queue_stop();
    FlushStreamReqList(&queues[0]);
    FlushStreamReqList(&queues[1]);
    active = NULL;
    for (idx = 0; idx < STREAM_REQUEST_COUNT; ++idx)
    {
        if (&requests[idx] != loan.request)
            requests[idx].allocation_state = 0xFFFFFFFF;
        requests[idx].index = idx;
    }
    return 0;
}

static STREAM_REQUEST *enqueue(const STREAM_REQUEST *initial)
{
    LIST_NODE *node;
    LIST_NODE *prev = NULL;
    STREAM_REQUEST *request = NULL;
    uint32 idx;
    node = queues[game_mode.cur != 0];
    while (node)
    {
        STREAM_REQUEST *queued = node->value;
        prev = node;
        if (queued->kind == initial->kind && queued->payload == initial->payload && (initial->kind == STREAM_REQUEST_MODULE || queued->source.read.destination.data == initial->source.read.destination.data))
            return NULL;
        node = prev->next;
    }
    for (idx = 0; idx < STREAM_REQUEST_COUNT; ++idx)
    {
        if (requests[idx].allocation_state != 0 && &requests[idx] != loan.request)
        {
            request = requests + idx;
            *request = *initial;
            request->index = idx;
            break;
        }
    }
    if (!request)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_stream, 108);
        DEBUG_OUTPUT(fprintf(stderr, "SF: stream request pool exhausted\n"));
        abort();
    }
    LIST_NODE **head = &queues[game_mode.cur != 0];
    if (!EGSListAddToEnd(head, prev, request))
    {
        request->allocation_state = 0xFFFFFFFF;
        DEBUG_OUTPUT(fprintf(stderr, "SF: shared list pool exhausted for stream request\n"));
        abort();
    }
    if (request->immediate)
        CheckStreamRequests(0);
    return request;
}

STREAM_REQUEST *StreamRequest(STREAM_BUFFER dst, uint32 sector, sint32 sectors, uint8 immediate, STREAM_COMPLETION callback, uint32 payload)
{
    FUNCTION_MARKER(0x800823B0, "SCUS_942.40");
    const STREAM_REQUEST initial = {
        .kind = STREAM_REQUEST_READ,
        .source.read = {dst, sector, (uint32)sectors, STREAM_DATA_NONE},
        .immediate = immediate,
        .completion = callback,
        .payload = payload,
    };
    return enqueue(&initial);
}

STREAM_REQUEST *StreamModuleRequest(GAME_MODULE_ID module)
{
    const STREAM_REQUEST initial = {
        .kind = STREAM_REQUEST_MODULE,
        .source.module = module,
        .completion = STREAM_COMPLETE_DATA,
        .payload = 0xFF000000 | 'M',
    };
    return enqueue(&initial);
}

static void DataStreamCallback(STREAM_REQUEST *request)
{
    FUNCTION_MARKER(0x8008250C, "SCUS_942.40");
    if (request->kind == STREAM_REQUEST_MODULE)
        game_module_stream_complete(request->source.module);
    else
    {
        STREAM_DATA_COMPLETION callback = request->source.read.data_completion;
        if (callback)
        {
            file_complete(callback, request->payload);
        }
    }
    game_module_cache_publish(request->payload);
}

STREAM_REQUEST *DataStream(STREAM_BUFFER dst, uint32 sector, sint32 sectors, uint32 payload, STREAM_DATA_COMPLETION callback)
{
    STREAM_REQUEST *request;
    FUNCTION_MARKER(0x80082568, "SCUS_942.40");
    request = StreamRequest(dst, sector, sectors, 0, STREAM_COMPLETE_DATA, payload);
    /* authorized sf-stream-request-null-and-exhaustion repair */
    if (request)
        request->source.read.data_completion = callback;
    return request;
}

sint32 StreamLock(void)
{
    FUNCTION_MARKER(0x800826C0, "SCUS_942.40");
    if (scheduler.paused || queues[game_mode.cur != 0])
        return 0;
    PauseTerrainStream();
    return 1;
}

uint32 StreamSynchronous(void)
{
    uint16 flags;
    uint32 mode;
    FUNCTION_MARKER(0x80082724, "SCUS_942.40");
    flags = view_at(3)->flags;
    mode = game_mode.cur;
    view_at(3)->flags = (uint16)(flags & 65534);
    for (;;)
    {
        if (queues[mode != 0] == 0)
            return 0;
        CheckStreamRequests(0);
        CheckStreamRequests(0);
        mode = game_mode.cur;
    }
}

static void FlushStreamReqList(LIST_NODE **head)
{
    FUNCTION_MARKER(0x800828A4, "SCUS_942.40");
    LIST_NODE *node = *head;
    while (node != 0)
    {
        LIST_NODE *next = node->next;
        detach(head, node);
        node = next;
    }
}

void FlushAllStreamRequests(void)
{
    LIST_NODE **head;
    FUNCTION_MARKER(0x800828F8, "SCUS_942.40");
    file_queue_stop();
    head = &queues[game_mode.cur != 0];
    FlushStreamReqList(head);
    active = NULL;
    scheduler.paused = 0;
}

uint32 CheckStreamRequests(uint8 skip_submit)
{
    FUNCTION_MARKER(0x8008294C, "SCUS_942.40");
    if (loan.request)
        return 0;
    uint32 reply = view_at(3)->flags;
    uint32 mode = game_mode.cur;
    LIST_NODE *node;
    LIST_NODE **head;
    STREAM_REQUEST *request;
    STREAM_COMPLETION callback;
    uint32 delay, now;
    sint32 status;
    static const char no_interrupt_message[] = "NOINTR";
    static const char cd_error_message[] = "CDERR";
    uint8 carry = 1;
    reply &= 1;
    if (reply)
        return reply;
    if (mode != scheduler.previous_mode)
    {
        file_queue_stop();
        if (!mode)
            FlushStreamReqList(&queues[1]);
        active = NULL;
        scheduler.paused = 0;
        scheduler.previous_mode = game_mode.cur;
    }
    node = active;
    if (node)
    {
        if (!node->value)
        {
            reply = 0;
            goto clear_current;
        }
    }
    if (scheduler.paused || player_aim.mode == 2)
    {
        if (!queues[game_mode.cur != 0])
            return 0;
        reply = game_session.scripted;
        if (reply)
            return reply;
        delay = (uint32)((sint32)scheduler.retry_ticks >> 3) + 1;
        snprintf(stream_diagnostics.message, sizeof(stream_diagnostics.message), "WAIT %d", (sint32)delay);
        reply = scheduler.retry_ticks + 1;
        scheduler.retry_ticks = reply;
        if (reply == 61)
        {
            reply = SysStopXA();
            scheduler.retry_ticks = 0;
        }
        return reply;
    }
    scheduler.retry_ticks = 0;
    while (1)
    {
        if (active)
        {
            request = active->value;
            status = request && request->kind == STREAM_REQUEST_MODULE ? 0 : file_queue_read_status();
            request = active->value;
            reply = status;
            if (!request)
                goto clear_current;
            if (status)
            {
                if (status < 0)
                    goto clear_current;
                reply = carry;
                if (!request->immediate)
                    return reply;
                continue;
            }
            stream_diagnostics.message[0] = '\0';
            if (request->kind == STREAM_REQUEST_READ)
            {
                file_queue_stop();
                if (request->source.read.source_sector != scheduler.last_sector)
                {
                    request->immediate = 0;
                    mode = game_mode.cur;
                    request->allocation_state = 0xFFFFFFFF;
                    head = &queues[mode != 0];
                    reply = list_remove(head, active, 0xFFFFFFFF);
                    goto clear_current;
                }
            }
            callback = request->completion;
            loan.request = request;
            loan.node = active;
            loan.head = &queues[game_mode.cur != 0];
            if (callback)
                dispatch(callback, request);
            mode = game_mode.cur;
            if (loan.node)
                detach(loan.head, loan.node);
            loan = (STREAM_COMPLETION_LOAN){0};
            active = NULL;
            request->allocation_state = 0xFFFFFFFF;
            request->immediate = 0;
        }
        mode = game_mode.cur;
        head = &queues[mode != 0];
        reply = skip_submit;
        if (!*head || reply)
            return reply;
        request = (*head)->value;
        if (!request || request->kind == STREAM_REQUEST_READ)
        {
            status = file_queue_ready_status();
            stream_diagnostics.message[0] = '\0';
            if (!status)
            {
                if (!scheduler.deadline)
                {
                    now = VSync(-1);
                    scheduler.deadline = now + 120;
                    memcpy(stream_diagnostics.message, no_interrupt_message, sizeof(no_interrupt_message));
                    return 0x4E494F4E;
                }
                now = VSync(-1);
                reply = now < scheduler.deadline;
                if (reply)
                    return reply;
                status = 5;
            }
            if (status == 5)
            {
                memcpy(stream_diagnostics.message, cd_error_message, sizeof(cd_error_message));
                file_queue_stop();
            }
        }
        else
        {
            stream_diagnostics.message[0] = '\0';
        }
        node = active;
        scheduler.deadline = 0;
        if (!node)
        {
            node = queues[game_mode.cur != 0];
            active = node;
            if (!node)
                EGSDebugAssert(1, NULL, diagnostic_file_stream, 489);
        }
        node = active;
        if (!node)
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: Required file queue head is missing after diagnostic\n"));
            abort();
        }
        request = node->value;
        if (request->kind == STREAM_REQUEST_READ)
        {
            file_queue_submit(request);
            scheduler.last_sector = request->source.read.source_sector;
        }
        reply = carry;
        if (!request->immediate)
        {
            carry = 0;
            reply = carry;
        }
        if (!reply)
            return reply;
    }
clear_current:
    active = NULL;
    return reply;
}

uint32 PauseTerrainStream(void)
{
    FUNCTION_MARKER(0x80082DE0, "SCUS_942.40");
    uint32 paused = scheduler.paused;
    LIST_NODE *prev = active;
    if (!paused)
    {
        paused = 1;
        if (prev)
        {
            do
            {
                CheckStreamRequests(1);
                paused = 1;
            } while (active == prev);
        }
        scheduler.paused = (uint8)paused;
    }
    return paused;
}

void stream_wait_for_vram(void)
{
    LIST_NODE *node;
    STREAM_REQUEST *request;
    FUNCTION_MARKER(0x80082E40, "SCUS_942.40");
    node = active;
    if (scheduler.paused)
        return;
    SysStatePush(6);
    if (!node)
        return;
    request = node->value;
    if (request->completion != STREAM_COMPLETE_VRAM)
        return;
    if (active != node)
        return;
    do
    {
        CheckStreamRequests(1);
    } while (active == node);
}

void UnpauseTerrainStream(void)
{
    FUNCTION_MARKER(0x80082EC0, "SCUS_942.40");
    scheduler.paused = 0;
    stream_diagnostics.message[0] = '\0';
}

void FlushStreamRequests(sint32 payload)
{
    FUNCTION_MARKER(0x80082ED4, "SCUS_942.40");
    LIST_NODE *node = queues[game_mode.cur != 0];
    if (active)
    {
        STREAM_REQUEST *request = active->value;
        if (request->payload == (uint32)payload)
        {
            if (request->completion != STREAM_COMPLETE_CAMERA_CUT)
            {
                request->completion = STREAM_COMPLETE_PART;
                if (request != loan.request)
                    request->allocation_state = 0xFFFFFFFF;
                active = NULL;
            }
        }
    }
    while (node)
    {
        STREAM_REQUEST *request = node->value;
        LIST_NODE *next = node->next;
        if (request->payload == (uint32)payload)
        {
            LIST_NODE **head = &queues[game_mode.cur != 0];
            detach(head, node);
        }
        node = next;
    }
}

VRAM_STREAM_STATE vram_stream;

static uint32 vram_pixels[8192];

static void require_vram_page(uint32 column, uint32 bank)
{
    XASSERT(column < VRAM_COLUMN_COUNT && bank < VRAM_BANK_COUNT);
    if (column >= VRAM_COLUMN_COUNT || bank >= VRAM_BANK_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: VRAM page outside native bank/column domain\n"));
        abort();
    }
}

static const PSX_RECT vram_page_rectangle = {0, 0, 64, 256};

sint32 VramSwap(STREAM_REQUEST *request)
{
    PSX_RECT rect = vram_page_rectangle;
    uint32 column;
    sint32 bank;
    uint32 adjacent;
    FUNCTION_MARKER(0x8007FEC8, "SCUS_942.40");
    column = (sint32)request->payload & 31u;
    bank = (sint32)request->payload >> 5;
    require_vram_page(column, bank);
    adjacent = (column & 15) < 6 ? column + 6 : column - 6;
    vram_stream.resident[bank][column] = 1;
    vram_stream.resident[bank != 0 ? 0 : 1][column] = 0;
    vram_stream.resident[0][adjacent] = 0;
    vram_stream.resident[1][adjacent] = 0;
    if ((column & 15) < 6)
        column += 6;
    if (column >= 28)
        rect.h = (sint16)((uint16)rect.h - 32u);
    rect.x = (sint16)((column & 15) << 6);
    rect.y = column < 16 ? 0 : 256;
    return graphics_upload(&rect, (RESOURCE_SPAN){(const uint8 *)vram_pixels, (uint32)sizeof(vram_pixels)});
}

void StreamVramPage(uint32 column, uint32 bank)
{
    uint32 bank_bits;
    sint32 sector;
    FUNCTION_MARKER(0x8008040C, "SCUS_942.40");
    require_vram_page(column, bank);
    bank_bits = bank << 5;
    sector = CdPosToInt(&vram_stream.sources[bank][column]);
    StreamRequest((STREAM_BUFFER){vram_pixels, (uint32)sizeof(vram_pixels)}, sector, 16, 0, STREAM_COMPLETE_VRAM, column + bank_bits);
    SysLoadTextureCacheOverlay(GAME_MODULE_NONE);
}

uint32 InitStreaming(void)
{
    CdlFILE file;
    char filename[80];
    uint32 bank, column, source_idx, sector;
    sint32 found;
    FUNCTION_MARKER(0x80152D6C, "FULL.INIT.OVL");
    InitStreamRequests();
    for (bank = 0; bank < VRAM_BANK_COUNT; ++bank)
    {
        for (column = VRAM_COLUMN_COUNT; column; --column)
        {
            vram_stream.resident[bank][column - 1] = 0;
        }
        level_resource_path(filename, sizeof(filename), bank ? LEVEL_PATH_VRAM_ALT : LEVEL_PATH_VRAM, (sint16)level_metadata.selected_level);
        found = (EGSFileSearchCD(&file, filename) != NULL);
        if (!bank && !found)
            EGSDebugAssert(1, NULL, diagnostic_file_init, 1830);
        if (found)
        {
            vram_stream.source_count = (uint16)(vram_stream.source_count + 1);
            sector = CdPosToInt(&file.pos) + 1;
            for (source_idx = 0; source_idx < VRAM_SOURCE_POSITION_COUNT; ++source_idx)
            {
                CdIntToPos(sector, &vram_stream.sources[bank][source_idx]);
                sector += 16;
            }
        }
    }
    return 0;
}
