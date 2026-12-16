#ifndef TEXT_H
#define TEXT_H

#include "psx.h"

sint32 font_glyph(uint8 ch, GsSPRITE *spr, uint8 small);

#include "render.h"

enum
{
    TEXT_CONNECTOR_PAIRS = 5,
    TEXT_CONNECTOR_LINES = 2 * TEXT_CONNECTOR_PAIRS
};

typedef struct
{
    RENDER_PRIMITIVE connectors[TEXT_CONNECTOR_LINES];
    RENDER_PRIMITIVE background;
} TEXT_PRIMITIVES;

enum
{
    TEXT_WINDOW_COUNT = 7
};

typedef struct
{
    uint32 flags;
    uint8 red, green, blue;
    sint8 scroll;
    PSX_RECT rect;
    LIST_NODE *head;
} TEXT_WINDOW;

enum
{
    TEXT_REQUEST_COUNT = 40,
    TEXT_GLYPH_COUNT = 120
};

typedef struct
{
    SPRITE *data;
    uint32 capacity;
} TEXT_GLYPH_BUFFER;

typedef struct TEXT_REQUEST
{
    TEXT_GLYPH_BUFFER glyphs;
    uint8 pool_glyphs;
    uint32 start_frame, expiry;
    uint16 glyph_count;
    sint16 x;
    // the colour code byte stores the line count
    RGBC colour;
    uint8 flags, generation;
    uint16 parameter;
    struct TEXT_REQUEST *next;
} TEXT_REQUEST;

typedef struct
{
    TEXT_WINDOW windows[TEXT_WINDOW_COUNT];
    TEXT_REQUEST requests[TEXT_REQUEST_COUNT];
    SPRITE glyphs[TEXT_GLYPH_COUNT];
    LIST_NODE *loose_head;
    uint32 next_glyph;
    uint16 next_string;
    uint32 deadline;
    uint32 update_frame, reveal_sound_frame;
    PSX_RECT bounds;
} TEXT_RUNTIME;

void TextSpriteInitialize(SPRITE *spr, uint32 count);

extern TEXT_RUNTIME text_runtime;
extern TEXT_PRIMITIVES text_primitives;

sint32 TextAddMarker(uint16 identity, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER buffer);
uint32 DamageShowFlakJacketMsg(uint16 identity);
TEXT_REQUEST *text_request_from_handle(uint16 handle);

uint32 TextReplaceString(uint16 handle, const char *text);
sint32 text_icon(const char *text, GsSPRITE *spr);

sint32 TextAddString(uint8 window_idx, const char *text, uint32 lifetime, TEXT_GLYPH_BUFFER supplied);
uint32 TextAddStringMulti(uint8 window_idx, sint32 string_count, const char *const *strings, uint32 lifetime, TEXT_GLYPH_BUFFER buffer, uint16 *handles);
sint32 TextStatusMessage(const char *text, sint32 duration);
sint32 TextAddPersistentString(const char *text, TEXT_GLYPH_BUFFER buffer, sint16 x, sint16 y);
sint32 TextComputeChecksum(const char *text);

SPRITE *text_glyph_range(TEXT_GLYPH_BUFFER buffer, uint32 first, uint32 count);

uint32 TextSetWindowJustification(uint8 idx, sint32 mode);
uint32 TextStringMakeNoise(uint16 handle, uint8 enabled);

uint32 TextStringLength(uint16 handle, sint32 include_chain);
uint32 TextMoveString(uint16 handle, uint32 x, uint32 y);

uint32 TextUpdate(void);
uint32 TextSetStringJustification(uint16 handle, sint32 align);
sint32 TextIsStringShowing(uint16 handle);

uint32 TextChangeStringDuration(uint16 handle, uint32 delay);
sint32 iTextRemoveWindow(TEXT_WINDOW *window);
uint32 TextSetWindowMini(uint8 idx, uint8 enabled);
uint32 TextSetStringIntensity(uint16 handle, uint8 red, uint8 green, uint8 blue);

uint32 TextSetStringSpeed(uint16 handle, uint16 value);

PSX_RECT *text_bounds(uint16 handle, sint32 include_chain);

uint32 TextActivateAllWindows(uint8 enabled);

uint32 TextRemoveWindow(uint8 window);

sint32 TextAddWindow(sint16 x, sint16 y, sint16 width, sint16 height);

uint32 TextRemoveWindowNow(uint8 idx);

