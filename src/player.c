#include "game.h"

#include "player.h"

#include "level.h"
#include "object.h"
#include "camera.h"

#include "events.h"

static void voice_unschedule(void);

PLAYER_ACTIONS player_actions;

/* action defaults from MAIN 0x8010BCC0, 0x8010BD98 and 0x8010BE70 */
static const PLAYER_ACTION action_templates[3][9] = {
    {{61, 13, 1, 0, 0, 0}, {34, 0, 1, 0, 0, 0}, {3, 66, 1, 0, 0, 0}, {67, 68, 0, 0, 0, 0}, {67, 68, 0, 0, 0, 0}, {95, 0, 1, 0, 0, 0}, {10, 11, 1, 3, 0, 0}, {21, 22, 0, 0, 0, 0}, {52, 0, 0, 0, 0, 0}},
    {{0, 13, 1, 0, 0, 0},  {34, 0, 1, 0, 0, 0}, {3, 66, 1, 0, 0, 0}, {67, 68, 0, 0, 0, 0}, {67, 68, 0, 0, 0, 0}, {95, 0, 1, 0, 0, 0}, {10, 11, 1, 0, 0, 0}, {21, 22, 0, 0, 0, 0}, {52, 0, 1, 0, 7, 0}},
    {{0, 13, 1, 0, 0, 0},  {0, 0, 0, 0, 0, 0},  {3, 66, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0},   {0, 0, 0, 0, 0, 0},   {0, 0, 0, 0, 0, 0},  {10, 11, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0},   {0, 0, 1, 0, 0, 0} },
};

static void use_align(GAME_OBJECT *player, GAME_OBJECT *subject, CAMERA_EVENT *event, sint32 camera_id);

static sint32 player_actions_clear_unused(sint32 mode)
{
    FUNCTION_MARKER(0x80034734, "SCUS_942.40");
    if (mode < 0 || mode >= 8)
        abort();
    for (uint32 idx = 9; idx < 16; ++idx)
    {
        PLAYER_ACTION *action = &player_actions.actions[16u * mode + idx];
        action->press_event = 0;
        action->release_event = 0;
        action->edge_only = 0;
        action->press_delay = 0;
        action->release_delay = 0;
    }
    return 0;
}

static void player_actions_apply_template(uint32 mode, uint32 tpl)
{
    for (uint32 idx = 0; idx < 9; ++idx)
    {
        uint32 binding = controller_bindings[idx];
        if (binding >= 9)
            abort();
        player_actions.actions[16 * mode + idx] = action_templates[tpl][binding];
    }
}

sint32 player_actions_build_mode0(void)
{
    FUNCTION_MARKER(0x8003477C, "SCUS_942.40");
    player_actions_apply_template(0, 0);
    return player_actions_clear_unused(0);
}

uint32 player_actions_copy_mode1(void)
{
    FUNCTION_MARKER(0x80034810, "SCUS_942.40");
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        player_actions.actions[16 + idx] = player_actions.actions[idx];
    }
    return 0;
}

sint32 player_actions_copy_mode3(void)
{
    FUNCTION_MARKER(0x80034870, "SCUS_942.40");
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        player_actions.actions[48 + idx] = player_actions.actions[idx];
    }
    return 0;
}

sint32 player_actions_build_mode2(void)
{
    FUNCTION_MARKER(0x800348D0, "SCUS_942.40");
    player_actions_apply_template(2, 1);
    return player_actions_clear_unused(2);
}

uint32 player_actions_build_mode6(void)
{
    FUNCTION_MARKER(0x80034964, "SCUS_942.40");
    player_actions_apply_template(6, 2);
    return player_actions_clear_unused(6);
}

sint32 player_actions_copy_mode7(void)
{
    FUNCTION_MARKER(0x800349F8, "SCUS_942.40");
    for (uint32 idx = 0; idx < 16; ++idx)
    {
        player_actions.actions[112 + idx] = player_actions.actions[idx];
    }
    return 0;
}

static void iJoystickRelTimerCB(PLAYER_ACTION *action)
{
    FUNCTION_MARKER(0x800346D0, "SCUS_942.40");
    uint32 actor_idx = player_input.actor_idx;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    sint16 delay = action->release_delay;
    GAME_OBJECT *actor = level_object_from(objects, actor_idx)->actor;
    if (delay > 0)
    {
        CASRequestAction(actor->identity, action->release_event);
    }
}

const TIMER_CALLBACK iJoystickRelTimerCB_timer = {.kind = TIMER_CALLBACK_PLAYER_ACTION, .function.player_action = iJoystickRelTimerCB};

static COLLISION_GRAB_REQUEST player_edge_grabs[14] = {
    {.requested_part = 2, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 3, 0u - 3u, 0}}, .align_edge = 1, .edge_facing = 1},
    {.requested_part = 7, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 12, 0, 0}}, .align_edge = 1},
    {.requested_part = 1, .duration = -1, .constrain_edge = 1},
    {.requested_part = 2, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 0u - 4u, 0u - 3u, 0}}, .align_edge = 1, .edge_facing = 1},
    {.requested_part = 10, .duration = -1, .constrain_edge = 1, .edge_facing = 2},
    {.requested_part = 4, .duration = -1, .constrain_edge = 1},
    {.requested_part = 7, .duration = -1, .constrain_edge = 1},
    {.requested_part = 2, .duration = -1, .constrain_edge = 1, .align_edge = 1},
    {.requested_part = 2, .duration = -1, .constrain_edge = 1},
    {.requested_part = 8, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 0u - 4u, 6, 0}}, .align_edge = 1, .edge_facing = 1},
    {.requested_part = 8, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 0u - 4u, 6, 0}}, .align_edge = 1, .edge_facing = 1},
    {.requested_part = 2, .duration = -1, .constrain_edge = 1},
    {.requested_part = 2, .retain_part = 1, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 0u - 4u, 6, 0}}, .align_edge = 1, .edge_facing = 1},
    {.requested_part = 2, .duration = -1, .constrain_edge = 1, .edge_offset = {.u = {0, 0u - 4u, 6, 0}}, .align_edge = 1, .edge_facing = 1},
};

void actor_grab_edge(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80024C8C, "SCUS_942.40");
    if (actor)
    {
        if (actor->movement && actor->movement->collision)
            collision_grab_edge_begin(actor, &player_edge_grabs[13]);
    }
}

void PlayerEdgeGrabCASAnimCB(sint16 identity, uint32 event, uint32 variant)
{
    FUNCTION_MARKER(0x80024CD8, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, identity)->actor;
    COLLISION_GRAB_REQUEST *grab;
    if (event - 25 >= 70)
        return;
    switch (event)
    {
        case 25u:
            grab = &player_edge_grabs[0];
            break;
        case 26u:
            grab = &player_edge_grabs[3];
            break;
        case 27u:
        case 94u:
            grab = &player_edge_grabs[4];
            break;
        case 28u:
        case 31u:
            grab = &player_edge_grabs[12];
            break;
        case 29u:
        case 30u:
            if (actor->character_animation->mode.kind != 8)
                return;
            SysPlaySong(0, 36, actor, NULL);
            grab = event == 29 ? &player_edge_grabs[8] : &player_edge_grabs[10];
            break;
        default:
            return;
    }
    collision_grab_edge_begin(actor, grab + variant);
}

sint32 PlayerClimbDownCAS(sint16 identity)
{
    FUNCTION_MARKER(0x80024E84, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, identity)->actor;
    VEC3 dir;
    uint32 *pitch_ret;
    sint32 yaw;
    dir.u[0] = actor->animation->frame->world.m[0][2];
    dir.u[1] = actor->animation->frame->world.m[1][2];
    dir.u[2] = actor->animation->frame->world.m[2][2];
    dir.u[0] = 0 - dir.u[0];
    dir.u[2] = 0 - dir.u[2];
    pitch_ret = &actor->movement->rotation.next[0].u[0];
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&dir, pitch_ret);
    yaw = ratan2((sint32)dir.u[0], (sint32)dir.u[2]);
    actor->movement->rotation.next[0].u[1] = yaw;
    actor->movement->rotation.next[0].u[2] = 0;
    CollisionGobjReleaseModeGrabCAS(identity);
    return CASRequestAction(identity, 32);
}

void PlayerUseCAS(sint32 actor_id, sint32 event)
{
    sint16 identity = (sint16)actor_id;
    sint32 action, target_id, linked_id, interaction, classification;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor, *target;
    uint32 handled, finish, queued_voice, edge_found, message, definition;
    FUNCTION_MARKER(0x80025204, "SCUS_942.40");
    actor = level_object_at(identity)->actor;
    handled = 0;
    finish = 0;
    switch (event)
    {
        case 34:
            if (!(actor->character_animation->flags[0] & 0x200) && !particle_system.taser.phase)
            {
                queued_voice = SysSoundIsXAQueued() & 255;
                if (queued_voice && !(actor->movement->flags & 0x100))
                {
                    voice_unschedule();
                    LevelRemoveContactMeiXingMsgForRadio();
                    GameSysSetLetterBoxMode(1);
                    JoystickDeactivate();
                    CASRequestAction(identity, 35);
                    CASRequestAction(identity, 92);
                    handled = 1;
                }
                else
                {
                    action = -1;
                    interaction = player_interaction.event;
                    switch (interaction)
                    {
                        case 20:
                        case 21:
                        case 24:
                            if (!(actor->character_animation->flags[0] & 0x100000) && actor->character_animation->mode.kind != 2)
                                action = interaction == 20 ? 47 : interaction == 21 ? 50 : 48;
                            break;
                        case 22:
                        case 23:
                            if ((uint8)PickupObjectIsNotMaxed(player_interaction.target))
                            {
                                action = 36;
                                if (interaction == 23)
                                {
                                    if (!(actor->character_animation->flags[0] & 0x100000) && actor->character_animation->mode.kind != 2)
                                        action = 65;
                                }
                            }
                            break;
                        case 35:
                            CASRequestAction(identity, 35);
                            target_id = player_interaction.target;
                            if (target_id != -1)
                                SysPostMessage((uint8)player_interaction.event, 4, identity, target_id, 0, 0, 0, 0);
                            handled = 1;
                            break;
                        case 36:
                            action = 64;
                            break;
                    }
                    if (action >= 0)
                    {
                        CASRequestAction(identity, action);
                        handled = 1;
                        finish = 1;
                    }
                }
            }
            if (!handled && player_aim.mode - 2 >= 2)
            {
                CASRequestAction(identity, 35);
                if (!particle_system.taser.phase)
                {
                    edge_found = (uint8)FriendlyGobjGetFoundEdge(actor, 5, 0);
                    if (!edge_found)
                        edge_found = (uint8)FriendlyGobjGetFoundEdge(actor, 6, 0);
                    if (!edge_found)
                        edge_found = (uint8)FriendlyGobjGetFoundEdge(actor, 7, 0);
                    if (edge_found && !player_aim.mode)
                        CASRequestAction(identity, 23);
                    else
                    {
                        if (actor->movement->character->mode == 5)
                            CASRequestAction(identity, 5);
                        CASRequestAction(identity, 79);
                    }
                }
            }
            else if (player_aim.mode)
                CASRequestAction(identity, 35);
            break;
        case 35:
            finish = 1;
            break;
        case 36:
        case 65:
            finish = 1;
            if ((uint8)PickupObjectTake(1))
            {
                pickup_play_sound_and_schedule(event);
            }
            CASRequestAction(identity, 35);
            break;
        case 47:
        case 50:
        case 64:
            message = player_interaction.event;
            finish = 1;
            if (message)
            {
                target_id = player_interaction.target;
                if (target_id != -1)
                    SysPostMessage(message & 255, 4, identity, target_id, 0, 0, 0, 0);
            }
            CASRequestAction(identity, 35);
            break;
        case 49:
            finish = 1;
            CASRequestAction(identity, 35);
            break;
        default:
            CASRequestAction(identity, 35);
            break;
    }
    if (!finish || identity < 0)
        return;
    if (identity != (sint32)player_input.actor_idx)
        return;
    if (event == 34)
    {
        target_id = player_interaction.target;
        if (target_id != -1)
        {
            objects = level_object_table();
            target = level_object_from(objects, target_id)->actor;
            linked_id = target->mode;
            if (linked_id == -1)
            {
                if (target->runtime_flags[2] != 2)
                    goto end_target;
                linked_id = ObjectInvisibleMatchToRefID(target->identity, 119);
            }
            else
            {
                if (linked_id == 666)
                    goto end_target;
                definition = level_object_from(objects, linked_id)->definition_index;
                classification = ((sint16)(uint16)level_definition_read(definition).classification);
                if (classification == 34)
                {
                    ObjectTeleportPlayer((sint16)linked_id, (target->runtime_flags[2] == 9 ? -1 : -2));
                    linked_id = level_object_at(linked_id)->reference_id;
                }
                if (linked_id == 666)
                    goto end_target;
                definition = level_object_at(linked_id)->definition_index;
                if (((sint16)(uint16)level_definition_read(definition).classification) != 119)
                    goto end_target;
            }
            use_align(actor, target, &camera_door_event, linked_id);
        end_target:
            JoystickDirInputDeactivate(0xFFFFFFFF, 0);
            return;
        }
    }
    JoystickDirInputDeactivate(0, 0);
    if ((uint8)GameCameraCheckAction(4))
        GameCameraRequestGetBehind();
    GameCameraSetModeFixed(0, 0, NULL, &camera_door_event, 1);
}

static void iWeaponShootCB(void)
{
    FUNCTION_MARKER(0x80025C04, "SCUS_942.40");
    uint32 player_idx = player_actor_index;
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, player_idx)->actor;
    if (actor->character_animation->flags[0] & 0x100)
    {
        CASRequestAction(actor->identity, 70);
        if (player_fire.shot_phase == 2)
        {
            sint16 identity = actor->identity;
            uint32 weapon;
            if ((uint32)identity == player_actor_index)
                weapon = player_weapon_kind;
            else
            {
                objects = level_object_table();
                weapon = (uint8)level_object_from(objects, identity)->flags;
            }
            if (weapon != 14)
                CASRequestAction(actor->identity, 21);
        }
    }
    player_fire.shot_phase = 0;
}

