#include "game.h"

#include "weapon.h"

#include <stdio.h>
#include <stdlib.h>

WEAPON_CALLBACKS weapon_callbacks;

const WEAPON_FIRED_CALLBACK *WeaponSetTaserHitNpcCallback(const WEAPON_FIRED_CALLBACK *callback)
{
    const WEAPON_FIRED_CALLBACK *prior = weapon_callbacks.fired;
    FUNCTION_MARKER(0x80046A54, "SCUS_942.40");
    weapon_callbacks.fired = callback;
    return prior;
}

WEAPON_TASER_CALLBACK weapon_on_taser(WEAPON_TASER_CALLBACK callback)
{
    WEAPON_TASER_CALLBACK prior = weapon_callbacks.taser;
    FUNCTION_MARKER(0x80046A64, "SCUS_942.40");
    weapon_callbacks.taser = callback;
    return prior;
}

uint32 weapon_fired_callback_invoke(const WEAPON_FIRED_CALLBACK *callback, uint32 identity, uint32 kind)
{
    if (!callback)
        return 0;
    switch (callback->kind)
    {
        case WEAPON_FIRED_SIGNED_PAIR:
            return callback->invoke.signed_pair((sint16)identity, (sint16)kind);
        case WEAPON_FIRED_UNSIGNED_SIGNED_PAIR:
            return callback->invoke.unsigned_signed_pair(identity, (sint16)kind);
        case WEAPON_FIRED_UNSIGNED_KIND:
            return callback->invoke.unsigned_kind(kind);
        case WEAPON_FIRED_SIGNED_KIND:
            return callback->invoke.signed_kind((sint16)kind);
        default:
            DEBUG_OUTPUT(fputs("SF: invalid native fired callback kind\n", stderr));
            abort();
    }
}

uint32 WeaponDoFiredCallback(sint16 identity, sint16 kind)
{
    const WEAPON_FIRED_CALLBACK *callback;
    FUNCTION_MARKER(0x80046550, "SCUS_942.40");
    callback = weapon_callbacks.fired;
    if (callback)
        return weapon_fired_callback_invoke(callback, identity, kind);
    return 0;
}

#include "sniper.h"
#include "character.h"
#include "lighting.h"

#include "interface.h"
#include "player.h"

#include "camera.h"

#include "park2.h"

#include "debug.h"
#include "psx_gpu.h"
#include "pickup.h"
#include "text.h"
#include "object.h"
#include "events.h"
#include "damage.h"
#include "timer.h"

ANIMATION_MASTER *weapon_models[WEAPON_PROFILE_COUNT];
ANIMATION_MASTER *weapon_default_master;
WEAPON_POOL weapon_pool;
static MATRIX weapon_tip_matrix;

sint32 WeaponGetTip(GAME_OBJECT *actor, VEC3 *pos)
{
    FUNCTION_MARKER(0x800456D0, "SCUS_942.40");
    const WEAPON_PROFILE *profile;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION *anim;
    uint32 flags, weapon, coeff, coord, idx;
    desc = level_object_at(actor->identity);
    weapon = (uint8)desc->flags;
    if (weapon >= 26)
        return 0;
    if (weapon)
        profile = weapon_profile(weapon);
    else
    {
        desc = level_object_at(actor->identity);
        flags = desc->flags & 0x3000;
        profile = weapon_profile(flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0);
    }
    pos->u[0] = 0;
    pos->u[1] = profile->tip_offset[0];
    pos->u[2] = profile->tip_offset[1];
    anim = actor->animation;
    /* sf-weapon-tip-required-part repair */
    XASSERT(anim && anim->parts && anim->master && anim->master->res && anim->master->res->part_count > 8 && anim->parts[8]);
    if (!anim || !anim->parts || !anim->master || !anim->master->res || anim->master->res->part_count <= 8 || !anim->parts[8])
    {
        DEBUG_OUTPUT(fputs("WeaponGetTip: required model part8 unavailable\n", stderr));
        abort();
    }
    for (idx = 0; idx < 9; ++idx)
    {
        coeff = (uint16)actor->animation->parts[8]->world.m[idx / 3][idx % 3];
        if (idx & 1)
            coeff = 0 - coeff;
        weapon_tip_matrix.m[idx / 3][idx % 3] = (sint16)(uint16)coeff;
    }
    for (idx = 0; idx < 3; ++idx)
    {
        coord = actor->animation->parts[8]->world.t[idx];
        if (idx == 1)
            coord = 0 - coord;
        weapon_tip_matrix.t[idx] = coord;
    }
    EGSGeometry_TransformVector(pos, &weapon_tip_matrix, pos);
    pos->u[0] += weapon_tip_matrix.t[0];
    pos->u[1] += weapon_tip_matrix.t[1];
    pos->u[2] += weapon_tip_matrix.t[2];
    return 1;
}

ANIMATION *weapon_player_animation(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x800456AC, "SCUS_942.40");
    if (actor == player_actor)
        return weapon_pool.slots[WEAPON_RING_COUNT].anim;
    return NULL;
}

ANIMATION_MASTER *weapon_model(uint32 kind)
{
    weapon_profile(kind);
    return weapon_models[kind];
}

static void weapon_pool_failure(const char *reason)
{
    DEBUG_OUTPUT(fprintf(stderr, "SF: weapon pool: %s\n", reason));
    abort();
}

static WEAPON_SLOT *weapon_slot(uint32 idx)
{
    XASSERT(idx < WEAPON_SLOT_COUNT);
    if (idx >= WEAPON_SLOT_COUNT)
        weapon_pool_failure("slot outside native extent");
    return &weapon_pool.slots[idx];
}

