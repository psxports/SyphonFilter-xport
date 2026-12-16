#include <string.h>

#include "render.h"
#include "level.h"
#include "game.h"
#include "text.h"
#include "pickup.h"
#include "player.h"
#include "weapon.h"
#include "lighting.h"
#include "events.h"

static uint32 PickupAddUseMsg(sint32 id, sint16 item, sint32 idx);
static void use_message_remove_at(sint32 idx);
PICKUP_REQUEST_LIST pickup_requests;
PICKUP_TEXT_STATE pickup_text;
USE_MESSAGE_LIST use_messages;

uint32 SetNextTickAllowMsgLongText(uint32 deadline)
{
    uint32 extend;
    FUNCTION_MARKER(0x8008BE60, "SCUS_942.40");
    extend = pickup_text.long_text_deadline < deadline;
    if (extend)
        pickup_text.long_text_deadline = deadline;
    return extend;
}

static sint32 iPickupObjectTakenMsg(const char *text, sint32 idx)
{
    FUNCTION_MARKER(0x8008CD00, "SCUS_942.40");
    PICKUP_TEXT_CACHE *cache;
    uint32 checksum, len;
    /* sf-pickup-message-cache-index repair */
    if (idx < 0 || idx >= PICKUP_TEXT_CACHE_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: pickup message index %d outside cache\n", idx));
        abort();
    }
    cache = &pickup_text.item[idx];
    if (TextIsStringShowing(cache->text_handle))
    {
        checksum = TextComputeChecksum(text);
        if ((uint32)cache->checksum == (checksum & 0xFF))
        {
            len = (uint32)strlen(text);
            TextChangeStringDuration(cache->text_handle, (len << 1) + 24);
            return 0;
        }
        TextRemoveString(cache->text_handle);
    }
    cache->text_handle = (uint16)TextStatusMessage(text, 0);
    checksum = TextComputeChecksum(text);
    cache->checksum = (uint8)checksum;
    return checksum;
}

SWITCH_DECISION_CALLBACK PickupInitData(void)
{
    uint32 idx, tick;
    FUNCTION_MARKER(0x8008BD14, "SCUS_942.40");
    for (idx = 0; idx < USE_MESSAGE_CAPACITY; ++idx)
    {
        use_messages.messages[idx].marker = 0xFFFF;
        use_messages.messages[idx].item = -1;
        use_messages.messages[idx].id = -1;
    }
    for (idx = 0; idx < PICKUP_REQUEST_CAPACITY; ++idx)
    {
        pickup_requests.requests[idx].id = -1;
        pickup_requests.requests[idx].extra_kind = 0;
        pickup_requests.requests[idx].weapon = 0;
        pickup_requests.requests[idx].amount = 0;
        pickup_requests.requests[idx].manual = 0;
    }
    tick = scene_update_clock;
    use_messages.count = 0;
    pickup_requests.count = 0;
    level_pickup_progress.total = 0;
    level_pickup_progress.recovered = 0;
    pickup_text.long_text_deadline = tick;
    for (idx = 0; idx < PICKUP_TEXT_CACHE_COUNT; ++idx)
    {
        pickup_text.item[idx].text_handle = 0xFFFF;
        pickup_text.item[idx].checksum = 0;
    }
    pickup_text.locked.text_handle = 0xFFFF;
    pickup_text.locked.checksum = 0;
    level_mission.warning_played = 0;
    level_mission.failure_voice_set = 0;
    level_mission.failure_started = 0;
    SetLockedStringCallback(NULL);
    interaction_on_use(NULL);
    PickupSetKeyCallback(NULL);
    object_on_bomb(NULL);
    UseSetBombCallback(NULL);
    UseSetLevSpecObjCallback(NULL);
    return switch_on_decision(NULL);
}