sint32 PlayerShootCASAnimCB(sint16 identity)
{
    FUNCTION_MARKER(0x80025D04, "SCUS_942.40");
    uint32 player_idx = player_actor_index;
    GAME_OBJECT *actor;
    sint32 ticks = 20;
    sint32 phase;
    if ((uint32)identity != player_idx)
        return (sint32)player_idx;
    actor = level_object_at(identity)->actor;
    if (actor->character_animation->flags[0] & 2)
        ticks = 5;
    else if (!(actor->character_animation->flags[0] & 4) && actor->character_animation->flags[0] & 8)
        ticks = 10;
    if (actor->character_animation->flags[0] & 0x100000)
        ticks += 3;
    if (player_fire.shot_phase == 1)
    {
        EGSDisplayQueueInterrupt(&iWeaponShootCB_timer, ticks, 0);
        phase = 2;
    }
    else if (!player_fire.shot_phase)
    {
        EGSDisplayQueueInterrupt(&iWeaponShootCB_timer, ticks, 0);
        phase = 3;
    }
    else
        return 1;
    player_fire.shot_phase = (uint8)phase;
    return phase;
}

sint32 PlayerReloadCAS(sint16 identity, sint32 event)
{
    FUNCTION_MARKER(0x80027AB8, "SCUS_942.40");
    LEVEL_OBJECT_TABLE objects = level_object_table();
    GAME_OBJECT *actor = level_object_from(objects, identity)->actor;
    sint16 actor_id = actor->identity;
    uint32 weapon;
    sint32 special_reload;
    uint8 reloaded;
    if ((uint32)actor_id == player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        LEVEL_OBJECT_DESCRIPTOR *desc = level_object_from(objects, actor_id);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            uint32 weapon_flags = desc->flags & 0x3000;
            weapon = weapon_flags == 0x1000 ? 19 : weapon_flags == 0x2000 ? 20 : 0;
        }
    }
    if (event == 100)
        return WeaponPlayReloadSndCASAnimCB(identity, 100, 1);
    if (player_aim.mode - 2 < 2)
        return 16;
    special_reload = weapon == 16 || weapon - 6 < 2;
    reloaded = (uint8)WeaponReload((sint32)weapon);
    if (!reloaded && !special_reload)
        return 0;
    if (actor->movement->character->mode == 5)
        CASRequestAction(actor->identity, 5);
    return CASRequestAction(actor->identity, special_reload ? 85 : 62);
}

const TIMER_CALLBACK iWeaponShootCB_timer = {.kind = TIMER_CALLBACK_VOID, .function.void_function = iWeaponShootCB};

static void voice_unschedule(void)
{
    FUNCTION_MARKER(0x8006CA48, "SCUS_942.40");
    EGSDisplayQueueInterrupt(&voice_dequeue_timer, 0, 0);
}

static void use_align(GAME_OBJECT *player, GAME_OBJECT *subject, CAMERA_EVENT *event, sint32 camera_id)
{
    FUNCTION_MARKER(0x80024FFC, "SCUS_942.40");
    VEC3 pos;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *cur_target;
    sint16 target_id;
    if (camera_id != -1 && camera_id != 666)
    {
        uint32 definition;
        LEVEL_DEFINITION_TABLE definitions;
        objects = level_object_table();
        definition = level_object_from(objects, camera_id)->definition_index;
        definitions = level_definition_table();
        if (((sint16)(uint16)level_definition_read_from(definitions, definition).classification) == 119)
        {
            desc = level_object_from(objects, (uint32)(sint32)(sint16)camera_id);
            pos.u[0] = desc->frame.world.t[0];
            pos.u[1] = desc->frame.world.t[1];
            pos.u[2] = desc->frame.world.t[2];
            camera_set_fixed_xyz(1, 0, &pos, event, 1);
        }
    }
    target_id = player_interaction.target;
    objects = level_object_table();
    cur_target = level_object_from(objects, target_id)->actor;
    if (!cur_target || !cur_target->animation)
    {
        target_id = player_interaction.target;
        objects = level_object_table();
        desc = level_object_from(objects, target_id);
        pos.u[0] = desc->frame.world.t[0];
        pos.u[1] = desc->frame.world.t[1];
        pos.u[2] = desc->frame.world.t[2];
    }
    else
    {
        pos.u[0] = subject->animation->frame->world.t[0];
        pos.u[1] = subject->animation->frame->world.t[1];
        pos.u[2] = subject->animation->frame->world.t[2];
        pos.u[1] = 0 - pos.u[1];
    }
    if (subject->runtime_flags[2] == 9)
        return;
    movement_teleport_toward(player, NULL, &pos, 0);
}

uint32 PlayerOpenDoorCASAnimCB(sint16 identity, uint32 event)
{
    FUNCTION_MARKER(0x80024F94, "SCUS_942.40");
    uint16 message;
    sint16 target;
    if (event != 48)
        return 48;
    message = player_interaction.event;
    if (!message)
        return 0xFFFFFFFF;
    target = player_interaction.target;
    if (target == -1)
        return 0xFFFFFFFF;
    return SysPostMessage((uint8)message, 4, identity, target, 0, 0, 0, 0);
}

#include "text.h"

PLAYER_DEMO player_demo = {.cursor = 0xFFFFFFFF, .window = 0xFF};
const uint32 player_demo_levels[PLAYER_DEMO_LEVEL_COUNT] = {
    3,
    18,
};
static const char player_demo_text[] = "DEMO";

sint32 demo_blink(void)
{
    FUNCTION_MARKER(0x80014B3C, "SCUS_942.40");
    uint16 marker;
    uint8 r, g, b;
    if ((uint32)player_demo.active == 0)
        return 0;
    if (player_demo.window == 255)
    {
        sint32 window_code = TextAddWindow(-20, -90, 50, 45);
        player_demo.window = window_code;
        TextSpriteInitialize(player_demo.glyphs, PLAYER_DEMO_INDICATOR_GLYPHS);
        marker = TextAddString(player_demo.window, player_demo_text, -1, (TEXT_GLYPH_BUFFER){player_demo.glyphs, PLAYER_DEMO_INDICATOR_GLYPHS});
        player_demo.marker = marker;
        r = 255;
        g = 96;
        b = 160;
    }
    else
    {
        uint32 phase = game_update_clock & 7;
        if (phase != 0)
            return phase;
        if (player_demo.visible != 0)
        {
            uint32 text_code;
            marker = player_demo.marker;
            player_demo.visible = 0;
            text_code = TextReplaceString(marker, "");
            player_demo.marker = text_code;
            return text_code;
        }
        marker = TextReplaceString(player_demo.marker, player_demo_text);
        player_demo.marker = marker;
        r = randPSX() % 255;
        g = randPSX() % 255;
        b = randPSX() % 255;
        marker = player_demo.marker;
    }
    TextSetStringIntensity(marker, r, g, b);
    player_demo.visible = 1;
    return 1;
}

sint32 demo_hide(void)
{
    uint8 window;
    FUNCTION_MARKER(0x80014CF0, "SCUS_942.40");
    window = player_demo.window;
    if (window != 255)
    {
        TextRemoveWindow(window);
        player_demo.window = 255;
    }
    return 255;
}

void player_demo_clear(void)
{
    player_demo.frame_count = 0;
}

void player_demo_load(const char *filename)
{
    uint8 wire[4096];
    uint32 bytes = 0;
    player_demo_clear();
    if (!file_load_buffer(filename, wire, sizeof(wire), &bytes))
        return;
    if (bytes > sizeof(wire))
        abort();
    for (uint32 idx = 0; idx < bytes / 6; ++idx)
    {
        const uint8 *src = wire + idx * 6;
        PLAYER_DEMO_FRAME *frame = &player_demo.frames[idx];
        frame->axis[0] = (sint8)src[0];
        frame->axis[1] = (sint8)src[1];
        frame->axis[2] = (sint8)src[2];
        frame->buttons = (uint16)(src[4] | (uint32)src[5] << 8);
        if (frame->buttons == 0xFFFF)
        {
            player_demo.frame_count = idx + 1;
            return;
        }
    }
    DEBUG_OUTPUT(fprintf(stderr, "SF: demo data has no complete end marker\n"));
    abort();
}

const PLAYER_DEMO_FRAME *player_demo_frame(uint32 cursor)
{
    if (cursor >= player_demo.frame_count)
        abort();
    return &player_demo.frames[cursor];
}

#include "collision.h"
#include "geometry.h"
#include "movie.h"
#include "runtime.h"

#include "interface.h"

#include "mission.h"

static void player_input_update_strafe_class(void);
static void player_input_clear_dir_action(void);
static void player_input_update_retreat(void);
static void player_input_update_actor_motion(void);
static void player_input_update_camera(void);
static void player_input_update_actor_dir(void);

static void player_input_camera_vectors(VEC3 *move, VEC3 *dir, uint8 mode)
{
    FUNCTION_MARKER(0x80035F4C, "SCUS_942.40");
    CAMERA *camera;
    uint32 idx, z_product;
    VEC3 terms[2];
    sint32 coeffs[9], tilt;
    VEC3 basis[2];
    uint16 coefficient;
    if (mode == 1 && (uint32)move->v[0] == 0 && (uint32)move->v[2] == 0)
    {
        {
            dir->v[0] = 0;
        }
        {
            dir->v[1] = 0;
        }
        {
            dir->v[2] = 0;
        }
        return;
    }
    if (mode == 0 && (uint32)dir->v[0] == 0 && (uint32)dir->v[2] == 0)
    {
        {
            move->v[0] = 0;
        }
        {
            move->v[1] = 0;
        }
        {
            move->v[2] = 0;
        }
        return;
    }
    camera = &game_camera;
    for (idx = 0; idx < 9; ++idx)
    {
        coefficient = camera->view->frame->world.m[idx / 3][idx % 3];
        if ((idx & 1) != 0)
            coefficient = (uint16)-coefficient;
        coeffs[idx] = (sint16)coefficient;
    }
    basis[0].v[0] = coeffs[0];
    basis[0].v[1] = 0;
    basis[0].v[2] = coeffs[6];
    basis[1].v[0] = coeffs[2];
    basis[1].v[1] = 0;
    basis[1].v[2] = coeffs[8];
    tilt = coeffs[3];
    if (tilt < 0)
        tilt = -tilt;
    if (tilt < 2896)
    {
        basis[1].v[0] = -coeffs[6];
        basis[1].v[2] = coeffs[0];
    }
    else
    {
        basis[0].v[0] = coeffs[8];
        basis[0].v[2] = -coeffs[2];
    }
    if (mode == 1)
    {
        terms[0].u[0] = EGSMathFIXMul(basis[0].v[0], move->v[0]);
        terms[0].u[1] = EGSMathFIXMul(basis[0].v[1], move->v[0]);
        terms[0].u[2] = EGSMathFIXMul(basis[0].v[2], move->v[0]);
        terms[1].u[0] = EGSMathFIXMul(basis[1].v[0], move->v[2]);
        terms[1].u[1] = EGSMathFIXMul(basis[1].v[1], move->v[2]);
        terms[1].u[2] = EGSMathFIXMul(basis[1].v[2], move->v[2]);
        {
            dir->v[0] = terms[0].u[0] + terms[1].u[0];
        }
        {
            dir->v[1] = terms[0].u[1] + terms[1].u[1];
        }
        {
            dir->v[2] = terms[0].u[2] + terms[1].u[2];
        }
    }
    else
    {
        terms[0].u[0] = EGSMathFIXMul(dir->v[0], basis[0].v[0]);
        terms[0].u[1] = EGSMathFIXMul(dir->v[1], basis[0].v[1]);
        terms[0].u[2] = EGSMathFIXMul(dir->v[2], basis[0].v[2]);
        {
            move->v[0] = terms[0].u[0] + terms[0].u[1] + terms[0].u[2];
        }
        {
            move->v[1] = 0;
        }
        terms[1].u[0] = EGSMathFIXMul(dir->v[0], basis[1].v[0]);
        terms[1].u[1] = EGSMathFIXMul(dir->v[1], basis[1].v[1]);
        z_product = EGSMathFIXMul(dir->v[2], basis[1].v[2]);
        {
            move->v[2] = terms[1].u[0] + terms[1].u[1] + z_product;
        }
    }
}

/* original control vectors at 80011440..8001148f */
static const uint32 input_camera_component_mask[4] = {1, 1, 1, 0};
const VEC4 player_input_zero_vector = {
    .u = {0, 0, 0, 0}
};
static const VEC4 input_camera_channel6_offset = {
    .u = {0xFFFFFF56, 0, 0, 0}
};
static const VEC4 input_camera_channel0_offset = {
    .u = {2048, 0, 2048, 0}
};
static const VEC4 input_camera_channel3_scale = {
    .u = {3072, 4096, 3072, 0}
};

PLAYER_INPUT_STATE player_input = {.actor_idx = 0, .sources = {[3] = {.z_routes = 32}}};

void JoystickActivate(void)
{
    FUNCTION_MARKER(0x800354FC, "SCUS_942.40");
    player_input.disabled = (uint8)0;
}

void player_input_block_pause(sint8 blocked)
{
    FUNCTION_MARKER(0x8003558C, "SCUS_942.40");
    player_input.pause_blocked = blocked;
}

void JoystickDirInputDeactivate(uint32 ticks, sint8 until_neutral)
{
    FUNCTION_MARKER(0x8003550C, "SCUS_942.40");
    player_input.block_ticks = ticks;
    player_input.until_neutral = until_neutral;
}

static sint32 JoystickIsDirInputDeactivated(void)
{
    FUNCTION_MARKER(0x80035524, "SCUS_942.40");
    if (player_input.block_ticks != 0 || player_input.until_neutral == 1 || player_input.mode == 5 || player_input.mode == 7)
        return 1;
    return player_input.disabled == 1;
}

sint32 GameSysJoystickSetMode(sint32 mode)
{
    FUNCTION_MARKER(0x8003545C, "SCUS_942.40");
    uint32 prev = player_input.mode;
    if (mode < 0 || mode >= 8 || prev >= 8)
        abort();
    PLAYER_ACTION *src = &player_actions.actions[16 * prev];
    player_input.mode = mode;
    player_actions.active = &player_actions.actions[16u * mode];
    for (uint32 bit = 0; bit < 16; ++bit)
    {
        player_actions.active[bit].press_ticks = src[bit].press_ticks;
    }
    return (sint32)prev;
}

sint32 GameSysJoystickGetMode(void)
{
    FUNCTION_MARKER(0x800354D8, "SCUS_942.40");
    return (sint32)player_input.mode;
}

sint32 JoystickDeactivate(void)
{
    FUNCTION_MARKER(0x800354E8, "SCUS_942.40");
    player_input.disabled = (uint8)1;
    return 1;
}