static WEAPON_REFERENCE weapon_sector_reference(sint32 sector)
{
    if (sector == -1)
        return (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
    if (sector < 0)
        weapon_pool_failure("negative sector outside native reference domain");
    return (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_SECTOR, .value.sector = sector};
}

static ANIMATION *iWeaponAllocateAnim(WEAPON_REFERENCE reference, uint32 *out_idx)
{
    FUNCTION_MARKER(0x80045B10, "SCUS_942.40");
    uint32 start = weapon_pool.cursor;
    uint32 idx = start + 1;
    uint32 sector_slot = 0xFFFFFFFF;
    uint32 scanned = 0;
    WEAPON_SLOT *slot;
    if ((sint32)idx >= WEAPON_RING_COUNT)
        idx = 0;
    if (idx != start)
    {
        do
        {
            WEAPON_REFERENCE current = weapon_slot(idx)->reference;
            if (current.kind == WEAPON_REFERENCE_FREE)
                break;
            if (current.kind == WEAPON_REFERENCE_SECTOR && (sint32)sector_slot < 0)
                sector_slot = idx;
            ++idx;
            if ((sint32)idx >= WEAPON_RING_COUNT)
                idx = 0;
            /* sf-weapon-slot-ring-exhaustion repair */
            if (++scanned >= WEAPON_RING_COUNT && idx != start)
            {
                idx = start;
                break;
            }
        } while (idx != start);
        if (idx != weapon_pool.cursor)
            goto store;
    }
    if (weapon_slot(idx)->anim->frame)
    {
        ++idx;
        if ((sint32)sector_slot >= 0)
            idx = sector_slot;
    }
store:
    slot = weapon_slot(idx);
    slot->reference = reference;
    weapon_pool.cursor = idx;
    if (out_idx)
        *out_idx = idx;
    return slot->anim;
}

sint32 WeaponReplace(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80045C04, "SCUS_942.40");
    LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(actor->identity);
    uint32 weapon = (uint8)desc->flags;
    uint32 kind_flags, cursor, model_kind;
    sint32 idx;
    ANIMATION *anim;
    if (weapon)
        model_kind = weapon;
    else
    {
        kind_flags = desc->flags & 0x3000;
        model_kind = kind_flags == 0x1000 ? 19 : kind_flags == 0x2000 ? 20 : 0;
    }
    for (idx = WEAPON_SLOT_COUNT - 1; idx >= 0; --idx)
    {
        WEAPON_REFERENCE reference = weapon_pool.slots[(uint32)idx].reference;
        if (reference.kind == WEAPON_REFERENCE_ACTOR && reference.value.actor == actor)
            break;
    }
    if (idx < 0)
        anim = iWeaponAllocateAnim((WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_ACTOR, .value.actor = actor}, NULL);
    else
        anim = weapon_pool.slots[(uint32)idx].anim;
    if (weapon_model(model_kind))
    {
        anim->attachment = NULL;
        anim->flags[1] = 17;
        anim->attachment = actor->animation;
        anim->frame = (actor->animation)->parts[(uint32)actor->runtime_flags[2] == 8 ? 4 : 8];
        anim->master = weapon_model(model_kind);
        desc = level_object_at(actor->identity);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            kind_flags = desc->flags & 0x3000;
            weapon = kind_flags == 0x1000 ? 19 : kind_flags == 0x2000 ? 20 : 0;
        }
        anim->depth_bias = (sint16)(uint16)weapon;
        return EGSDisplayAddAnim(game_camera.view, anim);
    }
    cursor = weapon_pool.cursor;
    anim->frame = NULL;
    weapon_slot(cursor)->reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
    weapon_pool.cursor = cursor - 1;
    return EGSDisplayDeleteAnim(game_camera.view, anim);
}

void WeaponSelect(GAME_OBJECT *actor, sint32 selection, sint32 immediate)
{
    uint32 weapon;
    sint32 id;
    FUNCTION_MARKER(0x80045E24, "SCUS_942.40");
    if (actor == player_actor)
    {
        if (selection == 28)
            selection = WeaponGetPreviousID(player_weapon_kind);
        else if (selection == 27)
        {
            weapon = WeaponGetNextID(((sint32)player_weapon_kind));
            if (!immediate)
            {
                for (;;)
                {
                    if (weapon_profile((32 * weapon) >> 5)->capacity)
                        if (player_ammo_at(weapon)->loaded || player_ammo_at(weapon)->reserve)
                            break;
                    weapon = WeaponGetNextID((sint32)weapon);
                }
            }
            selection = weapon;
        }
        player_weapon_kind = selection;
        if (!immediate)
        {
            InterfaceWeaponChange();
            WeaponReload(selection);
            CASRequestAction(actor->identity, 37);
        }
        if (weapon_pool.slots[WEAPON_RING_COUNT].reference.kind == WEAPON_REFERENCE_FREE)
            weapon_pool.slots[WEAPON_RING_COUNT].reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_ACTOR, .value.actor = actor};
    }
    id = actor->identity;
    level_object_set_flags(level_object_at(id), (uint8)selection, 0xFF);
}

intptr WeaponDrop(GAME_OBJECT *actor, uint8 place)
{
    FUNCTION_MARKER(0x80045F84, "SCUS_942.40");
    sint32 sector = -1;
    sint32 capacity, health;
    intptr sector_result;
    uint32 flags, weapon, idx;
    VEC3 pos;
    ANIMATION *sector_anim;
    ANIMATION_RESOURCE *res;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    ANIMATION *anim;
    for (uint32 i = 0; i < WEAPON_RING_COUNT; ++i)
    {
        WEAPON_SLOT *slot = &weapon_pool.slots[i];
        if (slot->reference.kind != WEAPON_REFERENCE_ACTOR || slot->reference.value.actor != actor)
            continue;
        anim = slot->anim;
        anim->attachment = NULL;
        anim->flags[1] = 17;
        anim->attachment = NULL;
        anim->flags[2] = (uint8)(anim->flags[2] & 0xEF);
        if (!place)
        {
            slot->reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
            anim->frame = NULL;
            EGSDisplayDeleteAnim(game_camera.view, anim);
            continue;
        }
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            pos.u[axis] = anim->frame->world.t[axis];
        }
        sector_anim = EGSDisplayGetPointSector(&pos);
        if (sector_anim)
        {
            sector = sector_anim->master->res->sector_id;
            slot->reference = weapon_sector_reference(sector);
            slot->frame.world = anim->frame->world;
            slot->frame.node = NULL;
            hd_frame_reset(&slot->frame);
            anim->frame = &slot->frame;
            slot->frame.world.m[0][0] = 0;
            slot->frame.world.m[2][0] = 0;
            slot->frame.world.m[1][1] = 0;
            slot->frame.world.m[1][2] = 0;
            MatrixNormal(&slot->frame.world, &slot->frame.world);
            slot->frame.world.t[1] = 0 - (actor->movement->floor_height + 40);
            desc = level_object_at(actor->identity);
            weapon = (uint8)desc->flags;
            if (!weapon)
            {
                flags = desc->flags & 0x3000;
                weapon = flags == 0x1000 ? 19 : flags == 0x2000 ? 20 : 0;
            }
            anim->depth_bias = (sint16)(uint16)weapon;
        }
        else
        {
            slot->reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
            anim->frame = NULL;
            EGSDisplayDeleteAnim(game_camera.view, anim);
        }
        level_object_set_flags(level_object_at(actor->identity), 0, 0xFF);
    }
    if (!place)
        return 0;
    if ((uint32)actor->identity != player_actor_index)
    {
        desc = level_object_at(actor->identity);
        if (!(desc->flags & 0x4000))
            return 0;
    }
    const OBJECT_PARAMETERS *params = actor->parameters;
    capacity = (sint16)params->capacity;
    if (!capacity)
        return capacity;
    health = (sint16)params->health;
    if (health > 0)
        return health;
    if (sector < 0)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            pos.u[axis] = actor->animation->frame->world.t[axis];
        }
        sector_anim = EGSDisplayGetPointSector(&pos);
        sector_result = (intptr)sector_anim;
        if (sector_anim)
        {
            res = sector_anim->master->res;
            sector_result = (intptr)res;
            sector = res->sector_id;
        }
        if (sector < 0)
            return sector_result;
    }
    anim = iWeaponAllocateAnim((WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_SECTOR, .value.sector = sector}, &idx);
    WEAPON_SLOT *slot = weapon_slot(idx);
    slot->frame.world = actor->animation->parts[13]->world;
    slot->frame.world.t[1] = 0 - (actor->movement->floor_height + 40);
    slot->frame.node = NULL;
    hd_frame_reset(&slot->frame);
    anim->depth_bias = 128;
    if ((uint32)actor->identity != player_actor_index)
    {
        desc = level_object_at(actor->identity);
        desc->flags &= 0xFFFFBFFF;
    }
    anim->master = weapon_default_master;
    return EGSDisplayAddAnim(game_camera.view, anim);
}

