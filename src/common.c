#include "game.h"

#include "common.h"

#include "level.h"

#include "animation.h"
#include "render.h"
#include "player.h"
#include "particle.h"
#include "texture.h"

static uint32 iElectronicStopShockSnd(void)
{
    /* original occurrences
     * FULL.CATACOMB.OVL:0x80146FF8
     * FULL.CAVE.OVL:0x80147A94
     * FULL.MUSEUM.OVL:0x80146CF8
     * FULL.MUSEUM2.OVL:0x80146CA0
     */
    return SysStopSong(0, 12);
}

const LEVEL_COMPLETION_CALLBACK shock_completion = {LEVEL_COMPLETION_UNSIGNED, {.unsigned_call = iElectronicStopShockSnd}};

uint32 ParticleBreath(uint32 id)
{
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor;
    uint32 aim_mode, life;
    FRAME *part;
    ANIMATION *anim;
    VEC3 pos;
    PARTICLE_EFFECT *effect;
    PARTICLE *particle;
    uint32 depth;
    sint32 basis_x, basis_y, basis_z, idx;
    FUNCTION_MARKER(0x8014AB64, "FULL.BASEEXT.OVL");
    desc = level_object_at(id);
    actor = desc->actor;
    if (id == player_actor_index)
    {
        aim_mode = player_aim.mode;
        if (aim_mode)
            return aim_mode;
    }
    pos.u[0] = actor->animation->parts[0]->world.t[0];
    part = actor->animation->parts[0];
    pos.u[1] = 8u - actor->animation->parts[0]->world.t[1];
    pos.u[2] = part->world.t[2];
    basis_x = actor->animation->parts[0]->world.m[0][2];
    basis_y = actor->animation->parts[0]->world.m[1][2];
    basis_z = actor->animation->parts[0]->world.m[2][2];
    basis_y = -basis_y;
    ParticleInitLifeColorNoInfrared(8, 0x1E1E1E);
    particle_emitter.flags = 16;
    effect = iParticleExplosion(&pos, 1, 0, -1, 4095, 0);
    if (!effect)
        return 3;
    idx = effect->head;
    effect->scale = (uint8)3;
    anim = actor->animation;
    particle = &particle_system.particles[idx];
    depth = animation_render_depth(anim);
    effect->depth_bias = (uint8)depth;
    if (id == player_actor_index)
        effect->depth_bias = (uint8)(depth + 30);
    effect->parameter = (sint16)3;
    particle->step = (uint16)(common_texture_groups[COMMON_TEXTURE_BREATH].count - 1);
    particle->velocity.u[0] = -(basis_x / 1024);
    particle->velocity.u[1] = (0u - basis_y) << 2;
    particle->velocity.u[2] = -(basis_z / 1024);
    particle->position.u[0] = pos.u[0] + 4 * particle->velocity.u[0];
    particle->position.u[1] = pos.u[1];
    particle->position.u[2] = pos.u[2] + 4 * particle->velocity.u[2];
    life = (randPSX() & 7) + 12;
    particle->life = (sint16)life;
    particle->vertices[2].polar.extent.lifetime = (uint16)life;
    return EGSTextureSetSpriteTransparency(&particle->visual.sprite, 1);
}

typedef struct
{
    LIST_NODE nodes[LIST_NODE_COUNT];
    LIST_NODE *free_head;
    uint16 used_count;
} LIST_POOL;

static LIST_POOL pool;

static uint8 contains(const LIST_NODE *node)
{
    uintptr address = (uintptr)node;
    uintptr base = (uintptr)pool.nodes;
    return address >= base && address - base < sizeof(pool.nodes) && (address - base) % sizeof(LIST_NODE) == 0;
}

void EGSListInit(void)
{
    uint32 idx;
    FUNCTION_MARKER(0x800DE504, "SCUS_942.40");
    pool.used_count = 0;
    for (idx = 0; idx < LIST_NODE_COUNT; ++idx)
    {
        LIST_NODE *node = pool.nodes + idx;
        node->next = idx + 1 < LIST_NODE_COUNT ? node + 1 : NULL;
        node->prev = idx ? node - 1 : NULL;
        node->value = NULL;
    }
    pool.free_head = pool.nodes;
}