static void player_input_update_strafe(const CONTROLLER_RECORD *pad)
{
    uint32 prev_strafe0, prev_strafe1;
    FUNCTION_MARKER(0x800357CC, "SCUS_942.40");
    prev_strafe0 = player_input.strafe_held[0];
    prev_strafe1 = player_input.strafe_held[1];
    if (((sint32)interface_weapon_select.ticks) >= 0)
    {
        player_input.strafe_held[0] = 0;
        player_input.strafe_held[1] = 0;
    }
    else
    {
        player_input.strafe_held[0] = controller_button_mask(pad, player_input.inverse_buttons[4]) != 0;
        player_input.strafe_held[1] = controller_button_mask(pad, player_input.inverse_buttons[3]) != 0;
    }
    if (player_input.strafe_held[0] != 0)
    {
        if (player_input.strafe_held[1] == 0 || prev_strafe0 == 0)
        {
            player_input.strafe_mode = 1;
            return;
        }
        if (prev_strafe1 != 0)
            return;
        player_input.strafe_mode = 2;
        return;
    }
    if (player_input.strafe_held[1] != 0)
        player_input.strafe_mode = 2;
    else
        player_input.strafe_mode = 0;
    return;
}

static void player_input_update_weapon_select(void)
{
    CONTROLLER_RECORD *pad;
    uint32 prev_pressed, next_pressed, idx, active;
    sint32 step;
    FUNCTION_MARKER(0x80039410, "SCUS_942.40");
    EGSDeviceControllerRead(&pad, 0);
    step = 0;
    if ((uint32)player_input.weapon_prev_buttons != (uint32)pad->buttons)
    {
        prev_pressed = controller_button_mask(pad, player_input.inverse_buttons[3]);
        next_pressed = controller_button_mask(pad, player_input.inverse_buttons[4]);
        if ((uint8)prev_pressed != 0)
        {
            if ((uint8)next_pressed == 0)
                step = -1;
        }
        else if ((uint8)next_pressed != 0)
            step = 1;
        player_input.weapon_prev_buttons = pad->buttons;
    }
    for (idx = 0; idx < 9; ++idx)
    {
        if (controller_bindings[idx] == 8)
            break;
    }
    active = 0;
    if (idx < 9 && controller_button_mask(pad, idx) != 0 && controller_button_mask(pad, 11) == 0 && pad->status != 255)
        active = 1;
    InterfaceWeaponSelect(active, step);
    return;
}

typedef struct
{
    uint32 x, z;
} PLAYER_INPUT_ROUTE;

static const uint8 player_input_source_kind[4] = {0, 1, 1, 2};

static const PLAYER_INPUT_ROUTE player_input_routes[5][4] = {
    {{0, 0}, {15, 13}, {1, 1}, {15, 13}},
    {{0, 0}, {6, 5},   {1, 1}, {6, 5}  },
    {{0, 0}, {1, 1},   {1, 1}, {1, 1}  },
    {{0, 0}, {9, 9},   {1, 1}, {9, 9}  },
    {{2, 2}, {2, 2},   {0, 0}, {0, 0}  },
};

static void player_input_shape_vector(const VECTOR *stick, sint8 analog, VEC4 *shaped)
{
    VEC4 sample;
    uint32 gain, axis;
    sint32 mag, divisor, axis_mag;
    VEC3 quotients;
    FUNCTION_MARKER(0x800358DC, "SCUS_942.40");
    if ((uint8)analog == 0)
    {
        shaped->u[1] = 0;
        if (stick->vx != 0 && stick->vz != 0)
        {
            shaped->u[0] = (stick->vx > 0 ? 2896 : -2896);
            axis_mag = 2896;
        }
        else
        {
            if (stick->vx > 0)
                shaped->u[0] = 4096;
            else
                shaped->u[0] = stick->vx >> 31 & 0xFFFFF000;
            axis_mag = 4096;
        }
        if (stick->vz > 0)
        {
            shaped->u[2] = axis_mag;
            return;
        }
        shaped->u[2] = (uint32)(stick->vz >> 31) & (uint32)-axis_mag;
        return;
    }
    sample.u[0] = stick->vx;
    sample.u[1] = stick->vy;
    sample.u[2] = stick->vz;
    sample.u[3] = stick->pad;
    shaped->u[0] = sample.u[0];
    shaped->u[1] = sample.u[1];
    shaped->u[2] = sample.u[2];
    shaped->u[3] = sample.u[3];
    shaped->u[1] = 0;
    EGSMath_VectorModulus(&shaped->xyz, &mag);
    if (mag < 56)
    {
        shaped->u[0] = 0;
        shaped->u[1] = 0;
        shaped->u[2] = 0;
        return;
    }
    if (mag >= 127)
    {
        VEC3 n = {
            .v = {(sint32)shaped->u[0], (sint32)shaped->u[1], (sint32)shaped->u[2]}
        };
        GTEMath_VectorNormal(&n, &n);
        for (axis = 0; axis < 3; ++axis)
        {
            shaped->u[axis] = n.v[axis];
        }
        return;
    }
    gain = mag - 55;
    /* length 56..126 gives a positive denominator, excluding both MIPS div traps */
    divisor = 72 * mag;
    for (axis = 0; axis < 3; ++axis)
    {
        shaped->u[axis] = (shaped->u[axis] << 12) * gain;
        quotients.v[axis] = (sint32)shaped->u[axis] / divisor;
    }
    shaped->u[0] = quotients.v[0];
    shaped->u[1] = quotients.v[1];
    shaped->u[2] = quotients.v[2];
    return;
}

static void player_input_filter_sources(void)
{
    uint32 idx, next_ticks;
    PLAYER_INPUT_SOURCE *src;
    FUNCTION_MARKER(0x80035B24, "SCUS_942.40");
    if ((uint32)player_input.until_neutral == 1)
    {
        player_input.until_neutral = 0;
        for (idx = 0; idx < 4; ++idx)
        {
            src = &player_input.sources[idx];
            if (src->vec.u[0] != 0 || src->vec.u[1] != 0 || src->vec.u[2] != 0)
            {
                player_input.until_neutral = 1;
                break;
            }
        }
    }
    if ((uint8)JoystickIsDirInputDeactivated() != 0)
    {
        for (idx = 0; idx < 4; ++idx)
        {
            src = &player_input.sources[idx];
            src->vec.u[0] = 0;
            src->vec.u[1] = 0;
            src->vec.u[2] = 0;
        }
        player_input.strafe_mode = 0;
    }
    next_ticks = player_input.block_ticks - 1;
    if ((sint32)player_input.block_ticks > 0)
        player_input.block_ticks = next_ticks;
    return;
}

static void player_input_route_sources(void)
{
    uint32 route_idx, idx;
    sint32 camera_mode;
    FUNCTION_MARKER(0x80035C04, "SCUS_942.40");
    camera_mode = GameCameraGetAction();
    switch (camera_mode)
    {
        case 1:
        case 4:
            route_idx = 2;
            break;
        case 2:
            route_idx = 3;
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            route_idx = 4;
            break;
        default:
            route_idx = player_input.strafe_mode != 0;
            break;
    }
    for (idx = 0; idx < 4; ++idx)
    {
        PLAYER_INPUT_SOURCE *src = &player_input.sources[idx];
        const PLAYER_INPUT_ROUTE *route = &player_input_routes[route_idx][player_input_source_kind[idx]];
        if ((src->x_routes & 32) == 0)
            src->x_routes = route->x;
        if ((src->z_routes & 32) == 0)
            src->z_routes = route->z;
    }
    return;
}

static void player_input_update(const CONTROLLER_RECORD *pad)
{
    uint32 modifier_bit = player_input.inverse_buttons[0];
    uint32 src_idx, vec_idx, axis, route_x, route_z, paired, strafe_mode;
    PLAYER_INPUT_SOURCE *src;
    PLAYER_INPUT_VECTOR *vec;
    FUNCTION_MARKER(0x80038AB4, "SCUS_942.40");
    player_input.modifier_held = controller_button_mask(pad, modifier_bit) != 0;
    player_input_update_strafe(pad);
    for (vec_idx = 0; vec_idx < 4; ++vec_idx)
    {
        vec = &player_input.vectors[vec_idx];
        vec->raw.v[0] = vec->raw.v[1] = vec->raw.v[2] = 0;
        vec->src[1] = -1;
        vec->src[0] = -1;
    }
    player_input_shape_vector(&pad->digital, 0, &player_input.sources[2].vec);
    strafe_mode = player_input.strafe_mode;
    player_input.sources[3].vec.u[0] = strafe_mode == 1 ? 4096 : strafe_mode == 2 ? (uint32)-4096 : 0;
    player_input.sources[3].vec.u[1] = 0;
    player_input.sources[3].vec.u[2] = 0;
    if (pad->analog)
    {
        player_input_shape_vector(&pad->left_stick, 1, &player_input.sources[1].vec);
        player_input_shape_vector(&pad->right_stick, 1, &player_input.sources[0].vec);
    }
    else
    {
        player_input.sources[1].vec.u[0] = 0;
        player_input.sources[1].vec.u[1] = 0;
        player_input.sources[1].vec.u[2] = 0;
        player_input.sources[0].vec.u[0] = 0;
        player_input.sources[0].vec.u[1] = 0;
        player_input.sources[0].vec.u[2] = 0;
    }
    player_input_filter_sources();
    player_input_route_sources();
    for (src_idx = 0; src_idx < 4; ++src_idx)
    {
        src = &player_input.sources[src_idx];
        for (vec_idx = 0; vec_idx < 4; ++vec_idx)
        {
            vec = &player_input.vectors[vec_idx];
            route_x = src->x_routes & 1u << vec_idx;
            route_z = src->z_routes & 1u << vec_idx;
            paired = route_x && route_z && (src->vec.u[0] || src->vec.u[2]);
            if (paired || route_x && src->vec.u[0])
            {
                vec->src[0] = src_idx;
                vec->raw.v[0] = src->vec.u[0];
            }
            if (paired || route_z && src->vec.u[2])
            {
                vec->src[1] = src_idx;
                vec->raw.v[2] = src->vec.u[2];
            }
        }
    }
    for (vec_idx = 0; vec_idx < 4; ++vec_idx)
    {
        VEC3 raw;
        vec = &player_input.vectors[vec_idx];
        for (axis = 0; axis < 3; ++axis)
        {
            raw.u[axis] = vec->raw.v[axis];
        }
        EGSMath_VectorModulus(&raw, &vec->mag);
        if (vec->mag != 0)
        {
            VEC3 dir = {
                .v = {vec->raw.v[0], vec->raw.v[1], vec->raw.v[2]}
            };
            GTEMath_VectorNormal(&dir, &dir);
            for (axis = 0; axis < 3; ++axis)
            {
                vec->dir.v[axis] = dir.v[axis];
            }
        }
        else
            vec->dir.v[0] = vec->dir.v[1] = vec->dir.v[2] = 0;
        if (vec->mag >= 4097)
            for (axis = 0; axis < 4; ++axis)
            {
                vec->raw.v[axis] = vec->dir.v[axis];
            }
    }
    player_input_update_strafe_class();
    player_input_clear_dir_action();
    player_input_update_retreat();
    player_input_update_actor_motion();
    player_input_update_camera();
    player_input_update_actor_dir();
}

static sint32 input_camera_scale_units(sint32 scale)
{
    sint32 product = (uint32)scale << 2;
    if (product < 0)
        return (sint32)(0u - ((sint32)(0u - product) >> 12));
    return product >> 12;
}

static sint32 input_camera_request_units(sint32 value)
{
    sint32 mag = value < 0 ? (sint32)(0u - value) : value;
    if (mag < 4097)
        return value > 0 ? 1 : value >> 31;
    if (value < 0)
        return (sint32)(0u - (mag >> 12));
    return value >> 12;
}

static uint32 input_camera_scaled_component(uint32 value, uint32 multiplier)
{
    sint32 product;
    if ((sint32)value <= 0)
        return value;
    product = value * multiplier;
    if (product < 0)
        return 0u - ((sint32)(0u - product) >> 12);
    return product >> 12;
}

static void mask_copy(uint32 dst[4], const uint32 src[4])
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static sint32 input_camera_heading(bool reverse)
{
    sint32 x, z;
    if (reverse)
    {
        z = player_input.vectors[2].dir.v[2];
        x = player_input.vectors[2].dir.v[0];
        z = 0u - z;
    }
    else
    {
        x = player_input.vectors[2].dir.v[0];
        z = player_input.vectors[2].dir.v[2];
    }
    return ratan2(x, z);
}

static sint32 input_camera_motion_scale(sint32 scale, bool retain_scale)
{
    sint32 units, angle;
    bool reverse, analog_input = true;
    if (player_input.strafe_class)
    {
        units = input_camera_scale_units(scale);
        angle = input_camera_heading(false);
        if (angle < 0)
            angle = 0u - input_camera_heading(false);
        else
            angle = input_camera_heading(false);
        if (angle >= 1025)
            return (sint32)((uint32)(units / 4) << 12);
        angle = input_camera_heading(false);
        if (angle < 0)
            angle = 0u - input_camera_heading(false);
        else
            angle = input_camera_heading(false);
        return (sint32)((uint32)(((sint32)((uint32)units * (uint32)angle)) / 4096) << 12);
    }
    if (retain_scale)
        return scale;
    if (player_input.vectors[2].src[0] != 1)
    {
        analog_input = player_input.vectors[2].src[1] == 1 || player_input.vectors[2].src[0] == 0 || player_input.vectors[2].src[1] == 0;
    }
    reverse = player_input.retreat_mode >= 2;
    if (analog_input)
    {
        angle = input_camera_heading(reverse);
        if (reverse ? (sint32)(0u - angle) >= 0 : angle < 0)
            angle = 0u - input_camera_heading(reverse);
        else
            angle = input_camera_heading(reverse);
        if ((sint32)(angle - 284u) <= 0)
            return 0;
        units = input_camera_scale_units(scale);
        angle = input_camera_heading(reverse);
        if (reverse ? (sint32)(0u - angle) >= 0 : angle < 0)
            angle = 0u - input_camera_heading(reverse);
        else
            angle = input_camera_heading(reverse);
        angle -= 284u;
        return (sint32)((uint32)(((sint32)((uint32)units * (uint32)angle)) / 2960) << 12);
    }
    units = input_camera_scale_units(scale);
    angle = input_camera_heading(reverse);
    if (reverse ? (sint32)(0u - angle) < 0 : angle >= 0)
        angle = input_camera_heading(reverse);
    else
        angle = 0u - input_camera_heading(reverse);
    return (sint32)((uint32)(((sint32)((uint32)units * (uint32)angle)) / 4096) << 12);
}