sint32 PickupObjectSet(uint32 id, uint32 extra, uint32 weapon, uint32 amount, uint8 manual)
{
    uint32 count, idx, next_count;
    sint32 health;
    FUNCTION_MARKER(0x8008CC68, "SCUS_942.40");
    health = (sint16)player_actor->parameters->damage_context;
    if (health <= 0)
        return health;
    count = pickup_requests.count;
    if ((sint32)count >= 4)
        return 0;
    pickup_requests.requests[count].extra_kind = (uint8)extra;
    idx = pickup_requests.count;
    pickup_requests.requests[count].id = (sint16)(uint16)id;
    pickup_requests.requests[idx].weapon = (uint8)weapon;
    count = pickup_requests.count;
    next_count = count + 1;
    pickup_requests.requests[count].amount = (sint16)(uint16)amount;
    pickup_requests.requests[count].manual = manual;
    pickup_requests.count = next_count;
    return next_count;
}

static sint32 pickup_request_remove_at(sint32 idx)
{
    uint32 cursor = idx, count, amount, manual, tail_offset, tail_idx;
    PICKUP_REQUEST *src, *dst;
    FUNCTION_MARKER(0x8008BFEC, "SCUS_942.40");
    count = pickup_requests.count - 1;
    pickup_requests.count = count;
    if ((sint32)cursor < (sint32)count)
    {
        src = &pickup_requests.requests[cursor + 1];
        dst = &pickup_requests.requests[cursor];
        do
        {
            dst->id = (sint16)(uint16)(uint32)((uint16)src->id);
            dst->extra_kind = src->extra_kind;
            dst->weapon = src->weapon;
            amount = (uint16)src->amount;
            ++cursor;
            dst->amount = (sint16)(uint16)amount;
            manual = src->manual;
            ++src;
            dst->manual = (uint16)manual;
            count = pickup_requests.count;
            ++dst;
        } while ((sint32)cursor < (sint32)count);
    }
    count = pickup_requests.count;
    pickup_requests.requests[count].extra_kind = 0;
    tail_idx = pickup_requests.count;
    pickup_requests.requests[count].id = -1;
    pickup_requests.requests[tail_idx].weapon = 0;
    count = pickup_requests.count;
    tail_offset = count << 3;
    pickup_requests.requests[count].amount = 0;
    pickup_requests.requests[count].manual = 0;
    return tail_offset;
}

sint32 PickupObjectIsNotMaxed(sint32 id)
{
    FUNCTION_MARKER(0x8008CDE4, "SCUS_942.40");
    char item_text[64], health_text[64];
    GAME_OBJECT *player;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    sint32 health, weapon, inventory_kind, can_take = 1;
    sint16 item;
    uint8 armor;
    player = player_actor;
    objects = level_object_table();
    health = (sint16)player->parameters->damage_context;
    actor = level_object_from(objects, id)->actor;
    if (health <= 0)
        return 0;
    armor = (actor->flags[1] & 0x80) != 0;
    weapon = actor->flags[1] & 0x3F;
    inventory_kind = weapon == 2 ? 1 : weapon;
    if (inventory_kind && (uint8)WeaponHasMaxAmmo(inventory_kind))
    {
        can_take = 0;
        item = weapon_profile((32 * (uint32)weapon) >> 5)->text_item;
        StringMaxedAmmoMsg(item_text, item, (uint32)(inventory_kind - 19) >= 2, (uint32)(inventory_kind - 6) >= 2);
        iPickupObjectTakenMsg(item_text, weapon);
    }
    if (armor == 1)
    {
        if ((sint16)player_actor->parameters->health >= 600)
        {
            StringUndamagedFlakJacket(health_text);
            iPickupObjectTakenMsg(health_text, 26);
            return 0;
        }
    }
    return can_take;
}