sint32 WeaponUpdate(void)
{
    FUNCTION_MARKER(0x80045138, "SCUS_942.40");
    VEC4 player_pos;
    VEC3 weapon_pos;
    uint32 range, rounds;
    sint16 variant, weapon;
    for (uint32 idx = 0; idx < WEAPON_RING_COUNT; ++idx)
    {
        WEAPON_SLOT *slot = &weapon_pool.slots[idx];
        WEAPON_REFERENCE reference = slot->reference;
        ANIMATION *anim = slot->anim;
        if (reference.kind != WEAPON_REFERENCE_SECTOR || reference.value.sector < 0)
            continue;
        if (!level_terrain.sectors[(uint32)reference.value.sector].animation->scene_node)
        {
            if (anim->frame)
            {
                anim->frame = NULL;
                EGSDisplayDeleteAnim(game_camera.view, anim);
            }
            continue;
        }
        if (!anim->frame)
        {
            anim->frame = &slot->frame;
            EGSDisplayAddAnim(game_camera.view, anim);
        }
        ACTOR_MOVEMENT *movement = player_actor->movement;
        for (uint32 i = 0; i < 4; ++i)
        {
            player_pos.u[i] = movement->translation.cur[0].u[i];
        }
        player_pos.u[1] = 0 - player_pos.u[1];
        for (uint32 i = 0; i < 3; ++i)
        {
            weapon_pos.u[i] = anim->frame->world.t[i];
        }
        EGSGeometry_GetFuzzyDistancePoint2Point(&player_pos.xyz, &weapon_pos, &range);
        if ((sint32)range >= 192)
            continue;
        PickupSetDataIDs((uint8)anim->depth_bias, &variant, &weapon);
        rounds = weapon ? weapon_profile(weapon)->drop_rounds : 0;
        if (weapon == 15)
            continue;
        PickupObjectSet(0xFFFFFFFF, variant, weapon, rounds, 0);
        if ((uint8)PickupObjectTake(0))
        {
            slot->reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
            EGSDisplayDeleteAnim(game_camera.view, anim);
        }
    }
    return 0;
}

uint32 WeaponGetSaveInfo(WEAPON_SNAPSHOT snapshots[WEAPON_RING_COUNT])
{
    FUNCTION_MARKER(0x800478D0, "SCUS_942.40");
    for (uint32 idx = 0; idx < WEAPON_RING_COUNT; ++idx)
    {
        WEAPON_REFERENCE reference = weapon_pool.slots[idx].reference;
        if (reference.kind == WEAPON_REFERENCE_ACTOR && (sint16)reference.value.actor->parameters->health <= 0)
            WeaponDrop(reference.value.actor, 1);
    }
    for (uint32 idx = 0; idx < WEAPON_RING_COUNT; ++idx)
    {
        WEAPON_SLOT *slot = &weapon_pool.slots[idx];
        WEAPON_REFERENCE reference = slot->reference;
        ANIMATION *anim = slot->anim;
        WEAPON_SNAPSHOT *snapshot = &snapshots[idx];
        if (reference.kind != WEAPON_REFERENCE_SECTOR)
        {
            snapshot->pickup = 0;
            snapshot->sector = 0;
        }
        else
        {
            snapshot->pos.v[0] = (sint16)(uint16)slot->frame.world.t[0];
            snapshot->pos.v[1] = (sint16)(uint16)slot->frame.world.t[1];
            snapshot->pos.v[2] = (sint16)(uint16)slot->frame.world.t[2];
            snapshot->pickup = ((uint8)anim->depth_bias);
            snapshot->sector = (sint8)(uint8)reference.value.sector;
        }
    }
    return 1;
}

sint32 WeaponRestoreSaveInfo(const WEAPON_SNAPSHOT snapshots[WEAPON_RING_COUNT])
{
    FUNCTION_MARKER(0x80047A0C, "SCUS_942.40");
    VEC3 dir;
    VECTOR n, basis;
    /* sf-inventory-restore-random-vector-z repair */
    dir.v[2] = 0;
    for (uint32 idx = 0; idx < WEAPON_RING_COUNT; ++idx)
    {
        WEAPON_SLOT *slot = &weapon_pool.slots[idx];
        ANIMATION *anim = slot->anim;
        const WEAPON_SNAPSHOT *snapshot = &snapshots[idx];
        if (!snapshot->pickup && !snapshot->sector)
        {
            anim->frame = NULL;
            slot->reference = (WEAPON_REFERENCE){.kind = WEAPON_REFERENCE_FREE};
            continue;
        }
        slot->frame.world.t[0] = snapshot->pos.v[0];
        slot->frame.world.t[1] = snapshot->pos.v[1];
        slot->frame.world.t[2] = snapshot->pos.v[2];
        anim->depth_bias = snapshot->pickup;
        slot->reference = weapon_sector_reference(snapshot->sector);
        anim->frame = &slot->frame;
        if (slot->frame.world.m[1][0] != 1 && slot->frame.world.m[1][0] != -1)
        {
            dir.v[0] = 0;
            basis.vx = (randPSX() & 1u) ? 4096 : -4096;
            basis.vz = 0;
            basis.vy = 0;
            slot->frame.world.m[1][0] = (sint16)basis.vx;
            slot->frame.world.m[1][1] = (sint16)basis.vy;
            slot->frame.world.m[1][2] = (sint16)basis.vz;
            for (;;)
            {
                dir.v[1] = randPSX() << 1;
                if (dir.v[1])
                    break;
                dir.v[2] = randPSX() << 1;
                if (dir.v[2])
                    break;
            }
            GTEMath_VectorNormal(&dir, &dir);
            n.vx = dir.v[0];
            n.vy = dir.v[1];
            n.vz = dir.v[2];
            OuterProduct12(&n, &basis, &basis);
            slot->frame.world.m[0][0] = (sint16)dir.v[0];
            slot->frame.world.m[0][1] = (sint16)dir.v[1];
            slot->frame.world.m[0][2] = (sint16)dir.v[2];
            slot->frame.world.m[2][0] = (sint16)basis.vx;
            slot->frame.world.m[2][1] = (sint16)basis.vy;
            slot->frame.world.m[2][2] = (sint16)basis.vz;
        }
        uint32 weapon = snapshot->pickup & 63;
        anim->master = weapon ? weapon_model(weapon) : weapon_default_master;
    }
    return 1;
}

uint32 WeaponRemove(uint32 kind)
{
    PLAYER_AMMO *ammo;
    uint32 mask;
    sint32 next;
    FUNCTION_MARKER(0x800453A4, "SCUS_942.40");
    ammo = player_ammo_at(kind);
    if (player_weapon_kind == kind)
    {
        next = WeaponGetNextID((sint32)kind);
        WeaponSelect(player_actor, next, 0);
    }
    ammo->reserve = (uint16)0;
    ammo->loaded = (uint16)0;
    mask = player_weapon_mask & ~player_weapon_bit(kind);
    player_weapon_mask = mask;
    return mask;
}