static sint32 input_motion_fixed_units(uint32 value)
{
    if ((sint32)value < 0)
        return (sint32)(0u - ((sint32)(0 - value) >> 12));
    return (sint32)value >> 12;
}

static sint32 input_motion_wrap_angle(uint32 angle)
{
    if ((sint32)angle >= 2049)
        return (sint32)(angle - 4096);
    if ((sint32)angle < -2048)
        return (sint32)(angle + 4096);
    return (sint32)angle;
}

static uint32 input_actor_motion_mode(GAME_OBJECT *actor)
{
    return actor->movement->character->mode;
}

static void input_set_facing(CHARACTER_MOVEMENT *motion, const VEC4 *dir)
{
    motion->facing.u[0] = dir->u[0];
    motion->facing.u[1] = dir->u[1];
    motion->facing.u[2] = dir->u[2];
    motion->facing.u[3] = dir->u[3];
}

static void player_input_update_strafe_class(void)
{
    uint32 actor_idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 prev;
    uint32 src_idx;
    PLAYER_INPUT_SOURCE *src;
    uint32 has_input, keep_strafe;
    FUNCTION_MARKER(0x80035D58, "SCUS_942.40");
    actor_idx = player_input.actor_idx;
    objects = level_object_table();
    prev = player_input.strafe_class;
    actor = level_object_from(objects, actor_idx)->actor;
    player_input.prev_strafe_class = prev;
    if ((uint32)actor->character_animation->mode.kind == 8)
    {
        player_input.strafe_class = 0;
        return;
    }
    has_input = 0;
    for (src_idx = 0; src_idx < 4; ++src_idx)
    {
        src = &player_input.sources[src_idx];
        /* bit clearing affects unused local copies, not these captured words */
        if (src_idx != 3 && (src->x_routes != 0 || src->z_routes != 0) && (src->vec.u[0] != 0 || src->vec.u[1] != 0 || src->vec.u[2] != 0))
        {
            has_input = 1;
            break;
        }
    }
    if (player_input.strafe_mode != 0)
    {
        if (has_input != 0)
        {
            player_input.strafe_class = 1;
            return;
        }
        player_input.strafe_class = (player_input.strafe_mode == 2 ? 2 : 3);
        return;
    }
    if (has_input != 0)
    {
        player_input.strafe_class = 0;
        return;
    }
    keep_strafe = actor->character_animation->mode.kind - 1u < 2;
    if (keep_strafe != 0)
        keep_strafe = player_input.strafe_class - 2 < 2;
    if (keep_strafe == 0)
        player_input.strafe_class = 0;
    return;
}

static void player_input_clear_dir_action(void)
{
    FUNCTION_MARKER(0x80035F44, "SCUS_942.40");
    player_input.dir_action = 0;
}

static void player_input_update_retreat(void)
{
    FUNCTION_MARKER(0x80038098, "SCUS_942.40");
    uint32 actor_idx = player_input.actor_idx;
    uint32 prev_mode = player_input.retreat_mode;
    GAME_OBJECT *actor = level_object_at(actor_idx)->actor;
    VEC4 dir;
    uint32 next_mode = 0;
    sint32 next_countdown;
    dir.v[0] = (uint32)player_input.vectors[3].dir.v[0];
    dir.v[1] = (uint32)player_input.vectors[3].dir.v[1];
    dir.v[2] = (uint32)player_input.vectors[3].dir.v[2];
    dir.v[3] = (uint32)player_input.vectors[3].dir.v[3];
    /* retain original descriptor reads whose flag is unused */
    (void)actor->movement->character->mode;
    if (player_input.retreat_mode >= 2 && player_input.dir_action == 3)
    {
        next_mode = prev_mode == 5 ? 5 : 4;
        goto publish;
    }
    if (!(actor->character_animation->mode.kind - 1u < 2))
        goto publish;
    if (!((uint8)GameCameraCheckAction(0)))
        goto publish;
    if ((sint32)player_input.strafe_class)
        goto publish;
    if (dir.v[0] || dir.v[1] || dir.v[2])
    {
        if (prev_mode < 2)
        {
            if (dir.v[2] >= -2633)
                goto publish;
        }
        else
        {
            if (dir.v[2] > 2633)
                goto publish;
        }
        if (prev_mode == 1)
        {
            player_input.turn_countdown = ((uint32)-1);
            next_mode = 2;
        }
        else if (prev_mode == 2)
        {
            sint32 countdown = (uint32)player_input.turn_countdown;
            double ticks = __floatsidf(countdown);
            sint32 turn_pending = ticks > -3.0;
            next_countdown = countdown - 1u;
            if (turn_pending > 0)
            {
                player_input.turn_countdown = ((uint32)next_countdown);
                next_mode = 2;
            }
            else
                next_mode = 4;
        }
        else
        {
            next_mode = prev_mode == 4 ? 4 : 5;
        }
    }
    else
    {
        next_mode = prev_mode == 2 ? 3 : 1;
    }
publish:
    player_input.prev_retreat_mode = prev_mode;
    player_input.retreat_mode = next_mode;
    return;
}

static void player_input_update_actor_motion(void)
{
    uint32 actor_idx, prev_mode, move_mode;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *body;
    CHARACTER_MOVEMENT *motion;
    uint32 abs_z, default_view, axis, turn_blocked, mode_blocked;
    CHARACTER_ANIMATION *anim;
    VEC4 dir;
    VEC3 forward, spin, angle;
    VEC4 relative;
    sint32 dot_x, dot_y, dot;
    SVECTOR rot;
    MATRIX matrix;
    FUNCTION_MARKER(0x800362C4, "SCUS_942.40");
    actor_idx = player_input.actor_idx;
    for (axis = 0; axis < 4; ++axis)
    {
        dir.v[axis] = player_input_zero_vector.u[axis];
    }
    actor = level_object_at(actor_idx)->actor;
    if (!actor)
        return;
    body = actor->movement;
    if (!body)
        return;
    motion = body->character;
    if (!motion)
        return;
    prev_mode = motion->mode;
    spin.v[0] = input_motion_fixed_units(body->rotation.next[1].u[0]);
    spin.v[1] = input_motion_fixed_units(actor->movement->rotation.next[1].u[1]);
    spin.v[2] = input_motion_fixed_units(actor->movement->rotation.next[1].u[2]);
    for (axis = 0; axis < 3; ++axis)
    {
        angle.v[axis] = input_motion_wrap_angle(actor->movement->rotation.next[0].u[axis] + spin.v[axis]);
    }
    rot.vx = (sint16)(0u - angle.v[0]);
    rot.vy = (sint16)angle.v[1];
    rot.vz = (sint16)(0u - angle.v[2]);
    rot.pad = 0;
    RotMatrixYXZ(&rot, &matrix);
    matrix.m[0][1] = (sint16) - ((uint16)matrix.m[0][1]);
    matrix.m[1][2] = (sint16) - ((uint16)matrix.m[1][2]);
    matrix.m[1][0] = (sint16) - ((uint16)matrix.m[1][0]);
    matrix.m[2][1] = (sint16) - ((uint16)matrix.m[2][1]);
    forward.v[0] = matrix.m[0][2];
    forward.v[1] = matrix.m[1][2];
    forward.v[2] = matrix.m[2][2];
    default_view = GameCameraCheckAction(0);
    if (((uint8)JoystickIsDirInputDeactivated()))
    {
        dir.v[0] = dir.v[1] = dir.v[2] = 0;
        MovementGobjRegisterCharacterMovement(actor, &dir, 5);
        /* define only the originally unproduced stopped-motion word */
        motion->relative_move.u[0] = 0;
        motion->relative_move.u[1] = 0;
        motion->relative_move.u[2] = 0;
        motion->relative_move.u[3] = 0;
        CASRequestAction(actor->identity, 4);
        return;
    }
    for (axis = 0; axis < 4; ++axis)
    {
        relative.v[axis] = player_input.vectors[0].dir.v[axis];
    }
    if (player_input.vectors[0].dir.v[0] || player_input.vectors[0].dir.v[1] || player_input.vectors[0].dir.v[2])
    {
        player_input_camera_vectors(&relative.xyz, &dir.xyz, 1);
    }
    else
    {
        dir.v[0] = dir.v[1] = dir.v[2] = 0;
    }
    move_mode = 5;
    if (player_input.dir_action == 3 || player_input.dir_action == 4 && !relative.v[0] && !relative.v[1] && !relative.v[2])
    {
        if (prev_mode == 5 || prev_mode - 8 < 2)
        {
            dir.v[0] = dir.v[1] = dir.v[2] = 0;
            relative.v[0] = relative.v[1] = relative.v[2] = 0;
        }
        else
        {
            dir.v[0] = actor->animation->frame->world.m[0][2];
            dir.v[1] = actor->animation->frame->world.m[1][2];
            dir.v[2] = actor->animation->frame->world.m[2][2];
            dir.v[1] = -dir.v[1];
            player_input_camera_vectors(&relative.xyz, &dir.xyz, 0);
        }
        move_mode = prev_mode;
        goto publish;
    }
    if ((uint8)GameCameraCheckAction(8))
        goto publish;
    if (actor->movement->collision->mode == 1 && actor->character_animation->mode.kind != 8)
        goto publish;
    if ((uint32)actor->character_animation->mode.kind == 4 || (uint32)actor->character_animation->mode.kind == 10 || (uint32)actor->character_animation->mode.kind == 12 || !dir.v[0] && !dir.v[1] && !dir.v[2])
        goto publish;
    if ((uint32)actor->character_animation->mode.kind == 8)
    {
        abs_z = relative.v[2];
        if ((sint32)abs_z < 0)
            abs_z = 0 - abs_z;
        move_mode = (sint32)abs_z < 3850 ? 6 : 5;
        goto publish;
    }
    if (actor->character_animation->mode.kind - 1u >= 2 && (uint32)actor->character_animation->mode.kind != 9)
        goto publish;
    dot_x = EGSMathFIXMul(forward.v[0], dir.v[0]);
    dot_y = EGSMathFIXMul(forward.v[1], dir.v[1]);
    dot = (uint32)dot_x + (uint32)dot_y + (uint32)EGSMathFIXMul(forward.v[2], dir.v[2]);
    if (player_input.retreat_mode >= 2)
        dot = 0u - dot;
    turn_blocked = dot < 3548;
    if (prev_mode == 5 || prev_mode - 8 < 2)
    {
        if ((uint8)default_view)
        {
            if (player_input.strafe_class)
                goto select_mode;
            turn_blocked = relative.v[2] + 2633u < 0x1493;
        }
        if (turn_blocked)
            goto publish;
    }
select_mode:
    if (player_input.prev_retreat_mode >= 2)
    {
        if (player_input.retreat_mode < 2)
            goto publish;
    }
    else if (player_input.retreat_mode >= 2)
        goto publish;
    move_mode = player_input.retreat_mode < 2 ? 7 : 6;
publish:
    mode_blocked = move_mode == 6 && player_input.retreat_mode < 2;
    if (!mode_blocked && move_mode == 7)
    {
        anim = actor->character_animation;
        mode_blocked = anim->mode.kind == 2;
        if (!mode_blocked)
            mode_blocked = (anim->flags[0] & 0x100000) != 0;
    }
    if (mode_blocked && actor->movement->flags & 8)
        move_mode = 5;
    MovementGobjRegisterCharacterMovement(actor, &dir, (sint32)move_mode);
    CASRequestAction(actor->identity, 4);
    motion->relative_move.u[0] = relative.v[0];
    motion->relative_move.u[1] = relative.v[1];
    motion->relative_move.u[2] = relative.v[2];
    motion->relative_move.u[3] = relative.v[3];
    if (move_mode == 7)
        player_input.move_mode_ticks = 10;
    else
    {
        player_input.move_mode_ticks = ((sint32)player_input.move_mode_ticks > 0 ? (sint32)player_input.move_mode_ticks - 1u : 0);
    }
    return;
}