sint32 PickupObjectTake(sint8 collect)
{
    FUNCTION_MARKER(0x8008CF8C, "SCUS_942.40");
    char item_text[64], extra_text[64];
    OBJECT_PARAMETERS *params;
    uint32 idx;
    PICKUP_REQUEST *request;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE definitions;
    uint32 weapon, inventory_kind, owned_mask;
    sint32 id, class_id, ammo_amount, armor_health, link_id;
    sint16 item, added_rounds;
    uint8 manual = collect;
    uint8 changed = 0, play_sound = 0, discard, weapon_changed, extra_changed;
    uint8 show_unit, non_shell;
    if ((sint16)player_actor->parameters->damage_context <= 0)
        return 0;
    idx = pickup_requests.count - 1;
    while ((sint32)idx >= 0)
    {
        request = &pickup_requests.requests[idx];
        if (!manual)
        {
            if (request->manual)
                goto next_item;
        }
        else
        {
            id = request->id;
            if (id != -1)
            {
                objects = level_object_table();
                actor = level_object_from(objects, id)->actor;
                if (actor->flags[0] & 0x20)
                    goto next_item;
            }
        }
        extra_changed = 0;
        id = request->id;
        weapon_changed = 0;
        if (id == -1)
            class_id = -1;
        else if (id == 666)
            class_id = 666;
        else
        {
            objects = level_object_table();
            definition_idx = level_object_from(objects, id)->definition_index;
            definitions = level_definition_table();
            class_id = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
        }
        discard = 0;
        if (class_id == -1)
            discard = 1;
        else
        {
            id = request->id;
            objects = level_object_table();
            actor = level_object_from(objects, id)->actor;
            if (actor->runtime_flags[2] == 2 || class_id == 99)
                discard = 1;
        }
        weapon = request->weapon;
        inventory_kind = weapon == 2 ? 1 : weapon;
        if (inventory_kind)
        {
            owned_mask = player_weapon_mask;
            if (owned_mask & player_weapon_bit(inventory_kind))
            {
                show_unit = inventory_kind - 19 >= 2;
                non_shell = inventory_kind - 6 >= 2;
                if (!(uint8)WeaponHasMaxAmmo(inventory_kind))
                {
                    weapon_changed = 1;
                    added_rounds = (sint16)WeaponAddAmmo(inventory_kind, request->amount);
                    item = weapon_profile((32 * weapon) >> 5)->text_item;
                    StringTakeAmmoMsg(item_text, added_rounds, item, show_unit, non_shell);
                }
                else
                {
                    item = weapon_profile((32 * weapon) >> 5)->text_item;
                    StringMaxedAmmoMsg(item_text, item, show_unit, non_shell);
                }
            }
            else
            {
                weapon_changed = 1;
                WeaponAdd(inventory_kind, request->amount);
                ammo_amount = request->amount;
                item = weapon_profile((32 * weapon) >> 5)->text_item;
                StringTakeObjectMsg(item_text, ammo_amount, item);
                if (inventory_kind == 18)
                    SysPlayXA(130, 0, 1);
            }
            iPickupObjectTakenMsg(item_text, weapon);
        }
        if (request->extra_kind == 1)
        {
            if ((sint16)player_actor->parameters->health < 600)
            {
                extra_changed = 1;
                StringTakeObjectMsg(extra_text, 1, 24);
                params = player_actor->parameters;
                if (discard)
                {
                    armor_health = (sint16)params->health + 250;
                    if (armor_health >= 601)
                        armor_health = 600;
                    params->health = (uint16)armor_health;
                }
                else
                    params->health = 600;
            }
            else
            {
                StringUndamagedFlakJacket(extra_text);
            }
            iPickupObjectTakenMsg(extra_text, 26);
        }
        else if (request->extra_kind == 2)
        {
            if (request->id == -1)
                EGSDebugAssert(1, NULL, diagnostic_file_pickup, 883);
            id = request->id;
            objects = level_object_table();
            actor = level_object_from(objects, id)->actor;
            id = actor->identity;
            link_id = (sint16)(uint16)level_object_from(objects, id)->reference_id;
            extra_changed = 1;
            if (link_id == -1)
                EGSDebugAssert(1, NULL, diagnostic_file_pickup, 886);
            StringTakeObjectMsg(extra_text, 1, 25);
            WeaponAdd(23, 0);
            if (link_id != -1)
            {
                SysPostMessage(27, 5, request->id, link_id, 0, 0, 0, 0);
            }
            TextStatusMessage(extra_text, 0);
        }
        if (weapon_changed || extra_changed)
        {
            if (manual)
            {
                id = request->id;
                if (id != -1)
                    PickUpInventory(id);
            }
            changed = 1;
            if (!discard)
                goto next_item;
            play_sound = 1;
        }
        if (discard)
            pickup_request_remove_at((sint32)idx);
    next_item:
        --idx;
    }
    if (play_sound)
        pickup_play_delayed_sound();
    return changed;
}

