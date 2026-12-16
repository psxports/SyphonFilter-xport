#include "game.h"

#include "text.h"

typedef struct
{
    uint8 u, v, width;
} TEXT_FONT_GLYPH;

static const TEXT_FONT_GLYPH font_normal_upper[26] = {
    {56, 16, 6},
    {32, 24, 5},
    {40, 24, 5},
    {48, 24, 6},
    {56, 24, 4},
    {32, 32, 4},
    {40, 32, 5},
    {48, 32, 5},
    {56, 32, 1},
    {32, 40, 4},
    {40, 40, 5},
    {48, 40, 4},
    {56, 40, 7},
    {32, 48, 6},
    {40, 48, 5},
    {48, 48, 5},
    {56, 48, 6},
    {32, 56, 5},
    {40, 56, 5},
    {48, 56, 5},
    {56, 56, 5},
    {64, 0,  6},
    {72, 0,  9},
    {88, 0,  6},
    {96, 0,  6},
    {64, 8,  5},
};

static const TEXT_FONT_GLYPH font_normal_lower[26] = {
    {8,  32, 5},
    {16, 32, 4},
    {24, 32, 4},
    {0,  40, 5},
    {8,  40, 4},
    {16, 40, 4},
    {24, 40, 5},
    {0,  48, 5},
    {8,  48, 1},
    {16, 48, 4},
    {24, 48, 4},
    {0,  56, 4},
    {8,  56, 6},
    {16, 56, 5},
    {24, 56, 5},
    {32, 0,  4},
    {40, 0,  5},
    {48, 0,  4},
    {56, 0,  4},
    {32, 8,  5},
    {40, 8,  5},
    {48, 8,  5},
    {56, 8,  8},
    {32, 16, 5},
    {40, 16, 5},
    {48, 16, 4},
};

static const TEXT_FONT_GLYPH font_normal_digits[10] = {
    {0,  0,  5},
    {8,  0,  5},
    {16, 0,  5},
    {24, 0,  5},
    {0,  8,  5},
    {8,  8,  5},
    {16, 8,  5},
    {24, 8,  5},
    {0,  16, 5},
    {8,  16, 5},
};

static const TEXT_FONT_GLYPH font_small_letters[26] = {
    {64, 26, 6},
    {72, 26, 6},
    {80, 26, 6},
    {88, 26, 6},
    {64, 33, 6},
    {72, 33, 6},
    {80, 33, 6},
    {88, 33, 6},
    {96, 33, 2},
    {64, 40, 6},
    {72, 40, 6},
    {80, 40, 6},
    {88, 40, 8},
    {64, 47, 6},
    {72, 47, 6},
    {80, 47, 6},
    {88, 47, 6},
    {64, 54, 6},
    {72, 54, 6},
    {80, 54, 6},
    {88, 54, 6},
    {96, 54, 6},
    {64, 61, 8},
    {74, 61, 7},
    {82, 61, 6},
    {90, 61, 6},
};

static const TEXT_FONT_GLYPH font_small_digits[10] = {
    {98, 61, 6},
    {64, 68, 6},
    {72, 68, 6},
    {80, 68, 6},
    {88, 68, 6},
    {96, 68, 6},
    {64, 75, 6},
    {72, 75, 6},
    {80, 75, 6},
    {88, 75, 6},
};

static const TEXT_FONT_GLYPH font_normal_colon = {16, 16, 2};
static const TEXT_FONT_GLYPH font_normal_slash = {20, 16, 5};
static const TEXT_FONT_GLYPH font_normal_period = {28, 16, 1};
static const TEXT_FONT_GLYPH font_normal_question = {0, 24, 4};
static const TEXT_FONT_GLYPH font_normal_exclamation = {8, 24, 1};
static const TEXT_FONT_GLYPH font_normal_apostrophe = {24, 24, 1};
static const TEXT_FONT_GLYPH font_normal_quote = {24, 24, 3};
static const TEXT_FONT_GLYPH font_normal_comma = {0, 32, 1};
static const TEXT_FONT_GLYPH font_normal_dash = {4, 32, 3};
static const TEXT_FONT_GLYPH font_normal_left_parenthesis = {88, 16, 3};
static const TEXT_FONT_GLYPH font_normal_right_parenthesis = {96, 16, 3};
static const TEXT_FONT_GLYPH font_small_colon = {68, 82, 2};
static const TEXT_FONT_GLYPH font_small_period = {96, 75, 2};
static const TEXT_FONT_GLYPH font_small_question = {100, 75, 6};
static const TEXT_FONT_GLYPH font_small_exclamation = {64, 82, 2};
static const TEXT_FONT_GLYPH font_small_apostrophe = {80, 82, 2};
static const TEXT_FONT_GLYPH font_small_quote = {80, 82, 5};
static const TEXT_FONT_GLYPH font_small_comma = {76, 82, 2};
static const TEXT_FONT_GLYPH font_small_dash = {4, 32, 3};
static const TEXT_FONT_GLYPH font_icon_l2 = {82, 165, 21};
static const TEXT_FONT_GLYPH font_icon_r2 = {82, 156, 21};
static const TEXT_FONT_GLYPH font_icon_l1 = {82, 147, 21};
static const TEXT_FONT_GLYPH font_icon_r1 = {82, 138, 21};
static const TEXT_FONT_GLYPH font_icon_triangle = {94, 184, 11};
static const TEXT_FONT_GLYPH font_icon_circle = {82, 175, 9};
static const TEXT_FONT_GLYPH font_icon_cross = {94, 175, 10};
static const TEXT_FONT_GLYPH font_icon_square = {82, 184, 8};
static const TEXT_FONT_GLYPH font_icon_select = {82, 129, 21};
static const TEXT_FONT_GLYPH font_icon_start = {82, 124, 6};

sint32 font_glyph(uint8 ch, GsSPRITE *spr, uint8 small)
{
    FUNCTION_MARKER(0x800876F0, "SCUS_942.40");
    const TEXT_FONT_GLYPH *glyph = NULL;
    uint32 height = small ? 6 : 8;
    if (ch >= 'a' && ch <= 'z')
        glyph = small ? font_small_letters + (ch - 'a') : font_normal_lower + (ch - 'a');
    else if (ch >= 'A' && ch <= 'Z')
        glyph = small ? font_small_letters + (ch - 'A') : font_normal_upper + (ch - 'A');
    else if (ch >= '0' && ch <= '9')
        glyph = small ? font_small_digits + (ch - '0') : font_normal_digits + (ch - '0');
    else if (small)
    {
        switch (ch)
        {
            case '!':
                glyph = &font_small_exclamation;
                break;
            case '"':
                glyph = &font_small_quote;
                break;
            case 39:
                glyph = &font_small_apostrophe;
                break;
            case ',':
                glyph = &font_small_comma;
                break;
            case '-':
                glyph = &font_small_dash;
                break;
            case '.':
                glyph = &font_small_period;
                break;
            case ':':
                glyph = &font_small_colon;
                break;
            case '?':
                glyph = &font_small_question;
                break;
        }
    }
    else
    {
        switch (ch)
        {
            case '!':
                glyph = &font_normal_exclamation;
                break;
            case '"':
                glyph = &font_normal_quote;
                break;
            case 39:
                glyph = &font_normal_apostrophe;
                break;
            case '(':
                glyph = &font_normal_left_parenthesis;
                break;
            case ')':
                glyph = &font_normal_right_parenthesis;
                break;
            case ',':
                glyph = &font_normal_comma;
                break;
            case '-':
                glyph = &font_normal_dash;
                break;
            case '.':
                glyph = &font_normal_period;
                break;
            case '/':
                glyph = &font_normal_slash;
                break;
            case ':':
                glyph = &font_normal_colon;
                break;
            case '?':
                glyph = &font_normal_question;
                break;
        }
    }
    spr->h = height;
    if (glyph)
    {
        uint32 v = glyph->v;
        uint32 width = glyph->width;
        spr->u = glyph->u;
        spr->w = width;
        spr->v = v;
        return (uint8)(width + (small ? 1 : 2));
    }
    spr->w = 0;
    return 0;
}