static void player_input_update_camera(void)
{
    uint32 actor_idx;
    LEVEL_OBJECT_TABLE objects;
    CAMERA *camera;
    GAME_OBJECT *actor;
    sint32 motion_mode;
    sint32 lock_eligible;
    uint8 smooth_turn;
    uint8 view_controls;
    bool default_view;
    sint32 lens_neg;
    sint32 lens_pos;
    CAMERA *zoom_camera;
    sint32 held_ticks;
    const VEC3 *aim;
    sint32 camera_z;
    CAMERA *pan_camera;
    CAMERA *mask_camera;
    sint32 base_rate;
    CHARACTER_ANIMATION *base_anim;
    CHARACTER_ANIMATION *input_anim;
    sint32 input_z_mag;
    bool within_z_limit;
    bool no_analog;
    bool use_base_accel;
    bool use_smoothing;
    bool yaw_positive;
    sint32 input_mag;
    sint32 yaw_input;
    sint32 yaw_rate;
    CAMERA *acceleration_camera;
    sint32 base_damp;
    sint32 base_accel;
    sint32 response_mode;
    sint32 boost_mode;
    sint32 boost_allowed;
    sint32 forward_dot_x;
    sint32 forward_dot_y;
    sint32 side_dot_x;
    sint32 side_dot_y;
    sint32 next_forward;
    sint32 next_reverse;
    sint32 next_side;
    sint32 pitch_step;
    sint32 yaw_step;
    sint32 mask_w;
    CONTROLLER_RECORD *pad;
    VEC4 view_angles;
    VEC4 look_offset;
    VEC4 dir;
    sint32 projection;
    VEC4 aim_position;
    VEC4 rate;
    sint32 target_rate;
    sint32 accel_rate, accel_step;
    sint32 damp_rate, damp_step;
    VEC3 side;
    VEC3 longitudinal;
    VEC3 lateral;
    sint32 forward_rate;
    sint32 side_rate;
    FUNCTION_MARKER(0x80036A1C, "SCUS_942.40");
    actor_idx = player_input.actor_idx;
    objects = level_object_table();
    actor = level_object_from(objects, actor_idx)->actor;
    mask_w = player_input_zero_vector.u[3];
    motion_mode = actor->movement->character->mode;
    if (motion_mode == 5 || (lock_eligible = 0, motion_mode - 8u < 2))
        lock_eligible = 1;
    smooth_turn = 0;
    if (!lock_eligible)
        goto check_camera_mode;
    view_controls = 0;
    if ((actor->character_animation->flags[0] >> 1 & 1) != 0)
    {
        smooth_turn = 1;
    check_camera_mode:
        view_controls = 0;
    }
    if ((uint8)GameCameraCheckAction(6) || (uint8)GameCameraCheckAction(7) || (uint8)GameCameraCheckAction(8) || (uint8)GameCameraCheckAction(9))
        view_controls = 1;
    default_view = (uint8)GameCameraCheckAction(0) != 0;
    if (player_aim.mode - 2 >= 2)
    {
        player_input.lens_step = 0;
        goto update_look_offset;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (controller_button_mask(pad, ((sint32)player_input.inverse_buttons[1])) != 0)
    {
        lens_neg = player_input.lens_step - 45u;
        if (player_input.lens_step <= 0)
        {
            if (lens_neg < -45)
                lens_neg = -45;
            player_input.lens_step = ((uint32)lens_neg);
            goto publish_lens;
        }
    }
    else
    {
        if (controller_button_mask(pad, ((sint32)player_input.inverse_buttons[5])) != 0)
        {
            if (player_input.lens_step >= 0)
            {
                lens_pos = 45;
                if ((sint32)(player_input.lens_step + 45u) < 46)
                    lens_pos = player_input.lens_step + 45u;
                player_input.lens_step = ((uint32)lens_pos);
                goto publish_lens;
            }
        }
    }
    player_input.lens_step = 0;
publish_lens:
    camera = SniperGetCam();
    camera->property.value.u[0] = player_input.lens_step;
    camera = SniperGetCam();
    camera->property.copy_related = 1;
    CameraAccessMoveInfo(SniperGetCam(), 3, 8, 1);
    CameraAccessFrameInfo(&game_camera, 0, 0, 4);
    camera = &game_camera;
    view_angles = camera->property.value;
    zoom_camera = SniperGetCam();
    if (zoom_camera->channels[8].format)
    {
        projection = zoom_camera->channels[8].input.pos.u[0];
        (void)zoom_camera->channels[8].input.pos.u[3];
        (void)zoom_camera->channels[8].input.pos.u[2];
    }
    else
    {
        projection = zoom_camera->channels[8].input.pos.u[0];
    }
    InterfaceSetSniperDoodads(view_angles.v[0], view_angles.v[1], projection);
update_look_offset:
    if ((uint8)GameCameraCheckAction(6) || (uint8)GameCameraCheckAction(7) || (uint8)GameCameraCheckAction(8))
    {
        look_offset = player_input_zero_vector;
        held_ticks = player_input.look_ticks;
        if (held_ticks < 0)
            held_ticks = 0u - held_ticks;
        aim = 0;
        if ((uint32)held_ticks >= 0x14)
        {
            LOSGetGobjLOSTestPoint(actor, &aim_position.xyz);
            VEC3 pos;
            camera = &game_camera;
            pos.v[0] = camera->view->frame->world.t[0];
            pos.v[1] = camera->view->frame->world.t[1];
            aim = &aim_position.xyz;
            camera_z = camera->view->frame->world.t[2];
            pos.v[1] = 0u - pos.v[1];
            aim_position.u[0] = pos.v[0];
            pos.v[2] = camera_z;
            aim_position.u[2] = camera_z;
        }
        LOSOverride(aim);
        if ((sint32)player_input.strafe_mode == 1)
        {
            look_offset.v[0] = 128;
            if (player_input.look_ticks > 0)
            {
                if (player_input.look_ticks < 20)
                    player_input.look_ticks += 1u;
            }
            else
            {
                player_input.look_ticks = 1;
            }
        }
        else if ((sint32)player_input.strafe_mode == 2)
        {
            look_offset.v[0] = -128;
            if (player_input.look_ticks < 0)
            {
                if (player_input.look_ticks >= -19)
                    player_input.look_ticks -= 1u;
            }
            else
            {
                player_input.look_ticks = 0xFFFFFFFF;
            }
        }
        else
        {
            look_offset.v[0] = 0;
            player_input.look_ticks = 0;
        }
        pan_camera = &game_camera;
        pan_camera->property.value = look_offset;
        mask_camera = &game_camera;
        mask_camera->property.axis_enabled[0] = 1;
        mask_camera->property.axis_enabled[1] = 0;
        mask_camera->property.axis_enabled[2] = 0;
        mask_camera->property.axis_enabled[3] = mask_w;
        game_camera.property.copy_related = 0;
        CameraAccessMoveInfo(&game_camera, 1, 1, 1);
    }
    else
    {
        player_input.look_ticks = 0;
        LOSOverride(NULL);
    }
    if (player_aim.mode - 2 < 2 || player_aim.mode == 4)
    {
        base_rate = 184320;
        target_rate = 184320;
    speed_selected:;
        goto scale_speed;
    }
    if (view_controls)
    {
        GameCameraCheckAction(9);
    use_base_rate:
        base_rate = 311296;
        goto apply_motion_speed;
    }
    if (!default_view)
        goto use_base_rate;
    base_anim = actor->character_animation;
    base_rate = 311296;
    if (base_anim->mode.kind != 10)
    {
        if ((base_anim->flags[0] & 0x8000) == 0 && base_anim->mode.kind != 12 && base_anim->mode.kind != 7 && (base_anim->flags[0] & 0x2000) == 0 && base_anim->mode.kind != 4 && (base_anim->flags[0] & 0x1000) == 0)
            base_rate = 466944;
    }
apply_motion_speed:;
    target_rate = base_rate;
    if (!player_input.vectors[2].dir.v[0] && !player_input.vectors[2].dir.v[1])
    {
        if (!player_input.vectors[2].dir.v[2])
            goto scale_speed;
    }
    input_anim = actor->character_animation;
    if (input_anim->mode.kind != 10)
    {
        if ((input_anim->flags[0] & 0x8000) == 0 && input_anim->mode.kind != 12 && input_anim->mode.kind != 7 && (input_anim->flags[0] & 0x2000) == 0)
        {
            if (input_anim->mode.kind == 4 || (input_anim->flags[0] & 0x1000) != 0)
            {
                target_rate = 0;
                goto speed_selected;
            }
            target_rate = input_camera_motion_scale(target_rate, smooth_turn != 0);
            goto speed_selected;
        }
    }
    input_z_mag = player_input.vectors[2].dir.v[2];
    if (input_z_mag < 0)
        input_z_mag = 0u - input_z_mag;
    within_z_limit = input_z_mag < 2634;
    if (!within_z_limit)
    {
        target_rate = 0;
        goto speed_selected;
    }
scale_speed:
    if (view_controls)
        input_mag = player_input.vectors[1].mag;
    else
        input_mag = player_input.vectors[2].mag;
    target_rate = EGSMathFIXMul(target_rate, input_mag);
    if (player_input.vectors[2].src[0] != 1)
    {
        if (player_input.vectors[2].src[1] != 1)
        {
            if (player_input.vectors[2].src[0])
            {
                no_analog = player_input.vectors[2].src[1] != 0;
                if (no_analog)
                {
                smooth_motion:
                    if (view_controls)
                    {
                        if (player_aim.mode - 2 < 2 || player_aim.mode == 4)
                        {
                            accel_rate = 294;
                            damp_rate = 4096;
                            acceleration_camera = SniperGetCam();
                            if (acceleration_camera->channels[8].format)
                            {
                                accel_rate = acceleration_camera->channels[8].input.pos.u[1];
                                damp_rate = acceleration_camera->channels[8].input.pos.u[2];
                            }
                            else
                            {
                            }
                            accel_rate = (sint32)((uint32)accel_rate * (uint32)((sint32)acceleration_camera->channels[8].input.pos.u[0])) / 827;
                        limit_response:
                            if (accel_rate >= 4097)
                                accel_rate = 4096;
                            if (damp_rate >= 4097)
                                damp_rate = 4096;
                            accel_step = EGSMathFIXMul(accel_rate, target_rate);
                            damp_step = EGSMathFIXMul(damp_rate, base_rate);
                            if (target_rate && accel_step < 61)
                                accel_step = 61;
                            if (base_rate && damp_step < 61)
                                damp_step = 61;
                            rate = player_input.camera_rate;
                            dir = player_input.vectors[1].dir;
                            if (!dir.v[0] && !dir.v[1] && !dir.v[2] && (rate.v[0] || rate.v[1] || rate.v[2]))
                            {
                                dir.xyz = rate.xyz;
                                GTEMath_VectorNormal(&dir.xyz, &dir.xyz);
                                dir.v[0] = 0u - dir.v[0];
                                dir.v[2] = 0u - dir.v[2];
                                dir.v[1] = 0u - dir.v[1];
                            }
                            side.v[1] = 0;
                            side.v[0] = dir.v[2];
                            side.v[2] = 0u - dir.v[0];
                            forward_dot_x = EGSMathFIXMul(rate.v[0], dir.v[0]);
                            forward_dot_y = EGSMathFIXMul(rate.v[1], dir.v[1]);
                            forward_rate = (uint32)forward_dot_x + (uint32)forward_dot_y + (uint32)EGSMathFIXMul(rate.v[2], dir.v[2]);
                            side_dot_x = EGSMathFIXMul(rate.v[0], side.v[0]);
                            side_dot_y = EGSMathFIXMul(rate.v[1], side.v[1]);
                            side_rate = (uint32)side_dot_x + (uint32)side_dot_y + (uint32)EGSMathFIXMul(rate.v[2], side.v[2]);
                            if (target_rate >= forward_rate)
                            {
                                next_forward = target_rate;
                                if (forward_rate < 0)
                                {
                                    next_reverse = (uint32)forward_rate + (uint32)damp_step;
                                    if ((sint32)((uint32)forward_rate + (uint32)damp_step) > 0)
                                        next_reverse = 0;
                                    forward_rate = next_reverse;
                                damp_lateral:
                                    if (side_rate <= 0)
                                    {
                                        if (side_rate >= 0)
                                        {
                                        publish_motion:
                                            longitudinal.v[0] = EGSMathFIXMul(dir.v[0], forward_rate);
                                            longitudinal.v[1] = EGSMathFIXMul(dir.v[1], forward_rate);
                                            longitudinal.v[2] = EGSMathFIXMul(dir.v[2], forward_rate);
                                            lateral.v[0] = EGSMathFIXMul(side.v[0], side_rate);
                                            lateral.v[1] = EGSMathFIXMul(side.v[1], side_rate);
                                            lateral.v[2] = EGSMathFIXMul(side.v[2], side_rate);
                                            player_input.camera_rate.v[0] = (uint32)longitudinal.v[0] + (uint32)lateral.v[0];
                                            player_input.camera_rate.v[1] = (uint32)longitudinal.v[1] + (uint32)lateral.v[1];
                                            player_input.camera_rate.v[2] = (uint32)longitudinal.v[2] + (uint32)lateral.v[2];
                                            goto publish_camera;
                                        }
                                        next_side = (uint32)side_rate + (uint32)accel_step;
                                        if ((sint32)((uint32)side_rate + (uint32)accel_step) > 0)
                                            next_side = 0;
                                    }
                                    else
                                    {
                                        next_side = (uint32)side_rate - (uint32)accel_step;
                                        if ((sint32)((uint32)side_rate - (uint32)accel_step) < 0)
                                            next_side = 0;
                                    }
                                    side_rate = next_side;
                                    goto publish_motion;
                                }
                                if ((sint32)((uint32)forward_rate + (uint32)accel_step) < target_rate)
                                    next_forward = (uint32)forward_rate + (uint32)accel_step;
                            }
                            else
                            {
                                next_forward = (uint32)forward_rate - (uint32)damp_step;
                                if (target_rate >= (sint32)((uint32)forward_rate - (uint32)damp_step))
                                    next_forward = target_rate;
                            }
                            forward_rate = next_forward;
                            goto damp_lateral;
                        }
                        if ((uint8)GameCameraCheckAction(9))
                        {
                            accel_rate = 256;
                            base_damp = 3072;
                        set_damping:
                            damp_rate = base_damp;
                            goto limit_response;
                        }
                        if (player_aim.mode != 5)
                        {
                            accel_rate = 128;
                            base_damp = 614;
                            goto set_damping;
                        }
                        base_accel = 341;
                    }
                    else
                    {
                        response_mode = actor->movement->character->mode;
                        if (response_mode == 5 || (boost_mode = 0, response_mode - 8u < 2))
                            boost_mode = 1;
                        if (boost_mode || (boost_allowed = 0, (actor->character_animation->flags[0] & 2) != 0))
                            boost_allowed = 1;
                        use_base_accel = boost_allowed == 0;
                        base_accel = 273;
                        if (!use_base_accel)
                        {
                            base_accel = 409;
                            if (actor->character_animation->mode.kind - 1u >= 2)
                            {
                                base_accel = 273;
                                if (actor->character_animation->mode.kind == 9)
                                    base_accel = 409;
                            }
                        }
                    }
                    accel_rate = base_accel;
                    base_damp = 4096;
                    goto set_damping;
                }
            }
        }
    }
    use_smoothing = smooth_turn != 0;
    if (use_smoothing)
        goto smooth_motion;
    if (!default_view)
        goto smooth_motion;
    if (player_input.strafe_class)
        goto smooth_motion;
    yaw_input = player_input.vectors[1].raw.v[0];
    yaw_positive = yaw_input > 0;
    player_input.camera_rate.v[2] = 0;
    if (yaw_positive)
    {
        yaw_rate = target_rate;
    }
    else if (yaw_input >= 0)
    {
        yaw_rate = 0;
    }
    else
    {
        yaw_rate = 0u - target_rate;
    }
    player_input.camera_rate.v[0] = ((uint32)yaw_rate);
publish_camera:
    pitch_step = player_input.camera_rate.v[2];
    yaw_step = player_input.camera_rate.v[0];
    pitch_step = input_camera_request_units(pitch_step);
    yaw_step = input_camera_request_units(yaw_step);
    if (!player_input.look_y_mode)
        pitch_step = 0u - pitch_step;
    if (player_input.retreat_mode == 3)
        yaw_step = 2048;
    camera = &game_camera;
    camera->property.value.u[0] = pitch_step;
    camera->property.value.u[1] = yaw_step;
    camera->property.value.u[2] = 0;
    /* sf-controller-movement-camera-fourth-word repair */
    camera->property.value.u[3] = 0;
    camera = &game_camera;
    camera->property.axis_enabled[0] = 1;
    camera->property.axis_enabled[1] = 1;
    camera->property.axis_enabled[2] = 0;
    camera->property.axis_enabled[3] = mask_w;
    game_camera.property.copy_related = 1;
    CameraAccessMoveInfo(&game_camera, 3, 6, 1);
    if ((uint8)GameCameraCheckAction(0))
    {
        camera = &game_camera;
        camera->property.value = input_camera_channel6_offset;
        camera = &game_camera;
        camera->property.axis_enabled[0] = 1;
        camera->property.axis_enabled[1] = 0;
        camera->property.axis_enabled[2] = 0;
        camera->property.axis_enabled[3] = mask_w;
        game_camera.property.copy_related = 0;
        CameraAccessMoveInfo(&game_camera, 1, 6, 2);
    }
    if ((uint8)GameCameraCheckAction(0))
    {
        if (actor->movement->character->mode == 5 || actor->movement->character->mode - 8 < 2)
        {
            VEC4 offset, scale, scaled;
            uint32 mask[4];
            offset = input_camera_channel0_offset;
            scale = input_camera_channel3_scale;
            camera = &game_camera;
            camera->property.value = offset;
            mask[0] = 1;
            mask[1] = 0;
            mask[2] = 1;
            mask[3] = mask_w;
            mask_copy(game_camera.property.axis_enabled, mask);
            game_camera.property.copy_related = 0;
            CameraAccessMoveInfo(&game_camera, 1, 0, 6);
            scaled.u[0] = input_camera_scaled_component(offset.u[0], scale.u[0]);
            scaled.u[1] = input_camera_scaled_component(offset.u[1], scale.u[1]);
            scaled.u[2] = input_camera_scaled_component(offset.u[2], scale.u[2]);
            scaled.u[3] = offset.u[3];
            game_camera.property.value = scaled;
            mask_copy(game_camera.property.axis_enabled, mask);
            game_camera.property.copy_related = 0;
            CameraAccessMoveInfo(&game_camera, 1, 3, 6);
            mask[0] = input_camera_component_mask[0];
            mask[1] = input_camera_component_mask[1];
            mask[2] = input_camera_component_mask[2];
            mask[3] = input_camera_component_mask[3];
            camera = &game_camera;
            scaled.u[0] = offset.u[0];
            scaled.u[1] = offset.u[0];
            scaled.u[2] = offset.u[0];
            camera->property.value = scaled;
            mask_copy(game_camera.property.axis_enabled, mask);
            game_camera.property.copy_related = 0;
            CameraAccessMoveInfo(&game_camera, 1, 2, 6);
        }
    }
    return;
}

static void player_input_update_actor_dir(void)
{
    const PLAYER_INPUT_VECTOR *move_input = &player_input.vectors[0];
    const PLAYER_INPUT_VECTOR *camera_input = &player_input.vectors[1];
    const PLAYER_INPUT_VECTOR *steer_input = &player_input.vectors[2];
    uint32 actor_idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *body;
    CHARACTER_MOVEMENT *motion;
    CHARACTER_ANIMATION *anim;
    CAMERA *camera, *event_camera;
    uint32 motion_mode, use_forward;
    VEC4 dir, forward, lateral;
    MATRIX matrix;
    SVECTOR angles;
    sint32 camera_action_id, yaw, distance, half_distance;
    uint32 active;
    FUNCTION_MARKER(0x800382B0, "SCUS_942.40");
    actor_idx = player_input.actor_idx;
    objects = level_object_table();
    actor = level_object_from(objects, actor_idx)->actor;
    if (!actor)
        return;
    body = actor->movement;
    if (!body)
        return;
    motion = body->character;
    if (!motion)
        return;
    active = GameCameraCheckAction(0);
    camera_action_id = camera_action();
    camera = &game_camera;
    (void)camera->channels[6].value.u[0];
    if (camera->channels[6].format)
    {
        yaw = camera->channels[6].value.u[1];
        (void)camera->channels[6].value.u[2];
        (void)camera->channels[6].value.u[3];
    }
    else
    {
        /* sf-controller-direction-required-yaw repair */
        DEBUG_OUTPUT(fprintf(stderr, "SF: 800382B0: camera orientation has no yaw\n"));
        abort();
    }
    angles.vx = 0;
    angles.vy = (sint16)yaw;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    forward.u[0] = matrix.m[0][2];
    matrix.m[0][1] = (sint16)(0 - (uint32)matrix.m[0][1]);
    matrix.m[1][2] = (sint16)(0 - (uint32)matrix.m[1][2]);
    matrix.m[1][0] = (sint16)(0 - (uint32)matrix.m[1][0]);
    matrix.m[2][1] = (sint16)(0 - (uint32)matrix.m[2][1]);
    forward.u[1] = matrix.m[1][2];
    forward.u[2] = matrix.m[2][2];
    lateral.u[0] = forward.u[2];
    lateral.u[1] = 0;
    lateral.u[2] = 0 - forward.u[0];
    /* sf-controller-direction-fourth-words repair */
    forward.u[3] = 0;
    lateral.u[3] = 0;
    if ((camera_action_id == 7 || camera_action_id == 5) && (move_input->dir.v[0] || move_input->dir.v[1] || move_input->dir.v[2] || camera_input->dir.v[0] || camera_input->dir.v[1] || camera_input->dir.v[2] || steer_input->dir.v[0] || steer_input->dir.v[1] || steer_input->dir.v[2]))
        camera_action_id = 0;
    anim = actor->character_animation;
    if (anim->mode.kind == 4)
        goto finish;
    if (anim->flags[0] & 0x1000)
        goto finish;
    body = actor->movement;
    if (body)
    {
        if (body->collision && body->collision->mode == 1)
            goto finish;
    }
    if (camera_action_id == 5)
        goto clear_direction;
    if (camera_action_id == 7)
        goto finish;
    anim = actor->character_animation;
    if (anim->mode.kind - 1u >= 2 && (uint32)anim->mode.kind != 9)
    {
        if ((uint8)active)
            goto set_forward;
        goto clear_direction;
    }
    if ((uint8)active && motion->mode == 5)
    {
        if (anim->flags[0] & 2 && (uint32)anim->mode.kind != 9 && !(anim->flags[0] & 0x400))
        {
            if (camera_input->raw.v[0])
                motion->mode = (sint32)(uint32)camera_input->raw.v[0] > 0 ? 9 : 8;
        }
    }
    if (player_input.retreat_mode >= 2 && (uint8)GameCameraCheckAction(2))
    {
        dir.u[0] = motion->dir.u[0];
        dir.u[2] = motion->dir.u[2];
        motion->facing.u[0] = 0 - dir.u[0];
        dir.u[1] = motion->dir.u[1];
        motion->facing.u[2] = 0 - dir.u[2];
        motion->facing.u[1] = 0 - dir.u[1];
        goto finish;
    }
    if ((uint8)GameCameraCheckAction(6) || (uint8)GameCameraCheckAction(7) || (uint8)GameCameraCheckAction(8) || (uint8)GameCameraCheckAction(9))
    {
        motion_mode = input_actor_motion_mode(actor);
        use_forward = motion_mode == 5 || motion_mode - 8 < 2;
        if (!use_forward)
            use_forward = actor->character_animation->flags[0] >> 1 & 1;
        if (use_forward && !move_input->raw.v[0] && !move_input->raw.v[1] && !move_input->raw.v[2])
            goto set_forward;
    }
    if ((uint8)GameCameraCheckMode(1))
        goto copy_or_keep;
    GAME_OBJECT *camera_actor = GameCameraGetPrimaryGobj();
    actor_idx = player_input.actor_idx;
    objects = level_object_table();
    if (camera_actor != level_object_from(objects, actor_idx)->actor)
        goto copy_or_keep;
    if (!(uint8)active || player_input.dir_action == 3)
        goto clear_direction;
    if (player_input.strafe_class)
    {
        if (actor->character_animation->mode.kind == 9 || actor->character_animation->flags[0] & 0x400)
        {
            if (player_input.strafe_class == 2)
            {
                motion->facing.u[0] = 0 - lateral.u[0];
                motion->facing.u[1] = 0 - lateral.u[1];
                motion->facing.u[2] = 0 - lateral.u[2];
                goto finish;
            }
            if (player_input.strafe_class == 3)
            {
                input_set_facing(motion, &lateral);
                goto finish;
            }
            goto copy_direction;
        }
        motion_mode = input_actor_motion_mode(actor);
        if (motion_mode != 5 && motion_mode - 8 >= 2)
            goto copy_direction;
    }
    else
    {
        motion_mode = input_actor_motion_mode(actor);
        use_forward = motion_mode == 5 || motion_mode - 8 < 2;
        if (!use_forward)
            use_forward = actor->character_animation->flags[0] >> 1 & 1;
        if (use_forward)
        {
            if (actor->character_animation->mode.kind != 9 && !(actor->character_animation->flags[0] & 0x400))
                goto set_forward;
        }
        if (!steer_input->raw.v[0] && !steer_input->raw.v[1] && !steer_input->raw.v[2])
            goto finish;
    }
set_forward:
    input_set_facing(motion, &forward);
    goto finish;
copy_or_keep:
    if (!motion->dir.u[0] && !motion->dir.u[1] && !motion->dir.u[2])
        goto finish;
copy_direction:
    dir.u[0] = motion->dir.u[0];
    dir.u[1] = motion->dir.u[1];
    dir.u[2] = motion->dir.u[2];
    dir.u[3] = motion->dir.u[3];
    motion->facing.u[0] = dir.u[0];
    motion->facing.u[1] = dir.u[1];
    motion->facing.u[2] = dir.u[2];
    motion->facing.u[3] = dir.u[3];
    goto finish;
clear_direction:
    motion->facing.u[0] = 0;
    motion->facing.u[1] = 0;
    motion->facing.u[2] = 0;
finish:
    if (player_input.retreat_mode == 3)
    {
        camera_action_id = 7;
        input_set_facing(motion, &forward);
    }
    if (player_input.retreat_mode >= 2 && ((uint8)active || (uint8)GameCameraCheckAction(2)))
    {
        distance = camera_profile_distance();
        half_distance = distance >> 1;
        if (distance < 0)
            half_distance = 0u - ((sint32)(0u - distance) >> 1);
        camera = &game_camera;
        camera->property.copy_related = 0;
        event_camera = &game_camera;
        camera->property.value.u[0] = half_distance;
        CameraAccessMoveInfo(event_camera, 1, 5, 1);
    }
    GameCameraSetTransitionTime(camera_action_id);
}

void GameSysJoystickInit(void)
{
    FUNCTION_MARKER(0x80034A58, "SCUS_942.40");
    uint32 idx;
    if (!player_input.initialized)
        player_input.look_y_mode = 1;
    player_input.initialized = 1;
    player_demo.cursor = 0xFFFFFFFF;
    player_actions_build_mode0();
    player_actions_copy_mode1();
    player_actions_copy_mode3();
    player_actions_build_mode2();
    player_actions_build_mode6();
    player_actions_copy_mode7();
    GameSysJoystickSetMode(0);
    player_actions.active = player_actions.actions;
    for (idx = 0; idx < 9; ++idx)
    {
        player_input.inverse_buttons[controller_bindings[idx]] = idx;
    }
    player_input.modifier_held = 0;
    player_input.strafe_held[0] = 0;
    player_input.strafe_held[1] = 0;
    player_input.strafe_mode = 0;
    for (idx = 0; idx < 3; ++idx)
    {
        player_input.camera_rate.v[idx] = 0;
    }
    player_input.turn_countdown = 0;
    player_input.prev_retreat_mode = 0;
    player_input.retreat_mode = 0;
    player_input.prev_strafe_class = 0;
    player_input.strafe_class = 0;
    player_input.dir_action = 0;
    player_input.block_ticks = 0;
    player_input.until_neutral = 0;
    player_input.disabled = player_input.until_neutral;
    player_input.pause_blocked = (uint8)0;
    player_input.lens_step = 0;
    player_input.look_ticks = 0;
    player_input.move_mode_ticks = 0;
    player_input.prev_buttons = (uint16)0;
}

sint32 JoystickGobjIsInPureStrafe(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8003559C, "SCUS_942.40");
    if ((uint32)actor->identity != player_input.actor_idx || player_input.mode == 5)
        return 0;
    return player_input.strafe_class - 2 < 2;
}