void WeaponSpecialUse(uint32 kind)
{
    PLAYER_AMMO *ammo;
    uint32 capacity, loaded, equipped;
    FUNCTION_MARKER(0x80045458, "SCUS_942.40");
    capacity = weapon_profile((32 * kind) >> 5)->capacity;
    if (capacity)
        return;
    ammo = player_ammo_at(kind);
    loaded = ammo->loaded;
    if (!loaded)
        return;
    --loaded;
    equipped = player_weapon_kind;
    ammo->loaded = ((uint16)loaded);
    if (kind == equipped)
        InterfaceWeaponDisplayUpdate();
}

uint32 WeaponUnlimitedAmmo(void)
{
    uint32 kind;
    sint32 level;
    FUNCTION_MARKER(0x80047C0C, "SCUS_942.40");
    for (kind = 0; kind < 26; ++kind)
    {
        if (kind == 18 && ((sint16)level_metadata.selected_level) != 14)
            continue;
        if (kind == 19 && (uint32)level_metadata.selected_level - 5 < 9)
            continue;
        if (kind == 20)
        {
            level = ((sint16)level_metadata.selected_level);
            if (level < 7 || level >= 14 && level != 19)
                continue;
        }
        if (weapon_model(kind) && weapon_profile(kind)->icon)
        {
            WeaponAdd((sint32)kind, 0);
            player_ammo[kind].loaded = 0xFFFF;
        }
    }
    return InterfaceWeaponDisplayUpdate();
}

uint32 PlayerChangeWpnCAS(sint16 id, sint32 event)
{
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 weapon, profile_idx, cas_kind, kind_flags, anim_flags;
    sint16 actor_id;
    FUNCTION_MARKER(0x800258B4, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, id)->actor;
    actor_id = actor->identity;
    if ((uint32)actor_id == player_actor_index)
        weapon = player_weapon_kind;
    else
        weapon = (uint8)level_object_from(objects, actor_id)->flags;
    if (weapon == 14 && (uint32)id == player_actor_index)
    {
        if (particle_system.taser.phase)
            WeaponTaser(actor, 0);
    }
    if (event == 37)
    {
        if ((uint32)id == player_actor_index)
        {
            InterfaceWeaponSelect(0, 0);
            if (player_flashlight.node)
                player_set_flashlight_enabled(0);
        }
        WeaponReplace(actor);
        actor_id = actor->identity;
        objects = level_object_table();
        desc = level_object_from(objects, actor_id);
        weapon = (uint8)desc->flags;
        profile_idx = (weapon << 5) >> 5;
        if (!weapon)
        {
            kind_flags = desc->flags & 0x3000;
            if (kind_flags == 0x1000)
                profile_idx = 19;
            else
                profile_idx = kind_flags == 0x2000 ? 20 : 0;
        }
        cas_kind = weapon_profile(profile_idx)->flags >> 3 & 7;
        switch (cas_kind)
        {
            case 0:
                return CASRequestAction(id, 38);
            case 1:
                actor_id = actor->identity;
                objects = level_object_table();
                weapon = (uint8)level_object_from(objects, actor_id)->flags;
                if (weapon == 21)
                {
                    CASRequestAction(actor_id, 43);
                    player_set_flashlight_enabled(1);
                }
                return CASRequestAction(id, 40);
            case 2:
                return CASRequestAction(id, 41);
            case 4:
                return CASRequestAction(id, 39);
            default:
                return 4;
        }
    }
    if (event != 52)
        return 52;
    anim_flags = actor->character_animation->flags[0];
    if ((anim_flags & 0x01000200) == 0x01000200)
        return anim_flags & 0x200;
    if (anim_flags & 0x200)
        SniperSetMode(0);
    player_fire.fire_tick = 0;
    return InterfaceWeaponSelect(1, 0);
}

uint32 WeaponSubRound(GAME_OBJECT *actor)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 weapon;
    uint32 kind_flags;
    const WEAPON_FIRED_CALLBACK *on_fire;
    NPC_STATE *npc;
    PLAYER_AMMO *ammo;
    uint32 capacity, fired_weapon;
    uint32 reload;
    sint32 id, sound, player_id;
    sint16 radius;
    FUNCTION_MARKER(0x80046584, "SCUS_942.40");
    id = actor->identity;
    if ((uint32)id != player_actor_index)
    {
        desc = level_object_at(id);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            kind_flags = desc->flags & 0x3000;
            weapon = kind_flags == 0x1000 ? 19 : kind_flags == 0x2000 ? 20 : 0;
        }
        sound = ((sint8)(weapon_profile((32 * weapon) >> 5)->flags >> 24));
        if (sound == -2)
            SysPlaySong(1, (uint32)((sint8)(weapon_profile((32 * weapon) >> 5)->flags >> 16)), actor, 0);
        else if (sound >= 0)
            SysPlayWpnSnd(1, sound, actor, (sint8)actor->state->movement_slot);
        on_fire = weapon_callbacks.fired;
        id = actor->identity;
        if (on_fire)
            weapon_fired_callback_invoke(on_fire, id, weapon);
        reload = 1;
        if (weapon_profile((32 * weapon) >> 5)->flags & 7)
        {
            npc = actor->state;
            npc->rounds = (uint16)(npc->rounds - 1);
            reload = 0;
            if (weapon_profile((32 * weapon) >> 5)->flags & 7)
            {
                npc = actor->state;
                if (!(sint16)npc->rounds)
                {
                    capacity = weapon_profile((32 * weapon) >> 5)->capacity;
                    reload = 1;
                    npc->rounds = (uint16)capacity;
                }
            }
        }
        if (!actor->character_animation)
            return reload;
        if (!reload)
            return weapon - 6;
        npc = actor->state;
        npc->queued_action = weapon - 6 < 2 || weapon == 16 ? 85 : 62;
        npc = actor->state;
        npc->reload_ticks = 20;
        if (actor->movement->character->mode == 5)
            CASRequestAction(actor->identity, 5);
        return (uint32)CASRequestAction(actor->identity, (sint32)actor->state->queued_action);
    }
    weapon = player_weapon_kind;
    ammo = player_ammo_at(weapon);
    if (ammo->loaded)
    {
        if (weapon != 14)
            ammo->loaded = ((uint16)(ammo->loaded - 1));
        weapon = player_weapon_kind;
        sound = ((sint8)(weapon_profile((32 * weapon) >> 5)->flags >> 16));
        if (sound >= 0)
        {
            SysPlaySong(1, sound, actor, 0);
            weapon = player_weapon_kind;
            if (weapon - 19 >= 2)
            {
                player_id = player_actor_index;
                radius = weapon_profile((32 * weapon) >> 5)->noise_radius;
                NPCSoundGobj(0, player_id, NULL, radius);
                player_id = player_actor_index;
                on_fire = weapon_callbacks.fired;
                fired_weapon = player_weapon_kind;
                if (on_fire)
                    weapon_fired_callback_invoke(on_fire, (uint32)(sint32)(sint16)player_id, (uint32)(sint32)(sint16)fired_weapon);
            }
        }
    }
    if (actor->character_animation->mode.kind == 8)
        goto display;
    weapon = player_weapon_kind;
    if (weapon_profile((32 * weapon) >> 5)->flags & 7)
    {
        if (ammo->loaded)
            goto display;
        if (!ammo->reserve)
            goto display;
    }
    if (weapon - 6 < 2 || weapon == 16)
    {
        if (actor->character_animation->flags[0] & 12)
        {
            if (player_weapon_kind != 16)
                WeaponPlayReloadSndCASAnimCB(actor->identity, 85, 0);
        }
        else
        {
            if (actor->movement->character->mode == 5)
                CASRequestAction(actor->identity, 5);
            CASRequestAction(actor->identity, 85);
        }
    }
    else if ((uint8)WeaponReload((sint32)weapon))
    {
        if (actor->movement->character->mode == 5)
            CASRequestAction(actor->identity, 5);
        CASRequestAction(actor->identity, 62);
    }