uintptr use_message_add(sint16 id, sint16 item)
{
    uint32 idx, count, full_code, next_count;
    sint32 existing_id;
    FUNCTION_MARKER(0x8008C358, "SCUS_942.40");
    if (script_camera_active)
    {
        for (idx = 0; idx < 2; ++idx)
        {
            if (use_messages.suspended_ids[idx] == -1)
            {
                use_messages.suspended_ids[idx] = id;
                return (uintptr)&use_messages.suspended_ids[idx];
            }
        }
        return 4;
    }
    count = use_messages.count;
    idx = 0;
    while ((sint32)idx < (sint32)count)
    {
        existing_id = use_messages.messages[idx].id;
        ++idx;
        if (existing_id == id)
            return (uint32)existing_id;
    }
    count = use_messages.count;
    full_code = count << 1;
    if ((sint32)count < 2)
    {
        use_messages.messages[count].item = item;
        use_messages.messages[count].id = id;
        PickupAddUseMsg(id, item, count);
        next_count = use_messages.count + 1;
        use_messages.count = next_count;
        return next_count;
    }
    return full_code;
}

void use_messages_suspend(void)
{
    uint32 idx = 0;
    sint32 id;
    FUNCTION_MARKER(0x8008C5E0, "SCUS_942.40");
    if ((sint32)use_messages.count > 0)
    {
        do
        {
            ++idx;
            use_messages.suspended_ids[idx - 1] = use_messages.messages[idx - 1].id;
            id = use_messages.messages[idx - 1].id;
            /* four semantic payload words are zero */
            SysPostMessage(19, 5, id, id, 0, 0, 0, 0);
        } while ((sint32)idx < (sint32)use_messages.count);
    }
    if ((sint32)idx < 2)
    {
        do
        {
            use_messages.suspended_ids[idx] = -1;
            ++idx;
        } while ((sint32)idx < 2);
    }
    return;
}

void use_messages_resume(void)
{
    uint32 idx;
    sint32 id;
    FUNCTION_MARKER(0x8008C6A4, "SCUS_942.40");
    for (idx = 0; idx < 2; ++idx)
    {
        id = use_messages.suspended_ids[idx];
        if (id == -1)
            break;
        /* four semantic payload words are zero */
        SysPostMessage(18, 5, id, id, 0, 0, 0, 0);
    }
}

sint32 PickupSetDataIDs(uint32 pickup, sint16 *armor, sint16 *weapon)
{
    FUNCTION_MARKER(0x8008C900, "SCUS_942.40");
    uint32 weapon_id;
    *armor = (pickup & 0x80) != 0;
    weapon_id = pickup & 0x3F;
    *weapon = (sint16)weapon_id;
    return weapon_id;
}

