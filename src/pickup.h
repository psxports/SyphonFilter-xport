#ifndef PICKUP_H
#define PICKUP_H

#include "object.h"

typedef struct
{
    uint16 marker;
    sint16 id;
    sint16 item;
} USE_MESSAGE;

enum
{
    USE_MESSAGE_CAPACITY = 2
};

typedef struct
{
    uint32 count;
    USE_MESSAGE messages[USE_MESSAGE_CAPACITY];
    sint16 suspended_ids[USE_MESSAGE_CAPACITY];
} USE_MESSAGE_LIST;

extern USE_MESSAGE_LIST use_messages;

void UseMsgUpdate4FlashlightChange(void);
uintptr use_message_add(sint16 id, sint16 item);
void use_messages_suspend(void);
void use_messages_resume(void);

typedef struct
{
    sint16 id;
    uint8 extra_kind;
    uint8 weapon;
    sint16 amount;
    uint16 manual;
} PICKUP_REQUEST;

enum
{
    PICKUP_REQUEST_CAPACITY = 4
};

typedef struct
{
    uint32 count;
    PICKUP_REQUEST requests[PICKUP_REQUEST_CAPACITY];
} PICKUP_REQUEST_LIST;

extern PICKUP_REQUEST_LIST pickup_requests;

typedef struct
{
    uint16 text_handle;
    uint8 checksum;
} PICKUP_TEXT_CACHE;

enum
{
    PICKUP_TEXT_CACHE_COUNT = 27
};

typedef struct
{
    PICKUP_TEXT_CACHE item[PICKUP_TEXT_CACHE_COUNT];
    PICKUP_TEXT_CACHE locked;
    uint32 long_text_deadline;
} PICKUP_TEXT_STATE;

extern PICKUP_TEXT_STATE pickup_text;

sint32 PickupSetDataIDs(uint32 pickup, sint16 *armor, sint16 *weapon);
uint32 PickupObjectAddUseMsgs(GAME_OBJECT *actor, uint8 pickup);

uint32 SetNextTickAllowMsgLongText(uint32 deadline);

SWITCH_DECISION_CALLBACK PickupInitData(void);
sint32 PickupObjectSet(uint32 id, uint32 extra, uint32 weapon, uint32 amount, uint8 manual);

sint32 PickupObjectTake(sint8 collect);
sint32 PickupObjectIsNotMaxed(sint32 id);

uint32 UseObjectAlreadyInList(sint16 id);
uint32 PickupRemoveUseMsg(sint16 id);
uint32 UseObject(sint16 id);
uint32 PickUpInventory(sint16 id);
uint32 UseKey(void);
uint32 UseLevelSpecificObject(void);

uint32 PickupGetData(GAME_OBJECT *actor);

#endif