display:
    return InterfaceWeaponDisplayUpdate();
}

void iPlayerShoot(GAME_OBJECT *actor, uint32 event)
{
    FUNCTION_MARKER(0x80025DFC, "SCUS_942.40");
    sint16 actor_id = actor->identity;
    uint32 flash_weapon;
    uint32 weapon;
    CHARACTER_ANIMATION *anim;
    uint32 anim_flags, weapon_flags;
    uint32 loaded;
    uint32 reserve;
    uint32 profile_idx;
    uint32 fire_mode;
    uint32 kind_flags, fire_tick, cas_kind, damage_flags, damage;
    if ((uint32)actor_id == player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(actor_id);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            kind_flags = desc->flags & 0x3000;
            weapon = kind_flags == 0x1000 ? 19 : kind_flags == 0x2000 ? 20 : 0;
        }
    }
    anim = actor->character_animation;
    if (!(anim->flags[1] & 0x10))
    {
        if (anim->flags[0] & 0x01080000 || anim->mode.kind == 8 && (!(anim->flags[0] & 0x200000) || weapon - 19 < 2))
        {
            if (event == 8)
                WeaponTaser(actor, 0);
            return;
        }
    }
    WeaponGetRounds((sint32)weapon, &loaded, &reserve);
    if (event == 8)
    {
        player_fire.trigger_ready = 1;
        if (weapon == 21)
        {
            uint8 enabled;
            if (player_flashlight.node)
            {
                CASRequestAction(actor->identity, 44);
                enabled = 0;
            }
            else
            {
                CASRequestAction(actor->identity, 43);
                enabled = 1;
            }
            player_set_flashlight_enabled(enabled);
        }
        if (weapon == 14)
        {
            WeaponTaser(actor, 0);
            return;
        }
        if (weapon == 18)
        {
            CASRequestAction(actor->identity, 13);
            return;
        }
        anim_flags = actor->character_animation->flags[0];
        if (anim_flags & 0x01001400)
            goto clear_burst;
        if (weapon - 19 < 2)
        {
            GAME_OBJECT *grenade = grenade_objects.actors[0];
            if (grenade->flags[0] && loaded && !(anim_flags & 0x800))
            {
                grenade->mode = weapon;
                CASRequestAction(actor->identity, 59);
                WeaponSubRound(actor);
                return;
            }
        }
        fire_mode = weapon_profile((32 * weapon) >> 5)->flags >> 8 & 7;
        if (fire_mode != 1 || !loaded)
            goto clear_burst;
        if ((sint32)player_fire.burst >= 3)
            goto clear_burst;
        player_fire.burst += 100;
        goto queue_shot;
    }
    if (event != 7)
        return;
    if (weapon - 19 < 2)
    {
        if (loaded && player_fire.trigger_ready && grenade_objects.actors[0]->flags[0])
        {
            fire_tick = scene_update_clock;
            player_fire.trigger_ready = 0;
            player_fire.fire_tick = fire_tick;
        }
        if (player_fire.streak)
            player_fire.streak = 0;
        return;
    }
    if (weapon == 21)
        return;
    if (weapon == 18 && player_aim.mode != 4)
    {
        CASRequestAction(actor->identity, 61);
        return;
    }
    if (weapon - 24 < 2)
    {
        UseLevelSpecificObject();
        return;
    }
    if (weapon == 23)
    {
        UseKey();
        return;
    }
    if (!player_aim.mode)
    {
        anim = actor->character_animation;
        anim_flags = anim->flags[0];
        if (!(anim_flags & 0x100))
        {
            CASRequestAction(actor->identity, 43);
            anim = actor->character_animation;
            player_fire.shot_phase = 1;
            if (anim->mode.kind == 8)
                PlayerShootCASAnimCB(actor->identity);
            return;
        }
        if ((anim_flags & 0x120) == 0x100 && !(anim->flags[1] & 0x10))
        {
            if (anim->mode.kind == 8)
                PlayerShootCASAnimCB(actor->identity);
            return;
        }
    }
    if (weapon == 14 && particle_system.taser.phase != 3)
    {
        WeaponTaser(actor, 1);
        return;
    }
    profile_idx = (weapon << 5) >> 5;
    weapon_flags = weapon_profile(profile_idx)->flags;
    if ((weapon_flags >> 8 & 7) - 1 < 2)
    {
        cas_kind = weapon_flags >> 3 & 7;
        if (cas_kind == 1)
            CASRequestAction(actor->identity, 59);
        else if (cas_kind == 2)
            CASRequestAction(actor->identity, 60);
    }
    damage_flags = weapon_profile(profile_idx)->damage_flags;
    if ((uint8)GameSysIsTime((sint32)player_fire.fire_tick, damage_flags >> 26 & 31))
    {
        fire_mode = weapon_profile(profile_idx)->flags >> 8 & 7;
        if (!fire_mode && player_fire.trigger_ready || fire_mode - 1 < 2)
        {
            fire_tick = scene_update_clock;
            player_fire.trigger_ready = 0;
            player_fire.fire_tick = fire_tick;
            if (loaded)
            {
                ANIMATION *model;
                uint32 colour;
                player_fire.burst += 1;
                WeaponSubRound(actor);
                flash_weapon = player_weapon_kind;
                model = actor->animation;
                colour = weapon_profile((32 * flash_weapon) >> 5)->colour;
                EGSAnimGunFlash2(model, 3, colour);
                if (player_aim.mode)
                    SniperShoot();
                else if (TargetShoot(actor, 1))
                {
                    sint16 target_id = actor->target->target_identity;
                    LEVEL_OBJECT_TABLE objects = level_object_table();
                    WEAPON_HIT_CALLBACK on_hit = weapon_callbacks.hit;
                    GAME_OBJECT *target = level_object_from(objects, target_id)->actor;
                    NPC_STATE *npc;
                    uint32 range;
                    sint16 reason;
                    sint16 sender;
                    sint16 receiver;
                    if (on_hit)
                        on_hit(target->identity, 0u);
                    npc = target->state;
                    if (npc)
                        range = (sint32)(sint16)npc->player_distance;
                    else
                    {
                        VEC3 pos;
                        ACTOR_MOVEMENT *motion;
                        pos.u[0] = target->animation->frame->world.t[0];
                        pos.u[1] = target->animation->frame->world.t[1];
                        pos.u[2] = target->animation->frame->world.t[2];
                        pos.u[1] = 0 - pos.u[1];
                        motion = actor->movement;
                        EGSGeometry_GetFuzzyDistancePoint2Point(&pos, &motion->translation.cur[0].xyz, &range);
                    }
                    reason = (sint16)GetMasterVolume((sint32)weapon);
                    sender = actor->identity;
                    receiver = target->identity;
                    if ((sint32)range < 961)
                        damage = weapon_profile(profile_idx)->damage_flags >> 6;
                    else
                        damage = ((uint16)(weapon_profile(profile_idx)->damage_flags >> 16));
                    DamageGOBJ(sender, sender, receiver, (sint16)(damage & 1023), reason);
                    player_fire.streak += 1;
                }
                else
                    player_fire.streak = 0;
                if (weapon - 19 >= 2)
                    WeaponDoFiredCallback((sint16)player_actor_index, (sint16)weapon);
            }
            else if ((sint32)player_fire.burst >= 101)
                player_fire.burst = 0;
            else if (reserve && actor->character_animation->mode.kind != 8)
                WeaponSubRound(actor);
            else
                SysPlaySong(1, 18, 0, 0);
        }
    }
    if (player_fire.burst - 101 < 2)
        goto queue_shot;
    if ((sint32)player_fire.burst >= 103)
        goto clear_burst;
    return;