uint32 PickupObjectAddUseMsgs(GAME_OBJECT *actor, uint8 pickup)
{
    sint16 armor, weapon, id, item;
    uint32 profile_idx, capacity, weapon_flags, rounds = 0;
    FUNCTION_MARKER(0x8008C928, "SCUS_942.40");
    PickupSetDataIDs(pickup, &armor, &weapon);
    if (weapon)
    {
        profile_idx = ((uint32)(32 * weapon)) >> 5;
        id = actor->identity;
        item = weapon_profile(profile_idx)->text_item;
        use_message_add(id, item);
        if ((uint32)weapon - 19 < 2 || weapon == 16)
            rounds = weapon_profile((uint32)(32 * weapon) >> 5)->pickup_rounds;
        else
        {
            profile_idx = ((uint32)(32 * weapon)) >> 5;
            weapon_flags = weapon_profile(profile_idx)->flags;
            capacity = weapon_profile(profile_idx)->capacity;
            rounds = capacity * ((weapon_flags & 7) + 1);
        }
    }
    if (armor)
    {
        use_message_add(actor->identity, (sint16)PICKUP_TEXT_ITEM_FLAK_JACKET);
    }
    return PickupObjectSet(actor->identity, armor, weapon, rounds, 1);
}

static uint32 PickupAddUseMsg(sint32 id, sint16 item, sint32 idx)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE definitions;
    const char *text = NULL;
    const INTERACTION_TEXT_CALLBACK *callback;
    sint16 callback_event;
    uint32 marker;
    sint32 class_id;
    FUNCTION_MARKER(0x8008C10C, "SCUS_942.40");
    objects = level_object_table();
    desc = level_object_from(objects, id);
    actor = desc->actor;
    class_id = 666;
    if (id != 666)
    {
        definition_idx = desc->definition_index;
        definitions = level_definition_table();
        class_id = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
    }
    if ((uint32)actor->runtime_flags[2] == 11)
    {
        if (!player_flashlight.node && class_id == 79)
            text = "";
    }
    else if ((uint32)actor->runtime_flags[2] == 13 && (actor->flags[0] & 10) == 10 || !player_flashlight.node && (class_id == 120 || class_id == 87 || (uint32)class_id - 121 < 2 || (uint32)class_id - 123 < 2))
        text = "";
    else if ((uint32)actor->runtime_flags[2] == 9 && actor->flags[0] & 16)
    {
        callback = interaction_text.locked;
        if (callback)
        {
            callback_event = 666;
            if (id != 666)
            {
                objects = level_object_table();
                definition_idx = level_object_from(objects, id)->definition_index;
                definitions = level_definition_table();
                callback_event = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
            }
            callback = interaction_text.locked;
            text = interaction_text_invoke(callback, (sint16)id, callback_event);
        }
    }
    else
    {
        callback = interaction_text.use;
        if (callback)
        {
            text = interaction_text_invoke(callback, (sint16)id, item);
        }
    }
    if (!text)
        text = StringSetUseMsg(item);
    marker = 65535;
    if (strlen(text))
        marker = TextAddMarker(id, text, -1, (TEXT_GLYPH_BUFFER){0});
    use_messages.messages[idx].marker = (uint16)marker;
    return marker;
}