sint32 JoystickGobjIsInFullRetreat(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x80035638, "SCUS_942.40");
    if ((uint32)actor->identity != player_input.actor_idx)
        return 0;
    return player_input.retreat_mode >= 2;
}

void JoystickSetFlightControls(sint8 enabled)
{
    FUNCTION_MARKER(0x80039708, "SCUS_942.40");
    player_input.look_y_mode = enabled;
}

uint32 JoystickGetFlightControls(void)
{
    FUNCTION_MARKER(0x800396F8, "SCUS_942.40");
    return player_input.look_y_mode;
}

static void GameSysJoystick(sint32 actor_idx)
{
    FUNCTION_MARKER(0x80034C30, "SCUS_942.40");
    LEVEL_OBJECT_DESCRIPTOR *desc = level_object_at(actor_idx);
    GAME_OBJECT *actor = desc->actor;
    CONTROLLER_RECORD *pad;
    uint32 demo_idx, bit, press_ticks, press_event;
    const PLAYER_DEMO_FRAME *demo_frame;
    PLAYER_ACTION *action;
    uint16 buttons, skip_ticks;
    sint32 demo_buttons, demo_axis, release_ticks, subject;
    if (!player_input.initialized)
        return;
    if (game_update_clock < 4 || !actor)
        return;
    EGSDeviceControllerRead(&pad, 0);
    if (player_demo.active)
    {
        if (!(player_demo.frame_count != 0))
            return;
        if (player_demo.cursor == 0xFFFFFFFF)
        {
            player_demo.cursor = 0;
            srandPSX(1);
            GameSysSetLetterBoxMode(2);
            GameSysSetLetterBoxMode(0);
        }
        demo_idx = player_demo.cursor;
        demo_frame = player_demo_frame(demo_idx);
        demo_buttons = (sint16)demo_frame->buttons;
        if (demo_buttons == -1 || pad->buttons || (sint16)player_actor->parameters->capacity < 6)
        {
            player_demo.cursor = 0xFFFFFFFF;
            player_demo.active = 0;
            player_demo_clear();
            InterfaceForceOff();
            TextInitialize(0);
            SysStall(GAME_MODULE_NONE, 7, &program_demo_complete);
            return;
        }
        pad->buttons = (uint16)demo_buttons;
        pad->digital.vx = (uint32)demo_frame->axis[0];
        demo_axis = demo_frame->axis[1];
        player_demo.cursor = demo_idx + 1;
        pad->digital.vy = (uint32)demo_axis;
        demo_axis = demo_frame->axis[2];
        pad->analog = 0;
        pad->digital.vz = (uint32)demo_axis;
    }
    buttons = pad->buttons;
    if (((sint32)game_mode.cur) == 3)
    {
        uint32 skip_wait = player_input.skip_ticks < 41;
        player_input.skip_ticks = (uint16)(player_input.skip_ticks + 1);
        /* preserve the authorized Cross timer bypass */
        if (!skip_wait || (buttons & PADRdown))
        {
            if (buttons & 0x40 || buttons == 2048)
            {
                player_input.skip_ticks = 0;
                SysStopMovie();
                return;
            }
        }
        return;
    }
    if (game_session.scripted)
    {
        uint32 skip_wait = player_input.skip_ticks < 41;
        player_input.skip_ticks = (uint16)(player_input.skip_ticks + 1);
        if (!skip_wait || buttons < player_input.prev_buttons || ((buttons & PADRdown) && !(player_input.prev_buttons & PADRdown)))
        {
            if (player_input.prev_buttons != buttons)
            {
                if (player_input.prev_buttons < buttons && buttons & 0x40)
                {
                    player_input.skip_ticks = 0;
                    PlayerConfirmOrders();
                    return;
                }
                if (buttons < player_input.prev_buttons)
                    player_input.prev_buttons = buttons;
            }
        }
        return;
    }
    if (player_input.mode == 5 && GameCameraGetAction() == 11 && !game_session.scripted)
    {
        skip_ticks = player_input.skip_ticks;
        player_input.skip_ticks = (uint16)(skip_ticks + 1);
        if (skip_ticks >= 41 || ((buttons & PADRdown) && !(player_input.prev_buttons & PADRdown)))
        {
            if (buttons)
            {
                if (buttons != player_input.prev_buttons)
                {
                    if (player_input.prev_buttons < buttons && buttons & 0x40)
                    {
                        subject = GameCameraGetPrimaryGobj()->identity;
                        SysPostMessage(0x13, 4, subject, subject, 0, 0, 0, 0);
                        player_input.skip_ticks = 0;
                    }
                    else if (buttons < player_input.prev_buttons)
                        player_input.prev_buttons = buttons;
                }
            }
        }
    }
    player_input_update(pad);
    if (player_input.mode == 5)
        return;
    if (player_input.disabled)
        return;
    for (bit = 0; bit < 16; ++bit)
    {
        action = player_actions.active + bit;
        if (buttons & 1 << bit)
        {
            if (action->edge_only && (uint32)player_input.prev_buttons & (uint32)1 << bit)
            {
                if (action->press_delay < action->press_ticks)
                    continue;
            }
            press_ticks = action->press_delay ? action->press_ticks : 0;
            if (action->press_delay && press_ticks < action->press_delay)
            {
                if (press_ticks != 666)
                    action->press_ticks = press_ticks + 1;
            }
            else if (!action->press_delay || press_ticks != 666)
            {
                press_event = action->press_event;
                release_ticks = action->release_delay;
                action->press_ticks = 666;
                if (release_ticks < 0)
                    release_ticks = -release_ticks;
                action->release_delay = (sint16)(uint16)(0 - (uint32)release_ticks);
                CASRequestAction(actor->identity, press_event);
            }
        }
        else if ((uint32)player_input.prev_buttons & (uint32)1 << bit)
        {
            if (!action->press_delay || action->press_ticks >= action->press_delay)
            {
                release_ticks = action->release_delay;
                if (release_ticks)
                {
                    if (release_ticks < 0)
                        release_ticks = -release_ticks;
                    action->release_delay = (sint16)(uint16)release_ticks;
                    EGSDisplayQueueInterrupt(&iJoystickRelTimerCB_timer, (sint16)release_ticks, (uintptr)(player_actions.active + bit));
                }
                else
                {
                    CASRequestAction(actor->identity, (uint32)action->release_event);
                }
            }
            action->press_ticks = 0;
        }
    }
    if (player_input.mode == 6)
    {
        player_input_update_weapon_select();
    }
    if (player_input.mode != 5)
    {
        if (buttons & 0x800 && !(player_input.prev_buttons & 0x800) && !player_aim.mode || pad->status == 255 && game_mode.cur != 3)
        {
            if (!player_demo.active && !player_input.pause_blocked && scene_update_clock >= 11)
            {
                player_input.prev_buttons = (uint16)(player_input.prev_buttons | 0x800);
                SysStatePush(7);
                goto publish_mode;
            }
        }
        player_input.prev_buttons = buttons;
    }
publish_mode:;
    player_input.prev_mode = player_input.mode;
    return;
}