queue_shot:
    actor_id = actor->identity;
    SysPostMessage(7, 4, actor_id, actor_id, 0, 0, 0, 0);
    return;
clear_burst:
    player_fire.burst = 0;
}

#include "psx.h"

static const WEAPON_PROFILE profiles[WEAPON_PROFILE_COUNT] = {
    {"",             0,  0,  0,  0,  0xFFFF0000, 0,    0,  0x000003CF, 0,  {0, 0},     0x00000000},
    {"GLOKSIL.GMD",  1,  15, 15, 5,  0xFE00580D, 480,  15, 0x10190C8A, 5,  {-39, -9},  0x00040608},
    {"GLOCK17.GMD",  0,  15, 15, 10, 0xFE01180D, 2400, 15, 0x30190C8A, 6,  {-23, -9},  0x00304050},
    {"",             0,  0,  0,  0,  0xFEFF0000, 0,    0,  0x000003CF, 0,  {0, 0},     0x00304050},
    {"COLT45.GMD",   2,  10, 10, 10, 0xFE02080D, 2400, 15, 0x204B2585, 7,  {-24, -8},  0x00304050},
    {"GLOCK18.GMD",  3,  33, 33, 33, 0x1F25120D, 2400, 15, 0x04190C85, 13, {-23, -9},  0x00304050},
    {"BERELLI.GMD",  4,  30, 5,  5,  0xFE0C0010, 2400, 17, 0x48964B1E, 9,  {-78, -15}, 0x00304050},
    {"ITHICA37.GMD", 5,  25, 5,  5,  0xFE0D0210, 2400, 17, 0x3C4B321E, 8,  {-78, -11}, 0x00304050},
    {"AK102.GMD",    6,  30, 30, 10, 0x262C1915, 2400, 16, 0x08190C80, 10, {-68, -8},  0x00304050},
    {"M16.GMD",      7,  30, 30, 15, 0x1F251915, 2400, 16, 0x08190C80, 11, {-83, -10}, 0x00304050},
    {"BIZON2.GMD",   8,  66, 66, 66, 0x1F25120D, 2400, 16, 0x082312C0, 14, {-59, -6},  0x00304050},
    {"MP5.GMD",      9,  32, 32, 8,  0x262C1A0D, 2400, 16, 0x08190C80, 12, {-36, -17}, 0x00304050},
    {"DRAGSVD.GMD",  11, 10, 10, 10, 0xFE004812, 480,  15, 0x505A16BC, 16, {-90, -9},  0x0010151A},
    {"SUPERG.GMD",   12, 10, 10, 10, 0xFE004812, 480,  15, 0x10190C8F, 17, {-67, -12}, 0x0010151A},
    {"TASER.GMD",    13, 1,  0,  0,  0xFE114008, 480,  16, 0x00001923, 21, {-25, -7},  0x00304050},
    {"FLAMEGDF.GMD", 0,  90, 90, 90, 0xFE121215, 2400, 16, 0x08320C80, 21, {-95, -17}, 0x00304050},
    {"GRENLAUN.GMD", 16, 15, 5,  1,  0xFE1C0008, 480,  17, 0x52589600, 20, {0, 0},     0x00304050},
    {"G3.GMD",       10, 20, 20, 20, 0x2D33190D, 2400, 16, 0x08190C80, 15, {-83, -10}, 0x00304050},
    {"FLASHLT.GMD",  19, 0,  0,  0,  0xFFFF0008, 0,    0,  0x00000028, 23, {-34, 0},   0x00000000},
    {"GRENADE.GMD",  14, 10, 5,  1,  0xFE0A0020, 480,  17, 0x3C009600, 18, {0, 0},     0x00304050},
    {"GRENADE.GMD",  15, 10, 5,  1,  0xFE0A4020, 480,  18, 0x3C009600, 19, {0, 0},     0x00304050},
    {"FLASHLT.GMD",  18, 0,  0,  0,  0xFFFF0008, 0,    0,  0x00000028, 22, {34, 0},    0x00000000},
    {"CHNGUN.GMD",   0,  90, 90, 90, 0x09FF0115, 2400, 16, 0x084B12C0, 21, {-95, -17}, 0x006080A0},
    {"KCARD.ZZZ",    20, 0,  0,  0,  0xFFFF0020, 0,    0,  0x00000028, 25, {34, 0},    0x00000000},
    {"C4.ZZZ",       21, 0,  0,  0,  0xFFFF0020, 0,    0,  0x00000028, 26, {34, 0},    0x00000000},
    {"ANTIGEN.ZZZ",  22, 0,  0,  0,  0xFFFF0020, 0,    0,  0x00000028, 27, {34, 0},    0x00000000},
};

const WEAPON_PROFILE *weapon_profile(uint32 kind)
{
    XASSERT(kind < WEAPON_PROFILE_COUNT);
    if (kind >= WEAPON_PROFILE_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: weapon profile index %u outside native catalogue\n", kind));
        abort();
    }
    return &profiles[kind];
}

static const uint8 next_kinds[WEAPON_PROFILE_COUNT] = {1, 4, 0, 0, 9, 10, 5, 6, 7, 11, 17, 8, 19, 12, 21, 0, 14, 13, 23, 20, 16, 18, 0, 24, 25, 1};

static const uint8 previous_kinds[WEAPON_PROFILE_COUNT] = {1, 25, 0, 0, 1, 6, 7, 8, 11, 4, 5, 9, 13, 17, 16, 0, 20, 10, 21, 12, 19, 14, 0, 18, 23, 24};

static uint32 next(uint32 kind)
{
    weapon_profile(kind);
    return next_kinds[kind];
}

static uint32 previous(uint32 kind)
{
    weapon_profile(kind);
    return previous_kinds[kind];
}