sint32 EGSListFind(LIST_NODE *const *head, const LIST_NODE *target, const void *value)
{
    const LIST_NODE *node;
    FUNCTION_MARKER(0x800DE5A0, "SCUS_942.40");
    if (!head)
        return 0;
    node = *head;
    while (node)
    {
        if (node == target || node->value == value)
            return 1;
        node = node->next;
    }
    return 0;
}

LIST_NODE *EGSListAdd(LIST_NODE **head, void *value)
{
    LIST_NODE *node, *next, *prev_head;
    FUNCTION_MARKER(0x800DE5E0, "SCUS_942.40");
    node = pool.free_head;
    if (!node || !head)
        return NULL;
    next = node->next;
    pool.free_head = next;
    /* authorized sf-native-list-pool-boundaries repair */
    if (next)
        next->prev = NULL;
    node->value = value;
    prev_head = *head;
    node->prev = NULL;
    node->next = prev_head;
    prev_head = *head;
    if (prev_head)
        prev_head->prev = node;
    *head = node;
    pool.used_count = (uint16)(pool.used_count + 1);
    return *head;
}

LIST_NODE *EGSListAddToEnd(LIST_NODE **head, LIST_NODE *after, void *value)
{
    LIST_NODE *node, *next, *front;
    FUNCTION_MARKER(0x800DE644, "SCUS_942.40");
    node = pool.free_head;
    if (!node || !head)
        return NULL;
    next = node->next;
    pool.free_head = next;
    /* authorized sf-native-list-pool-boundaries repair */
    if (next)
        next->prev = NULL;
    node->value = value;
    node->next = NULL;
    node->prev = NULL;
    front = *head;
    if (!front)
        *head = node;
    else
    {
        if (!after)
        {
            after = front;
            while (after->next)
            {
                after = after->next;
            }
        }
        after->next = node;
        node->prev = after;
    }
    pool.used_count = (uint16)(pool.used_count + 1);
    return *head;
}

uint32 list_remove(LIST_NODE **head, LIST_NODE *node, uint32 fallback)
{
    LIST_NODE *prev, *next, *free_head;
    uint32 used;
    if (!node)
        return fallback;
    if (!head || !*head)
        return 0;
    if (!contains(node))
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: list removal received a non-pool node\n"));
        abort();
    }
    prev = node->prev;
    next = node->next;
    if (prev)
        prev->next = next;
    else
        *head = next;
    if (next)
    {
        prev = node->prev;
        next->prev = prev;
    }
    free_head = pool.free_head;
    used = pool.used_count;
    pool.free_head = node;
    used -= 1;
    /* authorized sf-native-list-pool-boundaries repair */
    if (free_head)
        free_head->prev = node;
    node->prev = NULL;
    node->next = free_head;
    pool.used_count = (uint16)used;
    return used;
}

uint32 EGSListRemove(LIST_NODE **head, LIST_NODE *node)
{
    FUNCTION_MARKER(0x800DE6E0, "SCUS_942.40");
    return list_remove(head, node, 0);
}

void EGSListFlush(LIST_NODE **head)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x800DE784, "SCUS_942.40");
    if (!head)
        return;
    node = *head;
    while (node)
    {
        LIST_NODE *next = node->next;
        EGSListRemove(head, node);
        node = next;
    }
    *head = NULL;
}

__declspec(noreturn) void _break(uint32 code, uint32 subcode)
{
    DEBUG_OUTPUT(fprintf(stderr, "Guest BREAK exception %u,%u\n", code, subcode));
    abort();
}

void arithmetic_fault(uint32 entry, uint32 site)
{
    /* missing original arithmetic exception service */
    DEBUG_OUTPUT(fprintf(stderr, "Missing arithmetic exception adapter at %08X in %08X\n", site, entry));
    abort();
}