static uint32 input_turn_angle_offset(uint32 angle, uint32 offset)
{
    if ((sint32)offset < 0)
        return angle - ((sint32)(0 - offset) >> 12);
    return angle + (offset >> 12);
}

void player_turn_direction(void)
{
    FUNCTION_MARKER(0x80038E1C, "SCUS_942.40");
    VEC4 target_dir;
    LEVEL_OBJECT_TABLE objects;
    uint32 actor_idx, axis;
    VEC4 dir;
    GAME_OBJECT *actor;
    ACTOR_MOVEMENT *body;
    CHARACTER_MOVEMENT *motion;
    const VEC4 *src;
    VEC4 angle_offset, rot, turn;
    uint32 turn_step, queued_turn, angle_delta;
    sint32 target_yaw, blend, angle_step, angle_left, angle_mag;
    sint32 yaw_adjust;
    SVECTOR angles;
    MATRIX matrix;
    actor_idx = player_input.actor_idx;
    objects = level_object_table();
    actor = level_object_from(objects, actor_idx)->actor;
    if (actor == 0)
        return;
    body = actor->movement;
    if (body == 0)
        return;
    motion = body->character;
    if (motion == 0)
        return;
    if (motion->facing.u[0] != 0 || motion->facing.u[1] != 0 || motion->facing.u[2] != 0)
        src = &motion->facing;
    else
        src = &motion->dir;
    for (axis = 0; axis < 4; ++axis)
    {
        dir.u[axis] = src->u[axis];
    }
    for (axis = 0; axis < 4; ++axis)
    {
        target_dir.u[axis] = dir.u[axis];
    }
    motion->turn_rate[1] = (actor->character_animation->flags[0] & 0x0C000000) != 0 ? 3072 : 1024;
    motion->turn_rate[0] = 3072;
    motion->turn_rate[1] = 3072;
    motion->turn_rate[0] = 3072;
    motion->turn_rate[1] = 3072;
    body = actor->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        angle_offset.u[axis] = body->rotation.cur[2].u[axis];
    }
    body = actor->movement;
    for (axis = 0; axis < 4; ++axis)
    {
        rot.u[axis] = body->rotation.cur[0].u[axis];
    }
    for (axis = 0; axis < 3; ++axis)
    {
        rot.u[axis] = input_turn_angle_offset(rot.u[axis], angle_offset.u[axis]);
    }
    angles.vx = (sint16)(uint16)(0 - rot.u[0]);
    angles.vy = (sint16)(uint16)rot.u[1];
    angles.vz = (sint16)(uint16)(0 - rot.u[2]);
    /* the SDK reads six angle bytes; its matrix output is only used locally */
    RotMatrixYXZ(&angles, &matrix);
    for (axis = 0; axis < 4; ++axis)
    {
        turn.u[axis] = player_input_zero_vector.u[axis];
    }
    if (target_dir.u[0] != 0 || target_dir.u[1] != 0 || target_dir.u[2] != 0)
    {
        target_yaw = ratan2(((sint32)target_dir.u[0]), ((sint32)target_dir.u[2]));
        if (motion->mode == 5 || motion->mode - 8 < 2 || motion->mode == 6)
            blend = motion->turn_rate[0];
        else
            blend = motion->turn_rate[1];
        EGSGeometry_AngleInterpolate((sint32)rot.u[1], target_yaw, blend, 1, &angle_step, &angle_left);
        angle_delta = angle_step + (uint32)angle_left;
        angle_mag = angle_delta;
        if (angle_mag < 0)
            angle_mag = 0 - angle_delta;
        if ((uint32)actor->character_animation->mode.kind == 9)
        {
            if (angle_mag >= 1935)
                angle_step = 0;
        }
        else if (angle_mag >= 1935 && player_input.strafe_class - 2 < 2)
        {
            if (player_input.strafe_mode == 1 && (sint32)angle_delta < 0 || player_input.strafe_mode == 2 && (sint32)angle_delta > 0)
                angle_step = 0u - angle_step;
        }
        turn_step = (uint32)angle_step << 12;
        if (actor->movement->character->mode == 5 || actor->movement->character->mode - 8 < 2)
            yaw_adjust = (sint32)(2 * (5 * turn_step + 3 * angle_offset.u[1])) / 22;
        else if ((uint8)GameCameraCheckAction(0) == 0)
            yaw_adjust = (sint32)(8 * angle_offset.u[1] + 4 * turn_step) / 32;
        else if (player_input.strafe_class != 0)
            yaw_adjust = (sint32)(8 * angle_offset.u[1] + 4 * turn_step) / 28;
        else
            yaw_adjust = (sint32)(8 * angle_offset.u[1] + 4 * turn_step) / 20;
        turn.u[1] = yaw_adjust;
        for (axis = 0; axis < 3; ++axis)
        {
            body = actor->movement;
            queued_turn = body->rotation.next[3].u[axis];
            body->rotation.next[3].u[axis] = queued_turn + turn.u[axis];
        }
    }
    if (motion->facing.u[0] != 0 || motion->facing.u[1] != 0 || motion->facing.u[2] != 0)
        src = &motion->facing;
    else
        src = &motion->dir;
    for (axis = 0; axis < 4; ++axis)
    {
        dir.u[axis] = src->u[axis];
    }
    for (axis = 0; axis < 4; ++axis)
    {
        target_dir.u[axis] = dir.u[axis];
    }
}

static sint32 JoystickGobjIsInPureNonRollingStrafe(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x800355EC, "SCUS_942.40");
    if ((uint8)JoystickGobjIsInPureStrafe(actor) == 0)
        return 0;
    return actor->character_animation->mode.kind != 9;
}

static sint32 JoystickGobjIsInFastWalkBack(GAME_OBJECT *actor)
{
    FUNCTION_MARKER(0x8003566C, "SCUS_942.40");
    if ((uint32)actor->identity != player_input.actor_idx || actor->character_animation->mode.kind != 1)
        return 0;
    return (uint8)JoystickGobjIsInFullRetreat(actor) != 0;
}

sint32 JoystickGobjShouldCollideWithEdges(GAME_OBJECT *actor)
{
    CHARACTER_ANIMATION *anim;
    FUNCTION_MARKER(0x800356CC, "SCUS_942.40");
    if ((uint32)actor->identity != player_input.actor_idx)
        return 0;
    anim = actor->character_animation;
    if ((uint32)anim->mode.kind != 4)
    {
        if ((anim->flags[0] & 0x1000) == 0 && (uint32)anim->mode.kind != 10 && (anim->flags[0] & 0x8000) == 0 && (uint32)anim->mode.kind != 12 && (uint32)anim->mode.kind != 2)
            return 0;
    }
    if ((uint8)JoystickGobjIsInFastWalkBack(actor) != 0 || (actor->movement->flags & 0x100) != 0 && (sint32)actor->movement->translation.cur[2].u[1] > -94662 || (actor->movement->flags & 0x80000) != 0)
        return 0;
    return (uint32)actor->character_animation->mode.kind != 9 && (uint32)actor->character_animation->mode.kind != 6;
}

void input_poll(void)
{
    GameSysJoystick((sint32)player_input.actor_idx);
}

uintptr JoystickGobjTeleport_ByXZLookAtPoint(GAME_OBJECT *actor, const VEC3 *pos, const VEC3 *dir, uint32 twist)
{
    uint32 player_idx;
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *player;
    FUNCTION_MARKER(0x80039600, "SCUS_942.40");
    player_idx = player_input.actor_idx;
    objects = level_object_table();
    player = level_object_from(objects, player_idx)->actor;
    if (actor != player)
        return (uintptr)player;
    MovementGobjTeleport(actor, pos, dir, twist);
    GameCameraRequestGetBehind();
    JoystickDirInputDeactivate(5, 0);
    return 5u;
}

#include <stdio.h>
#include <stdlib.h>

#include "weapon.h"
#include "save.h"
#include "character.h"
#include "stream.h"

#include "particle.h"

static void weapon_restore(sint32 weapon);

static sint32 aim_priority(void);
static void aim_activate(sint32 priority);
static void aim_deactivate(void);

PLAYER_POSITION_OVERRIDE player_pos_override;

uint32 player_actor_index;
uint32 player_weapon_kind = 1;
uint32 player_weapon_mask;
PLAYER_FIRE_STATE player_fire;
uint8 player_burning_phase = 0;
PLAYER_INTERACTION_STATE player_interaction;
PLAYER_AIM_STATE player_aim = {.saved_sniper_projection = 827, .saved_game_projection = 827};

uint32 player_weapon_bit(uint32 kind)
{
    XASSERT(kind < 32u);
    if (kind >= 32)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: weapon bit index outside inventory mask: %u\n", kind));
        abort();
    }
    return 1u << kind;
}

PLAYER_AMMO player_ammo[WEAPON_PROFILE_COUNT];
PLAYER_EQUIPMENT_SNAPSHOT player_checkpoint;
PLAYER_EQUIPMENT_SNAPSHOT player_level_start;

void LOSOverride(const VEC3 *pos)
{
    FUNCTION_MARKER(0x800628C8, "SCUS_942.40");
    uint32 z;
    if (pos)
    {
        player_pos_override.pos.u[0] = pos->u[0];
        player_pos_override.pos.u[1] = pos->u[1];
        z = pos->u[2];
        player_pos_override.enabled = 1;
        player_pos_override.pos.u[2] = z;
    }
    else
    {
        player_pos_override.enabled = 0;
    }
}

PLAYER_AMMO *player_ammo_at(uint32 kind)
{
    weapon_profile(kind);
    return &player_ammo[kind];
}

void WeaponGetRounds(sint32 kind, uint32 *out_loaded, uint32 *out_reserve)
{
    FUNCTION_MARKER(0x800469B8, "SCUS_942.40");
    uint32 loaded, reserve_rounds;
    if (kind == 14)
    {
        if (out_loaded)
        {
            loaded = particle_system.taser.phase == 0;
            *out_loaded = loaded;
        }
        if (out_reserve)
            *out_reserve = 0;
    }
    else
    {
        if (out_loaded)
        {
            loaded = player_ammo_at(kind)->loaded;
            *out_loaded = loaded;
        }
        if (out_reserve)
        {
            reserve_rounds = player_ammo_at(kind)->reserve;
            *out_reserve = reserve_rounds;
        }
    }
}