void UseMsgUpdate4FlashlightChange(void)
{
    uint32 count = use_messages.count;
    uint32 idx = 0;
    LEVEL_OBJECT_TABLE objects;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE definitions;
    sint32 id, class_id;
    uint16 marker;
    FUNCTION_MARKER(0x8008C720, "SCUS_942.40");
    if ((sint32)count > 0)
    {
        do
        {
            id = use_messages.messages[idx].id;
            if (id == 666)
                class_id = 666;
            else
            {
                objects = level_object_table();
                definition_idx = level_object_from(objects, id)->definition_index;
                definitions = level_definition_table();
                class_id = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
            }
            if (class_id == 79 || class_id == 120 || class_id == 87 || (uint32)class_id - 121 < 2 || (uint32)class_id - 123 < 2)
            {
                marker = use_messages.messages[idx].marker;
                if (marker != 0xFFFF)
                    TextRemoveString(marker);
                PickupAddUseMsg(use_messages.messages[idx].id, use_messages.messages[idx].item, idx);
            }
            count = use_messages.count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    return;
}

uint32 UseObjectAlreadyInList(sint16 id)
{
    sint32 count;
    uint32 idx;
    FUNCTION_MARKER(0x8008BEA0, "SCUS_942.40");
    if (id == -1)
        return 0;
    count = use_messages.count;
    if (count <= 0)
        return 0;
    idx = 0;
    do
    {
        if (id == use_messages.messages[idx].id)
            return 1;
        ++idx;
    } while ((sint32)idx < count);
    return 0;
}

uint32 PickupRemoveUseMsg(sint16 id)
{
    uint32 count;
    uint32 idx = 0;
    uint32 marker;
    uint32 class_id;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_DEFINITION_TABLE definitions;
    uint32 definition_idx;
    uint32 class_code, more;
    FUNCTION_MARKER(0x8008C464, "SCUS_942.40");
    count = use_messages.count;
    if ((sint32)count > 0)
    {
        do
        {
            if (use_messages.messages[idx].id == id)
            {
                marker = use_messages.messages[idx].marker;
                if (marker != 0xFFFF)
                    TextRemoveString(marker);
                use_message_remove_at(idx);
                break;
            }
            count = use_messages.count;
            ++idx;
        } while ((sint32)idx < (sint32)count);
    }
    if (id == 666)
        class_id = 666;
    else
    {
        objects = level_object_table();
        definition_idx = level_object_from(objects, id)->definition_index;
        definitions = level_definition_table();
        class_id = ((uint16)level_definition_read_from(definitions, definition_idx).classification);
    }
    class_code = class_id << 16;
    if (class_id - 79 >= 2)
    {
        class_code = (sint16)class_id;
        if ((sint16)class_id != 44)
            return class_code;
    }
    count = pickup_requests.count;
    if ((sint32)count <= 0)
        return class_code;
    idx = 0;
    do
    {
        if (pickup_requests.requests[idx].id == id)
            return pickup_request_remove_at(idx);
        ++idx;
        more = (sint32)idx < (sint32)count;
    } while (more);
    return more;
}

uint32 UseObject(sint16 id)
{
    FUNCTION_MARKER(0x8008CA44, "SCUS_942.40");
    uint32 idx = use_messages.count - 1;
    uint32 listed = 0, empty_code, post_result;
    sint32 other_id;
    while ((sint32)idx >= 0)
    {
        if (id == use_messages.messages[idx].id)
        {
            listed = 1;
            break;
        }
        --idx;
    }
    if (!listed)
        return 0;
    idx = use_messages.count - 1;
    empty_code = (uint32)id << 16;
    if ((sint32)idx < 0)
        return empty_code;
    while ((sint32)idx >= 0)
    {
        other_id = use_messages.messages[idx].id;
        if (other_id == id)
        {
            PickupRemoveUseMsg(id);
            post_result = SysPostMessage(25, 3, id, player_actor_index, 0, 0, 0, 0);
        }
        else
        {
            post_result = SysPostMessage(39, 3, player_actor_index, other_id, 0, 0, 0, 0);
        }
        --idx;
    }
    return post_result;
}

uint32 PickUpInventory(sint16 id)
{
    FUNCTION_MARKER(0x8008CB5C, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, id)->actor;
    uint32 flags = actor->flags[0] | 0x20;
    uint32 model_char;
    uint32 definition_idx;
    sint32 actor_id;
    if (actor->flags[0] & 0x20)
        return flags;
    actor->flags[0] = (uint8)flags;
    UseObject(id);
    actor_id = actor->identity;
    objects = level_object_table();
    definition_idx = level_object_from(objects, actor_id)->definition_index;
    model_char = (uint8)level_definition_read(definition_idx).model[0].name[0];
    if (!model_char)
        return model_char;
    if (!(actor->animation->flags[2] & 8) || (uint32)actor->runtime_flags[2] != 11)
        return 11;
    EGSDisplayRemoveDamage(actor);
    return animation_show_detail(actor->animation);
}

uint32 UseKey(void)
{
    uint32 idx = 0;
    GAME_OBJECT *match;
    FUNCTION_MARKER(0x8008D634, "SCUS_942.40");
    if ((sint32)use_messages.count <= 0)
        return 0;
    do
    {
        if (use_messages.messages[idx].item == PICKUP_TEXT_ITEM_SWITCH)
        {
            match = ObjectMatchToRefID(use_messages.messages[idx].id, 99);
            if (match->identity != use_messages.messages[idx].id)
            {
                PlayerUseCAS(((sint16)(uint16)player_actor_index), 34);
                return 1;
            }
        }
        ++idx;
    } while ((sint32)idx < (sint32)use_messages.count);
    return 0;
}

uint32 UseLevelSpecificObject(void)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 weapon;
    uint32 kind_flags;
    uint32 idx = 0;
    uint32 definition_idx;
    LEVEL_DEFINITION_TABLE definitions;
    sint32 id, class_id;
    FUNCTION_MARKER(0x80090490, "SCUS_942.40");
    id = player_actor->identity;
    if (id == ((sint32)player_actor_index))
        weapon = player_weapon_kind;
    else
    {
        objects = level_object_table();
        desc = level_object_from(objects, id);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            kind_flags = desc->flags & 0x3000;
            weapon = kind_flags == 0x1000 ? 19 : (kind_flags == 0x2000 ? 20 : 0);
        }
    }
    if ((sint32)use_messages.count <= 0)
        return 0;
    do
    {
        if (use_messages.messages[idx].item == PICKUP_TEXT_ITEM_GENERIC)
        {
            id = use_messages.messages[idx].id;
            class_id = 666;
            if (id != 666)
            {
                objects = level_object_table();
                definition_idx = level_object_from(objects, id)->definition_index;
                definitions = level_definition_table();
                class_id = ((sint16)(uint16)level_definition_read_from(definitions, definition_idx).classification);
            }
            if (weapon == 25 && class_id == 92 || weapon == 24 && class_id == 88)
            {
                PlayerUseCAS(((sint16)(uint16)player_actor_index), 34);
                return 1;
            }
        }
        ++idx;
    } while ((sint32)idx < (sint32)use_messages.count);
    return 0;
}