sint32 text_icon(const char *text, GsSPRITE *spr)
{
    FUNCTION_MARKER(0x8008798C, "SCUS_942.40");
    const TEXT_FONT_GLYPH *icon = NULL;
    uint32 suffix;
    switch ((uint8)text[0])
    {
        case 'c':
        case 'o':
            icon = &font_icon_circle;
            break;
        case 'l':
            suffix = (uint8)text[1];
            if (suffix == '1')
                icon = &font_icon_l1;
            else if (suffix == '2')
                icon = &font_icon_l2;
            break;
        case 'r':
            suffix = (uint8)text[1];
            if (suffix == '1')
                icon = &font_icon_r1;
            else if (suffix == '2')
                icon = &font_icon_r2;
            break;
        case 's':
            suffix = (uint8)text[1];
            if (suffix == 'q')
                icon = &font_icon_square;
            else if (suffix == 't')
                icon = &font_icon_start;
            else if (suffix == 'e')
                icon = &font_icon_select;
            break;
        case 't':
            icon = &font_icon_triangle;
            break;
        case 'x':
            icon = &font_icon_cross;
            break;
        default:
            break;
    }
    if (!icon)
        return 0;
    uint32 width = icon->width;
    uint32 u = icon->u;
    uint32 v = icon->v;
    spr->h = 8;
    spr->w = width;
    spr->u = u;
    spr->v = v;
    return width + 2;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interface.h"
#include "runtime.h"

#include "render.h"
#include "camera.h"

#include "events.h"

static sint32 text_layout_string(TEXT_WINDOW *window, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER supplied, uint16 *position_x, uint16 *position_y);
static SPRITE *text_glyph_write(TEXT_REQUEST *request, uint32 idx);
static sint32 detach(sint32 pair_idx);
static void darken(TEXT_REQUEST *request);

static sint32 fade(TEXT_REQUEST *request);

static uint32 position(TEXT_REQUEST *request, uint32 x, uint32 y);

static sint32 reveal(TEXT_REQUEST *request);
static uint32 backdrop(LIST_NODE *node);
static void discard(TEXT_REQUEST *request);

void TextSpriteInitialize(SPRITE *spr, uint32 count)
{
    FUNCTION_MARKER(0x800848D4, "SCUS_942.40");
    while (count)
    {
        spr->image.attribute = 0x01000000;
        spr->image.h = 8;
        spr->image.tpage = 13;
        spr->image.cx = 768;
        spr->image.mx = 0;
        spr->image.my = 0;
        spr->image.cy = 483;
        spr->image.r = 0;
        spr->image.g = 0;
        spr->image.b = 0;
        spr->image.rotate = 0;
        spr->image.scalex = 4096;
        spr->image.scaley = 4096;
        spr->depth = 0;
        spr->node = NULL;
        spr->held = 0;
        EGSTextureSetSpriteTransparency(spr, 1);
        --count;
        ++spr;
    }
}

TEXT_PRIMITIVES text_primitives;
TEXT_RUNTIME text_runtime = {.update_frame = 0xFFFFFFFF};

TEXT_REQUEST *text_request_from_handle(uint16 handle)
{
    uint32 slot;
    TEXT_REQUEST *request;
    FUNCTION_MARKER(0x80083584, "SCUS_942.40");
    slot = (uint8)handle;
    // authorized sf-text-handle-request-bounds repair
    if (slot >= TEXT_REQUEST_COUNT)
        return NULL;
    request = &text_runtime.requests[slot];
    if (handle >> 8 != request->generation)
        return 0;
    return slot < 40 ? request : 0;
}

static sint32 text_request_align(TEXT_REQUEST *request)
{
    uint32 count = request->glyph_count;
    SPRITE *start = text_glyph_range(request->glyphs, 0, count);
    SPRITE *line_last = start;
    SPRITE *cursor = start;
    SPRITE *end;
    uint32 result;
    sint32 midpoint, dx;
    FUNCTION_MARKER(0x800835C8, "SCUS_942.40");
    if (!count)
        return 0;
    end = start + count;
    do
    {
        // authorized sf-text-alignment-terminal-lookahead repair
        if (cursor + 1 < end)
        {
            if (cursor->image.x < cursor[1].image.x)
            {
                count = request->glyph_count;
                SPRITE *last = text_glyph_range(request->glyphs, count - 1, 1);
                while (line_last < last)
                {
                    ++cursor;
                    ++line_last;
                    if (line_last == last)
                        break;
                    if (line_last->image.x >= line_last[1].image.x)
                        break;
                }
            }
        }
        if (request->flags & 64)
        {
            dx = request->x - (cursor->image.x + cursor->image.w);
        }
        else if (request->flags & 8)
        {
            midpoint = cursor->image.x;
            midpoint = (midpoint + (sint32)(uint32)cursor->image.w - start->image.x) / 2 + start->image.x;
            dx = request->x - midpoint;
        }
        else
        {
            dx = request->x - start->image.x;
        }
        if (dx)
        {
            if (line_last >= start)
            {
                do
                {
                    start->image.x = (uint16)(((uint16)start->image.x) + dx);
                    ++start;
                } while (line_last >= start);
            }
        }
        else
            start = line_last + 1;
        ++cursor;
        count = request->glyph_count;
        end = text_glyph_range(request->glyphs, 0, count);
        if (count)
            end += count;
        result = start < end;
        ++line_last;
    } while (result);
    return result;
}

static uint32 text_schedule_update(void)
{
    FUNCTION_MARKER(0x800834D8, "SCUS_942.40");
    uint32 paused = SysIsPaused() & 0xFF;
    uint32 now = game_update_clock;
    uint32 cached = text_runtime.deadline;
    if (!(now + 1 < cached && paused == 0 || cached < now))
        return 0xFFFFFFFF;
    /* the less-than branch reloads the cached value before cancellation */
    if (!(now + 1 < cached && paused == 0))
        cached = text_runtime.deadline;
    if (cached != 0xFFFFFFFF)
        EGSDisplayQueueInterrupt(&TextUpdate_timer, 0, 0);
    SysPostMessage(0x1F, 4, 65534, 65534, 0, 0, 0, 0);
    now = game_update_clock + 1;
    text_runtime.deadline = now;
    return now;
}

static void text_request_expire(TEXT_REQUEST *head)
{
    FUNCTION_MARKER(0x80086050, "SCUS_942.40");
    SPRITE *spr;
    uint32 idx;
    uint32 b;
    while (head != 0)
    {
        idx = 1;
        if (head->glyph_count > 1)
        {
            do
            {
                spr = text_glyph_range(head->glyphs, idx, 1);
                spr->image.r = (spr - 1)->image.r;
                spr = text_glyph_range(head->glyphs, idx, 1);
                spr->image.g = (spr - 1)->image.g;
                spr = text_glyph_range(head->glyphs, idx, 1);
                b = (spr - 1)->image.b;
                ++idx;
                spr->image.b = b;
            } while (idx < (uint32)head->glyph_count);
        }
        if (game_update_clock < head->expiry)
            head->expiry = game_update_clock;
        head = head->next;
    }
}

static uint32 iTextGetWindowOffsets(TEXT_WINDOW *window, uint16 *x, uint16 *y)
{
    if (!x || !y)
        abort();
    FUNCTION_MARKER(0x80085794, "SCUS_942.40");
    LIST_NODE *node = window->head;
    uint32 lines = 0;
    uint32 line_height = 8;
    uint32 vertical;
    uint32 horizontal;
    while (node)
    {
        TEXT_REQUEST *request = node->value;
        node = node->next;
        lines += request->colour.code;
    }
    if (window && window->flags & 0x10)
        line_height = 6;
    vertical = lines * line_height - window->scroll;
    if (window == &text_runtime.windows[6])
        vertical = 0 - vertical;
    vertical += (uint16)window->rect.y;
    *y = (uint16)vertical;
    horizontal = (uint16)window->rect.x;
    *x = (uint16)horizontal;
    return horizontal;
}

static const char body_armor_marker_text[] = "Body Armor";

sint32 TextAddMarker(uint16 identity, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER buffer)
{
    FUNCTION_MARKER(0x80085EB0, "SCUS_942.40");
    LIST_NODE *node = text_runtime.loose_head;
    TEXT_REQUEST *request;
    uint16 pos[2] = {0, 300};
    uint16 handle;
    while (node)
    {
        request = node->value;
        if (request->flags & 2)
        {
            if (request->parameter == identity)
                return 0xFFFF;
            ++pos[0];
        }
        node = node->next;
    }
    if ((sint16)pos[0] >= 5)
        EGSDebugAssert(1, NULL, diagnostic_file_text, 2087);
    pos[0] = 0;
    handle = text_layout_string(0, text, lifetime, buffer, &pos[0], &pos[1]);
    if (handle == 0xFFFF)
        return handle;
    request = text_request_from_handle(handle);
    text_schedule_update();
    EGSListAdd(&text_runtime.loose_head, request);
    request->flags = request->flags & 0x7F | 2;
    text_request_align(request);
    request->parameter = identity;
    request->colour.r = 0xE0;
    request->colour.g = 0xE0;
    request->colour.b = 0xE0;
    return handle;
}

uint32 DamageShowFlakJacketMsg(uint16 identity)
{
    const char *text;
    FUNCTION_MARKER(0x80068720, "SCUS_942.40");
    if (((sint16)level_metadata.selected_level) == 4)
        text = body_armor_marker_text;
    else
        text = pickup_item_name(PICKUP_TEXT_ITEM_FLAK_JACKET);
    return TextAddMarker(identity, text, 40, (TEXT_GLYPH_BUFFER){0});
}

static uint32 text_packet_count(const char *text)
{
    FUNCTION_MARKER(0x80085024, "SCUS_942.40");
    uint32 idx = 0;
    uint32 ch = (uint8)text[idx];
    uint32 count = 0;
    while (ch)
    {
        if (ch != 32 && ch - 9 >= 2 && ch != 13)
            ++count;
        ++idx;
        ch = (uint8)text[idx];
    }
    return count;
}

static sint32 text_layout_string(TEXT_WINDOW *window, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER supplied, uint16 *position_x, uint16 *position_y)
{
    FUNCTION_MARKER(0x8008507C, "SCUS_942.40");
    if (!text || !position_x || !position_y)
        abort();
    uint32 char_idx = 0;
    SPRITE *word_start = 0;
    uint32 lines = 1;
    uint32 checksum = 0;
    sint32 initial_x = ((sint16)*position_x);
    uint32 first_slot;
    TEXT_REQUEST *request;
    uint32 glyph_start;
    uint32 wrapped = 0;
    uint32 needed;
    uint32 frame;
    uint32 expiry;
    SPRITE *spr;
    uint32 count = 0;
    uint32 ch;
    uint32 anchor_x, occupied, rows_code;
    if (window)
    {
        if (!window->rect.w || !window->rect.h)
            return 65535;
    }
    if (supplied.data && (!supplied.capacity || supplied.data->node || supplied.data->held))
        return 0xFFFF;
    first_slot = text_runtime.next_string;
    request = &text_runtime.requests[first_slot];
    while (request->flags & 1)
    {
        uint32 next;
        text_runtime.next_string += 1;
        if (text_runtime.next_string >= 40)
            text_runtime.next_string = 0;
        next = text_runtime.next_string;
        if (next == first_slot)
            return 0xFFFF;
        request = &text_runtime.requests[next];
    }
    needed = text_packet_count(text + char_idx);
    // authorized sf-text-glyph-range-guards repair
    if (!supplied.data && needed >= TEXT_GLYPH_COUNT || supplied.data && needed > supplied.capacity || needed > 0xFFFF)
        return 0xFFFF;
    glyph_start = text_runtime.next_glyph;
    request->glyphs = supplied;
    request->pool_glyphs = !supplied.data;
    if (!supplied.data)
    {
        uint32 original_start = glyph_start;
        uint32 early_wrap = (sint32)glyph_start < (sint32)needed;
        do
        {
            uint32 remaining;
            if ((sint32)(needed + glyph_start) >= 120)
            {
                uint32 already_wrapped = wrapped;
                wrapped = 1;
                if (already_wrapped)
                    return 0xFFFF;
                glyph_start = 0;
            }
            remaining = needed - 1;
            request->glyphs = (TEXT_GLYPH_BUFFER){text_glyph_range((TEXT_GLYPH_BUFFER){text_runtime.glyphs, TEXT_GLYPH_COUNT}, glyph_start, needed), needed};
            while ((sint32)remaining >= 0)
            {
                SPRITE *base = text_glyph_range(request->glyphs, remaining, 1);
                if (base->node || base->held)
                {
                    uint32 next = glyph_start + remaining + 1;
                    if ((sint32)glyph_start < (sint32)original_start && (sint32)next >= (sint32)original_start)
                        return 0xFFFF;
                    glyph_start = next;
                    if ((sint32)(next + needed) >= 120 && early_wrap)
                        return 0xFFFF;
                    request->glyphs = (TEXT_GLYPH_BUFFER){0};
                    break;
                }
                --remaining;
            }
        } while (!request->glyphs.data);
    }
    text_runtime.next_glyph = glyph_start;
    if (window)
    {
        window->flags |= 3;
    }
    frame = game_update_clock;
    request->start_frame = frame + (text_runtime.deadline != frame);
    anchor_x = (*position_x);
    expiry = frame + lifetime;
    request->expiry = expiry;
    request->x = anchor_x;
    if (expiry < frame)
        request->expiry = 0xFFFFFFFF;
    ch = ((uint8)text[char_idx]);
    spr = request->glyphs.data;
    while (ch)
    {
        checksum += ch;
        if (ch == 10)
        {
            sint32 y;
            uint32 step = 8;
            {
                *position_x = (uint16)initial_x;
            }
            y = ((sint16)*position_y);
            if (window && window->flags & 0x10)
                step = 6;
            word_start = 0;
            ++lines;
            {
                *position_y = (uint16)(y + step);
            }
        }
        else if (ch == 9)
        {
            sint32 x = ((sint16)*position_x);
            // authorized sf-text-windowless-tab-origin repair
            sint32 origin = window ? window->rect.x : (supplied.data ? text_glyph_range(supplied, 0, 1)->image.x : initial_x);
            sint32 stop = (x - origin) / 25 + 1;
            {
                *position_x = (uint16)(origin + 25 * stop);
            }
            word_start = 0;
        }
        else if (ch == 32)
        {
            uint32 x = (*position_x);
            word_start = 0;
            {
                *position_x = (uint16)(x + 4);
            }
        }
        else if (ch != 13)
        {
            if (window)
            {
                sint32 top = window->rect.y;
                sint32 height = window->rect.h;
                sint32 y = ((sint16)*position_y);
                sint32 left;
                sint32 width;
                sint32 x;
                if (top + height < y)
                {
                    request->glyph_count = count;
                    if (request->pool_glyphs)
                        request->glyphs.capacity = count;
                    discard(request);
                    return 0xFFFF;
                }
                left = window->rect.x;
                width = window->rect.w;
                x = ((sint16)*position_x);
                if (x >= left + width)
                {
                    sint32 y;
                    uint32 step = 8;
                    if (word_start)
                    {
                        sint32 delta = word_start->image.x - initial_x;
                        SPRITE *cursor = word_start;
                        while (cursor != spr)
                        {
                            uint32 advance = 8;
                            cursor->image.x = (uint32)((uint16)cursor->image.x) - delta;
                            if (window && window->flags & 0x10)
                                advance = 6;
                            cursor->image.y += advance;
                            ++cursor;
                        }
                        x = (*position_x);
                        word_start = 0;
                        {
                            *position_x = (uint16)(x - (uint32)delta);
                        }
                    }
                    else
                    {
                        *position_x = (uint16)initial_x;
                    }
                    y = ((sint16)*position_y);
                    if (window && window->flags & 0x10)
                        step = 6;
                    ++lines;
                    --char_idx;
                    {
                        *position_y = (uint16)(y + step);
                    }
                    goto next_character;
                }
            }
            spr = text_glyph_range(request->glyphs, count, 1);
            if (!word_start)
                word_start = spr;
            anchor_x = (*position_x);
            spr->image.x = anchor_x;
            occupied = spr->node || spr->held;
            {
                uint32 y = (*position_y);
                spr->image.b = 0;
                spr->image.g = 0;
                spr->image.r = 0;
                spr->image.tpage = 13;
                spr->image.y = y;
            }
            if (!occupied)
            {
                VIEW *ordering = views.overlay_view;
                LIST_NODE *node = EGSListAdd(&ordering->sprites, spr);
                spr->node = node;
                spr->held = node == NULL;
            }
            ch = ((uint8)text[char_idx]);
            if (ch == 37)
            {
                uint32 advance;
                uint32 x;
                ++char_idx;
                advance = text_icon(text + char_idx, &spr->image);
                x = (*position_x);
                {
                    *position_x = (uint16)(x + advance);
                }
                ch = ((uint8)text[char_idx]);
                if (ch == 114 || ch == 108 || ch == 115)
                    ++char_idx;
            }
            else
            {
                sint8 small = 0;
                uint32 advance;
                uint32 x;
                if (window)
                    small = (window->flags & 0x10) != 0;
                advance = (uint8)font_glyph(ch, &spr->image, small);
                x = (*position_x);
                {
                    *position_x = (uint16)(x + advance);
                }
            }
            ++spr;
            ++count;
        }
    next_character:
        ++char_idx;
        ch = ((uint8)text[char_idx]);
    }
    request->glyph_count = count;
    if (request->pool_glyphs)
        request->glyphs.capacity = count;
    checksum &= 0xFF;
    request->colour.code = lines;
    request->generation = checksum;
    if (request->glyph_count)
    {
        SPRITE *base = request->glyphs.data;
        sint32 last_y = text_glyph_range(request->glyphs, count - 1, 1)->image.y;
        sint32 rows = last_y - base->image.y;
        if (window && window->flags & 0x10)
            rows /= 6;
        else
            rows /= 8;
        rows_code = rows >= 15 ? 0xFFFF : ((uint32)rows + 1) << 12;
    }
    else
        rows_code = 0x1000;
    request->parameter = rows_code;
    // authorized sf-text-windowless-colour-initialization repair
    request->colour.r = (uint32)(window ? window->red : 0);
    request->colour.g = (uint32)(window ? window->green : 0);
    request->colour.b = (uint32)(window ? window->blue : 0);
    if (window && window->flags & 0x10)
    {
        request->flags |= 0x80;
    }
    if (!supplied.data)
    {
        text_runtime.next_glyph += count;
    }
    request->flags |= 1;
    return (text_runtime.next_string | checksum << 8) & 0xFFFF;
}

sint32 TextAddString(uint8 window_idx, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER supplied)
{
    FUNCTION_MARKER(0x8008582C, "SCUS_942.40");
    if (window_idx < 7 && !text)
        abort();
    uint16 pos[2];
    uint16 handle;
    TEXT_WINDOW *window;
    TEXT_REQUEST *request;
    uint32 adjustment;
    if (window_idx >= 7)
        return 0xFFFF;
    window = &text_runtime.windows[window_idx];
    iTextGetWindowOffsets(window, &pos[0], &pos[1]);
    handle = text_layout_string(window, text, lifetime, supplied, &pos[0], &pos[1]);
    if (handle == 0xFFFF)
        return handle;
    request = text_request_from_handle(handle);
    request->next = 0;
    EGSListAddToEnd(&window->head, 0, request);
    if (window->flags & 4)
    {
        request->flags |= 8;
        adjustment = window->rect.w / 2;
    }
    else if (window->flags & 8)
    {
        request->flags |= 0x40;
        adjustment = (uint16)window->rect.w;
    }
    else
    {
        text_schedule_update();
        return handle;
    }
    request->x = (uint32)((uint16)request->x) + adjustment;
    text_request_align(request);
    text_schedule_update();
    return handle;
}

uint32 TextAddStringMulti(uint8 window_idx, sint32 string_count, const char *const *strings, uint32 lifetime, TEXT_GLYPH_BUFFER buffer, uint16 *handles)
{
    FUNCTION_MARKER(0x800859A0, "SCUS_942.40");
    uint16 pos[2];
    uint16 rollback[TEXT_REQUEST_COUNT];
    uint16 first = 0xFFFF;
    uint16 last = 0xFFFF;
    TEXT_WINDOW *window;
    uint32 string_idx = 0;
    uint32 used;
    if (window_idx >= 7)
        return 0xFFFF;
    window = &text_runtime.windows[window_idx];
    iTextGetWindowOffsets(window, &pos[0], &pos[1]);
    // authorized sf-text-chain-output-lifetime repair
    if (string_count <= 0)
        return first;
    while ((sint32)string_idx < string_count)
    {
        uint16 handle = text_layout_string(window, strings[string_idx], lifetime, buffer, &pos[0], &pos[1]);
        TEXT_REQUEST *request;
        if (handle == 0xFFFF)
        {
            uint32 reverse = string_idx;
            while (reverse)
            {
                --reverse;
                text_request_expire(text_request_from_handle(rollback[reverse]));
            }
            string_idx = 0;
            while ((sint32)string_idx < string_count)
            {
                if (handles)
                    handles[string_idx] = 0xFFFF;
                ++string_idx;
            }
            return 0xFFFF;
        }
        if (string_idx >= TEXT_REQUEST_COUNT)
        {
            DEBUG_OUTPUT(fputs("SF: text chain exceeds live request capacity\n", stderr));
            abort();
        }
        rollback[string_idx] = handle;
        request = text_request_from_handle(handle);
        request->glyphs.capacity = request->glyph_count;
        if (last != 0xFFFF)
        {
            TEXT_REQUEST *prev = text_request_from_handle(last);
            TEXT_REQUEST *head;
            prev->next = request;
            head = text_request_from_handle(first);
            head->colour.code = head->colour.code + 255 + request->colour.code;
        }
        else
        {
            EGSListAddToEnd(&window->head, 0, request);
            first = handle;
        }
        if (handles)
            handles[string_idx] = handle;
        last = handle;
        used = request->glyph_count;
        ++string_idx;
        // authorized sf-text-chain-automatic-buffer-advance repair
        if (buffer.data)
        {
            buffer.data = text_glyph_range(buffer, used, 0);
            buffer.capacity -= used;
        }
    }
    if (window->flags & 4)
    {
        sint32 left = window->rect.x;
        sint32 width = window->rect.w;
        TEXT_REQUEST *tail = text_request_from_handle(last);
        uint32 count = tail->glyph_count;
        SPRITE *base = tail->glyphs.data;
        SPRITE *last_glyph = text_glyph_range(tail->glyphs, count ? count - 1 : 0xFFFFFFFF, 1);
        sint32 dx = (left + width - (last_glyph->image.x + last_glyph->image.w)) / 2;
        TEXT_REQUEST *request = text_request_from_handle(first);
        while (request)
        {
            count = request->glyph_count;
            base = request->glyphs.data;
            last_glyph = text_glyph_range(request->glyphs, count ? count - 1 : 0xFFFFFFFF, 1);
            request->x = (uint32)((sint32)(request->x + last_glyph->image.x + (uint32)last_glyph->image.w) / 2) + (uint32)dx;
            request->flags |= 8;
            text_request_align(request);
            request = request->next;
        }
    }
    if (window->flags & 8)
    {
        TEXT_REQUEST *request = text_request_from_handle(first);
        sint32 left = window->rect.x;
        sint32 width = window->rect.w;
        TEXT_REQUEST *tail = text_request_from_handle(last);
        sint32 delta = left + width - tail->x;
        while (request)
        {
            request->x = (uint32)((uint16)request->x) + delta;
            request->flags |= 0x40;
            text_request_align(request);
            request = request->next;
        }
    }
    return first;
}

static sint32 text_status_finish(uint16 handle, sint32 duration)
{
    TEXT_REQUEST *request;
    uint32 lines;
    uint32 idx;
    if (handle == 0xFFFF)
        return handle;
    request = text_request_from_handle(handle);
    if (duration)
        request->expiry = game_update_clock + duration;
    else
        request->expiry = game_update_clock + 24 + 2 * request->glyph_count;
    lines = request->colour.code;
    if (lines >= 2 && request->glyph_count)
    {
        idx = 0;
        do
        {
            SPRITE *spr = text_glyph_range(request->glyphs, idx, 1);
            uint16 y = spr->image.y;
            ++idx;
            spr->image.y = y - 8 * (lines - 1);
        } while (idx < request->glyph_count);
    }
    return handle;
}

sint32 TextStatusMessage(const char *text, sint32 duration)
{
    FUNCTION_MARKER(0x80085D04, "SCUS_942.40");
    uint16 handle = (uint16)TextAddString(6, text, -1, (TEXT_GLYPH_BUFFER){0});
    return text_status_finish(handle, duration);
}

sint32 TextAddPersistentString(const char *text, TEXT_GLYPH_BUFFER buffer, sint16 x, sint16 y)
{
    FUNCTION_MARKER(0x80085E04, "SCUS_942.40");
    uint16 pos[2];
    uint16 handle;
    TEXT_REQUEST *request;
    pos[0] = x;
    pos[1] = y;
    if (!buffer.data)
        return 0xFFFF;
    handle = text_layout_string(NULL, text, 0xFFFFFFFF, buffer, &pos[0], &pos[1]);
    if (handle == 0xFFFF)
        return handle;
    text_schedule_update();
    request = text_request_from_handle(handle);
    EGSListAdd(&text_runtime.loose_head, request);
    request = text_request_from_handle(handle);
    request->flags &= 0x7F;
    return handle;
}

uint32 TextReplaceString(uint16 handle, const char *text)
{
    if (!text)
        abort();
    FUNCTION_MARKER(0x80086EA0, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    uint32 glyphs = 0;
    uint32 checksum = 0;
    SPRITE *spr;
    uint32 x;
    uint32 y;
    uint32 initial_x;
    uint32 length;
    uint16 count;
    if (!request || game_update_clock >= request->expiry || !request->glyphs.data)
        return 65535;
    spr = text_glyph_range(request->glyphs, 0, 1);
    x = spr->image.x;
    y = spr->image.y;
    length = (uint32)strlen(text);
    initial_x = x;
    if ((sint32)length > 0)
    {
        uint32 cursor = 0;
        do
        {
            uint32 ch = (uint8)text[cursor];
            checksum += ch;
            if (ch == 32)
                x += 4;
            else if (ch == 9)
                x += 25;
            else if (ch == 10)
            {
                // authorized sf-text-replacement-line-height repair
                x = initial_x;
                y += (request->flags & 0x80 ? 6 : 8);
            }
            else
            {
                uint32 glyph = (uint8)text[cursor];
                spr = text_glyph_write(request, glyphs);
                spr->image.x = x;
                spr->image.y = y;
                if (glyph == 37)
                {
                    uint32 advance;
                    uint32 selector;
                    ++cursor;
                    advance = text_icon(text + cursor, &spr->image);
                    selector = (uint8)text[cursor];
                    x += advance;
                    if (selector == 108 || selector - 114 < 2)
                        ++cursor;
                }
                else
                {
                    uint32 advance = (uint8)font_glyph(glyph, &spr->image, (uint32)request->flags >> 7);
                    x += advance;
                }
                ++glyphs;
                ++spr;
            }
            ++cursor;
        } while ((sint32)cursor < (sint32)length);
    }
    count = request->glyph_count;
    if ((sint32)glyphs < count)
    {
        do
        {
            EGSDisplayDeleteSprite(views.overlay_view, spr);
            count = request->glyph_count - 1;
            request->glyph_count = count;
            ++spr;
        } while ((sint32)glyphs < count);
    }
    count = request->glyph_count;
    if (request->pool_glyphs)
        request->glyphs.capacity = glyphs;
    if (count < (sint32)glyphs)
    {
        do
        {
            spr = text_glyph_range(request->glyphs, count, 1);
            if (!(spr->node || spr->held))
            {
                VIEW *view = views.overlay_view;
                LIST_NODE *node = EGSListAdd(&view->sprites, spr);
                spr->node = node;
                spr->held = node == NULL;
            }
            if (request->glyph_count)
            {
                uint32 green = (spr - 1)->image.g;
                uint32 blue = (spr - 1)->image.b;
                spr->image.r = (spr - 1)->image.r;
                spr->image.g = green;
                spr->image.b = blue;
            }
            else
            {
                spr->image.r = request->colour.r;
                spr->image.g = request->colour.g;
                spr->image.b = request->colour.b;
            }
            spr->image.scalex = 0x1000;
            spr->image.scaley = 0x1000;
            count = request->glyph_count + 1;
            request->glyph_count = count;
        } while (count < (sint32)glyphs);
    }
    text_request_align(request);
    request->generation = checksum;
    return (checksum & 0xFF) << 8 | (uint8)handle;
}

sint32 TextComputeChecksum(const char *text)
{
    FUNCTION_MARKER(0x800865BC, "SCUS_942.40");
    uint32 idx = 0;
    uint32 ch = (uint8)text[idx];
    uint32 sum = 0;
    while (ch)
    {
        sum += ch;
        ++idx;
        ch = (uint8)text[idx];
    }
    return sum & 0xFF;
}

SPRITE *text_glyph_range(TEXT_GLYPH_BUFFER buffer, uint32 first, uint32 count)
{
    // authorized sf-text-glyph-range-guards repair
    if (first > buffer.capacity || count > buffer.capacity - first || !buffer.data && (buffer.capacity || first || count))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: text glyph range %u + %u exceeds capacity %u\n", first, count, buffer.capacity));
        abort();
    }
    return first ? buffer.data + first : buffer.data;
}

static SPRITE *text_glyph_write(TEXT_REQUEST *request, uint32 idx)
{
    // authorized sf-text-glyph-range-guards repair
    if (idx >= 0xFFFF)
    {
        DEBUG_OUTPUT(fputs("SF: text glyph count exceeds its 16-bit field\n", stderr));
        abort();
    }
    if (request->pool_glyphs && idx == request->glyphs.capacity)
    {
        uint32 start = (uint32)(request->glyphs.data - text_runtime.glyphs);
        SPRITE *base = text_glyph_range((TEXT_GLYPH_BUFFER){text_runtime.glyphs, TEXT_GLYPH_COUNT}, start, idx + 1);
        SPRITE *next = base + idx;
        if (next->node || next->held)
        {
            DEBUG_OUTPUT(fputs("SF: text glyph growth overlaps another request\n", stderr));
            abort();
        }
        request->glyphs.capacity = idx + 1;
    }
    return text_glyph_range(request->glyphs, idx, 1);
}

static RENDER_PRIMITIVE *text_connector_pair(sint32 pair_idx)
{
    // authorized sf-text-label-connector-capacity repair
    if (pair_idx < 0 || pair_idx >= TEXT_CONNECTOR_PAIRS)
        return NULL;
    return text_primitives.connectors + 2 * pair_idx;
}

static uint32 text_label_half(uint32 value)
{
    if ((sint32)value < 0)
        return 0u - ((sint32)(0 - value) >> 1);
    return (uint32)((sint32)value >> 1);
}

static sint32 text_label_divide(sint32 numerator, sint32 denominator)
{
    if (!denominator)
        _break(7, 0);
    if (denominator == -1 && numerator == (sint32)0x80000000)
        _break(6, 0);
    return numerator / denominator;
}

static uint32 text_clip_quotient(uint32 product, uint32 divisor)
{
    if (!divisor)
        _break(7, 0);
    if (divisor == 0xFFFFFFFF && product == 0x80000000)
        _break(6, 0);
    return (uint32)((sint32)product / (sint32)divisor);
}

static uint32 text_clip_horizontal(uint32 p0[3], uint32 p1[3], const uint32 slope[2], const uint32 flags[2])
{
    FUNCTION_MARKER(0x80083800, "SCUS_942.40");
    uint32 other, denominator, x, y, product;
    uint32 dx = 0, dy = 0;
    uint32 idx = 0;
    uint32 *point;
    do
    {
        point = idx == 0 ? p0 : p1;
        denominator = slope[0];
        other = idx == 0;
        if (denominator)
        {
            if (flags[idx] & 2 && !(flags[other] & 2))
            {
                x = point[0];
                product = slope[1];
                dx = x - 134;
                product *= dx;
                dy = text_clip_quotient(product, denominator);
                y = point[1];
                point[0] = x - dx;
                point[1] = y - dy;
            }
            if (flags[idx] & 1 && !(flags[other] & 1))
            {
                x = point[0];
                product = slope[1];
                dx = x + 150;
                product *= dx;
                dy = text_clip_quotient(product, slope[0]);
                y = point[1];
                point[0] = x - dx;
                point[1] = y - dy;
            }
            if (point[1] + 88 >= 161)
            {
                y = point[1];
                point[0] += dx;
                point[1] = y + dy;
                return 0;
            }
        }
        ++idx;
        if (idx == 2)
            break;
    } while (1);
    return 1;
}

static uint32 text_clip_vertical(uint32 p0[3], uint32 p1[3], const uint32 slope[2], const uint32 flags[2])
{
    FUNCTION_MARKER(0x8008398C, "SCUS_942.40");
    uint32 other, denominator, x, y, product;
    uint32 dy = 0, dx = 0;
    uint32 idx = 0;
    uint32 *point;
    do
    {
        point = idx == 0 ? p0 : p1;
        denominator = slope[1];
        other = idx == 0;
        if (denominator)
        {
            if (flags[idx] & 8 && !(flags[other] & 8))
            {
                product = slope[0];
                dy = point[1] - 72;
                product *= dy;
                dx = text_clip_quotient(product, denominator);
                x = point[0];
                point[1] -= dy;
                point[0] = x - dx;
            }
            if (flags[idx] & 4 && !(flags[other] & 4))
            {
                product = slope[0];
                dy = point[1] + 88;
                product *= dy;
                dx = text_clip_quotient(product, slope[1]);
                x = point[0];
                point[1] -= dy;
                point[0] = x - dx;
            }
            x = point[0];
            if (x + 150 >= 285)
            {
                y = point[1];
                point[0] = x + dx;
                point[1] = y + dy;
                return 0;
            }
        }
        ++idx;
        if (idx == 2)
            break;
    } while (1);
    return 1;
}

static uint32 text_clip_seg(uint32 p0[3], uint32 p1[3])
{
    FUNCTION_MARKER(0x80083B1C, "SCUS_942.40");
    uint32 flags[2] = {0, 0}, delta[3], idx, shared, coord0, coord1, x0, x1, y0, y1, result;
    uint32 *point;
    for (idx = 0; idx < 2; ++idx)
    {
        point = idx ? p1 : p0;
        if ((sint32)point[0] >= 135)
            flags[idx] |= 2;
        if ((sint32)point[0] < -150)
            flags[idx] |= 1;
        if ((sint32)point[1] >= 73)
            flags[idx] |= 8;
        if ((sint32)point[1] < -88)
            flags[idx] |= 4;
    }
    if (!flags[0] && !flags[1])
        return 0;
    for (idx = 0; idx < 3; ++idx)
    {
        coord0 = p0[idx];
        coord1 = p1[idx];
        delta[idx] = coord0 - coord1;
    }
    shared = flags[0] & flags[1];
    if (shared == 1 || shared == 2)
    {
        text_clip_vertical(p0, p1, delta, flags);
        x0 = p0[0];
        x1 = p1[0];
        if (shared == 1 ? (sint32)x0 < (sint32)x1 : (sint32)x1 < (sint32)x0)
        {
            result = p1[1];
            p0[1] = result;
            goto copy_p0_x;
        }
        result = shared == 1 ? (uint32)((sint32)x1 < (sint32)x0) : (uint32)((sint32)x0 < (sint32)x1);
        if (!result)
            return result;
        result = p0[1];
        p1[1] = result;
        goto copy_p1_x;
    }
    if (shared == 4 || shared == 8)
    {
        text_clip_horizontal(p0, p1, delta, flags);
        y0 = p0[1];
        y1 = p1[1];
        if (shared == 4 ? (sint32)y0 < (sint32)y1 : (sint32)y1 < (sint32)y0)
        {
            p0[1] = y1;
            goto copy_p0_x;
        }
        result = shared == 4 ? (uint32)((sint32)y1 < (sint32)y0) : (uint32)((sint32)y0 < (sint32)y1);
        if (!result)
            return result;
        p1[1] = y0;
        goto copy_p1_x;
    }
    text_clip_horizontal(p0, p1, delta, flags);
    return text_clip_vertical(p0, p1, delta, flags);
copy_p0_x:
    result = p1[0];
    p0[0] = result;
    return result;
copy_p1_x:
    result = p0[0];
    p1[0] = result;
    return result;
}

static sint32 text_update_object_label(TEXT_REQUEST *request, sint32 pair_idx)
{
    LEVEL_OBJECT_TABLE table;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    SPRITE *first;
    uint32 identity;
    uint32 model_tag;
    RENDER_PRIMITIVE *connector;
    uint32 definition_idx;
    VEC3 centre;
    VEC3 p0, p1;
    ANIMATION *anim;
    ANIMATION_MASTER *bounds;
    const MATRIX *matrix;
    uint32 tx, ty, tz, label_x, label_y;
    CAMERA *camera;
    VIEW *scene;
    uint32 colour;
    SPRITE *glyph_end;
    uint32 magnitude;
    uint32 denominator;
    uint32 extent;
    uint32 packet_x;
    uint32 offset;
    sint32 width, quotient;
    uint32 expiry;
    uint32 npc_anchor = 0;
    FUNCTION_MARKER(0x80083DF8, "SCUS_942.40");
    identity = request->parameter;
    table = level_object_table();
    actor = level_object_from(table, identity)->actor;
    desc = level_object_from(table, actor->identity);
    definition_idx = desc->definition_index;
    model_tag = (uint8)level_definition_read(definition_idx).model[0].name[0];
    TEXT_GLYPH_BUFFER glyphs = request->glyphs;
    first = glyphs.data;
    connector = text_connector_pair(pair_idx);
    if (!model_tag)
    {
        p0.u[0] = desc->frame.world.t[0];
        p0.u[1] = desc->frame.world.t[1];
        p0.u[2] = desc->frame.world.t[2];
        EGSDisplayTransformWorldToScreen(&p0, &p0);
        p1.u[0] = p0.u[0];
        p1.u[1] = p0.u[1];
        p1.u[2] = p0.u[2];
        goto projected;
    }
    if (actor->runtime_flags[2] == 2)
    {
        if (!(actor->state->flags & 0x200))
        {
            if (game_update_clock < request->expiry)
                text_request_expire(request);
            return 0;
        }
        p1.u[0] = actor->animation->parts[14]->world.t[0];
        p1.u[1] = actor->animation->parts[14]->world.t[1];
        p1.u[2] = actor->animation->parts[14]->world.t[2];
        p1.u[1] = 0 - p1.u[1];
        matrix = &actor->animation->parts[0]->world;
        p0.u[0] = matrix->t[0];
        p0.u[1] = matrix->t[1];
        p0.u[2] = matrix->t[2];
        p0.u[1] = 0 - p0.u[1];
        p0.u[0] -= matrix->m[0][1] / 128;
        p0.u[1] += matrix->m[1][1] / 128;
        p0.u[2] -= matrix->m[2][1] / 128;
        npc_anchor = 1;
    }
    else
    {
        anim = actor->animation;
        if (!anim->scene_node)
            return 0;
        bounds = anim->master;
        p1.u[0] = (sint32)(((uint32)bounds->bounds[0].vx) + ((uint32)bounds->bounds[1].vx)) / 2;
        p0.u[0] = p1.u[0];
        p0.u[1] = 0 - (uint32)bounds->bounds[0].vy;
        p1.u[1] = 0 - (uint32)bounds->bounds[1].vy;
        p1.u[2] = (sint32)(((uint32)bounds->bounds[0].vz) + ((uint32)bounds->bounds[1].vz)) / 2;
        p0.u[2] = p1.u[2];
        frame_transform_vector(&p0, &actor->animation->frame->world, NULL, &p0);
        frame_transform_vector(&p1, &actor->animation->frame->world, NULL, &p1);
        camera = &game_camera;
        if (!CameraGetDisplay(camera, &scene))
        {
            DEBUG_OUTPUT(fprintf(stderr, "SF: Required camera output is missing during object-label update\n"));
            abort();
        }
        view_set_world_matrix(scene);
        tx = actor->animation->frame->world.t[0];
        ty = actor->animation->frame->world.t[1];
        tz = actor->animation->frame->world.t[2];
        p0.u[1] -= ty;
        p0.u[0] += tx;
        p1.u[1] -= ty;
        p1.u[0] += tx;
        p0.u[2] += tz;
        p1.u[2] += tz;
    }
    EGSDisplayTransformWorldToScreen(&p0, &p0);
    EGSDisplayTransformWorldToScreen(&p1, &p1);
projected:
    if ((sint32)p0.u[2] <= 0 && (sint32)p1.u[2] <= 0)
    {
        expiry = request->start_frame;
        if (game_update_clock - expiry < 100)
        {
            expiry = request->expiry;
            if (expiry != 0xFFFFFFFF)
                request->expiry = expiry + 1;
        }
        label_y = 300;
        if (connector && connector->node)
        {
            EGSDisplayDeletePoly(views.overlay_view, connector);
            EGSDisplayDeletePoly(views.overlay_view, connector + 1);
        }
        // define the original hidden branch's unproduced label coordinate
        label_x = 0;
    }
    else
    {
        if ((sint32)p1.u[2] >= (sint32)p0.u[2])
            p0.u[2] = p1.u[2];
        p1.u[2] = p0.u[2];
        glyph_end = text_glyph_range(glyphs, request->glyph_count ? request->glyph_count - 1 : 0xFFFFFFFF, 1) + 1;
        width = (glyph_end - 1)->image.x + (glyph_end - 1)->image.w - first->image.x;
        if (p0.u[0] != p1.u[0] || p0.u[1] != p1.u[1])
            text_clip_seg(p0.u, p1.u);
        if (npc_anchor)
        {
            centre.u[0] = p0.u[0];
            centre.u[1] = p0.u[1];
            centre.u[2] = p0.u[2];
        }
        else
        {
            centre.u[0] = text_label_half(p0.u[0] + p1.u[0]);
            centre.u[1] = text_label_half(p0.u[1] + p1.u[1]);
            centre.u[2] = text_label_half(p0.u[2] + p1.u[2]);
        }
        label_y = centre.u[1] + 8;
        if ((sint32)label_y < -80)
            label_y = -80;
        if ((sint32)label_y >= 81)
            label_y = 80;
        if ((sint32)(centre.u[0] + width + 8) < 143)
        {
            request->flags &= 0xBF;
            label_x = centre.u[0] + 8;
            if ((sint32)label_x < -142)
                label_x = -142;
            packet_x = label_x;
            extent = 6;
        }
        else
        {
            magnitude = 150 - centre.u[0];
            denominator = (uint32)width + 16;
            quotient = text_label_divide((sint32)(6 * magnitude), (sint32)denominator);
            label_x = 142;
            extent = quotient < 0 ? 0 : (uint32)quotient;
            quotient = text_label_divide((sint32)(width * magnitude), (sint32)denominator);
            if (quotient < 0)
                quotient = 0;
            packet_x = 142 - (uint32)quotient;
            request->flags |= 0x40;
        }
        if (game_update_clock < request->expiry && connector)
        {
            offset = (0 - centre.u[1]) << 16;
            connector->packet.line_f.p[0].xy = (uint16)centre.u[0] | offset;
            offset = (0 - label_y) << 16;
            connector->packet.line_f.p[1].xy = (uint16)packet_x | offset;
            connector[1].packet.line_f.p[0].xy = (uint16)(packet_x + extent) | offset;
            connector[1].packet.line_f.p[1].xy = (uint16)(packet_x - 6 + extent) | offset;
            colour = ((uint32)first->image.b << 16) + ((uint32)first->image.g << 8) + first->image.r;
            colour |= 0x40000000;
            connector[1].packet.line_f.rgbc.rgbc = colour;
            connector->packet.line_f.rgbc.rgbc = colour;
            if (!connector->node)
            {
                EGSDisplayAddPoly(views.overlay_view, connector);
                EGSDisplayAddPoly(views.overlay_view, connector + 1);
            }
        }
        label_y += 8;
    }
    position(request, (uint16)label_x, (uint16)(0 - label_y));
    return game_update_clock < request->expiry;
}

static uint32 text_window_update(TEXT_WINDOW *window)
{
    uint32 next_update = 0xFFFFFFFF, labels = 0, scroll = 0;
    LIST_NODE *node;
    TEXT_REQUEST *request;
    TEXT_REQUEST *part;
    uint32 count;
    SPRITE *spr;
    uint32 idx;
    uint32 y;
    uint32 height;
    uint32 lines;
    LIST_NODE *next;
    LIST_NODE *old_node;
    uint32 denominator;
    CAMERA *camera;
    uint32 colour;
    sint32 elapsed;
    uint8 scroll_byte;
    FUNCTION_MARKER(0x800869EC, "SCUS_942.40");
    node = window ? window->head : text_runtime.loose_head;
    while (node)
    {
        request = node->value;
        if (request->flags & 0x10)
        {
            if (request->expiry < 0xFFFFFFFF)
                request->expiry += 1;
        }
        else
        {
            if (window && scroll)
            {
                part = request;
                while (part)
                {
                    count = part->glyph_count;
                    spr = text_glyph_range(part->glyphs, 0, count);
                    for (idx = 0; idx < count; ++idx)
                    {
                        y = (uint16)spr->image.y;
                        y = window == &text_runtime.windows[6] ? y + scroll : y - scroll;
                        spr->image.y = y;
                        count = part->glyph_count;
                        ++spr;
                    }
                    part = part->next;
                }
                request = node->value;
            }
            if (request->flags & 2)
            {
                if (!labels)
                {
                    camera = &game_camera;
                    if (!camera)
                    {
                        DEBUG_OUTPUT(fprintf(stderr, "SF 800869EC: required camera is missing\n"));
                        abort();
                    }
                    view_set_world_matrix(camera->view);
                }
                if (text_update_object_label(request, (sint32)labels))
                    ++labels;
                else
                    detach(labels);
                next_update = 0;
            }
            if (game_update_clock < request->expiry)
            {
                while (request)
                {
                    denominator = request->flags & 2 ? 1 : request->parameter;
                    count = request->glyph_count;
                    if (!denominator)
                    {
                        DEBUG_OUTPUT(fprintf(stderr, "SF 800869EC: text timing division by zero\n"));
                        abort();
                    }
                    if (request->start_frame + (count << 12) / denominator + 8 < game_update_clock)
                    {
                        spr = request->glyphs.data;
                        colour = request->colour.rgbc;
                        // authorized sf-text-empty-glyph-reveal repair
                        if (!count)
                        {
                            if (request->expiry < next_update)
                                next_update = request->expiry;
                        }
                        else
                        {
                            SPRITE *last = text_glyph_range((TEXT_GLYPH_BUFFER){spr, request->glyphs.capacity}, count - 1, 1);
                            if ((colour & 0xFFFFFF) == ((last->image.r | (uint32)last->image.g << 8 | (uint32)last->image.b << 16) & 0xFFFFFF))
                            {
                                if (request->expiry < next_update)
                                    next_update = request->expiry;
                            }
                            else
                            {
                                fade(request);
                                next_update = 0;
                            }
                        }
                    }
                    else if ((uint8)reveal(request))
                        next_update = 0;
                    request = request->next;
                }
            }
            else
            {
                height = request->flags & 0x80 ? 6 : 8;
                elapsed = game_update_clock - request->expiry;
                lines = request->colour.code;
                if ((sint32)(8 - height) < elapsed)
                    scroll += lines;
                if (elapsed >= 8)
                {
                    discard(request);
                    old_node = node;
                    next = node->next;
                    if (window)
                    {
                        window->scroll = ((uint8)window->scroll) - height * lines;
                        EGSListRemove(&window->head, old_node);
                        if (!window->head)
                            iTextRemoveWindow(window);
                    }
                    else
                        EGSListRemove(&text_runtime.loose_head, old_node);
                    node = next;
                    continue;
                }
                darken(request);
                next_update = 0;
            }
        }
        node = node->next;
    }
    if (window)
    {
        scroll_byte = window->scroll + scroll;
        window->scroll = scroll_byte;
        if (scroll_byte & 0x80)
            window->scroll = 0;
        if (!window->head && window->scroll)
            window->scroll = 0;
    }
    return next_update;
}

uint32 TextSetWindowJustification(uint8 idx, sint32 mode)
{
    uint32 result = 4 * idx;
    TEXT_WINDOW *window;
    FUNCTION_MARKER(0x80084CC0, "SCUS_942.40");
    if (idx >= 7)
        return result;
    result = 20 * idx;
    window = &text_runtime.windows[idx];
    if (!mode)
        result = (window->flags | 4) & ~8;
    else if (mode < 0)
    {
        result = 0xFFFFFFFF;
        if (mode != -1)
            return result;
        result = window->flags & ~4 & ~8;
    }
    else
    {
        result = 1;
        if (mode != 1)
            return result;
        result = window->flags & ~4 | 8;
    }
    window->flags = result;
    return result;
}

uint32 TextStringMakeNoise(uint16 handle, uint8 enabled)
{
    TEXT_REQUEST *request;
    uint32 result;
    FUNCTION_MARKER(0x800861AC, "SCUS_942.40");
    request = text_request_from_handle(handle);
    result = enabled;
    if (request)
    {
        result = request->flags;
        if (enabled)
            result |= 4;
        else
            result &= 0xFB;
        request->flags = result;
    }
    return result;
}

static uint32 position(TEXT_REQUEST *request, uint32 x, uint32 y)
{
    SPRITE *spr;
    uint32 dy;
    TEXT_REQUEST *part;
    uint32 idx;
    uint32 prev_y;
    uint32 result;
    FUNCTION_MARKER(0x80083750, "SCUS_942.40");
    spr = text_glyph_range(request->glyphs, 0, 1);
    request->x = (uint16)x;
    dy = y - spr->image.y;
    text_request_align(request);
    spr = text_glyph_range(request->glyphs, 0, 1);
    spr->image.y = (uint16)y;
    part = request;
    while (part)
    {
        result = (uint32)part->glyph_count > 1;
        if (result)
        {
            idx = 1;
            do
            {
                spr = text_glyph_range(part->glyphs, idx, 1);
                prev_y = (uint16)spr->image.y;
                ++idx;
                spr->image.y = (uint16)(prev_y + dy);
                result = idx < (uint32)part->glyph_count;
            } while (result);
        }
        part = part->next;
    }
    return result;
}

uint32 TextStringLength(uint16 handle, sint32 include_chain)
{
    FUNCTION_MARKER(0x800862DC, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    uint32 total = 0;
    if (!include_chain)
        return request ? request->glyph_count : 0;
    while (request)
    {
        uint32 count = request->glyph_count;
        request = request->next;
        total += count;
    }
    return total;
}

uint32 TextMoveString(uint16 handle, uint32 x, uint32 y)
{
    FUNCTION_MARKER(0x80086208, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    if (!request)
        return 0;
    return position(request, x, y);
}

static PSX_RECT *TextStringRect(TEXT_REQUEST *request, sint32 include_chain)
{
    FUNCTION_MARKER(0x8008634C, "SCUS_942.40");
    SPRITE *spr;
    uint32 width, count;
    uint32 idx = 0;
    sint32 height = 8;
    if (!request)
        return NULL;
    // authorized sf-text-empty-and-missing-bounds repair
    if (!request->glyph_count)
        return include_chain ? TextStringRect(request->next, 1) : NULL;
    if (request->flags & 0x80)
        height = 6;
    TEXT_GLYPH_BUFFER glyphs = request->glyphs;
    spr = text_glyph_range(glyphs, 0, 1);
    text_runtime.bounds.x = (uint16)((uint32)((uint16)spr->image.x));
    text_runtime.bounds.y = (uint16)((uint32)((uint16)spr->image.y));
    width = spr->image.w;
    text_runtime.bounds.h = (uint16)height;
    text_runtime.bounds.w = (uint16)width;
    if (include_chain)
    {
        TEXT_REQUEST *next = request->next;
        if (next)
            TextStringRect(next, 1);
    }
    if (request->glyph_count)
    {
        do
        {
            spr = text_glyph_range(glyphs, idx, 1);
            sint32 edge = text_runtime.bounds.x;
            sint32 coord = spr->image.x;
            if (coord < edge)
            {
                text_runtime.bounds.w = (uint16)((uint32)((uint16)text_runtime.bounds.w) + (edge - coord));
                text_runtime.bounds.x = (uint16)((uint32)((uint16)spr->image.x));
            }
            edge = text_runtime.bounds.y;
            coord = spr->image.y;
            if (coord < edge)
            {
                text_runtime.bounds.h = (uint16)((uint32)((uint16)text_runtime.bounds.h) + (edge - coord));
                text_runtime.bounds.y = (uint16)((uint32)((uint16)spr->image.y));
            }
            edge = text_runtime.bounds.x;
            coord = spr->image.x;
            if (edge + text_runtime.bounds.w < coord + (sint32)(uint32)spr->image.w)
                text_runtime.bounds.w = (uint16)(coord + (sint32)(uint32)spr->image.w - edge);
            edge = text_runtime.bounds.y;
            coord = spr->image.y;
            if (edge + text_runtime.bounds.h < coord + height)
                text_runtime.bounds.h = (uint16)(coord + height - edge);
            ++idx;
            count = request->glyph_count;
            ++spr;
        } while (idx < count);
    }
    return &text_runtime.bounds;
}

uint32 TextUpdate(void)
{
    FUNCTION_MARKER(0x80086830, "SCUS_942.40");
    uint32 next_update = 0xFFFFFFFF;
    uint32 window_idx;
    TEXT_WINDOW *window = text_runtime.windows;
    uint32 reply;
    LIST_NODE *head = 0;
    if (game_update_clock)
    {
        uint32 cached_frame = text_runtime.update_frame;
        if (cached_frame == game_update_clock)
            return cached_frame;
    }
    text_runtime.update_frame = game_update_clock;
    for (window_idx = 0; window_idx < 7; ++window_idx)
    {
        if (window->flags)
        {
            reply = text_window_update(window);
            if (reply < next_update)
                next_update = reply;
        }
        ++window;
    }
    reply = text_window_update(0);
    if (reply < next_update)
        next_update = reply;
    if (text_runtime.windows[6].flags & 2)
        head = text_runtime.windows[6].head;
    if (head)
        backdrop(head);
    else
    {
        if (text_primitives.background.node)
        {
            EGSDisplayDeletePoly(views.overlay_view, &text_primitives.background);
        }
    }
    reply = SysIsPaused() & 0xFF;
    if (reply)
    {
        reply = text_runtime.deadline + 1;
        text_runtime.deadline = reply;
        return reply;
    }
    if (!next_update)
    {
        SysPostMessage(0x1F, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        reply = game_update_clock + 1;
        text_runtime.deadline = reply;
        return reply;
    }
    if (next_update == text_runtime.deadline)
        return 0xFFFFFFFF;
    reply = 0xFFFFFFFF;
    if (next_update != 0xFFFFFFFF)
    {
        reply = EGSDisplayQueueInterrupt(&TextUpdate_timer, (sint32)(next_update - game_update_clock + 1), 0);
    }
    text_runtime.deadline = next_update;
    return reply;
}

static sint32 fade(TEXT_REQUEST *request)
{
    FUNCTION_MARKER(0x80087528, "SCUS_942.40");
    uint32 count = request->glyph_count;
    SPRITE *spr = text_glyph_range(request->glyphs, 0, count);
    uint32 idx = 0;
    if (count)
    {
        do
        {
            sint32 red_step = (request->colour.r - spr->image.r) / 8;
            sint32 green_step = (request->colour.g - spr->image.g) / 8;
            sint32 blue_step = (request->colour.b - spr->image.b) / 8;
            if (red_step)
                spr->image.r += red_step;
            else if (spr->image.r < request->colour.r)
                spr->image.r += 1;
            else if (request->colour.r < spr->image.r)
                spr->image.r -= 1;
            if (green_step)
            {
                spr->image.g += green_step;
            }
            else
            {
                if (spr->image.g < request->colour.g)
                    spr->image.g += 1;
                else if (request->colour.g < spr->image.g)
                    spr->image.g -= 1;
            }
            if (blue_step)
            {
                spr->image.b += blue_step;
            }
            else
            {
                if (spr->image.b < request->colour.b)
                    spr->image.b += 1;
                else if (request->colour.b < spr->image.b)
                    spr->image.b -= 1;
            }
            ++idx;
            count = request->glyph_count;
            ++spr;
        } while (idx < count);
    }
    return 0;
}

uint32 TextSetStringJustification(uint16 handle, sint32 align)
{
    FUNCTION_MARKER(0x80086254, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    if (request == 0)
        return 0;
    uint32 flags = request->flags;
    if (align == 0)
        flags = (flags | 8) & 0xBF;
    else if (align == 1)
        flags = (flags | 0x40) & 0xF7;
    else
        flags &= 0xB7;
    request->flags = flags;
    return text_request_align(request);
}

sint32 TextIsStringShowing(uint16 handle)
{
    FUNCTION_MARKER(0x80086104, "SCUS_942.40");
    TEXT_REQUEST *request;
    uint32 generation;
    if (handle == 0xFFFF || (uint8)handle >= TEXT_REQUEST_COUNT)
        return 0;
    request = &text_runtime.requests[(uint8)handle];
    generation = request->generation;
    if (request->expiry != 0xFFFFFFFF)
    {
        if (game_update_clock >= request->expiry)
            return 0;
    }
    return generation == handle >> 8;
}

const TIMER_CALLBACK TextUpdate_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = TextUpdate};

static sint32 detach(sint32 pair_idx)
{
    uint32 line_idx;
    RENDER_PRIMITIVE *prim;
    FUNCTION_MARKER(0x80084620, "SCUS_942.40");
    if (pair_idx < 0 || pair_idx >= TEXT_CONNECTOR_PAIRS)
        return 0;
    line_idx = (uint32)pair_idx << 1;
    prim = text_primitives.connectors + line_idx;
    while (line_idx < TEXT_CONNECTOR_LINES)
    {
        if (prim->node)
        {
            EGSDisplayDeletePoly(views.overlay_view, prim);
        }
        ++line_idx;
        ++prim;
    }
    return 0;
}

uint32 TextChangeStringDuration(uint16 handle, uint32 delay)
{
    TEXT_REQUEST *request;
    uint32 expiry;
    FUNCTION_MARKER(0x80086540, "SCUS_942.40");
    request = text_request_from_handle(handle);
    if (!request)
        return 0;
    expiry = game_update_clock + delay;
    if (expiry >= request->expiry)
    {
        request->expiry = expiry < game_update_clock ? 0xFFFFFFFF : expiry;
        text_schedule_update();
    }
    return request->expiry;
}

sint32 iTextRemoveWindow(TEXT_WINDOW *window)
{
    LIST_NODE *node;
    TEXT_REQUEST *request;
    FUNCTION_MARKER(0x80084B58, "SCUS_942.40");
    if (window >= &text_runtime.windows[6])
        return 0;
    node = window->head;
    if (node)
    {
        do
        {
            request = node->value;
            text_request_expire(request);
            node = node->next;
        } while (node);
    }
    else
    {
        window->flags &= 0xFFFFFFFE;
    }
    return 1;
}

uint32 TextSetWindowMini(uint8 idx, uint8 enabled)
{
    TEXT_WINDOW *window;
    uint32 result = enabled;
    FUNCTION_MARKER(0x80084D70, "SCUS_942.40");
    if (idx >= 7)
        return result;
    window = &text_runtime.windows[idx];
    result = window->flags;
    if (enabled)
        result |= 0x10;
    else
        result &= 0xFFFFFFEF;
    window->flags = result;
    return result;
}

static void darken(TEXT_REQUEST *request)
{
    FUNCTION_MARKER(0x80087194, "SCUS_942.40");
    while (request)
    {
        uint32 count = request->glyph_count;
        SPRITE *spr = text_glyph_range(request->glyphs, 0, count);
        while (count)
        {
            uint32 red = spr->image.r;
            uint32 green = spr->image.g;
            --count;
            spr->image.r = red - (red >> 2);
            spr->image.g = green - (green >> 2);
            spr->image.b -= (uint32)spr->image.b >> 2;
            ++spr;
        }
        request = request->next;
    }
}

uint32 TextSetStringIntensity(uint16 handle, uint8 red, uint8 green, uint8 blue)
{
    FUNCTION_MARKER(0x80086E44, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    if (!request)
        return 0;
    request->colour.r = red;
    request->colour.g = green;
    request->colour.b = blue;
    return text_schedule_update();
}

uint32 TextSetStringSpeed(uint16 handle, uint16 value)
{
    FUNCTION_MARKER(0x8008616C, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    uint32 prev = 0;
    if (request)
    {
        prev = request->parameter;
        request->parameter = value;
    }
    return prev;
}

PSX_RECT *text_bounds(uint16 handle, sint32 include_chain)
{
    FUNCTION_MARKER(0x800864F8, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    if (!request)
        return NULL;
    return TextStringRect(request, include_chain);
}

uint32 TextActivateAllWindows(uint8 enabled)
{
    FUNCTION_MARKER(0x80084E18, "SCUS_942.40");
    TEXT_WINDOW *window = text_runtime.windows;
    uint32 window_idx, line_idx;
    for (window_idx = 0; window_idx < 8; ++window_idx)
    {
        LIST_NODE *node;
        if (window_idx < 7)
        {
            if (!(window->flags & 1))
            {
                ++window;
                continue;
            }
            node = window->head;
            if (enabled)
                window->flags |= 2;
            else
                window->flags &= 0xFFFFFFFD;
        }
        else
            node = text_runtime.loose_head;
        while (node)
        {
            TEXT_REQUEST *request = node->value;
            uint32 count = request->glyph_count;
            SPRITE *base = text_glyph_range(request->glyphs, 0, count);
            SPRITE *limit = count ? base + count : base;
            SPRITE *cursor = count ? limit - 1 : limit;
            base = request->glyphs.data;
            if (enabled)
                request->flags &= 0xEF;
            else
                request->flags |= 0x10;
            if (count)
            {
                uint32 more;
                do
                {
                    SPRITE *spr = cursor;
                    VIEW *view = views.overlay_view;
                    if (enabled)
                    {
                        EGSDisplayAddSprite(view, spr);
                        spr->held = spr->node == NULL;
                        base = request->glyphs.data;
                        more = base < spr;
                        if (spr != base)
                            --cursor;
                    }
                    else
                    {
                        if (spr != base)
                            --cursor;
                        EGSDisplayDeleteSprite(view, spr);
                        spr->held = 1;
                        base = request->glyphs.data;
                        more = base < spr;
                    }
                } while (more);
            }
            node = node->next;
        }
        if (window_idx < TEXT_WINDOW_COUNT)
            ++window;
    }
    if (enabled)
        return text_schedule_update();
    for (line_idx = 0; line_idx < TEXT_CONNECTOR_LINES; ++line_idx)
    {
        text_primitives.connectors[line_idx].packet.line_f.p[1].xy = 0x04000400;
        text_primitives.connectors[line_idx].packet.line_f.p[0].xy = 0x04000400;
    }
    return 0;
}

uint32 TextRemoveWindow(uint8 window)
{
    FUNCTION_MARKER(0x80084BD8, "SCUS_942.40");
    if (window >= 7)
        return 0;
    return (uint8)iTextRemoveWindow(&text_runtime.windows[window]);
}

static sint32 reveal(TEXT_REQUEST *request)
{
    FUNCTION_MARKER(0x80087208, "SCUS_942.40");
    uint32 elapsed = game_update_clock - request->start_frame;
    sint32 visible;
    sint32 step;
    SPRITE *spr;
    sint32 idx;
    if (!(request->flags & 2))
    {
        uint32 product;
        product = elapsed * request->parameter;
        if ((sint32)product < 0)
            elapsed = 0 - (uint32)((sint32)(0 - product) >> 12);
        else
            elapsed = (sint32)product >> 12;
    }
    visible = request->glyph_count;
    if (request->glyph_count >= (sint32)elapsed)
    {
        visible = elapsed;
        if (request->glyph_count)
        {
            if (game_update_clock != text_runtime.reveal_sound_frame)
            {
                uint32 emit;
                emit = request->flags & 4;
                if (!emit)
                    emit = game_mode.cur == 4;
                if (emit)
                {
                    uint32 mode = game_mode.cur;
                    text_runtime.reveal_sound_frame = game_update_clock;
                    SysPlaySong(5, mode == 7 ? 3 : 4, 0, 0);
                }
            }
        }
    }
    step = request->parameter >> 12;
    if (visible + step >= 0)
    {
        if (visible < request->glyph_count)
        {
            sint32 highlight_count;
            highlight_count = (uint32)request->flags & 2 ? 1 : step;
            for (idx = 0; idx < highlight_count; ++idx)
            {
                sint32 glyph_idx = visible + idx;
                if (glyph_idx >= request->glyph_count)
                    break;
                if (glyph_idx >= 0)
                {
                    SPRITE *base = text_glyph_range(request->glyphs, 0, request->glyph_count);
                    SPRITE *highlighted = base + glyph_idx;
                    highlighted->image.r = 0xFF;
                    highlighted->image.g = 0xFF;
                    highlighted->image.b = 0xFF;
                }
            }
        }
    }
    spr = text_glyph_range(request->glyphs, 0, request->glyph_count);
    for (idx = 0; idx < visible; ++idx)
    {
        uint8 red = spr->image.r;
        uint8 target_red = request->colour.r;
        sint32 red_step = (target_red - red) / 4;
        sint32 green_difference = request->colour.g - spr->image.g;
        sint32 blue_difference = request->colour.b - spr->image.b;
        uint32 green_step;
        uint32 blue_step;
        if (green_difference < 0)
            green_difference += 3;
        if (blue_difference < 0)
            blue_difference += 3;
        green_step = (uint32)green_difference >> 2;
        blue_step = (uint32)blue_difference >> 2;
        if (red_step)
            spr->image.r = red + red_step;
        else if (red < target_red)
            spr->image.r = red + 1;
        else if (target_red < red)
            spr->image.r = red - 1;
        if (green_step & 0xFF)
        {
            spr->image.g += green_step;
        }
        else
        {
            if (spr->image.g < request->colour.g)
                spr->image.g += 1;
            else if (request->colour.g < spr->image.g)
                spr->image.g -= 1;
        }
        if (blue_step & 0xFF)
        {
            spr->image.b += blue_step;
        }
        else
        {
            if (spr->image.b < request->colour.b)
                spr->image.b += 1;
            else if (request->colour.b < spr->image.b)
                spr->image.b -= 1;
        }
        ++spr;
    }
    if (visible != request->glyph_count)
        return 1;
    // authorized sf-text-empty-glyph-reveal repair
    if (!request->glyph_count)
        return 0;
    --spr;
    {
        if ((uint32)spr->image.r != (uint32)request->colour.r || (uint32)spr->image.b != (uint32)request->colour.g)
            return 1;
        return (uint32)spr->image.g != (uint32)request->colour.b;
    }
}

static uint32 backdrop(LIST_NODE *node)
{
    FUNCTION_MARKER(0x800865EC, "SCUS_942.40");
    TEXT_REQUEST *request;
    const PSX_RECT *bounds = NULL;
    // authorized sf-text-empty-and-missing-bounds repair
    while (node)
    {
        request = node->value;
        bounds = TextStringRect(request, 1);
        if (bounds)
            break;
        node = node->next;
    }
    if (!bounds)
    {
        if (text_primitives.background.node)
            EGSDisplayDeletePoly(views.overlay_view, &text_primitives.background);
        return 0;
    }
    uint16 left = bounds->x;
    uint16 top = bounds->y;
    uint16 width = bounds->w;
    uint16 height = bounds->h;
    uint16 right;
    uint16 bottom;
    uint32 opcode;
    for (;;)
    {
        sint32 coord;
        sint32 extent;
        node = node->next;
        if (!node)
            break;
        request = node->value;
        bounds = TextStringRect(request, 1);
        if (!bounds)
            continue;
        coord = bounds->x;
        if (coord < (sint16)left)
        {
            width += (sint16)left - coord;
            left = bounds->x;
        }
        coord = bounds->y;
        if (coord < (sint16)top)
        {
            height += (sint16)top - coord;
            top = bounds->y;
        }
        coord = bounds->x;
        extent = bounds->w;
        if ((sint16)left + (sint16)width < coord + extent)
            width = coord + extent - (sint16)left;
        coord = bounds->y;
        extent = bounds->h;
        if ((sint16)top + (sint16)height < coord + extent)
            height = coord + extent - (sint16)top;
    }
    left -= 3;
    top -= 2;
    width += 7;
    height += 4;
    right = left + width;
    bottom = top + height;
    text_primitives.background.packet.f4.p[0].xy = left | (uint32)top << 16;
    text_primitives.background.packet.f4.p[1].xy = left | (uint32)bottom << 16;
    text_primitives.background.packet.f4.p[2].xy = right | (uint32)top << 16;
    text_primitives.background.packet.f4.p[3].xy = right | (uint32)bottom << 16;
    if (!text_primitives.background.node)
    {
        EGSDisplayAddPoly(views.overlay_view, &text_primitives.background);
    }
    text_primitives.background.packet.f4.rgbc.rgbc = interface_panel_colours.fill | 0x28000000;
    opcode = text_primitives.background.packet.f4.rgbc.code;
    opcode |= 2;
    text_primitives.background.packet.f4.rgbc.code = opcode;
    return opcode;
}

sint32 TextAddWindow(sint16 x, sint16 y, sint16 width, sint16 height)
{
    FUNCTION_MARKER(0x80084998, "SCUS_942.40");
    TEXT_WINDOW *window = text_runtime.windows;
    uint32 idx;
    uint32 flags;
    for (idx = 0; idx < 6; ++idx)
    {
        if (window->rect.x == x && window->rect.y == y && window->rect.w == width && window->rect.h == height)
        {
            LIST_NODE *node;
            window->flags |= 3;
            node = window->head;
            while (node)
            {
                TEXT_REQUEST *request = node->value;
                if (game_update_clock < request->expiry)
                    node = node->next;
                else
                {
                    LIST_NODE *next = node->next;
                    discard(request);
                    EGSListRemove(&window->head, node);
                    node = next;
                }
            }
            window->scroll = 0;
            return idx;
        }
        ++window;
    }
    window = text_runtime.windows;
    idx = 0;
    flags = window->flags;
    if (flags & 1)
    {
        do
        {
            ++window;
            if (!(idx < 6))
                return 255;
            flags = window->flags;
            ++idx;
        } while (flags & 1);
    }
    if (idx >= 6)
        return 255;
    window->blue = 0x80;
    window->green = 0x80;
    window->red = 0x80;
    window->rect.x = x;
    window->rect.y = y;
    window->rect.w = width;
    window->rect.h = height;
    window->scroll = 0;
    window->flags = 3;
    return idx;
}

static void discard(TEXT_REQUEST *request)
{
    FUNCTION_MARKER(0x80087660, "SCUS_942.40");
    if (request)
    {
        uint32 count = request->glyph_count;
        TEXT_REQUEST *next = request->next;
        SPRITE *spr = text_glyph_range(request->glyphs, 0, count);
        if (next)
            discard(next);
        while (count)
        {
            SPRITE *removed = spr;
            VIEW *view;
            spr->image.b = 0;
            spr->image.g = 0;
            spr->image.r = 0;
            ++spr;
            view = views.overlay_view;
            --count;
            EGSDisplayDeleteSprite(view, removed);
        }
        request->glyphs = (TEXT_GLYPH_BUFFER){0};
        request->pool_glyphs = 0;
        request->flags = 0;
        request->next = 0;
        request->glyph_count = 0;
    }
}

uint32 TextRemoveWindowNow(uint8 idx)
{
    FUNCTION_MARKER(0x80084C30, "SCUS_942.40");
    TEXT_WINDOW *window;
    LIST_NODE *node;
    if (idx >= 7)
        return 0;
    window = &text_runtime.windows[idx];
    for (;;)
    {
        node = window->head;
        if (node == 0)
            break;
        discard(node->value);
        EGSListRemove(&window->head, window->head);
    }
    window->flags = 0;
    text_schedule_update();
    return 1;
}

TEXT_WINDOW *TextSetWindowColor(uint8 idx, uint8 red, uint8 green, uint8 blue)
{
    TEXT_WINDOW *window;
    FUNCTION_MARKER(0x80084DD0, "SCUS_942.40");
    window = idx < 7 ? &text_runtime.windows[idx] : 0;
    if (window != 0)
    {
        window->red = red;
        window->green = green;
        window->blue = blue;
    }
    return window;
}

sint32 TextInitialize(sint32 create_object)
{
    FUNCTION_MARKER(0x80084698, "SCUS_942.40");
    VEC4 offset;
    TEXT_REQUEST *request;
    VIEW *owner;
    RENDER_PRIMITIVE *prim;
    uint32 flags;
    uint32 window_idx, request_idx, line_idx;
    offset.v[0] = view_overlay_offset.v[0];
    offset.v[1] = view_overlay_offset.v[1];
    offset.v[2] = view_overlay_offset.v[2];
    offset.v[3] = view_overlay_offset.v[3];
    if (create_object)
    {
        view_create(NULL, &offset.xyz, 1, &view_overlay_rect, 4, 2, 0, &views.overlay_view);
        owner = views.overlay_view;
        owner->flags |= 1;
    }
    text_runtime.next_glyph = 0;
    text_runtime.next_string = 0;
    text_runtime.deadline = 0xFFFFFFFF;
    TEXT_WINDOW *window = text_runtime.windows;
    for (window_idx = 0; window_idx < 6; ++window_idx)
    {
        window->rect.y = 0;
        window->rect.x = 0;
        window->rect.h = 0;
        window->rect.w = 0;
        window->head = 0;
        window->flags = 0;
        window->blue = 0x80;
        window->green = 0x80;
        window->red = 0x80;
        window->scroll = 0;
        ++window;
    }
    flags = window->flags;
    window->rect.x = -122;
    window->rect.y = 90;
    window->rect.w = 210;
    window->rect.h = 60;
    window->head = 0;
    window->blue = 0x80;
    window->green = 0x80;
    window->red = 0x80;
    window->scroll = 0;
    // preserve the early first-connector coordinate store
    text_primitives.connectors[0].packet.line_f.p[0].xy = 0;
    window->flags = flags | 4;
    request = text_runtime.requests;
    for (request_idx = 0; request_idx < 40; ++request_idx)
    {
        request->glyph_count = 0;
        request->expiry = 0;
        request->start_frame = 0;
        request->glyphs = (TEXT_GLYPH_BUFFER){0};
        request->pool_glyphs = 0;
        request->next = 0;
        request->flags = 0;
        ++request;
    }
    text_runtime.loose_head = NULL;
    TextSpriteInitialize(text_runtime.glyphs, TEXT_GLYPH_COUNT);
    prim = text_primitives.connectors;
    for (line_idx = 0; line_idx < TEXT_CONNECTOR_LINES; ++line_idx)
    {
        EGSDisplayBuildLineF(prim, 0, 0x04000400, 0x04000400);
        prim->node = NULL;
        ++prim;
    }
    EGSDisplayBuildPoly4F(&text_primitives.background, 0x00503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    text_primitives.background.node = NULL;
    text_primitives.background.depth = 3;
    return 3;
}

uint32 TextRemoveString(uint16 handle)
{
    FUNCTION_MARKER(0x80086018, "SCUS_942.40");
    TEXT_REQUEST *request = text_request_from_handle(handle);
    if (!request)
        return 0;
    text_request_expire(request);
    return text_schedule_update();
}

#include "pickup.h"

INTERACTION_TEXT_STATE interaction_text;

static const char *const pickup_item_names[PICKUP_TEXT_ITEM_COUNT] = {
    [PICKUP_TEXT_ITEM_BOMB] = "Bomb",
    [PICKUP_TEXT_ITEM_COMPUTER] = "Computer",
    [PICKUP_TEXT_ITEM_ELEVATOR] = "Elevator",
    [PICKUP_TEXT_ITEM_GENERIC] = "*",
    [PICKUP_TEXT_ITEM_SWITCH] = "Switch",
    [PICKUP_TEXT_ITEM_SILENCED_9MM] = "Silenced 9mm",
    [PICKUP_TEXT_ITEM_9MM] = "9mm",
    [PICKUP_TEXT_ITEM_CAL_45] = ".45",
    [PICKUP_TEXT_ITEM_SHOTGUN] = "Shotgun",
    [PICKUP_TEXT_ITEM_COMBAT_SHOTGUN] = "Combat Shotgun",
    [PICKUP_TEXT_ITEM_PK102] = "PK-102",
    [PICKUP_TEXT_ITEM_M16] = "M-16",
    [PICKUP_TEXT_ITEM_HK5] = "HK-5",
    [PICKUP_TEXT_ITEM_G18] = "G-18",
    [PICKUP_TEXT_ITEM_BIZ2] = "BIZ-2",
    [PICKUP_TEXT_ITEM_K3G4] = "K3G4",
    [PICKUP_TEXT_ITEM_NIGHTVISION_RIFLE] = "Nightvision rifle",
    [PICKUP_TEXT_ITEM_SNIPER_RIFLE] = "Sniper rifle",
    [PICKUP_TEXT_ITEM_GRENADE] = "Grenade",
    [PICKUP_TEXT_ITEM_GAS_GRENADE] = "Gas Grenade",
    [PICKUP_TEXT_ITEM_M79] = "M-79",
    [PICKUP_TEXT_ITEM_TASER] = "Taser",
    [PICKUP_TEXT_ITEM_FLASHLIGHT] = "Flashlight",
    [PICKUP_TEXT_ITEM_VIRAL_SCANNER] = "Viral Scanner",
    [PICKUP_TEXT_ITEM_FLAK_JACKET] = "Flak Jacket",
    [PICKUP_TEXT_ITEM_CARDKEY] = "Cardkey",
    [PICKUP_TEXT_ITEM_C4_EXPLOSIVES] = "C4 Explosives",
    [PICKUP_TEXT_ITEM_ANTIGEN] = "Antigen",
};

const char *interaction_text_invoke(const INTERACTION_TEXT_CALLBACK *callback, sint16 id, sint16 event)
{
    switch (callback->kind)
    {
        case INTERACTION_TEXT_VOID:
            return callback->function.no_args();
        case INTERACTION_TEXT_IDENTITY:
            return callback->function.identity(id);
        case INTERACTION_TEXT_EVENT:
            return callback->function.event(event);
        case INTERACTION_TEXT_IDENTITY_EVENT:
            return callback->function.identity_event(id, event);
        case INTERACTION_TEXT_WORD_EVENT:
            return callback->function.word_event((uint32)(sint32)id, event);
        default:
            DEBUG_OUTPUT(fputs("SF: invalid interaction text callback kind\n", stderr));
            abort();
    }
}

const INTERACTION_TEXT_CALLBACK *SetLockedStringCallback(const INTERACTION_TEXT_CALLBACK *callback)
{
    const INTERACTION_TEXT_CALLBACK *prior;
    FUNCTION_MARKER(0x8008BE80, "SCUS_942.40");
    prior = interaction_text.locked;
    interaction_text.locked = callback;
    return prior;
}

const INTERACTION_TEXT_CALLBACK *interaction_on_use(const INTERACTION_TEXT_CALLBACK *callback)
{
    const INTERACTION_TEXT_CALLBACK *prior;
    FUNCTION_MARKER(0x8008BE90, "SCUS_942.40");
    prior = interaction_text.use;
    interaction_text.use = callback;
    return prior;
}

uint32 locked_message_show(sint16 id, sint16 message)
{
    const INTERACTION_TEXT_CALLBACK *callback;
    const char *text;
    uint32 checksum;
    FUNCTION_MARKER(0x8008D56C, "SCUS_942.40");
    callback = interaction_text.locked;
    if (!callback)
        return 0;
    text = interaction_text_invoke(callback, id, message);
    if (!text)
        return 0;
    if (TextIsStringShowing(pickup_text.locked.text_handle))
    {
        checksum = TextComputeChecksum(text);
        if ((uint32)pickup_text.locked.checksum == (checksum & 0xFF))
        {
            TextChangeStringDuration(pickup_text.locked.text_handle, 60);
            return 0;
        }
    }
    pickup_text.locked.text_handle = (uint16)TextStatusMessage(text, 0);
    checksum = TextComputeChecksum(text);
    pickup_text.locked.checksum = (uint8)checksum;
    return checksum;
}

const char *pickup_item_name(sint16 item)
{
    XASSERT((uint32)(sint32)item < PICKUP_TEXT_ITEM_COUNT);
    if ((uint32)item >= PICKUP_TEXT_ITEM_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "pickup_item_name: item %d outside native catalogue\n", item));
        abort();
    }
    return pickup_item_names[item];
}

const char *StringSetUseMsg(sint16 item)
{
    const char *name;
    uint32 rounds;
    const char *suffix;
    FUNCTION_MARKER(0x8008B5BC, "SCUS_942.40");
    name = pickup_item_name(item);
    if (item == PICKUP_TEXT_ITEM_GRENADE)
        rounds = weapon_profile(19)->pickup_rounds;
    else if (item == PICKUP_TEXT_ITEM_GAS_GRENADE)
        rounds = weapon_profile(20)->pickup_rounds;
    else
        return name;
    suffix = rounds == 1 ? "" : "s";
    snprintf(interaction_text.format_buffer, PICKUP_TEXT_CAPACITY, "%s%s", name, suffix);
    return interaction_text.format_buffer;
}

static const char *ammo_suffix(sint16 item, uint8 show_unit, uint8 non_shell)
{
    FUNCTION_MARKER(0x8008B668, "SCUS_942.40");
    snprintf(interaction_text.format_buffer, PICKUP_TEXT_CAPACITY, "%s%s", " ", pickup_item_name(PICKUP_TEXT_ITEM_GRENADE));
    if (!show_unit)
        return "";
    if (!non_shell)
        return " shell";
    if (item == PICKUP_TEXT_ITEM_M79)
        return interaction_text.format_buffer;
    return " bullet";
}

sint32 StringTakeAmmoMsg(char text[PICKUP_TEXT_CAPACITY], sint16 rounds, sint16 item, uint8 show_unit, uint8 non_shell)
{
    FUNCTION_MARKER(0x8008B718, "SCUS_942.40");
    const char *unit = ammo_suffix(item, show_unit, non_shell);
    const char *plural = rounds == 1 ? "" : "s";
    const char *name = pickup_item_name(item);
    return snprintf(text, PICKUP_TEXT_CAPACITY, "%s%s%s %s", name, unit, plural, "taken");
}

sint32 StringMaxedAmmoMsg(char text[PICKUP_TEXT_CAPACITY], sint16 item, uint8 show_unit, uint8 non_shell)
{
    FUNCTION_MARKER(0x8008B7C8, "SCUS_942.40");
    const char *unit = ammo_suffix(item, show_unit, non_shell);
    const char *name = pickup_item_name(item);
    return snprintf(text, PICKUP_TEXT_CAPACITY, "%s%ss maxed", name, unit);
}

sint32 StringTakeObjectMsg(char text[PICKUP_TEXT_CAPACITY], sint32 count, sint16 item)
{
    const char *plural = "";
    const char *name;
    FUNCTION_MARKER(0x8008B82C, "SCUS_942.40");
    if ((uint16)(item - PICKUP_TEXT_ITEM_GRENADE) < 2 && count != 1)
        plural = "s";
    name = pickup_item_name(item);
    return snprintf(text, PICKUP_TEXT_CAPACITY, "%s%s %s", name, plural, "taken");
}

sint32 StringUndamagedFlakJacket(char text[PICKUP_TEXT_CAPACITY])
{
    FUNCTION_MARKER(0x8008B8B0, "SCUS_942.40");
    const char *name = pickup_item_name(PICKUP_TEXT_ITEM_FLAK_JACKET);
    return snprintf(text, PICKUP_TEXT_CAPACITY, "%s undamaged", name);
}