uint32 WeaponGetPreviousID(uint32 kind)
{
    uint32 candidate, equipped;
    FUNCTION_MARKER(0x800459F8, "SCUS_942.40");
    candidate = previous(kind);
    equipped = player_weapon_kind;
    while (candidate != equipped)
    {
        if (player_weapon_mask & player_weapon_bit(candidate))
            break;
        candidate = previous(candidate);
    }
    return candidate;
}

sint32 WeaponGetNextID(sint32 kind)
{
    uint32 candidate, equipped;
    FUNCTION_MARKER(0x80045A84, "SCUS_942.40");
    candidate = next(kind);
    equipped = player_weapon_kind;
    while (candidate != equipped)
    {
        if (player_weapon_mask & player_weapon_bit(candidate))
            break;
        candidate = next(candidate);
    }
    return (sint32)candidate;
}

sint32 GetMasterVolume(sint32 kind)
{
    FUNCTION_MARKER(0x80046A3C, "SCUS_942.40");
    return weapon_profile(((uint32)kind << 5) >> 5)->damage_effect;
}

#include "particle.h"
#include "geometry.h"
#include "psx_spu.h"

/* original __gedf2 adapter at SCUS_942.40:800ff1a4 */
static sint32 compare(uint32 lhs_lo, uint32 lhs_hi, uint32 rhs_lo, uint32 rhs_hi)
{
    uint64 lhs = (uint64)lhs_hi << 32 | lhs_lo;
    uint64 rhs = (uint64)rhs_hi << 32 | rhs_lo;
    return __ltdf2(psx_double_value(lhs), psx_double_value(rhs));
}

WEAPON_TASER_STATE weapon_taser = {.sound_handle = 0xFFFF, .elapsed_ticks = 0xFFFFFFFF};

static GAME_OBJECT *taser_actor(sint32 id)
{
    return level_object_at(id)->actor;
}

static sint32 taser_actor_class(sint32 id)
{
    uint32 idx = level_object_at(id)->definition_index;
    return ((sint16)(uint16)level_definition_read(idx).classification);
}

static uint32 taser_body_guarded(sint32 id)
{
    if (id == ((sint32)player_actor_index))
        return 1;
    return level_object_at(id)->flags & 0x4000;
}

static void taser_apply_initial_hit(sint32 id)
{
    sint16 sender = ((sint16)(uint16)player_actor_index);
    sint16 damage = (sint16)(weapon_profile(14)->damage_flags >> 6 & 0x3FF);
    DamageGOBJ(sender, sender, id, damage, 15);
}

static sint32 taser_camera_scale(uint32 range)
{
    sint32 scale = (sint32)(3 * range) / 4;
    if (scale < 17)
        return 16;
    return scale >= 129 ? 128 : scale;
}

static const VEC4 taser_camera_orientation = {
    .u = {0, 284, 0, 0}
};