TEXT_WINDOW *TextSetWindowColor(uint8 idx, uint8 red, uint8 green, uint8 blue);

sint32 TextInitialize(sint32 create_object);

uint32 TextRemoveString(uint16 handle);

#include "xport.h"

enum
{
    PICKUP_TEXT_CAPACITY = 64
};

typedef enum
{
    PICKUP_TEXT_ITEM_BOMB,
    PICKUP_TEXT_ITEM_COMPUTER,
    PICKUP_TEXT_ITEM_ELEVATOR,
    PICKUP_TEXT_ITEM_GENERIC,
    PICKUP_TEXT_ITEM_SWITCH,
    PICKUP_TEXT_ITEM_SILENCED_9MM,
    PICKUP_TEXT_ITEM_9MM,
    PICKUP_TEXT_ITEM_CAL_45,
    PICKUP_TEXT_ITEM_SHOTGUN,
    PICKUP_TEXT_ITEM_COMBAT_SHOTGUN,
    PICKUP_TEXT_ITEM_PK102,
    PICKUP_TEXT_ITEM_M16,
    PICKUP_TEXT_ITEM_HK5,
    PICKUP_TEXT_ITEM_G18,
    PICKUP_TEXT_ITEM_BIZ2,
    PICKUP_TEXT_ITEM_K3G4,
    PICKUP_TEXT_ITEM_NIGHTVISION_RIFLE,
    PICKUP_TEXT_ITEM_SNIPER_RIFLE,
    PICKUP_TEXT_ITEM_GRENADE,
    PICKUP_TEXT_ITEM_GAS_GRENADE,
    PICKUP_TEXT_ITEM_M79,
    PICKUP_TEXT_ITEM_TASER,
    PICKUP_TEXT_ITEM_FLASHLIGHT,
    PICKUP_TEXT_ITEM_VIRAL_SCANNER,
    PICKUP_TEXT_ITEM_FLAK_JACKET,
    PICKUP_TEXT_ITEM_CARDKEY,
    PICKUP_TEXT_ITEM_C4_EXPLOSIVES,
    PICKUP_TEXT_ITEM_ANTIGEN,
    PICKUP_TEXT_ITEM_COUNT
} PICKUP_TEXT_ITEM;

typedef enum
{
    INTERACTION_TEXT_VOID,
    INTERACTION_TEXT_IDENTITY,
    INTERACTION_TEXT_EVENT,
    INTERACTION_TEXT_IDENTITY_EVENT,
    INTERACTION_TEXT_WORD_EVENT
} INTERACTION_TEXT_KIND;

typedef struct
{
    INTERACTION_TEXT_KIND kind;

    union
    {
        const char *(*no_args)(void);
        const char *(*identity)(sint16 id);
        const char *(*event)(sint16 event);
        const char *(*identity_event)(sint16 id, sint16 event);
        const char *(*word_event)(uint32 id, sint16 event);
    } function;
} INTERACTION_TEXT_CALLBACK;

typedef struct
{
    const INTERACTION_TEXT_CALLBACK *locked;
    const INTERACTION_TEXT_CALLBACK *use;
    char format_buffer[PICKUP_TEXT_CAPACITY];
} INTERACTION_TEXT_STATE;

extern INTERACTION_TEXT_STATE interaction_text;
const char *pickup_item_name(sint16 item);
const char *StringSetUseMsg(sint16 item);

sint32 StringTakeAmmoMsg(char text[PICKUP_TEXT_CAPACITY], sint16 rounds, sint16 item, uint8 show_unit, uint8 non_shell);
sint32 StringMaxedAmmoMsg(char text[PICKUP_TEXT_CAPACITY], sint16 item, uint8 show_unit, uint8 non_shell);
sint32 StringTakeObjectMsg(char text[PICKUP_TEXT_CAPACITY], sint32 count, sint16 item);
sint32 StringUndamagedFlakJacket(char text[PICKUP_TEXT_CAPACITY]);
const char *interaction_text_invoke(const INTERACTION_TEXT_CALLBACK *callback, sint16 id, sint16 event);
const INTERACTION_TEXT_CALLBACK *SetLockedStringCallback(const INTERACTION_TEXT_CALLBACK *callback);
const INTERACTION_TEXT_CALLBACK *interaction_on_use(const INTERACTION_TEXT_CALLBACK *callback);
uint32 locked_message_show(sint16 id, sint16 message);

#endif