static void use_message_remove_at(sint32 idx)
{
    uint32 count, cursor = idx, item, id;
    USE_MESSAGE *src, *dst;
    FUNCTION_MARKER(0x8008BF10, "SCUS_942.40");
    count = use_messages.count - 1;
    use_messages.count = count;
    if ((sint32)cursor < (sint32)count)
    {
        src = &use_messages.messages[cursor + 1];
        dst = &use_messages.messages[cursor];
        do
        {
            dst->marker = src->marker;
            item = (uint16)src->item;
            ++cursor;
            dst->item = (sint16)(uint16)item;
            id = (uint16)src->id;
            ++src;
            dst->id = (sint16)(uint16)id;
            ++dst;
        } while ((sint32)cursor < (sint32)count);
    }
    count = use_messages.count;
    use_messages.messages[count].marker = 0xFFFF;
    use_messages.messages[count].item = -1;
    use_messages.messages[count].id = -1;
    return;
}

uint32 PickupGetData(GAME_OBJECT *actor)
{
    sint32 id;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 pickup;
    uint32 kind_flags;
    FUNCTION_MARKER(0x8008C844, "SCUS_942.40");
    desc = level_object_at(actor->identity);
    pickup = (uint8)desc->flags;
    if (!pickup)
    {
        kind_flags = desc->flags & 0x3000;
        pickup = kind_flags == 0x1000 ? 19 : (kind_flags == 0x2000 ? 20 : 0);
    }
    id = actor->identity;
    if ((uint32)id == player_actor_index)
        pickup |= 0x80;
    else
    {
        desc = level_object_at(id);
        if (desc->flags & 0x4000)
            pickup |= 0x80;
    }
    return pickup & 0xFF;
}