void WeaponTaser(GAME_OBJECT *actor, uint8 enabled)
{
    uint32 release = 0;
    GAME_OBJECT *target = NULL;
    const VEC4 *point;
    TARGET_CONTROL *control;
    GAME_OBJECT *candidate, *player;
    WEAPON_TASER_CALLBACK on_taser;
    LEVEL_OBJECT_TABLE objects;
    uint32 aim_mode, hit_mask, bit, window_idx, i;
    VEC4 pos, target_pos;
    VEC3 dir, t;
    VEC4 rot;
    uint32 range, planar_range, ticks, next_ticks;
    VEC4 camera_pos = {0};
    CAMERA *camera;
    uint64 elapsed_bits;
    sint32 id, candidate_id, part, health, sound_id;
    uint32 restore_view, class_allowed, closeup;
    FUNCTION_MARKER(0x80046A74, "SCUS_942.40");
    if (!enabled)
    {
        weapon_taser.armed = (uint8)1;
        release = 1;
        goto release_target;
    }
    if (!particle_system.taser.phase && weapon_taser.armed)
    {
        aim_mode = player_aim.mode;
        weapon_taser.elapsed_ticks = 0xFFFFFFFF;
        weapon_taser.armed = (uint8)0;
        if (aim_mode && ((sint16)weapon_taser.target_identity) == -1)
        {
            point = SniperGetTarget(&candidate_id);
            JoystickDirInputDeactivate(-1, 0);
            if (candidate_id >= 0)
                target = taser_actor(candidate_id);
            if (!target)
                goto reject_candidate;
            if (taser_body_guarded(target->identity))
            {
                if (!(sniper_aim.hit_mask & 1) && sniper_aim.hit_mask & 0x6000)
                    goto reject_candidate;
            }
            if (target->character_animation->flags[0] & 0x400)
                goto reject_candidate;
            if (target->state && target->state->flags & 2)
                goto reject_candidate;
            if (candidate_id != 666 && taser_actor_class(candidate_id) == 2)
                goto reject_candidate;
            health = (sint16)target->parameters->health;
            if (health == 32767 || health <= 0)
                goto reject_candidate;
            hit_mask = sniper_aim.hit_mask;
            weapon_taser.target_identity = ((uint16)candidate_id);
            part = -1;
            for (bit = 0; bit < 15; ++bit)
            {
                if (hit_mask & 1)
                {
                    part = bit;
                    break;
                }
                hit_mask >>= 1;
            }
            ParticleTaserSetTarget(target, part);
            ParticleTaser(point);
            NPCDamagedByPC(((sint16)weapon_taser.target_identity));
            player = player_actor;
            on_taser = weapon_callbacks.taser;
            player->target->target_identity = (sint16)(uint16)candidate_id;
            if (on_taser)
                (void)on_taser(target->identity);
            goto candidate_hits;
        reject_candidate:
            weapon_taser.target_identity = (uint16)0xFFFF;
            ParticleTaser(point);
            if (candidate_id >= 0)
            {
                objects = level_object_table();
                candidate = level_object_from(objects, candidate_id)->actor;
                id = candidate->identity;
                if ((uint32)id == player_actor_index || level_object_from(objects, id)->flags & 0x4000)
                    DamageShowFlakJacketMsg((uint16)candidate_id);
            }
        candidate_hits:
            if (sniper_aim.window_count)
            {
                window_idx = 0;
                do
                {
                    id = sniper_aim.windows[window_idx]->identity;
                    if (id == 666 || taser_actor_class(id) != 109)
                        taser_apply_initial_hit(id);
                    ++window_idx;
                } while (window_idx < sniper_aim.window_count);
            }
        }
        else
        {
            control = actor->target;
            id = control->target_identity;
            if (id >= 0 && (sint16)control->probability > 0 && ((sint16)weapon_taser.target_identity) == -1)
            {
                objects = level_object_table();
                candidate = level_object_from(objects, id)->actor;
                if (candidate->runtime_flags[2] - 1u < 2 && (sint16)candidate->parameters->health > 0 && !(candidate->character_animation->flags[0] & 0x400))
                {
                    if (!candidate->state || !(candidate->state->flags & 2))
                    {
                        id = candidate->target->target_identity;
                        class_allowed = 1;
                        if (id >= 0 && id != 666)
                        {
                            uint32 idx = level_object_from(objects, id)->definition_index;
                            class_allowed = ((sint16)(uint16)level_definition_read(idx).classification) != 2;
                        }
                        if (id >= 0 && class_allowed)
                        {
                            id = candidate->identity;
                            if ((uint32)id == player_actor_index || level_object_from(objects, id)->flags & 0x4000)
                                DamageShowFlakJacketMsg((uint16)id);
                            else
                            {
                                on_taser = weapon_callbacks.taser;
                                target = candidate;
                                if (on_taser)
                                    (void)on_taser((sint16)id);
                            }
                        }
                    }
                }
            }
            if (target)
            {
                ParticleTaserSetTarget(target, -1);
                control = actor->target;
                weapon_taser.target_identity = target->identity;
                point = &control->hit_position;
            }
            else
            {
                control = actor->target;
                point = (control->flags & 2) ? &control->hit_position : &control->collision_position;
            }
            ParticleTaser(point);
            id = actor->target->secondary_identity;
            if (id >= 0 && (id == 666 || taser_actor_class(id) != 109))
                taser_apply_initial_hit(id);
        }
        SysPlaySong(1, 17, actor, 0);
        goto finish_update;
    }
    if (particle_system.taser.phase != 2)
        goto finish_update;
    id = ((sint16)weapon_taser.target_identity);
    if (id == -1)
        goto request_release;
    target = taser_actor(id);
    if (!target->state || !(target->state->flags & 0x200))
        goto request_release;
    if (((sint32)weapon_taser.elapsed_ticks) == -1)
    {
        if ((sint16)target->parameters->health > 0)
        {
            CASRequestAction(id, 81);
            NPCSoundGobj(1, ((sint16)weapon_taser.target_identity), NULL, 3200);
            weapon_taser.elapsed_ticks = 0;
        }
        goto finish_update;
    }
    if (player_aim.mode)
        JoystickDirInputDeactivate(-1, 0);
    else
    {
        id = ((sint16)weapon_taser.target_identity);
        rot.u[0] = taser_camera_orientation.u[0];
        rot.u[1] = taser_camera_orientation.u[1];
        rot.u[2] = taser_camera_orientation.u[2];
        rot.u[3] = taser_camera_orientation.u[3];
        target = taser_actor(id);
        closeup = target->character_animation->mode.kind == 2 || target->character_animation->flags[0] & 0x100000;
        point = &actor->movement->translation.cur[0];
        for (i = 0; i < 4; ++i)
        {
            pos.u[i] = point->u[i];
        }
        point = &target->movement->translation.cur[0];
        for (i = 0; i < 4; ++i)
        {
            target_pos.u[i] = point->u[i];
        }
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos.xyz, &target_pos.xyz, &planar_range);
        dir.v[0] = pos.u[0] - target_pos.u[0];
        dir.v[1] = pos.u[1] - target_pos.u[1];
        dir.v[2] = pos.u[2] - target_pos.u[2];
        GTEMath_VectorNormal(&dir, &dir);
        EGSGeometry_VectorRotateYXZ(&dir, &rot.xyz, &t);
        camera_pos.u[0] = EGSMathFIXMul(t.v[0], taser_camera_scale(planar_range));
        camera_pos.u[1] = EGSMathFIXMul(t.v[1], taser_camera_scale(planar_range));
        camera_pos.u[2] = EGSMathFIXMul(t.v[2], taser_camera_scale(planar_range));
        EGSGeometryINT_GetDistancePointToPoint(&pos.xyz, &target_pos.xyz, (sint32 *)&range);
        camera_pos.u[0] += pos.u[0];
        camera_pos.u[2] += pos.u[2];
        camera_pos.u[1] += pos.u[1] + 160;
        if (!(uint8)GameCameraCheckAction(10) && !(uint8)GameCameraCheckAction(5))
        {
            if ((sint32)range < 321 && randPSX() & 1 || (sint32)range < 481 && closeup)
                GameCameraSetModeInteraction(1, actor, &camera_pos, &camera_actor_position_event, 1);
            else
            {
                GameCameraSetModeTarget(1, target, actor, 1);
                if ((sint32)range < 321 || closeup)
                {
                    camera = &game_camera;
                    camera->property.copy_related = 1;
                    camera->property.value.u[0] = 156;
                    CameraAccessMoveInfo(camera, 1, 5, 1);
                }
            }
            view_at(0)->flags = (uint16)(view_at(0)->flags | 0x40);
        }
    }
    ticks = weapon_taser.elapsed_ticks;
    next_ticks = ticks + 1;
    elapsed_bits = psx_double_bits(__floatsidf(((sint32)ticks)));
    weapon_taser.elapsed_ticks = next_ticks;
    if (elapsed_bits != 0x403E000000000000ull)
    {
        if (psx_double_bits(__floatsidf(((sint32)next_ticks))) == 0x4046800000000000ull)
            taser_fade();
    }
    else
    {
        NPCPutFireOnNPCShow(((sint16)weapon_taser.target_identity));
        NPCSoundGobj(1, ((sint16)weapon_taser.target_identity), NULL, 16000);
        npc_voice(((sint16)weapon_taser.target_identity));
    }
    if (((sint16)weapon_taser.sound_handle) == -1)
    {
        sint32 sound = SysPlaySong(1, 25, taser_actor(((sint16)weapon_taser.target_identity)), 0);
        weapon_taser.sound_handle = ((uint16)sound);
    }
    AnimateGobjElectrocute(level_object_at((uint32)(sint32)((sint16)weapon_taser.target_identity))->actor);
    if (actor->target->previous_identity != ((sint16)weapon_taser.target_identity) || actor->target->flags & 2)
        goto finish_update;
request_release:
    release = 1;
finish_update:
    if (weapon_taser.armed)
        JoystickDirInputDeactivate(-1, 0);
release_target:
    if (!release)
        return;
    if (particle_system.taser.phase)
    {
        if (!player_aim.mode)
        {
            restore_view = (uint8)GameCameraCheckAction(10) || (uint8)GameCameraCheckAction(5);
            GameCameraSetModeInteraction(0, actor, NULL, &camera_actor_position_event, 1);
            GameCameraSetModeTarget(0, actor, 0, 1);
            if (restore_view)
                GameCameraRequestGetBehind();
            view_at(0)->flags = (uint16)(view_at(0)->flags & 0xFFBF);
        }
        ParticleTaserRetract();
        id = ((sint16)weapon_taser.target_identity);
        if (id != -1)
        {
            if ((sint16)taser_actor(id)->parameters->health > 0)
            {
                elapsed_bits = psx_double_bits(__floatsidf(((sint32)weapon_taser.elapsed_ticks)));
                if (compare((uint32)elapsed_bits, (uint32)(elapsed_bits >> 32), 0, 0x403E0000) < 0)
                    CASRequestAction(id, 83);
                else
                {
                    sint16 owner = actor->identity;
                    DamageGOBJ(owner, owner, id, 32767, 82);
                }
            }
            weapon_taser.target_identity = (uint16)0xFFFF;
        }
        JoystickDirInputDeactivate(0, 0);
        weapon_taser.elapsed_ticks = 0xFFFFFFFF;
    }
    sound_id = ((sint16)weapon_taser.sound_handle);
    if (sound_id != -1)
    {
        SysStopSong(1, sound_id);
        weapon_taser.sound_handle = (uint16)0xFFFF;
    }
}