static sint32 player_reinitialize_equipment(GAME_OBJECT *actor)
{
    uint8 demo_active;
    actor->parameters->damage_context = 150;
    actor->parameters->health = 600;
    WeaponAdd(1, 3 * weapon_profile(1)->pickup_rounds);
    WeaponAdd(13, weapon_profile(13)->pickup_rounds);
    WeaponAdd(14, 99);
    WeaponAdd(21, 0);
    if (((sint16)level_metadata.selected_level) >= 15)
        WeaponAdd(18, 0);
    PlayerCASInit(player_actor, 1);
    WeaponSelect(player_actor, 1, 1);
    WeaponReplace(player_actor);
    InterfaceWeaponChange();
    demo_active = player_demo.active;
    if (!demo_active)
        return SavePlayerPreserve();
    return demo_active;
}

sint32 PlayerReinit(void)
{
    FUNCTION_MARKER(0x80027C4C, "SCUS_942.40");
    return player_reinitialize_equipment(player_actor);
}

sint32 WeaponAddAmmo(sint32 kind, sint32 rounds)
{
    PLAYER_AMMO *ammo;
    uint32 capacity, reserve_mags, reserve, loaded, limit, overflow;
    const WEAPON_PROFILE *profile;
    uint32 accepted = rounds;
    FUNCTION_MARKER(0x80045554, "SCUS_942.40");
    profile = weapon_profile(kind);
    ammo = player_ammo_at(kind);
    capacity = profile->capacity;
    if (capacity)
    {
        reserve_mags = profile->flags & 7;
        if (reserve_mags)
        {
            reserve = ammo->reserve;
            loaded = ammo->loaded;
            if (reserve >= capacity * (reserve_mags + 1))
                return 0;
            reserve += accepted;
            limit = capacity * reserve_mags;
            overflow = reserve - limit;
            if ((sint32)limit < (sint32)reserve)
            {
                reserve = limit;
                if (overflow)
                {
                    loaded += overflow;
                    if ((sint32)capacity < (sint32)loaded)
                    {
                        accepted -= loaded - capacity;
                        loaded = capacity;
                    }
                    ammo->loaded = ((uint16)loaded);
                }
            }
            loaded = ammo->loaded;
            ammo->reserve = ((uint16)reserve);
            if (!loaded)
                WeaponReload(kind);
        }
        else
        {
            loaded = ammo->loaded + accepted;
            ammo->loaded = ((uint16)loaded);
            capacity = profile->capacity;
            loaded = (uint16)loaded;
            if (loaded > capacity)
            {
                accepted -= loaded - capacity;
                ammo->loaded = ((uint16)capacity);
            }
        }
    }
    else
    {
        ammo->loaded = ((uint16)(ammo->loaded + accepted));
    }
    if ((uint32)kind == player_weapon_kind)
        InterfaceWeaponDisplayUpdate();
    return (sint32)accepted;
}

sint32 WeaponReload(sint32 kind)
{
    PLAYER_AMMO *ammo;
    uint32 reserve, capacity, loaded;
    sint32 needed_rounds;
    FUNCTION_MARKER(0x800463D0, "SCUS_942.40");
    ammo = player_ammo_at(kind);
    reserve = ammo->reserve;
    if (!reserve)
        return 0;
    capacity = weapon_profile((32 * (uint32)kind) >> 5)->capacity;
    needed_rounds = (sint32)capacity - (sint32)(uint32)ammo->loaded;
    if (needed_rounds <= 0)
        return 0;
    if ((uint32)needed_rounds < reserve)
    {
        loaded = ammo->loaded;
        ammo->reserve = ((uint16)(reserve - needed_rounds));
        ammo->loaded = ((uint16)(loaded + needed_rounds));
    }
    else
    {
        ammo->loaded = ((uint16)(ammo->loaded + reserve));
        ammo->reserve = (uint16)0;
    }
    InterfaceWeaponDisplayUpdate();
    return 1;
}

sint32 WeaponHasMaxAmmo(uint32 kind)
{
    PLAYER_AMMO *ammo;
    uint32 capacity, reserve_mags;
    FUNCTION_MARKER(0x800454C4, "SCUS_942.40");
    capacity = weapon_profile((kind << 5) >> 5)->capacity;
    if (!capacity)
        return 0;
    ammo = player_ammo_at(kind);
    reserve_mags = weapon_profile((kind << 5) >> 5)->flags & 7;
    if (reserve_mags)
    {
        return ammo->reserve + (uint32)ammo->loaded >= capacity * (reserve_mags + 1);
    }
    return ammo->loaded >= capacity;
}

sint32 PlayerChangeSniperWpnCAS(sint16 identity)
{
    LEVEL_OBJECT_TABLE objects;
    GAME_OBJECT *actor;
    uint32 aim_request;
    FUNCTION_MARKER(0x80027A4C, "SCUS_942.40");
    objects = level_object_table();
    actor = level_object_from(objects, identity)->actor;
    aim_request = actor->character_animation->flags[0] & 0x200;
    if (aim_request)
        return SniperSetMode(1);
    return (sint32)aim_request;
}

sint32 SniperSetMode(uint8 command)
{
    uint32 priority;
    FUNCTION_MARKER(0x8002FA48, "SCUS_942.40");
    if (command == 1)
    {
        priority = 0;
        if (player_weapon_kind - 12 < 2 || player_weapon_kind == 18)
        {
            if (player_actor->character_animation->mode.kind != 8)
            {
                stream_wait_for_vram();
                priority = 2;
            }
        }
        if (priority != 2)
        {
            priority = player_weapon_kind - 19 >= 2;
        }
        aim_activate((sint32)priority);
    }
    else
        aim_deactivate();
    return player_aim.mode != 0;
}

static sint32 aim_priority(void)
{
    uint32 requests;
    sint32 priority = 2;
    FUNCTION_MARKER(0x8002F598, "SCUS_942.40");
    requests = player_aim.requests;
    while (priority >= 0)
    {
        if (requests >> (uint32)priority & 1u)
            return priority;
        --priority;
    }
    return priority;
}

CAMERA *SniperGetCam(void)
{
    FUNCTION_MARKER(0x8002FC18, "SCUS_942.40");
    if (player_aim.mode == 2)
        return &sniper_camera;
    if (player_aim.mode >= 2 && player_aim.mode < 5)
        return &game_camera;
    return NULL;
}

static void aim_activate(sint32 priority)
{
    uint32 weapon, aim_mode, projection;
    CAMERA *camera, *property_camera;
    VIEW *view;
    ANIMATION *hidden_anim, *anim;
    FUNCTION_MARKER(0x8002F5D8, "SCUS_942.40");
    if (aim_priority() < priority)
    {
        if (!priority)
        {
            GameCameraSetModeAim(1, 0, 0);
            player_aim.mode = 1;
        }
        else
        {
            if (priority <= 0)
                return;
            if (priority == 1)
            {
                GameCameraSetModeHead(1, 0, 0);
                weapon = player_weapon_kind;
                aim_mode = weapon_profile((weapon << 5) >> 5)->capacity ? 1 : 5;
                camera = &game_camera;
                view = camera->view;
                hidden_anim = player_actor->animation;
                player_aim.mode = aim_mode;
            }
            else if (priority == 2)
            {
                GameCameraSetModeStrafe(1, 0, 0);
                weapon = player_weapon_kind;
                if (weapon == 12)
                {
                    player_aim.mode = 3;
                    InterfaceSetMode(3);
                    camera = &game_camera;
                    projection = player_aim.saved_game_projection;
                    camera->property.copy_related = 1;
                    property_camera = &game_camera;
                    camera->property.value.u[0] = projection;
                    CameraAccessMoveInfo(property_camera, 1, 8, 1);
                }
                else if (weapon == 13)
                {
                    player_aim.mode = 2;
                    SysLoadTextureCacheOverlay(GAME_MODULE_NONE);
                    InterfaceSetMode(2);
                    projection = player_aim.saved_sniper_projection;
                    sniper_camera.property.copy_related = 1;
                    sniper_camera.property.value.u[0] = projection;
                    CameraAccessMoveInfo(&sniper_camera, 1, 8, 1);
                }
                else if (weapon == 18)
                {
                    player_aim.mode = 4;
                    InterfaceSetMode(5);
                }
                camera = &game_camera;
                view = camera->view;
                hidden_anim = player_actor->animation;
            }
            else
                return;
            EGSDisplayDeleteAnim(view, hidden_anim);
        }
    }
    if ((uint32)priority < 3)
    {
        player_aim.requests |= 1u << priority;
        return;
    }
    camera = &game_camera;
    EGSDisplayAddAnim(camera->view, player_actor->animation);
    anim = player_actor->animation;
    anim->flags[0] = (uint8)(anim->flags[0] & 0xEF);
    return;
}

static void aim_deactivate(void)
{
    sint32 priority, next_priority;
    uint32 clear_request = 0;
    CAMERA *camera, *zoom_camera;
    VIEW *view;
    ANIMATION *anim, *flag_anim;
    FUNCTION_MARKER(0x8002F804, "SCUS_942.40");
    priority = aim_priority();
    if (priority == 0)
    {
        GameCameraSetModeAim(0, 0, 0);
        clear_request = 1;
    }
    else if (priority == 1)
    {
        GameCameraSetModeHead(0, 0, 0);
        clear_request = 1;
    }
    else if (priority == 2)
    {
        if ((uint8)GameCameraCheckAction(8))
        {
            if (player_weapon_kind == 12)
            {
                zoom_camera = &game_camera;
                XASSERT(zoom_camera->channels[8].format == 0u);
                player_aim.saved_game_projection = zoom_camera->channels[8].input.pos.u[0];
            }
            else if (player_weapon_kind == 13)
            {
                XASSERT(sniper_camera.channels[8].format == 0u);
                player_aim.saved_sniper_projection = sniper_camera.channels[8].input.pos.u[0];
            }
        }
        GameCameraSetModeStrafe(0, 0, 0);
        clear_request = 1;
    }
    camera = &game_camera;
    view = camera->view;
    anim = player_actor->animation;
    player_aim.mode = 0;
    EGSDisplayAddAnim(view, anim);
    flag_anim = player_actor->animation;
    flag_anim->flags[0] = (uint8)(flag_anim->flags[0] & 0xEF);
    if (interface_control.phase)
        InterfaceSetMode(1);
    if (clear_request)
    {
        player_aim.requests &= ~(1u << (priority & 31u));
    }
    next_priority = aim_priority();
    if (next_priority >= 0)
    {
        player_aim.requests &= ~(1u << (next_priority & 31u));
        aim_activate(next_priority);
        return;
    }
    return;
}

sint32 SniperSetupCamera(void)
{
    CAMERA *camera;
    FUNCTION_MARKER(0x8002FB1C, "SCUS_942.40");
    CameraInit(&sniper_camera, NULL, NULL, NULL, 827, &sniper_camera_rect, 2, 1000, &sniper_camera_desc, &sniper_camera_defaults, 0, 0);
    camera = &game_camera;
    CameraSetParent(&sniper_camera, camera);
    sniper_camera.property.value.u[0] = 137;
    sniper_camera.property.copy_related = 1;
    CameraAccessMoveInfo(&sniper_camera, 1, 8, 2);
    sniper_camera.property.value.u[0] = 827;
    sniper_camera.property.copy_related = 1;
    CameraAccessMoveInfo(&sniper_camera, 1, 8, 3);
    player_aim.saved_sniper_projection = 827;
    player_aim.saved_game_projection = 827;
    return 1;
}

sint32 WeaponAdd(sint32 kind, sint32 rounds)
{
    uint32 mask;
    FUNCTION_MARKER(0x8004532C, "SCUS_942.40");
    mask = player_weapon_mask | player_weapon_bit(kind);
    player_weapon_mask = mask;
    if (rounds)
        return WeaponAddAmmo(kind, rounds);
    return (sint32)mask;
}

static void weapon_restore(sint32 weapon)
{
    FUNCTION_MARKER(0x800923F8, "SCUS_942.40");
    if (weapon == 21)
        PlayerChangeWpnCAS(((sint16)(uint16)player_actor_index), 37);
}

uint32 checkpoint_reset(void)
{
    uint32 energy, weapon, idx;
    FUNCTION_MARKER(0x80092428, "SCUS_942.40");
    energy = player_level_start.energy;
    weapon = player_level_start.weapon_kind;
    player_checkpoint.health = player_level_start.health;
    player_checkpoint.energy = (uint16)energy;
    player_checkpoint.weapon_kind = weapon;
    weapon_restore(weapon);
    player_checkpoint.weapon_mask = player_level_start.weapon_mask;
    for (idx = 0; idx < 26; ++idx)
    {
        player_checkpoint.ammo[idx] = player_level_start.ammo[idx];
    }
    return 0;
}

uint32 SavePlayerRestore(void)
{
    GAME_OBJECT *actor;
    OBJECT_PARAMETERS *params;
    uint32 weapon, weapon_flags, idx, cas_kind;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    sint16 identity;
    FUNCTION_MARKER(0x8009268C, "SCUS_942.40");
    actor = player_actor;
    params = actor->parameters;
    params->health = player_checkpoint.health;
    params = actor->parameters;
    params->capacity = player_checkpoint.energy;
    player_weapon_mask = player_checkpoint.weapon_mask;
    for (idx = 0; idx < 26; ++idx)
    {
        player_ammo[idx] = player_checkpoint.ammo[idx];
    }
    WeaponSelect(player_actor, player_checkpoint.weapon_kind, 1);
    WeaponReplace(player_actor);
    actor = player_actor;
    identity = actor->identity;
    if ((uint32)identity == player_actor_index)
        weapon = player_weapon_kind;
    else
    {
        objects = level_object_table();
        desc = level_object_from(objects, identity);
        weapon = (uint8)desc->flags;
        if (!weapon)
        {
            weapon_flags = desc->flags & 0x3000;
            if (weapon_flags == 0x1000)
                weapon = 19;
            else
                weapon = weapon_flags == 0x2000 ? 20 : 0;
        }
    }
    cas_kind = weapon_profile((weapon << 5) >> 5)->flags >> 3 & 7;
    PlayerCASInit(actor, cas_kind);
    weapon_restore(player_checkpoint.weapon_kind);
    InterfaceWeaponChange();
    return 1;
}

uint32 aim_cancel(void)
{
    uint32 mode;
    FUNCTION_MARKER(0x80027DF8, "SCUS_942.40");
    mode = player_aim.mode;
    if (mode != 0)
        return (uint32)CASRequestAction((sint32)player_actor_index, 13);
    return mode;
}
