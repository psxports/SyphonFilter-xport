#include "game.h"

#include "interface.h"

#include "runtime.h"
#include "npc.h"

#include "title.h"
#include "player.h"
#include "mission.h"

#include "text.h"

#include "menu.h"

#include "weapon.h"
#include "events.h"
#include "pickup.h"

#include "object.h"
#include "sniper.h"
#include "damage.h"
#include "timer.h"

static sint32 title(uint8 enabled);

static uint32 interface_random_countdown;

uint32 interface_update_random_countdown(void)
{
    uint32 ticks;
    FUNCTION_MARKER(0x80044870, "SCUS_942.40");
    if (interface_control.mode != 2 && interface_control.mode != 3)
        return 3;
    if ((((uint32)randPSX()) & 15) == 15)
    {
        ticks = ((sint32)((uint32)randPSX())) % 6;
    }
    else
    {
        ticks = (uint32)(sint32)interface_random_countdown - 1;
        if ((sint32)interface_random_countdown <= 0)
            return ticks;
    }
    interface_random_countdown = ticks;
    return ticks;
}

INTERFACE_CONTROL interface_control = {
    .text_window = 0xFF,
    .sniffer_text = 0xFFFF,
    .transition_ticks =
        {
                           -1,
                           -1,
                           -1,
                           -1,
                           -1,
                           -1,
                           -1,
                           -1,
                           },
};
INTERFACE_WEAPON_SELECT_STATE interface_weapon_select = {.ticks = 0xFFFFFFFB, .pad_mode = 6};

typedef struct
{
    RENDER_PRIMITIVE panels[2];
    RENDER_PRIMITIVE lines[2];
} WEAPON_POPUP;

static WEAPON_POPUP weapon_popup;

sint32 InterfaceWeaponChange(void)
{
    uint32 weapon, icon;
    VIEW *view;
    FUNCTION_MARKER(0x80040294, "SCUS_942.40");
    weapon = interface_weapon_select.weapon;
    icon = weapon_profile((weapon << 5) >> 5)->icon;
    view = views.interface_view;
    interface_require_icon_group(icon);
    SpriteHideMulti(view, interface_sprites.icons + icon);
    weapon = player_weapon_kind;
    interface_weapon_select.weapon = weapon;
    icon = weapon_profile((weapon << 5) >> 5)->icon;
    view = views.interface_view;
    interface_require_icon_group(icon);
    SpriteShowMulti(view, interface_sprites.icons + icon);
    return InterfaceWeaponDisplayUpdate();
}

sint32 InterfaceWeaponSelect(uint8 active, sint32 dir)
{
    sint32 pad_mode, prev_mode, next_tick, step, pending;
    GAME_OBJECT *actor;
    VIEW *view;
    uint32 weapon, icon, marker, idx;
    uint8 panel0_code, panel1_code;
    FUNCTION_MARKER(0x800405F4, "SCUS_942.40");
    if (active)
    {
        if ((sint32)interface_weapon_select.ticks == -5)
            interface_weapon_select.pad_mode = GameSysJoystickSetMode(6);
        else if (GameSysJoystickGetMode() != 6)
        {
            prev_mode = GameSysJoystickGetMode();
            interface_weapon_select.pad_mode = prev_mode;
            GameSysJoystickSetMode(6);
        }
    }
    if (interface_control.mode != 1 || interface_control.phase != 1)
    {
        if (active)
        {
            next_tick = (uint32)(sint32)interface_weapon_select.ticks + 1;
            if ((sint32)interface_weapon_select.ticks >= 0)
                return next_tick;
            goto store_phase;
        }
        if ((sint32)interface_weapon_select.ticks < -4)
            return 1;
        WeaponSelect(player_actor, 27, 0);
        interface_weapon_select.weapon = player_weapon_kind;
        InterfaceWeaponDisplayUpdate();
        pad_mode = interface_weapon_select.pad_mode;
        interface_weapon_select.ticks = -5;
        goto restore_mode;
    }
    if (dir && !interface_weapon_select.changed)
    {
        if ((sint32)interface_weapon_select.ticks < 0)
            goto advance;
        interface_weapon_select.changed = 1;
    }
    if ((sint32)interface_weapon_select.ticks < 0)
        goto advance;
    if (!active)
    {
        if ((sint32)interface_weapon_select.ticks <= 0)
            goto advance;
        weapon = player_weapon_kind;
        icon = weapon_profile((weapon << 5) >> 5)->icon;
        interface_carousel_clear();
        EGSDisplayDeletePoly(views.interface_view, weapon_popup.panels);
        EGSDisplayDeletePoly(views.interface_view, weapon_popup.panels + 1);
        EGSDisplayDeletePoly(views.interface_view, weapon_popup.lines);
        EGSDisplayDeletePoly(views.interface_view, weapon_popup.lines + 1);
        interface_require_icon_group(icon);
        SpriteShowMulti(views.interface_view, interface_sprites.icons + icon);
        goto advance;
    }
    if (!(sint32)interface_weapon_select.ticks)
    {
        EGSDisplayBuildLineF(weapon_popup.lines, 0x808080, (sint32)0xFFA4FF38, (sint32)0xFFA400C8);
        EGSDisplayBuildLineF(weapon_popup.lines + 1, 0x808080, (sint32)0xFFBCFF38, (sint32)0xFFBC00C8);
        EGSDisplayBuildPoly4F(weapon_popup.panels, 0x503028, (sint32)0xFFA6FF38, (sint32)0xFFA600C8, (sint32)0xFFBBFF38, (sint32)0xFFBB00C8);
        EGSDisplayBuildPoly4F(weapon_popup.panels + 1, 0x503028, (sint32)0xFFA3FFCF, (sint32)0xFFA30031, (sint32)0xFFBEFFCF, (sint32)0xFFBE0031);
        view = views.interface_view;
        panel0_code = weapon_popup.panels[0].packet.f4.rgbc.code;
        panel1_code = weapon_popup.panels[1].packet.f4.rgbc.code;
        weapon_popup.panels[0].packet.f4.rgbc.code = panel0_code | 2;
        weapon_popup.panels[1].packet.f4.rgbc.code = panel1_code | 2;
        EGSDisplayAddPoly(view, weapon_popup.panels);
        EGSDisplayAddPoly(views.interface_view, weapon_popup.panels + 1);
        EGSDisplayAddPoly(views.interface_view, weapon_popup.lines);
        EGSDisplayAddPoly(views.interface_view, weapon_popup.lines + 1);
        weapon = player_weapon_kind;
        icon = weapon_profile((weapon << 5) >> 5)->icon;
        interface_require_icon_group(icon);
        SpriteHideMulti(views.interface_view, interface_sprites.icons + icon);
        interface_carousel_build(weapon);
        marker = interface_sprites.ammo_text;
        marker = TextReplaceString(marker, " ");
        interface_sprites.ammo_text = (uint16)marker;
    }
    if (interface_sprites.carousel[3].x)
    {
        step = interface_sprites.carousel[3].x >> 1;
        if ((uint32)(interface_sprites.carousel[3].x + 32) >= 65)
            step = interface_sprites.carousel[3].x >> 2;
        if (!step)
            step = interface_sprites.carousel[3].x > 0 ? 1 : -1;
        for (idx = 0; idx < 7; ++idx)
        {
            SPRITE_GROUP *carousel = interface_sprites.carousel + idx;
            SpriteSetMultiXY(carousel, (sint16)((uint32)(sint32)carousel->x - (uint32)step), -80);
        }
    }
    if (dir)
    {
        interface_carousel_move(player_weapon_kind, dir);
        pending = dir;
        while (pending > 0)
        {
            actor = player_actor;
            --pending;
            WeaponSelect(actor, 27, 1);
        }
        while (pending < 0)
        {
            actor = player_actor;
            ++pending;
            WeaponSelect(actor, 28, 1);
        }
    }
advance:
    if (active)
    {
        next_tick = interface_weapon_select.ticks + 1;
    store_phase:
        interface_weapon_select.ticks = next_tick;
        return next_tick;
    }
    if ((sint32)interface_weapon_select.ticks < -4)
        return 1;
    if (interface_weapon_select.changed)
    {
        WeaponReload(((sint32)player_weapon_kind));
        CASRequestAction(((sint32)player_actor_index), 37);
    }
    else if ((sint32)interface_weapon_select.ticks < 2)
        WeaponSelect(player_actor, 27, 0);
    weapon = player_weapon_kind;
    interface_weapon_select.ticks = -5;
    interface_weapon_select.changed = 0;
    interface_weapon_select.weapon = weapon;
    InterfaceWeaponDisplayUpdate();
    pad_mode = interface_weapon_select.pad_mode;
restore_mode:
    if (pad_mode == 6)
        return 6;
    prev_mode = GameSysJoystickSetMode(pad_mode);
    interface_weapon_select.pad_mode = prev_mode;
    return prev_mode;
}

const char *const interface_diagnostic_text[INTERFACE_DIAGNOSTIC_TEXT_COUNT] = {"Status: ok", "diagnostic: ok", "power: ok", "monitoring..."};
const char *const interface_scope_text[INTERFACE_SCOPE_TEXT_COUNT] = {"Scope Pwr On", "Dest LMF", "Castor OK", "Mag On"};
const char *const interface_viral_text[INTERFACE_VIRAL_TEXT_COUNT] = {"Viral detector", "v 1.0c", "Init OK"};
const char interface_sniffer_prompt[] = "Plant beacon\non body";
const uint8 interface_mode_flags[8] = {1, 0, 0, 0, 1, 0, 1, 1};

typedef enum
{
    INTERFACE_ANIMATOR_SINT32_WORD,
    INTERFACE_ANIMATOR_UINT32_WORD,
    INTERFACE_ANIMATOR_SINT32_BYTE
} INTERFACE_ANIMATOR_KIND;

typedef struct
{
    INTERFACE_ANIMATOR_KIND kind;

    union
    {
        sint32 (*signed_word)(uint32 active);
        uint32 (*unsigned_word)(uint32 active);
        sint32 (*signed_byte)(uint8 active);
    } function;
} INTERFACE_ANIMATOR;

static const INTERFACE_ANIMATOR interface_animators[7] = {
    {INTERFACE_ANIMATOR_SINT32_WORD, {.signed_word = interface_panel_animate}     },
    {INTERFACE_ANIMATOR_UINT32_WORD, {.unsigned_word = interface_scope_animate}   },
    {INTERFACE_ANIMATOR_SINT32_WORD, {.signed_word = interface_side_panel_animate}},
    {INTERFACE_ANIMATOR_SINT32_BYTE, {.signed_byte = menu_frame_animate}          },
    {INTERFACE_ANIMATOR_SINT32_BYTE, {.signed_byte = interface_sniffer_animate}   },
    {INTERFACE_ANIMATOR_SINT32_BYTE, {.signed_byte = loading_transition}          },
    {INTERFACE_ANIMATOR_SINT32_BYTE, {.signed_byte = title}                       },
};

static uint32 interface_animate_element(uint32 mode, uint32 active)
{
    const INTERFACE_ANIMATOR *animator = &interface_animators[mode - 1];
    switch (animator->kind)
    {
        case INTERFACE_ANIMATOR_SINT32_WORD:
            return animator->function.signed_word(active);
        case INTERFACE_ANIMATOR_UINT32_WORD:
            return animator->function.unsigned_word(active);
        case INTERFACE_ANIMATOR_SINT32_BYTE:
            return animator->function.signed_byte((uint8)active);
        default:
            DEBUG_OUTPUT(fputs("SF: invalid native interface animator kind\n", stderr));
            abort();
    }
}

sint32 interface_transition_advance(uint32 enabled, sint32 *ticks)
{
    sint32 tick;
    FUNCTION_MARKER(0x80040B50, "SCUS_942.40");
    tick = *ticks;
    if ((uint8)enabled)
    {
        if (tick >= 13)
            return 0;
        ++tick;
        *ticks = tick;
        return tick < 13;
    }
    if (tick < 0)
        return 0;
    *ticks = tick - 1;
    return 1;
}

sint32 InterfaceSetMode(sint32 mode)
{
    sint32 prev;
    FUNCTION_MARKER(0x80044848, "SCUS_942.40");
    prev = interface_control.mode;
    if (mode != prev)
    {
        interface_control.needs_update = 1;
        interface_control.mode = mode;
        interface_control.phase = 9;
    }
    return prev;
}

sint32 InterfaceAnimate(void)
{
    uint32 activity = 0;
    uint32 idx, mode;
    FUNCTION_MARKER(0x8003B1FC, "SCUS_942.40");
    if (interface_control.needs_update != 0)
    {
        for (idx = 1; idx < 8; ++idx)
        {
            activity |= interface_animate_element(idx, idx == interface_control.mode);
        }
        if ((activity & 0xFF) == 0)
        {
            mode = interface_control.mode;
            interface_control.needs_update = 0;
            interface_control.phase = mode;
        }
    }
    interface_meter_update();
    return activity & 0xFF;
}

uint32 diagnostic_text(void)
{
    uint32 roll, window, choice;
    const char *text;
    FUNCTION_MARKER(0x80044900, "SCUS_942.40");
    roll = randPSX();
    window = interface_control.text_window;
    if (window == 255)
        return 255;
    choice = (sint32)roll >> 6;
    if ((roll & 63) != (game_update_clock & 63))
        return choice;
    text = interface_diagnostic_text[(choice & 12) >> 2];
    return (uint32)TextAddString((uint8)window, text, 20, (TEXT_GLYPH_BUFFER){0});
}

uint32 InterfaceForceOff(void)
{
    uint32 idx, xy0, xy2;
    FUNCTION_MARKER(0x8003B030, "SCUS_942.40");
    for (idx = 1; idx < INTERFACE_MODE_COUNT; ++idx)
    {
        if (interface_control.transition_ticks[idx] > 0)
            interface_control.transition_ticks[idx] = 1;
    }
    InterfaceSetMode(0);
    InterfaceAnimate();
    InterfaceAnimate();
    for (idx = 0; idx < 6; ++idx)
    {
        interface_meter.lines[idx].packet.line_f.p[1].xy = 0x04000400;
        interface_meter.lines[idx].packet.line_f.p[0].xy = 0x04000400;
    }
    xy0 = interface_meter.quads[0].packet.f4.p[0].xy;
    xy2 = interface_meter.quads[0].packet.f4.p[2].xy;
    interface_meter.quads[1].packet.f4.p[0].xy = xy0;
    interface_meter.quads[1].packet.f4.p[2].xy = xy2;
    for (idx = 0; idx < 4; ++idx)
    {
        xy0 = interface_meter.quads[idx].packet.f4.p[0].xy;
        xy2 = interface_meter.quads[idx].packet.f4.p[2].xy;
        interface_meter.quads[idx].packet.f4.p[1].xy = xy0;
        interface_meter.quads[idx].packet.f4.p[3].xy = xy2;
    }
    return 0;
}

static sint32 title(uint8 enabled)
{
    FUNCTION_MARKER(0x800447E4, "SCUS_942.40");
    if ((uint8)interface_transition_advance(enabled, &interface_control.transition_ticks[7]) == 0)
        return 0;
    return (uint8)title_animate_frame(enabled, interface_control.transition_ticks[7]);
}

static uint32 InterfaceUpdate(uint32 skip_npcs)
{
    FUNCTION_MARKER(0x8003FB14, "SCUS_942.40");
    if (skip_npcs == 0)
    {
        NPCLosCheck();
        NPCAim();
    }
    SniperUpdate();
    if (interface_control.mode == 1)
        reticle_update();
    if (interface_radar.enabled != 0 && interface_panel_fill[0].node != 0)
        interface_update_radar();
    WeaponUpdate();
    if (interface_control.needs_update != 0)
        InterfaceAnimate();
    else
    {
        if (interface_control.mode == 2 || interface_control.mode == 3)
            interface_update_random_countdown();
        else if (interface_control.mode == 5)
        {
            iInterfaceDoSniffer();
            diagnostic_text();
        }
        interface_meter_update();
    }
    return SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

uint32 interface_tick(void)
{
    FUNCTION_MARKER(0x8003FB0C, "SCUS_942.40");
    return InterfaceUpdate(game_mode.ending);
}

sint32 InterfaceSetup(void)
{
    VEC4 origin;
    uint32 idx, spr_idx, spr_count, pair;
    RENDER_PRIMITIVE *meter_line;
    SPRITE *spr;
    uint32 code, x, y, top_xy, bottom_xy;
    VIEW *view, *meter_view;
    uint16 w, h, marker;
    FUNCTION_MARKER(0x8003B320, "SCUS_942.40");
    origin.v[0] = view_interface_offset.v[0];
    origin.v[1] = view_interface_offset.v[1];
    origin.v[2] = view_interface_offset.v[2];
    origin.v[3] = view_interface_offset.v[3];
    interface_indicator.enabled = 0;
    interface_radar.target.v[0] = 0;
    interface_radar.target.v[1] = 0;
    interface_radar.target.v[2] = 0;
    interface_indicator.pos.v[0] = 0;
    interface_indicator.pos.v[1] = 0;
    interface_indicator.pos.v[2] = 0;
    EGSDeviceGraphicsGetResolution(&w, &h);
    view_create(NULL, &origin.xyz, 1, &view_interface_rect, 3, 3, 300, &views.interface_view);
    view = views.interface_view;
    view->flags = (uint16)(view->flags | 1);
    for (idx = 1; idx < INTERFACE_ICON_GROUP_COUNT; ++idx)
    {
        const INTERFACE_ICON_DEFINITION *desc = interface_icon_definition(idx);
        spr = SpriteGet(desc->first);
        spr_count = desc->count;
        SpriteSuperSetXY(spr, spr_count, 400, 400);
        SpriteCreateMulti(interface_sprites.icons + idx, spr_count, spr);
        for (spr_idx = 0; spr_idx < spr_count; ++spr_idx)
        {
            spr[spr_idx].depth = 0;
            spr[spr_idx].node = NULL;
        }
    }
    interface_sprites.cursor = *SpriteGet(0);
    interface_sprites.cursor.depth = 7;
    EGSTextureSetSpriteTransparency(&interface_sprites.cursor, 1);
    EGSDisplayAddSprite(views.interface_view, &interface_sprites.cursor);
    interface_sprites.cursor.image.h = 1;
    interface_sprites.cursor.image.w = 1;
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_fill + idx;
        EGSDisplayBuildPoly4F(prim, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        prim->depth = 3;
        prim->packet.f4.rgbc.code |= 2;
        prim->node = NULL;
    }
    EGSDisplayBuildPoly3G(&interface_panel_wedge, 0, 0x50FF67, 0x04000400, 0x04000400, 0x503028, 0x503028);
    code = interface_panel_wedge.packet.g3.p[0].rgbc.code;
    interface_panel_wedge.depth = 4;
    interface_panel_wedge.node = NULL;
    interface_panel_wedge.packet.g3.p[0].rgbc.code = code | 2;
    for (idx = 0; idx < 5; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_outline + idx;
        EGSDisplayBuildLineF(prim, 0xE77E6B, 0x04000400, 0x04000400);
        prim->depth = 2;
        prim->packet.line_f.rgbc.code |= 2;
        prim->node = NULL;
    }
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_direction + idx;
        EGSDisplayBuildPoly4F(prim, 0xE77E6B, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        prim->node = NULL;
        prim->packet.f4.rgbc.code |= 2;
    }
    interface_panel_colours.outline = 0xE77E6B;
    interface_panel_colours.fill = 0x503028;
    for (idx = 0; idx < 4; ++idx)
    {
        RENDER_PRIMITIVE *line = interface_panel_lines + idx;
        EGSDisplayBuildLineF(line, 0xE77E6B, 0x04000400, 0x04000400);
        line->depth = 2;
        line->packet.line_f.rgbc.code |= 2;
        line->node = NULL;
    }
    for (idx = 0; idx < 6; ++idx)
    {
        INTERFACE_RADAR_SLOT *radar = interface_radar_slot(idx);
        EGSDisplayBuildPoly4F(&radar->marker, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        radar->marker.node = NULL;
        radar->id = -1;
        EGSDisplayBuildPoly4G(&radar->glow, 0x400040, 0, 0, 0, 0, 255, 255, 255);
        radar->glow.depth = 3;
        radar->glow.packet.g4.p[0].rgbc.code |= 2;
        radar->glow.node = NULL;
        radar->threat = 0;
    }
    EGSDisplayBuildPoly4F(&interface_radar.selected, 0xFFFFFF, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    interface_radar.selected.depth = 1;
    interface_radar.selected.node = NULL;
    EGSDisplayBuildPoly3G(&interface_radar.heading, 0xFEC4C4, 0x50FF67, 0, 0, 0x75583E, 0x75583E);
    interface_radar.heading.node = NULL;
    EGSDisplayBuildPoly3G(&interface_radar.chase, 0xFEC4C4, 0, 0, 0, 0x75583E, 0x75583E);
    interface_radar.chase.node = NULL;
    interface_reticle.scale = 0;
    SniperInit();
    SpriteInitTemporary();
    interface_countdown.ticks = 0x7FFFFFFF;
    interface_countdown.limit = 0x7FFFFFFF;
    interface_weapon_select.weapon = 0;
    TextSpriteInitialize(interface_sprites.ammo_glyphs, INTERFACE_AMMO_GLYPH_COUNT);
    marker = (uint16)TextAddPersistentString("......", (TEXT_GLYPH_BUFFER){interface_sprites.ammo_glyphs, INTERFACE_AMMO_GLYPH_COUNT}, 400, 400);
    interface_sprites.ammo_text = marker;
    marker = (uint16)TextReplaceString(marker, "");
    interface_sprites.ammo_text = marker;
    TextSetStringIntensity(marker, 208, 208, 208);
    interface_countdown.text = 0xFFFF;
    TextSpriteInitialize(interface_countdown.glyphs, INTERFACE_COUNTDOWN_GLYPHS);
    TextSpriteInitialize(interface_meter.text_glyphs, INTERFACE_METER_TEXT_GLYPHS);
    interface_meter.text_handles[0] = 0xFFFF;
    interface_meter.text_handles[1] = 0xFFFF;
    interface_meter.text_handles[2] = 0xFFFF;
    for (idx = 0; idx < 4; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_meter.quads + idx;
        y = interface_meter_styles[idx].y;
        x = (uint16)interface_meter_styles[idx].x;
        top_xy = x | y << 16;
        bottom_xy = x | (y + 4) << 16;
        EGSDisplayBuildPoly4F(prim, interface_meter_styles[idx].colour, top_xy, top_xy, bottom_xy, bottom_xy);
        prim->packet.f4.rgbc.code |= 2;
        meter_view = views.interface_view;
        prim->depth = 1;
        prim->node = NULL;
        EGSDisplayAddPoly(meter_view, prim);
        if (idx > 0)
        {
            for (pair = 0; pair < 2; ++pair)
            {
                meter_line = interface_meter.lines + 2 * idx - 2 + pair;
                EGSDisplayBuildLineF(meter_line, 0xE77E6B, 0x04000400, 0x04000400);
                meter_view = views.interface_view;
                // authorized sf-interface-meter-line-node-reset repair
                meter_line->node = NULL;
                EGSDisplayAddPoly(meter_view, meter_line);
                meter_line->packet.line_f.rgbc.code |= 2;
                meter_line->depth = 0;
            }
        }
    }
    for (idx = 0; idx < 36; ++idx)
    {
        RENDER_PRIMITIVE *line = interface_lines + idx;
        EGSDisplayBuildLineF(line, 0x106010, 0x04000400, 0x04000400);
        line->packet.line_f.rgbc.code |= 2;
        line->node = NULL;
    }
    for (idx = 0; idx < 26; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_window.quads + idx;
        EGSDisplayBuildPoly4F(prim, 0x40FF40, 0, 0, 0, 0);
        prim->node = NULL;
    }
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_window.triangles + idx;
        EGSDisplayBuildPoly3F(prim, 0x106010, 0, 0, 0);
        prim->node = NULL;
    }
    for (idx = 45; idx < 59; ++idx)
    {
        spr = SpriteGet(idx);
        EGSTextureSetSpriteTransparency(SpriteGet(idx), 1);
        spr->image.b = 64;
        spr->image.g = 64;
        spr->image.r = 64;
        spr->node = NULL;
    }
    interface_sprites.vertical_dir = NULL;
    interface_sprites.horizontal_dir = SpriteGet(51);
    InterfaceSetMode(0);
    interface_control.needs_update = 1;
    for (idx = 0; idx < INTERFACE_MODE_COUNT; ++idx)
    {
        interface_control.transition_ticks[INTERFACE_MODE_COUNT - 1u - idx] = -1;
    }
    interface_panel_set_colours(0x503028, 0xE77E6B, 0xD0D0D0);
    interface_weapon_select.ticks = 0xFFFFFFFB;
    InterfaceSetAddLevelSpecificNPCCallback(NULL);
    InterfaceSetRadarWorldRadius(60);
    SysPostMessage(14, 4, 65534, 65534, 0, 0, 0, 0);
    return interface_palette_upload();
}

static sint32 InterfaceCountdownDisplay(void);
static const uint8 countdown_mode1_colour[3] = {
    0x28,
    0x30,
    0x50,
};

INTERFACE_COUNTDOWN interface_countdown = {.text = 0xFFFF, .colour_phase = 5, .enabled = 1};

static uint32 InterfaceCountdownUpdate(uint32 enabled)
{
    uint16 marker;
    FUNCTION_MARKER(0x8004008C, "SCUS_942.40");
    if (enabled == 0)
        return 0;
    if ((sint32)interface_countdown.ticks < ((sint32)interface_countdown.limit))
    {
        COUNTDOWN_COMPLETION completion = interface_countdown.completion;
        if (!completion)
        {
            DEBUG_OUTPUT(fputs("SF: missing countdown completion\n", stderr));
            abort();
        }
        (void)completion();
        interface_countdown.ticks = 0x7FFFFFFF;
        interface_countdown.limit = 0x7FFFFFFF;
        return 0x7FFFFFFF;
    }
    marker = interface_countdown.text;
    interface_countdown.ticks = (uint32)(sint32)interface_countdown.ticks - 1;
    if (marker == 0xFFFF)
        return 0xFFFF;
    InterfaceCountdownDisplay();
    return SysPostMessage(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

uint32 countdown_update(void)
{
    FUNCTION_MARKER(0x80040088, "SCUS_942.40");
    return InterfaceCountdownUpdate(interface_countdown.enabled);
}

uint32 InterfaceStartCountdown(sint16 start, sint16 limit, COUNTDOWN_COMPLETION callback)
{
    uint32 marker;
    const char *text;
    FUNCTION_MARKER(0x800401A0, "SCUS_942.40");
    interface_countdown.completion = callback;
    interface_countdown.ticks = start * 20;
    text = "00:00:00";
    interface_countdown.limit = limit * 20;
    marker = TextAddPersistentString(text, (TEXT_GLYPH_BUFFER){interface_countdown.glyphs, INTERFACE_COUNTDOWN_GLYPHS}, -153, 50);
    interface_countdown.text = (uint16)marker;
    TextSetStringJustification(marker & 0xFFFF, 0);
    SysPostMessage(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    // authorized sf-countdown-new-text-colour-cache repair
    interface_countdown.colour_phase = 5;
    InterfaceCountdownDisplay();
    interface_countdown.colour_phase = 5;
    return 5;
}

static sint32 InterfaceCountdownDisplay(void)
{
    sint32 minutes = 0, seconds = 0, fraction = 0, subticks;
    uint32 prev, units, marker;
    uint8 r, g, b;
    char text[9];
    FUNCTION_MARKER(0x8003FE58, "SCUS_942.40");
    if ((sint32)interface_countdown.ticks <= 0)
        interface_countdown.fraction_digit = 0;
    else
    {
        minutes = (sint32)interface_countdown.ticks / 1200;
        subticks = (sint32)interface_countdown.ticks % 1200;
        seconds = subticks / 20;
        fraction = subticks % 20 / 3;
        if (!fraction && !seconds)
            interface_countdown.fraction_digit = 0;
        else
        {
            prev = interface_countdown.fraction_digit;
            units = prev - 7;
            interface_countdown.fraction_digit = units;
            if ((sint32)units < 0)
                interface_countdown.fraction_digit = prev + 3;
        }
    }
    marker = interface_countdown.text;
    units = interface_countdown.fraction_digit;
    text[2] = ':';
    text[5] = ':';
    text[6] = (char)(fraction + '0');
    text[8] = 0;
    text[7] = (char)(units + '0');
    text[0] = (char)(minutes / 10 + '0');
    text[1] = (char)(minutes % 10 + '0');
    text[3] = (char)(seconds / 10 + '0');
    text[4] = (char)(seconds % 10 + '0');
    marker = TextReplaceString((uint16)marker, text);
    interface_countdown.text = (uint16)marker;
    if (minutes <= 0)
    {
        if (interface_countdown.colour_phase == 1)
            return 1;
        interface_countdown.colour_phase = 1;
        r = 192;
        g = 80;
        b = 96;
    }
    else
    {
        if (interface_countdown.colour_phase == 2)
            return 1;
        interface_countdown.colour_phase = 2;
        if (interface_control.mode == 1)
        {
            r = countdown_mode1_colour[0];
            g = countdown_mode1_colour[1];
            b = countdown_mode1_colour[2];
            r = (uint8)(r + 20);
            g = (uint8)(g + 30);
            b = (uint8)(b + 40);
        }
        else
        {
            r = (uint8)interface_panel_colours.text;
            g = (uint8)(interface_panel_colours.text >> 8);
            b = (uint8)(interface_panel_colours.text >> 16);
        }
    }
    return (sint32)TextSetStringIntensity((uint16)marker, r, g, b);
}

void InterfaceStartCountdownAfterGameCam(sint16 start, sint16 limit, COUNTDOWN_COMPLETION callback)
{
    FUNCTION_MARKER(0x80040154, "SCUS_942.40");
    interface_countdown.deferred_start = start;
    interface_countdown.deferred_limit = limit;
    interface_countdown.deferred_completion = callback;
    SysExeTickQueueTimer(&GameCamCheckScriptCamDoneCallback_timer, 20, (uintptr)&countdown_camera_completion, 0);
}

sint32 countdown_start(void)
{
    COUNTDOWN_COMPLETION callback;
    FUNCTION_MARKER(0x80040128, "SCUS_942.40");
    callback = interface_countdown.deferred_completion;
    return (sint32)InterfaceStartCountdown(interface_countdown.deferred_start, interface_countdown.deferred_limit, callback);
}

static uint32 InterfaceCountdownPause(uint32 disabled)
{
    uint32 enabled;
    FUNCTION_MARKER(0x8003FE00, "SCUS_942.40");
    enabled = disabled == 0;
    interface_countdown.enabled = enabled;
    if (enabled && interface_countdown.text != 0xFFFF)
        return SysPostMessage(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    return 0xFFFF;
}

sint16 GetStereoMode(void)
{
    FUNCTION_MARKER(0x80040288, "SCUS_942.40");
    return (sint16)(uint16)interface_countdown.ticks;
}

uint32 InterfaceCountdownAbort(void)
{
    FUNCTION_MARKER(0x8004024C, "SCUS_942.40");
    TextRemoveString(interface_countdown.text);
    interface_countdown.text = 0xFFFF;
    interface_countdown.ticks = 0;
    return 0xFFFF;
}

void InterfaceCountdownReset(uint32 ticks)
{
    FUNCTION_MARKER(0x8004027C, "SCUS_942.40");
    interface_countdown.ticks = ticks;
}

#include "camera.h"
#include "render.h"

INTERFACE_INDICATOR interface_indicator;

sint32 InterfaceViralRadarInit(void)
{
    VIEW *view;
    FUNCTION_MARKER(0x8003CD50, "SCUS_942.40");
    EGSDisplayBuildPoly4F(&interface_indicator.quad, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    view = views.interface_view;
    interface_indicator.quad.node = NULL;
    interface_indicator.quad.depth = 2;
    EGSDisplayAddPoly(view, &interface_indicator.quad);
    interface_indicator.enabled = 1;
    return 1;
}

uint32 InterfaceAddBomb(sint32 id)
{
    GAME_OBJECT *actor;
    uint32 x, y, z, position_code;
    FUNCTION_MARKER(0x8003CDCC, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    x = actor->animation->frame->world.t[0];
    interface_indicator.pos.v[0] = x;
    y = actor->animation->frame->world.t[1];
    interface_indicator.pos.v[1] = y;
    z = actor->animation->frame->world.t[2];
    y = 0 - y;
    interface_indicator.pos.v[1] = y;
    interface_indicator.pos.v[2] = z;
    position_code = z;
    if (x == 0 && y == 0)
    {
        position_code = 1;
        if (z == 0)
            interface_indicator.pos.v[1] = 1;
    }
    interface_indicator.id = (uint32)id;
    return position_code;
}

uint32 InterfaceDeleteBomb(void)
{
    FUNCTION_MARKER(0x8003CE88, "SCUS_942.40");
    interface_indicator.quad.packet.f4.p[3].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[2].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[1].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[0].xy = 0x04000400;
    interface_indicator.pos.v[0] = 0;
    interface_indicator.pos.v[1] = 0;
    interface_indicator.pos.v[2] = 0;
    return 0x04000400;
}

static uint32 dialog_animation_point(uint32 x, uint32 y)
{
    return x & 0xFFFF | y << 16;
}

sint32 interface_sniffer_animate(uint8 active)
{
    RENDER_PRIMITIVE *line;
    uint32 tick, window, idx, travel, bottom_bits, top_bits, lower_bits, xy;
    const char *label;
    uint32 left_bits, right_bits, outer_x, inner_x, left, inner_left;
    uint32 top, inner_top, notch_top, notch_bottom;
    sint32 vspan, hspan, half_w, half_h, notch, inset_x, inset_y, outer_y, inner_y;
    FUNCTION_MARKER(0x80044008, "SCUS_942.40");
    if (interface_control.transition_ticks[5] < 0 && interface_lines[0].node)
        return interface_control.mode == 5;
    if (!(uint8)interface_transition_advance(active, &interface_control.transition_ticks[5]))
        return 0;
    tick = interface_control.transition_ticks[5];
    if (active)
    {
        if ((sint32)tick >= 9 && interface_control.text_window == 255)
        {
            window = (uint8)TextAddWindow(-132, 36, 100, 100);
            interface_control.text_window = (uint8)window;
            TextSetWindowMini((uint8)window, 1);
            TextSetWindowColor(interface_control.text_window, 127, 82, 39);
            TextSetWindowJustification(interface_control.text_window, 1);
            window = interface_control.text_window;
            label = interface_viral_text[0];
            TextAddString((uint8)window, label, 45, (TEXT_GLYPH_BUFFER){0});
            window = interface_control.text_window;
            label = interface_viral_text[1];
            TextAddString((uint8)window, label, 45, (TEXT_GLYPH_BUFFER){0});
            window = interface_control.text_window;
            label = interface_viral_text[2];
            TextAddString((uint8)window, label, 30, (TEXT_GLYPH_BUFFER){0});
        }
    }
    else if (interface_control.text_window != 255)
    {
        SysPlaySong(2, 36, 0, 0);
        TextRemoveWindowNow(interface_control.text_window);
        interface_control.text_window = 255;
    }
    if (!tick && active)
    {
        EGSDisplayInfraredOn(game_camera.view, 1);
        interface_panel_set_colours(0x1E5080, 0x4DAEFF, 0x20D0D0);
        SysPlaySong(2, 35, 0, 0);
        for (idx = 0; idx < 28; ++idx)
        {
            line = interface_lines + idx;
            EGSDisplayBuildLineF(line, 0x4DAEFF, 0, 0);
            EGSDisplayAddPoly(views.interface_view, line);
        }
        interface_lines[0].packet.line_f.p[0].xy = 0x00780000;
        interface_lines[1].packet.line_f.p[0].xy = 0xFF880000;
        interface_lines[6].packet.line_f.p[0].xy = 192;
        interface_lines[7].packet.line_f.p[0].xy = 0xFF40;
    }
    else if ((sint32)tick < 0 && !active)
    {
        EGSDisplayInfraredOff(game_camera.view);
        interface_panel_set_colours(0x503028, 0xE77E6B, 0xD0D0D0);
        for (idx = 0; idx < 28; ++idx)
        {
            EGSDisplayDeletePoly(views.interface_view, interface_lines + idx);
        }
    }
    travel = 5 * tick;
    vspan = 120 - 2 * travel;
    if (vspan < 26)
        vspan = 26;
    bottom_bits = (uint32)vspan << 16;
    top_bits = (0 - (uint32)vspan) << 16;
    lower_bits = ((uint32)vspan + 8) << 16;
    interface_lines[0].packet.line_f.p[1].xy = bottom_bits;
    interface_lines[2].packet.line_f.p[1].xy = bottom_bits | 42;
    interface_lines[1].packet.line_f.p[1].xy = top_bits;
    interface_lines[3].packet.line_f.p[1].xy = top_bits | 42;
    interface_lines[3].packet.line_f.p[0].xy = top_bits | 0xFFD6;
    interface_lines[4].packet.line_f.p[1].xy = lower_bits | 0xFFD6;
    interface_lines[5].packet.line_f.p[0].xy = lower_bits | 0xFFD6;
    interface_lines[5].packet.line_f.p[1].xy = lower_bits | 0xFFE0;
    interface_lines[2].packet.line_f.p[0].xy = bottom_bits | 0xFFD6;
    interface_lines[4].packet.line_f.p[0].xy = bottom_bits | 0xFFD6;
    hspan = 192 - (tick << 4);
    if (hspan < 36)
        hspan = 36;
    right_bits = (uint16)hspan;
    left_bits = (0 - right_bits) & 0xFFFF;
    interface_lines[8].packet.line_f.p[0].xy = right_bits | 0x000A0000;
    interface_lines[6].packet.line_f.p[1].xy = right_bits;
    interface_lines[7].packet.line_f.p[1].xy = left_bits;
    interface_lines[8].packet.line_f.p[1].xy = right_bits | 0xFFF60000;
    interface_lines[9].packet.line_f.p[0].xy = left_bits | 0x000A0000;
    interface_lines[9].packet.line_f.p[1].xy = left_bits | 0xFFF60000;
    half_w = (sint32)(58 * tick) / 12 - 29;
    if (half_w < 0)
        half_w = 0;
    half_h = (sint32)(8 * travel) / 12 - 20;
    if (half_h < 0)
        half_h = 0;
    notch = half_h - 7;
    if (half_w || half_h)
    {
        left_bits = (0 - (uint32)half_w) & 0xFFFF;
        right_bits = half_w & 0xFFFF;
        top_bits = (0 - (uint32)half_h) << 16;
        bottom_bits = (uint32)half_h << 16;
        notch_top = (0 - (uint32)notch) << 16;
        notch_bottom = (uint32)notch << 16;
        interface_lines[10].packet.line_f.p[0].xy = left_bits | notch_top;
        interface_lines[11].packet.line_f.p[0].xy = left_bits | top_bits;
        interface_lines[10].packet.line_f.p[1].xy = left_bits | top_bits;
        interface_lines[12].packet.line_f.p[0].xy = right_bits | top_bits;
        interface_lines[11].packet.line_f.p[1].xy = right_bits | top_bits;
        interface_lines[13].packet.line_f.p[0].xy = right_bits | bottom_bits;
        interface_lines[12].packet.line_f.p[1].xy = right_bits | bottom_bits;
        interface_lines[14].packet.line_f.p[0].xy = left_bits | bottom_bits;
        interface_lines[13].packet.line_f.p[1].xy = left_bits | bottom_bits;
        interface_lines[14].packet.line_f.p[1].xy = left_bits | notch_bottom;
        interface_lines[15].packet.line_f.p[0].xy = right_bits | notch_top;
        interface_lines[16].packet.line_f.p[0].xy = right_bits | top_bits;
        interface_lines[15].packet.line_f.p[1].xy = right_bits | top_bits;
        interface_lines[17].packet.line_f.p[0].xy = left_bits | top_bits;
        interface_lines[16].packet.line_f.p[1].xy = left_bits | top_bits;
        interface_lines[18].packet.line_f.p[0].xy = left_bits | bottom_bits;
        interface_lines[17].packet.line_f.p[1].xy = left_bits | bottom_bits;
        interface_lines[19].packet.line_f.p[0].xy = right_bits | bottom_bits;
        interface_lines[18].packet.line_f.p[1].xy = right_bits | bottom_bits;
        interface_lines[19].packet.line_f.p[1].xy = right_bits | notch_bottom;
    }
    else
        for (idx = 0; idx < 10; ++idx)
        {
            interface_lines[19 - idx].packet.line_f.p[1].xy = 0x04000400;
            interface_lines[19 - idx].packet.line_f.p[0].xy = 0x04000400;
        }
    outer_x = 11 * tick;
    inset_x = (sint32)(32 * tick) / 12;
    if (inset_x >= 17)
        inset_x = 16;
    inner_x = outer_x - inset_x;
    if ((sint32)inner_x < 0)
        inner_x = 0;
    outer_y = (sint32)(41 * tick) / 12;
    inset_y = (sint32)(16 * tick) / 12;
    if (inset_y >= 9)
        inset_y = 8;
    inner_y = (uint32)outer_y - (uint32)inset_y;
    if (inner_y < 0)
        inner_y = 0;
    left = 0 - outer_x;
    inner_left = 0 - inner_x;
    top = 0 - (uint32)outer_y;
    inner_top = 0 - (uint32)inner_y;
    xy = dialog_animation_point(left, top);
    interface_lines[21].packet.line_f.p[0].xy = xy;
    interface_lines[20].packet.line_f.p[0].xy = xy;
    interface_lines[20].packet.line_f.p[1].xy = dialog_animation_point(left, inner_top);
    interface_lines[21].packet.line_f.p[1].xy = dialog_animation_point(inner_left, top);
    interface_lines[22].packet.line_f.p[1].xy = dialog_animation_point(outer_x, inner_top);
    interface_lines[23].packet.line_f.p[1].xy = dialog_animation_point(inner_x, top);
    xy = dialog_animation_point(outer_x, top);
    interface_lines[23].packet.line_f.p[0].xy = xy;
    interface_lines[22].packet.line_f.p[0].xy = xy;
    xy = dialog_animation_point(outer_x, outer_y);
    interface_lines[25].packet.line_f.p[0].xy = xy;
    interface_lines[24].packet.line_f.p[0].xy = xy;
    interface_lines[24].packet.line_f.p[1].xy = dialog_animation_point(outer_x, inner_y);
    interface_lines[25].packet.line_f.p[1].xy = dialog_animation_point(inner_x, outer_y);
    xy = dialog_animation_point(left, outer_y);
    interface_lines[27].packet.line_f.p[0].xy = xy;
    interface_lines[26].packet.line_f.p[0].xy = xy;
    interface_lines[26].packet.line_f.p[1].xy = dialog_animation_point(left, inner_y);
    interface_lines[27].packet.line_f.p[1].xy = dialog_animation_point(inner_left, outer_y);
    return 1;
}

uintptr iInterfaceDoSniffer(void)
{
    VEC3 proj;
    sint32 target_gap, gap, step, abs_x, abs_y;
    uint32 rgbc, window, x0, x1, x6, x7;
    uintptr repaint_code;
    uint32 left_end;
    RENDER_PRIMITIVE *prim;
    uint16 marker;
    sint32 idx;
    FUNCTION_MARKER(0x80044E68, "SCUS_942.40");
    rgbc = 0x404DAEFF;
    target_gap = 0;
    if (interface_indicator.pos.v[0] || interface_indicator.pos.v[1] || interface_indicator.pos.v[2])
    {
        view_project_point(&interface_indicator.pos, game_camera.view, &proj);
        if (proj.v[2] > 0)
        {
            abs_x = proj.v[0];
            if (abs_x < 0)
                abs_x = 0 - (uint32)abs_x;
            if (abs_x < 51)
            {
                abs_y = proj.v[1];
                if (abs_y < 0)
                    abs_y = 0 - (uint32)abs_y;
                if (abs_y < 21)
                    target_gap = 30;
            }
        }
    }
    gap = (sint16)(interface_lines[10].packet.line_f.p[0].xy - interface_lines[17].packet.line_f.p[0].xy);
    gap /= 2;
    if (target_gap > gap + 5)
        target_gap = gap + 5;
    if (target_gap < gap - 5)
        target_gap = gap - 5;
    if (target_gap == 30)
    {
        if (game_update_clock & 4)
            rgbc = 0x40070EDB;
        if (interface_control.sniffer_text == 0xFFFF)
        {
            window = interface_control.text_window;
            const char *text = interface_sniffer_prompt;
            marker = (uint16)TextAddString((uint8)window, text, -1, (TEXT_GLYPH_BUFFER){0});
            interface_control.sniffer_text = marker;
            TextStringMakeNoise(marker, 1);
        }
    }
    else
    {
        marker = interface_control.sniffer_text;
        if (marker != 0xFFFF)
        {
            TextRemoveString(marker);
            interface_control.sniffer_text = 0xFFFF;
        }
    }
    repaint_code = interface_lines[10].packet.line_f.rgbc.rgbc;
    step = target_gap - gap;
    if (repaint_code != rgbc)
    {
        prim = interface_lines + 27;
        for (idx = 0; idx < 18; ++idx)
        {
            prim->packet.line_f.rgbc.rgbc = rgbc;
            --prim;
        }
        repaint_code = (uintptr)prim;
    }
    if (!step)
        return repaint_code;
    prim = interface_lines + 10;
    for (idx = 0; idx < 5; ++idx)
    {
        x0 = (uint16)prim->packet.line_f.p[0].x;
        x1 = (uint16)prim->packet.line_f.p[1].x;
        prim->packet.line_f.p[0].x = (uint16)(x0 + step);
        prim->packet.line_f.p[1].x = (uint16)(x1 + step);
        ++prim;
    }
    prim = interface_lines + 15;
    for (idx = 0; idx < 5; ++idx)
    {
        x0 = (uint16)prim->packet.line_f.p[0].x;
        x1 = (uint16)prim->packet.line_f.p[1].x;
        prim->packet.line_f.p[0].x = (uint16)(x0 - step);
        prim->packet.line_f.p[1].x = (uint16)(x1 - step);
        ++prim;
    }
    x6 = (uint16)interface_lines[6].packet.line_f.p[1].x;
    x7 = (uint16)interface_lines[7].packet.line_f.p[1].x;
    interface_lines[6].packet.line_f.p[1].x = (uint16)(x6 + step);
    x0 = (uint16)interface_lines[8].packet.line_f.p[0].x;
    interface_lines[7].packet.line_f.p[1].x = (uint16)(x7 - step);
    x1 = (uint16)interface_lines[8].packet.line_f.p[1].x;
    interface_lines[8].packet.line_f.p[0].x = (uint16)(x0 + step);
    x0 = (uint16)interface_lines[9].packet.line_f.p[0].x;
    interface_lines[8].packet.line_f.p[1].x = (uint16)(x1 + step);
    x1 = (uint16)interface_lines[9].packet.line_f.p[1].x;
    left_end = x0 - step;
    interface_lines[9].packet.line_f.p[0].x = (uint16)left_end;
    interface_lines[9].packet.line_f.p[1].x = (uint16)(x1 - step);
    return left_end;
}

sint32 interface_update_indicator(const VECTOR *pos)
{
    FUNCTION_MARKER(0x8003CED0, "SCUS_942.40");
    sint32 abs_x, abs_y;
    uint32 pulse, shade, radius, code;
    if (!pos)
        goto inactive;
    abs_x = pos->vx;
    if (abs_x < 0)
        abs_x = 0u - abs_x;
    if (abs_x >= 24)
        goto inactive;
    abs_y = pos->vy;
    if (abs_y < 0)
        abs_y = 0u - abs_y;
    if (abs_y >= 20)
        goto inactive;
    pulse = ~game_update_clock & 7;
    shade = pulse << 5;
    interface_indicator.quad.packet.f4.rgbc.rgbc = (shade | 31) << 16 | shade << 8 | shade | 0x28000000;
    radius = pulse >> 1;
    InterfacePlaceQuad(&interface_indicator.quad, (sint32)((uint32)((uint16)pos->vx) + 0xFF67 & 0xFFFF | ((uint32)((uint16)pos->vy) + 0x50 & 0xFFFF) << 16), (sint16)radius, radius);
    code = interface_indicator.quad.packet.f4.rgbc.code | 2;
    interface_indicator.quad.packet.f4.rgbc.code = code;
    return code;
inactive:
    interface_indicator.quad.packet.f4.p[0].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[1].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[2].xy = 0x04000400;
    return 0x04000400;
}

RENDER_PRIMITIVE interface_lines[INTERFACE_LINES];

void interface_lines_build(RENDER_PRIMITIVE *lines, sint32 count, sint32 colour, sint32 transparent)
{
    RENDER_PRIMITIVE *primitive = lines;
    sint32 index;
    FUNCTION_MARKER(0x80040FDC, "SCUS_942.40");
    colour = colour & 0xFFFFFF | 0x40000000;
    for (index = 0; index < count; ++index)
    {
        EGSDisplayBuildLineF(primitive, colour, 0x04000400, 0x04000400);
        primitive->packet.line_f.rgbc.code = (uint8)(transparent ? primitive->packet.line_f.rgbc.code | 2 : primitive->packet.line_f.rgbc.code & 0xFD);
        if (!primitive->node)
            EGSDisplayAddPoly(views.interface_view, primitive);
        ++primitive;
    }
}

#include "target.h"

static sint32 interface_meter_animate_pair(sint32 idx, uint32 enabled);

INTERFACE_METER interface_meter = {
    .text_handles = {0xFFFF, 0xFFFF, 0xFFFF}
};

/* meter styles from MAIN 80011b68 and 80011b78 */
const INTERFACE_METER_STYLE interface_meter_styles[INTERFACE_METER_QUADS] = {
    {0xFF9696, -174, -94},
    {0x6464FF, -174, -94},
    {0x64FF64, -174, -64},
    {0x6464FF, -174, -79},
};

sint8 interface_anchor(const void *visual)
{
    uintptr address = (uintptr)visual;
    if (address - (uintptr)&interface_meter < sizeof(interface_meter) ||
        address - (uintptr)interface_countdown.glyphs < sizeof(interface_countdown.glyphs) ||
        address - (uintptr)interface_panel_lines < sizeof(interface_panel_lines) ||
        address - (uintptr)interface_panel_fill < sizeof(interface_panel_fill) ||
        address - (uintptr)interface_panel_direction < sizeof(interface_panel_direction) ||
        address - (uintptr)interface_panel_outline < sizeof(interface_panel_outline) ||
        visual == &interface_panel_wedge || visual == &interface_radar.heading ||
        visual == &interface_radar.chase || visual == &interface_radar.selected ||
        visual == &interface_indicator.quad)
    {
        return -1;
    }
    for (uint32 i = 0; i < INTERFACE_RADAR_SLOTS; ++i)
    {
        if (visual == &interface_radar.slots[i].marker || visual == &interface_radar.slots[i].glow)
        {
            return -1;
        }
    }
    if (address - (uintptr)interface_sprites.ammo_glyphs < sizeof(interface_sprites.ammo_glyphs))
    {
        return 1;
    }
    for (uint32 i = 0; i < INTERFACE_ICON_GROUP_COUNT; ++i)
    {
        const SPRITE_GROUP *group = &interface_sprites.icons[i];
        if (group->sprites && group->count > 0 && address - (uintptr)group->sprites < (uint64)(uint32)group->count * sizeof(SPRITE))
        {
            return 1;
        }
    }
    return 0;
}

sint32 interface_meter_update(void)
{
    GAME_OBJECT *player;
    OBJECT_PARAMETERS *params;
    TARGET_CONTROL *tracking;
    uint32 r, rgb, code, pulse, x0, x2;
    const char *label = NULL;
    uint16 marker;
    sint32 armor_goal = 0, health_goal = 0, armor_width, health_width;
    sint32 next_armor, next_health, health_end;
    sint32 aim_goal, aim_width, next_aim, right, left;
    sint32 danger_goal, danger_width, next_danger, visibility;
    FUNCTION_MARKER(0x8003DB64, "SCUS_942.40");
    if (interface_mode_flags[interface_control.mode] == 0)
    {
        player = player_actor;
        if (player != 0)
        {
            params = player->parameters;
            armor_goal = (sint16)params->health;
            health_goal = (sint16)params->damage_context;
            armor_goal /= 12;
            health_goal /= 3;
            if (armor_goal == 0)
            {
                pulse = (rcos((sint32)(game_update_clock << 8)) + 4096) >> 5;
                r = (pulse * 255) >> 8;
                label = "health";
                interface_meter.quads[1].packet.f4.rgbc.rgbc = r | 0x28000000;
            }
            else
            {
                rgb = interface_meter_styles[1].colour;
                interface_meter.quads[1].packet.f4.rgbc.rgbc = rgb | 0x28000000;
                code = interface_meter.quads[1].packet.f4.rgbc.code;
                label = "armor";
                interface_meter.quads[1].packet.f4.rgbc.code = code | 2;
            }
        }
    }
    health_width = interface_meter.quads[1].packet.f4.p[1].x - interface_meter.quads[0].packet.f4.p[0].x;
    armor_width = interface_meter.quads[0].packet.f4.p[1].x - interface_meter.quads[0].packet.f4.p[0].x;
    if (label)
    {
        marker = interface_meter.text_handles[0];
        if (marker == 0xFFFF)
        {
            marker = (uint16)TextAddPersistentString(label, (TEXT_GLYPH_BUFFER){interface_meter.text_glyphs, 6}, -172, -102);
            interface_meter.text_handles[0] = marker;
            if (marker != 0xFFFF)
            {
                TextSetStringIntensity(marker, ((uint8)interface_panel_colours.text), ((uint8)(interface_panel_colours.text >> 8)), ((uint8)(interface_panel_colours.text >> 16)));
            }
        }
        else if (armor_width > 0 && armor_goal == 0)
        {
            marker = (uint16)TextReplaceString(marker, label);
            interface_meter.text_handles[0] = marker;
        }
        else if (armor_width == 0 && armor_goal > 0)
        {
            marker = interface_meter.text_handles[0];
            marker = (uint16)TextReplaceString(marker, label);
            interface_meter.text_handles[0] = marker;
        }
    }
    else
    {
        marker = interface_meter.text_handles[0];
        if (marker != 0xFFFF)
        {
            TextRemoveString(marker);
            interface_meter.text_handles[0] = 0xFFFF;
        }
    }
    interface_meter_animate_pair(0, interface_mode_flags[interface_control.mode] == 0);
    if (armor_goal != armor_width)
    {
        next_armor = armor_width - 5;
        if (armor_goal >= next_armor)
            next_armor = armor_goal;
        if (armor_width + 5 < next_armor)
            next_armor = armor_width + 5;
        x0 = (uint16)interface_meter.quads[0].packet.f4.p[0].x;
        x2 = (uint16)interface_meter.quads[0].packet.f4.p[2].x;
        interface_meter.quads[1].packet.f4.p[0].x = (uint16)(x0 + next_armor);
        interface_meter.quads[0].packet.f4.p[1].x = (uint16)(x0 + next_armor);
        interface_meter.quads[1].packet.f4.p[2].x = (uint16)(x2 + next_armor);
        interface_meter.quads[0].packet.f4.p[3].x = (uint16)(x2 + next_armor);
        health_end = health_goal >= next_armor ? health_goal : next_armor;
    }
    else
        health_end = health_goal >= armor_goal ? health_goal : armor_goal;
    if (health_end != health_width)
    {
        next_health = health_width - 5;
        if (health_end >= next_health)
            next_health = health_end;
        if (health_width + 5 < next_health)
            next_health = health_width + 5;
        x0 = (uint16)interface_meter.quads[0].packet.f4.p[0].x;
        x2 = (uint16)interface_meter.quads[0].packet.f4.p[2].x;
        interface_meter.quads[1].packet.f4.p[1].x = (uint16)(x0 + next_health);
        interface_meter.quads[1].packet.f4.p[3].x = (uint16)(x2 + next_health);
    }
    aim_goal = -1;
    if (interface_mode_flags[interface_control.mode] == 0)
    {
        player = player_actor;
        if (player != 0)
        {
            tracking = player->target;
            if (tracking->target_identity >= 0 && target_tracking.locked != 0)
            {
                aim_goal = (sint16)tracking->probability;
                if (aim_goal >= 101)
                    aim_goal = 100;
                aim_goal /= 2;
            }
        }
    }
    rgb = interface_meter_styles[2].colour;
    right = interface_meter.quads[2].packet.f4.p[1].x;
    marker = interface_meter.text_handles[1];
    interface_meter.quads[2].packet.f4.rgbc.rgbc = rgb | 0x28000000;
    code = interface_meter.quads[2].packet.f4.rgbc.code;
    left = interface_meter.quads[2].packet.f4.p[0].x;
    interface_meter.quads[2].packet.f4.rgbc.code = code | 2;
    aim_width = right - left;
    if (marker == 0xFFFF)
    {
        if (aim_goal >= 0)
        {
            label = "target";
            marker = (uint16)TextAddPersistentString(label, (TEXT_GLYPH_BUFFER){interface_meter.text_glyphs + 6, 6}, -172, -72);
            interface_meter.text_handles[1] = marker;
            if (marker != 0xFFFF)
            {
                TextSetStringIntensity(marker, ((uint8)interface_panel_colours.text), ((uint8)(interface_panel_colours.text >> 8)), ((uint8)(interface_panel_colours.text >> 16)));
            }
        }
    }
    else if (aim_goal < 0)
    {
        TextRemoveString(marker);
        interface_meter.text_handles[1] = 0xFFFF;
    }
    interface_meter_animate_pair(1, aim_goal != -1);
    if (aim_goal < 0)
        aim_goal = 0;
    if (aim_goal != aim_width)
    {
        next_aim = aim_width - 5;
        if (aim_goal >= next_aim)
            next_aim = aim_goal;
        if (aim_width + 5 < next_aim)
            next_aim = aim_width + 5;
        x0 = (uint16)interface_meter.quads[2].packet.f4.p[0].x;
        x2 = (uint16)interface_meter.quads[2].packet.f4.p[2].x;
        interface_meter.quads[2].packet.f4.p[1].x = (uint16)(x0 + next_aim);
        interface_meter.quads[2].packet.f4.p[3].x = (uint16)(x2 + next_aim);
    }
    danger_goal = 0;
    if (interface_mode_flags[interface_control.mode] == 0)
    {
        visibility = 50 * interface_radar.visibility_weight;
        if (visibility < 0)
            danger_goal = ((sint32)(0u - visibility) >> 12) + 50;
        else
            danger_goal = 50 - (visibility >> 12);
        if (danger_goal < 3)
            danger_goal = 0;
        else if (danger_goal >= 51)
            danger_goal = 50;
    }
    if (danger_goal >= 49)
    {
        pulse = (rcos((sint32)(game_update_clock << 8)) + 4096) >> 5;
        r = ((256 - pulse) * 255) >> 8;
        interface_meter.quads[3].packet.f4.rgbc.rgbc = r | 0x28000000;
    }
    else
    {
        rgb = interface_meter_styles[3].colour;
        interface_meter.quads[3].packet.f4.rgbc.rgbc = rgb | 0x28000000;
        code = interface_meter.quads[3].packet.f4.rgbc.code;
        interface_meter.quads[3].packet.f4.rgbc.code = code | 2;
    }
    marker = interface_meter.text_handles[2];
    danger_width = interface_meter.quads[3].packet.f4.p[1].x - interface_meter.quads[3].packet.f4.p[0].x;
    if (marker == 0xFFFF)
    {
        if (danger_goal > 0)
        {
            label = "danger";
            marker = (uint16)TextAddPersistentString(label, (TEXT_GLYPH_BUFFER){interface_meter.text_glyphs + 12, 7}, -172, -87);
            interface_meter.text_handles[2] = marker;
            if (marker != 0xFFFF)
            {
                TextSetStringIntensity(marker, ((uint8)interface_panel_colours.text), ((uint8)(interface_panel_colours.text >> 8)), ((uint8)(interface_panel_colours.text >> 16)));
            }
        }
    }
    else if (danger_goal == 0)
    {
        TextRemoveString(marker);
        interface_meter.text_handles[2] = 0xFFFF;
    }
    interface_meter_animate_pair(2, danger_goal);
    if (danger_goal != danger_width)
    {
        next_danger = danger_width - 5;
        if (danger_goal >= next_danger)
            next_danger = danger_goal;
        if (danger_width + 5 < next_danger)
            next_danger = danger_width + 5;
        x0 = (uint16)interface_meter.quads[3].packet.f4.p[0].x;
        x2 = (uint16)interface_meter.quads[3].packet.f4.p[2].x;
        interface_meter.quads[3].packet.f4.p[1].x = (uint16)(x0 + next_danger);
        interface_meter.quads[3].packet.f4.p[3].x = (uint16)(x2 + next_danger);
    }
    interface_radar.visibility_weight = 4096;
    return 4096;
}

static sint32 interface_meter_animate_pair(sint32 idx, uint32 enabled)
{
    RENDER_PRIMITIVE *lines;
    const INTERFACE_METER_STYLE *style;
    uint32 x, xy;
    sint32 w, y, settled;
    FUNCTION_MARKER(0x8003D99C, "SCUS_942.40");
    if (idx < 0 || idx >= INTERFACE_METER_PAIRS)
        abort();
    style = interface_meter_styles + idx + 1;
    lines = interface_meter.lines + 2 * idx;
    enabled &= 0xFF;
    if (enabled == 0)
    {
        if (lines[0].packet.line_f.p[0].xy == lines[0].packet.line_f.p[1].xy)
        {
            lines[1].packet.line_f.p[1].xy = 0x04000400;
            lines[1].packet.line_f.p[0].xy = 0x04000400;
            lines[0].packet.line_f.p[1].xy = 0x04000400;
            lines[0].packet.line_f.p[0].xy = 0x04000400;
            return 1;
        }
    }
    w = lines[0].packet.line_f.p[1].x - lines[0].packet.line_f.p[0].x;
    settled = 0;
    if (enabled != 0)
    {
        if (lines[0].packet.line_f.p[0].xy == lines[0].packet.line_f.p[1].xy)
        {
            y = style->y;
            x = style->x - 3 & 0xFFFF;
            xy = x | (uint32)y << 16;
            lines[1].packet.line_f.p[0].xy = xy;
            xy = x | (uint32)(y + 4) << 16;
            lines[1].packet.line_f.p[1].xy = xy;
            xy = x | (uint32)(y + 5) << 16;
            lines[0].packet.line_f.p[0].xy = xy;
        }
        w += 8;
        if (w >= 53)
        {
            w = 53;
            settled = 1;
        }
    }
    else
    {
        w -= 8;
        if (w < 0)
            w = 0;
    }
    xy = style->x + w - 3 & 0xFFFFu | (uint32)(style->y + 5) << 16;
    lines[0].packet.line_f.p[1].xy = xy;
    return settled;
}

RENDER_PRIMITIVE interface_panel_lines[INTERFACE_PANEL_LINES];
RENDER_PRIMITIVE interface_panel_fill[2];
RENDER_PRIMITIVE interface_panel_direction[2];
RENDER_PRIMITIVE interface_panel_wedge;
RENDER_PRIMITIVE interface_panel_outline[5];

INTERFACE_PANEL_COLOURS interface_panel_colours = {
    .text = 0xD0D0D0,
};

sint32 interface_panel_set_colours(sint32 fill, sint32 outline, sint32 text)
{
    uint32 fill_rgb = fill & 0xFFFFFF;
    uint32 outline_rgb = outline & 0xFFFFFF;
    uint32 idx, code;
    RENDER_PRIMITIVE *line;
    uint16 marker;
    uint8 r, g, b;
    FUNCTION_MARKER(0x8003CA74, "SCUS_942.40");
    interface_panel_colours.fill = fill_rgb;
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_fill + idx;
        prim->packet.f4.rgbc.rgbc = fill_rgb | 0x28000000;
        prim->packet.f4.rgbc.code |= 2;
    }
    interface_panel_wedge.packet.g3.p[0].rgbc.rgbc = 0x30000000;
    code = interface_panel_wedge.packet.g3.p[0].rgbc.code;
    interface_panel_wedge.packet.g3.p[1].rgbc.rgbc = fill_rgb;
    interface_panel_wedge.packet.g3.p[2].rgbc.rgbc = fill_rgb;
    interface_panel_colours.outline = outline_rgb;
    interface_panel_wedge.packet.g3.p[0].rgbc.code = code | 2;
    for (idx = 0; idx < 5; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_outline + idx;
        prim->packet.line_f.rgbc.rgbc = outline_rgb | 0x40000000;
        prim->packet.line_f.rgbc.code |= 2;
    }
    for (idx = 0; idx < 4; ++idx)
    {
        RENDER_PRIMITIVE *line = interface_panel_lines + idx;
        line->packet.line_f.rgbc.rgbc = outline_rgb | 0x40000000;
        line->packet.line_f.rgbc.code |= 2;
    }
    for (idx = 0; idx < 6; ++idx)
    {
        line = interface_meter.lines + idx;
        line->packet.line_f.rgbc.rgbc = outline_rgb | 0x40000000;
        line->packet.line_f.rgbc.code |= 2;
    }
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *prim = interface_panel_direction + idx;
        prim->packet.f4.rgbc.rgbc = outline_rgb | 0x28000000;
        prim->packet.f4.rgbc.code |= 2;
    }
    marker = interface_meter.text_handles[0];
    interface_panel_colours.text = text;
    r = (uint8)text;
    g = (uint8)((uint32)text >> 8);
    b = (uint8)((uint32)text >> 16);
    if (marker != 0xFFFF)
        TextSetStringIntensity(marker, r, g, b);
    marker = interface_meter.text_handles[1];
    if (marker != 0xFFFF)
        TextSetStringIntensity(marker, r, g, b);
    marker = interface_meter.text_handles[2];
    if (marker != 0xFFFF)
        TextSetStringIntensity(marker, r, g, b);
    TextSetStringIntensity(interface_sprites.ammo_text, r, g, b);
    interface_countdown.colour_phase = 5;
    return 5;
}

static uint32 panel_animation_point(uint32 x, uint32 y)
{
    return x - 153 & 0xFFFF | (y + 80) << 16;
}

sint32 interface_panel_animate(uint32 enabled)
{
    RENDER_PRIMITIVE *line, *border;
    uint32 tick, idx, left, right, half_h, half_width;
    uint32 x, y, packed_y, icon_x, marker;
    sint32 panel_h, connector_h, inset_w, inset_h, span, len;
    uint8 active = (uint8)enabled;
    FUNCTION_MARKER(0x800410D0, "SCUS_942.40");
    if (!interface_mode_flags[interface_control.mode] && !active)
    {
        iDeleteTargetCursor();
        return 0;
    }
    if (!(uint8)interface_transition_advance(active, &interface_control.transition_ticks[1]))
        return 0;
    tick = interface_control.transition_ticks[1];
    if (active)
    {
        if (!tick)
        {
            if (interface_radar.enabled)
                iInterfaceRadarAdd();
            interface_lines_build(interface_panel_lines, 4, 0xE77E6B, 1);
        }
    }
    else
    {
        if ((sint32)tick < 0)
        {
            if (interface_radar.enabled)
                iInterfaceRadarRemove();
            for (idx = 0; idx < 4; ++idx)
            {
                line = interface_panel_lines + idx;
                if (line->node)
                    EGSDisplayDeletePoly(views.interface_view, line);
            }
            return 0;
        }
        iDeleteTargetCursor();
    }
    left = 0 - 2 * tick;
    right = 2 * tick;
    panel_h = (sint32)(20 * tick) / 12;
    interface_panel_fill[0].packet.f4.p[0].xy = panel_animation_point(left, 0 - (uint32)panel_h);
    interface_panel_fill[0].packet.f4.p[1].xy = panel_animation_point(right, 0 - (uint32)panel_h);
    interface_panel_fill[0].packet.f4.p[2].xy = panel_animation_point(left, panel_h);
    inset_w = (sint32)(18 * tick) / 12;
    inset_w = (sint32)(inset_w * tick) / 12;
    interface_panel_fill[0].packet.f4.p[3].xy = panel_animation_point(right, panel_h);
    interface_panel_wedge.packet.g3.p[1].xy.xy = panel_animation_point(left, 0 - (uint32)panel_h);
    interface_panel_wedge.packet.g3.p[2].xy.xy = panel_animation_point(right, 0 - (uint32)panel_h);
    interface_panel_outline[0].packet.line_f.p[0].xy = panel_animation_point(left, 0);
    inset_h = (sint32)(15 * tick) / 12;
    inset_h = (sint32)(inset_h * tick) / 12;
    interface_panel_outline[0].packet.line_f.p[1].xy = panel_animation_point(right - 1, 0);
    interface_panel_fill[1].packet.f4.p[0].xy = panel_animation_point(0 - (uint32)inset_w, 0 - (uint32)inset_h);
    interface_panel_fill[1].packet.f4.p[1].xy = panel_animation_point(inset_w, 0 - (uint32)inset_h);
    interface_panel_fill[1].packet.f4.p[2].xy = panel_animation_point(0 - (uint32)inset_w, inset_h);
    interface_panel_fill[1].packet.f4.p[3].xy = panel_animation_point(inset_w, inset_h);
    half_h = inset_h > 7 ? (uint32)(inset_h - 7) : 0;
    half_width = half_h ? 9 : 0;
    for (idx = 1; idx < 5; ++idx)
    {
        border = interface_panel_outline + idx;
        x = idx & 1 ? half_width : 0 - half_width;
        y = idx & 1 ? half_h : 0 - half_h;
        border->packet.line_f.p[0].xy = panel_animation_point(x, y);
        x = idx & 2 ? half_width : 0 - half_width;
        y = idx & 2 ? 0 - half_h : half_h;
        border->packet.line_f.p[1].xy = panel_animation_point(x, y);
    }
    interface_panel_lines[0].packet.line_f.p[0].xy = 0xFFA2FF4A;
    connector_h = (sint32)(30 * tick) / 12;
    interface_panel_lines[0].packet.line_f.p[1].xy = ((uint32)connector_h - 94) << 16 | 0xFF4A;
    for (idx = 0; idx < 3; ++idx)
    {
        span = interface_meter_styles[idx + 1].x + 178;
        len = 4 * (uint32)((sint32)(span * tick) / 12) - 3 * (uint32)span;
        line = interface_panel_lines + 1 + idx;
        if (len > 0)
        {
            packed_y = (uint32)(uint16)interface_meter_styles[idx + 1].y << 16;
            line->packet.line_f.p[0].xy = packed_y | 0xFF4B;
            line->packet.line_f.p[1].xy = packed_y | (uint32)len - 182 & 0xFFFF;
        }
        else
        {
            line->packet.line_f.p[1].xy = 0x04000400;
            line->packet.line_f.p[0].xy = 0x04000400;
        }
    }
    icon_x = 404 - (uint32)((sint32)(271 * tick) / 12);
    for (idx = 0; idx < 23; ++idx)
    {
        SpriteSetMultiXY(interface_sprites.icons + idx, (sint16)icon_x, 91);
    }
    TextMoveString(interface_sprites.ammo_text, icon_x - 15, 94);
    marker = interface_countdown.text;
    if (marker != 0xFFFF)
    {
        TextMoveString(marker, (uint32)-153, 130u - (sint32)(80 * tick) / 12);
    }
    return 1;
}

#include <stdio.h>
#include <stdlib.h>

#include "geometry.h"

#include "level.h"

static void interface_update_radar_marker(sint32 idx, const VECTOR *pos);

static uint32 pulse(void);

INTERFACE_RADAR interface_radar = {.enabled = 1};
const char *const interface_character_names[INTERFACE_CHARACTER_NAME_COUNT] = {"Lian Xing", "Phagan", "Aramov", "Rhoemer"};

static sint32 tint(sint32 idx, sint32 progress);

static sint32 tint(sint32 idx, sint32 threat)
{
    INTERFACE_RADAR_SLOT *slot;
    RENDER_PRIMITIVE *marker;
    uint32 rgb, prev_rgb, intensity, prev_intensity, channel, weight, id_code, highlight;
    GAME_OBJECT *player;
    FUNCTION_MARKER(0x8003BE84, "SCUS_942.40");
    slot = interface_radar_slot(idx);
    marker = &slot->marker;
    slot->threat = threat;
    if (threat < 0)
        rgb = 0x00FA6464;
    else if (threat < 1363)
        rgb = threat * 768u / 4096 & 255 | 0xFF00;
    else if (threat < 2727)
        rgb = (~((threat - 1363u) * 768 / 4096) & 255) << 8 | 255;
    else
        rgb = 255;
    prev_rgb = marker->packet.f4.rgbc.rgbc;
    for (channel = 0; channel < 3; ++channel)
    {
        intensity = rgb >> (8 * channel) & 255u;
        prev_intensity = prev_rgb >> (8 * channel) & 255u;
        if (intensity >= prev_intensity)
        {
            if (intensity > prev_intensity + 10)
                intensity = prev_intensity + 10;
        }
        else if ((sint32)intensity < (sint32)prev_intensity - 10)
            intensity = prev_intensity - 10;
        rgb = rgb & ~(255u << (8 * channel)) | intensity << (8 * channel);
    }
    player = player_actor;
    marker->packet.f4.rgbc.rgbc = rgb | 0x28000000;
    id_code = slot->id;
    if (player->target->target_identity == slot->id)
    {
        if (target_tracking.locked)
        {
            weight = (rcos((sint32)(game_update_clock << 8)) + 4096) >> 5;
            highlight = 0;
            for (channel = 0; channel < 3; ++channel)
            {
                highlight |= ((sint32)(weight * (rgb >> (8 * channel) & 255u) + (256 - weight) * (0x00503028u >> (8 * channel) & 255u)) >> 8 & 255u) << (8 * channel);
            }
            highlight |= 0x28000000;
            interface_radar.selected.packet.f4.rgbc.rgbc = highlight;
            return (sint32)highlight;
        }
        return 0x00500000;
    }
    return (sint32)id_code;
}

INTERFACE_RADAR_SLOT *interface_radar_slot(sint32 idx)
{
    // authorized sf-interface-radar-invalid-npc-slot repair
    if (idx < 0 || idx >= INTERFACE_RADAR_SLOTS)
    {
        DEBUG_OUTPUT(fprintf(stderr, "interface_radar_slot: invalid NPC slot %d\n", idx));
        abort();
    }
    return interface_radar.slots + idx;
}

INTERFACE_NPC_CALLBACK InterfaceSetAddLevelSpecificNPCCallback(INTERFACE_NPC_CALLBACK callback)
{
    INTERFACE_NPC_CALLBACK prev;
    FUNCTION_MARKER(0x8003B020, "SCUS_942.40");
    prev = interface_radar.add_callback;
    interface_radar.add_callback = callback;
    return prev;
}

INTERFACE_NPC_RESULT InterfaceAddNPC(sint32 id)
{
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    const char *label;
    INTERFACE_NPC_CALLBACK callback;
    INTERFACE_NPC_RESULT reply;
    INTERFACE_RADAR_SLOT *slot;
    FUNCTION_MARKER(0x8003D000, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    npc = actor->state;
    reply = (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = 2 * ((sint8)npc->movement_slot)}};
    label = interface_radar.primary_label;
    slot = interface_radar_slot(reply.value.scalar / 2);
    slot->id = (sint16)id;
    if (label)
    {
        reply = (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = npc_population.scripted[0]}};
        if (id == reply.value.scalar)
        {
            TextAddMarker((uint16)id, label, 60, (TEXT_GLYPH_BUFFER){0});
            callback = interface_radar.add_callback;
            reply = (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = 0}};
            if (callback)
                reply = callback((sint16)id);
        }
    }
    label = interface_radar.secondary_label;
    if (label)
    {
        reply = (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = npc_population.scripted[1]}};
        if (id == reply.value.scalar)
        {
            TextAddMarker((uint16)id, label, 60, (TEXT_GLYPH_BUFFER){0});
            callback = interface_radar.add_callback;
            reply = (INTERFACE_NPC_RESULT){INTERFACE_NPC_RESULT_SCALAR, {.scalar = 0}};
            if (callback)
                reply = callback((sint16)id);
        }
    }
    return reply;
}

/* main 80115f68..80115f6d and 80011cb8..80011cc3: zero matrix terms */
static const sint16 radar_scale_tail[3] = {
    0,
    0,
    0,
};

static const VEC3 radar_translation = {
    .v = {
          0, 0,
          0, }
};

/* main 8010c2e4..8010c363: two optional rectangles per compass sector */
static const PSX_RECT compass_rectangles[8][2] = {
    {
     {-129, 72, 3, 16},
     {0, 0, 0, 0},
     },
    {
     {-139, 60, 13, -2},
     {-129, 60, 3, 8},
     },
    {
     {-163, 60, 20, -2},
     {0, 0, 0, 0},
     },
    {
     {-180, 60, 13, -2},
     {-177, 60, -3, 8},
     },
    {
     {-177, 72, -3, 16},
     {0, 0, 0, 0},
     },
    {
     {-180, 100, 13, 2},
     {-177, 100, -3, -8},
     },
    {
     {-163, 100, 20, 2},
     {0, 0, 0, 0},
     },
    {
     {-139, 100, 13, 2},
     {-129, 100, 3, -8},
     },
};

static sint32 compass_shift12(sint32 product)
{
    if (product < 0)
        return (sint32)(0u - ((sint32)(0u - product) >> 12));
    return product >> 12;
}

static uint32 compass_point(sint32 x, sint32 y)
{
    return x + 0xFF67u & 0xFFFF | (y + 0x50u & 0xFFFF) << 16;
}

static uint32 radar_marker_offset(uint32 xy, sint32 dx, sint32 dy)
{
    return xy + dx & 0xFFFF | ((xy >> 16) + dy & 0xFFFF) << 16;
}

static void interface_update_heading(const MATRIX *view_matrix)
{
    MATRIX matrix = {0};
    VECTOR dir;
    VEC3 forward;
    GAME_OBJECT *player;
    const PSX_RECT *rect;
    uint32 count, idx;
    RENDER_PRIMITIVE *quad;
    uint32 xy0, xy1, xy2, x, y;
    sint32 sign_x, sign_z, tip_x, tip_y, base_dy, base_dx;
    sint32 angle, sector, h, rect_y;
    FUNCTION_MARKER(0x8003E2D4, "SCUS_942.40");
    player = player_actor;
    forward.v[0] = player->animation->frame->world.m[0][2];
    forward.v[1] = player->animation->frame->world.m[1][2];
    forward.v[2] = player->animation->frame->world.m[2][2];
    forward.v[1] = 0;
    GTEMath_VectorNormal(&forward, &forward);
    for (idx = 0; idx < 9; ++idx)
    {
        matrix.m[idx / 3][idx % 3] = view_matrix->m[idx / 3][idx % 3];
    }
    dir.vx = forward.v[0];
    dir.vy = forward.v[1];
    dir.vz = forward.v[2];
    ApplyMatrixLV(&matrix, &dir, &dir);
    sign_x = dir.vx < 0 ? -1 : 1;
    sign_z = dir.vz < 0 ? -1 : 1;
    tip_x = (compass_shift12((sint32)(24u * dir.vx)) - sign_x) / 8;
    tip_y = (compass_shift12((sint32)(20 * (0u - dir.vz))) - sign_z) / 8;
    base_dy = (compass_shift12((sint32)(20u * dir.vx)) - sign_x) / 6;
    base_dx = (compass_shift12((sint32)(24 * (0u - dir.vz))) - sign_z) / 6;
    xy0 = compass_point(tip_x, tip_y);
    xy1 = compass_point(base_dx - tip_x, -base_dy - tip_y);
    xy2 = compass_point(-base_dx - tip_x, base_dy - tip_y);
    interface_radar.heading.packet.g3.p[0].xy.xy = xy0;
    interface_radar.heading.packet.g3.p[1].xy.xy = xy1;
    interface_radar.heading.packet.g3.p[2].xy.xy = xy2;
    dir.vy = view_matrix->m[1][2];
    angle = ratan2(view_matrix->m[2][2], view_matrix->m[0][2]) + 256u;
    if (angle < 0)
        angle += 4096u;
    sector = compass_shift12((sint32)((uint32)angle << 3));
    rect = compass_rectangles[(uint32)sector];
    quad = interface_panel_direction;
    count = 0;
    while (count < 2)
    {
        if (rect->x == 0)
            break;
        x = (uint16)rect->x;
        y = (uint16)rect->y;
        quad->packet.f4.p[0].xy = x | y << 16;
        x = rect->x + rect->w & 0xFFFF;
        y = (uint16)rect->y;
        quad->packet.f4.p[1].xy = x | y << 16;
        rect_y = rect->y;
        h = rect->h;
        x = (uint16)rect->x;
        quad->packet.f4.p[2].xy = x | (uint32)(rect_y + h) << 16;
        rect_y = rect->y;
        h = rect->h;
        x = rect->x + rect->w & 0xFFFF;
        quad->packet.f4.p[3].xy = x | (uint32)(rect_y + h) << 16;
        ++rect;
        ++quad;
        ++count;
    }
    while (count < 2)
    {
        quad->packet.f4.p[3].xy = 0x04000400;
        quad->packet.f4.p[2].xy = 0x04000400;
        quad->packet.f4.p[1].xy = 0x04000400;
        quad->packet.f4.p[0].xy = 0x04000400;
        ++count;
        ++quad;
    }
    return;
}

sint32 InterfaceSetRadarWorldRadius(sint32 radius)
{
    sint32 radius_units, y_scale;
    FUNCTION_MARKER(0x8003B2A4, "SCUS_942.40");
    radius_units = (uint32)radius << 5;
    if (radius_units == 0)
    {
        DEBUG_OUTPUT(fprintf(stderr, "Original sub_8003B2A4 BREAK7 division by zero\n"));
        abort();
    }
    y_scale = -81920 / radius_units;
    interface_radar.axis_scale[0] = (sint16)(uint16)(98304 / radius_units);
    interface_radar.axis_scale[1] = (sint16)(uint16)y_scale;
    return y_scale;
}

sint32 interface_update_radar(void)
{
    MATRIX scale_matrix = {0}, view_matrix = {0};
    VECTOR pos;
    CAMERA *camera;
    RENDER_PRIMITIVE *marker;
    INTERFACE_RADAR_SLOT *slot;
    LIST_NODE *node;
    uint32 definition_idx;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *actor, *player;
    uint32 idx, assess, weapon_flags, rgb, prev_rgb, intensity, prev_intensity, channel;
    uint32 xy, xy1, threat_bits;
    sint32 id, class_id, threat, visibility;
    FUNCTION_MARKER(0x8003D100, "SCUS_942.40");
    /* native matrix padding is ignored by the reviewed consumers */
    scale_matrix.m[0][0] = interface_radar.axis_scale[0];
    scale_matrix.m[1][2] = interface_radar.axis_scale[1];
    scale_matrix.m[2][0] = radar_scale_tail[0];
    scale_matrix.m[2][1] = radar_scale_tail[1];
    scale_matrix.m[2][2] = radar_scale_tail[2];
    scale_matrix.t[0] = radar_translation.v[0];
    scale_matrix.t[1] = radar_translation.v[1];
    scale_matrix.t[2] = radar_translation.v[2];
    camera = &game_camera;
    view_matrix.m[0][0] = camera->view->frame->world.m[0][0];
    view_matrix.m[0][1] = (sint16)(uint16)(0u - (uint16)camera->view->frame->world.m[0][1]);
    view_matrix.m[0][2] = camera->view->frame->world.m[0][2];
    view_matrix.m[1][0] = (sint16)(uint16)(0u - (uint16)camera->view->frame->world.m[1][0]);
    view_matrix.m[1][1] = camera->view->frame->world.m[1][1];
    view_matrix.m[1][2] = (sint16)(uint16)(0u - (uint16)camera->view->frame->world.m[1][2]);
    view_matrix.m[2][0] = camera->view->frame->world.m[2][0];
    view_matrix.m[2][1] = (sint16)(uint16)(0u - (uint16)camera->view->frame->world.m[2][1]);
    view_matrix.m[2][2] = camera->view->frame->world.m[2][2];
    view_matrix.t[0] = camera->view->frame->world.t[0];
    view_matrix.t[1] = 0u - camera->view->frame->world.t[1];
    view_matrix.t[2] = camera->view->frame->world.t[2];
    view_matrix.m[2][1] = 0;
    view_matrix.m[1][2] = 0;
    view_matrix.m[1][0] = 0;
    view_matrix.m[0][1] = 0;
    view_matrix.m[1][1] = 4096;
    MatrixNormal(&view_matrix, &view_matrix);
    TransposeMatrix(&view_matrix, &view_matrix);
    interface_update_heading(&view_matrix);
    MulMatrix0(&scale_matrix, &view_matrix, &view_matrix);
    for (idx = 0; idx < 6; ++idx)
    {
        slot = interface_radar_slot(idx);
        marker = &slot->marker;
        id = slot->id;
        if (id == -1)
        {
            if (marker->node != 0)
            {
                prev_rgb = marker->packet.f4.rgbc.rgbc;
                if (prev_rgb == 0x28503028)
                {
                    EGSDisplayDeletePoly(views.interface_view, marker);
                    continue;
                }
                rgb = 0x503028;
                for (channel = 0; channel < 3; ++channel)
                {
                    intensity = rgb >> (8 * channel) & 0xFFu;
                    prev_intensity = prev_rgb >> (8 * channel) & 0xFFu;
                    if (intensity < prev_intensity)
                    {
                        if ((sint32)intensity < (sint32)prev_intensity - 10)
                            intensity = prev_intensity - 10;
                    }
                    else if (intensity > prev_intensity + 10)
                        intensity = prev_intensity + 10;
                    rgb = rgb & ~(0xFFu << (8 * channel)) | intensity << (8 * channel);
                }
                marker->packet.f4.rgbc.rgbc = rgb | 0x28000000;
            }
            continue;
        }
        desc = level_object_at(id);
        actor = desc->actor;
        class_id = 666;
        if (id != 666)
        {
            definition_idx = desc->definition_index;
            class_id = ((sint16)(uint16)level_definition_read(definition_idx).classification);
        }
        assess = 1;
        if (class_id == 53 && npc_population.cop_killed == 0 || class_id == 76 || class_id == 92)
            assess = 0;
        else if (class_id == 101)
        {
            desc = level_object_at(actor->identity);
            if ((uint8)desc->flags == 0)
            {
                weapon_flags = desc->flags & 0x3000;
                if (weapon_flags != 0x1000 && weapon_flags != 0x2000)
                    assess = 0;
            }
        }
        threat = -1;
        if (assess != 0)
        {
            threat_bits = actor->target->threat & 0xFFFF3FFF;
            threat = threat_bits;
            if (threat_bits >= 4097)
                threat = threat >= 4097 ? 4096 : 0;
            if (actor->state->role == 9 && threat < 2744)
                threat = 2744;
            if (actor->target->target_identity != ((sint32)player_actor_index))
                threat = 0;
        }
        player = player_actor;
        pos.vx = actor->movement->translation.cur[0].u[0] - player->movement->translation.cur[0].u[0];
        pos.vy = actor->movement->translation.cur[0].u[1] - player->movement->translation.cur[0].u[1];
        pos.vz = actor->movement->translation.cur[0].u[2] - player->movement->translation.cur[0].u[2];
        ApplyMatrixLV(&view_matrix, &pos, &pos);
        interface_update_radar_marker(idx, &pos);
        if (class_id == 53 || class_id == 101)
        {
            tint(idx, -1);
            slot->threat = threat;
        }
        else
            tint(idx, threat);
        visibility = EGSMathFIXMul((sint32)interface_radar.visibility_weight, (sint32)(4096u - threat));
        node = marker->node;
        interface_radar.visibility_weight = visibility;
        if (!node)
        {
            EGSDisplayAddPoly(views.interface_view, marker);
            xy = marker->packet.f4.p[0].xy;
            marker->packet.f4.rgbc.rgbc = 0x28FFFFFF;
            xy1 = marker->packet.f4.p[1].xy;
            marker->packet.f4.p[0].xy = radar_marker_offset(xy, -2, -2);
            xy = marker->packet.f4.p[2].xy;
            marker->packet.f4.p[1].xy = radar_marker_offset(xy1, 2, -2);
            marker->packet.f4.p[2].xy = radar_marker_offset(xy, -2, 2);
            xy = marker->packet.f4.p[3].xy;
            marker->packet.f4.p[3].xy = radar_marker_offset(xy, 2, 2);
        }
    }
    if (target_tracking.locked != 0 && player_actor->target->target_identity >= 0)
    {
        if (interface_radar.selected.node == 0)
            EGSDisplayAddPoly(views.interface_view, &interface_radar.selected);
    }
    else if (interface_radar.selected.node != 0)
        EGSDisplayDeletePoly(views.interface_view, &interface_radar.selected);
    if (interface_indicator.enabled != 0)
    {
        if (interface_indicator.pos.v[0] != 0 || interface_indicator.pos.v[1] != 0 || interface_indicator.pos.v[2] != 0)
        {
            player = player_actor;
            pos.vx = interface_indicator.pos.v[0] - player->movement->translation.cur[0].u[0];
            pos.vy = interface_indicator.pos.v[1] - player->movement->translation.cur[0].u[1];
            pos.vz = interface_indicator.pos.v[2] - player->movement->translation.cur[0].u[2];
            ApplyMatrixLV(&view_matrix, &pos, &pos);
            interface_update_indicator(&pos);
        }
        else
            interface_update_indicator(NULL);
    }
    return pulse();
}

uint32 iInterfaceRadarRemove(void)
{
    uint32 idx;
    RENDER_PRIMITIVE *prim;
    FUNCTION_MARKER(0x8003C718, "SCUS_942.40");
    EGSDisplayDeletePoly(views.interface_view, interface_panel_fill);
    EGSDisplayDeletePoly(views.interface_view, interface_panel_fill + 1);
    EGSDisplayDeletePoly(views.interface_view, &interface_panel_wedge);
    for (idx = 0; idx < 5; ++idx)
    {
        EGSDisplayDeletePoly(views.interface_view, interface_panel_outline + idx);
    }
    for (idx = 0; idx < 6; ++idx)
    {
        prim = &interface_radar.slots[idx].marker;
        if (prim->node)
            EGSDisplayDeletePoly(views.interface_view, prim);
        prim = &interface_radar.slots[idx].glow;
        if (prim->node)
            EGSDisplayDeletePoly(views.interface_view, prim);
    }
    for (idx = 0; idx < 2; ++idx)
    {
        RENDER_PRIMITIVE *quad = interface_panel_direction + idx;
        if (quad->node)
            EGSDisplayDeletePoly(views.interface_view, quad);
    }
    if (interface_radar.selected.node)
        EGSDisplayDeletePoly(views.interface_view, &interface_radar.selected);
    EGSDisplayDeletePoly(views.interface_view, &interface_radar.heading);
    if (interface_radar.chase.node)
        EGSDisplayDeletePoly(views.interface_view, &interface_radar.chase);
    interface_indicator.quad.packet.f4.p[0].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[1].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[2].xy = 0x04000400;
    interface_indicator.quad.packet.f4.p[3].xy = 0x04000400;
    return 0x04000400;
}

static uint32 InterfaceRadarTurnOff(void)
{
    uint32 visible;
    FUNCTION_MARKER(0x8003C8C4, "SCUS_942.40");
    visible = interface_radar.enabled;
    if (visible != 0)
    {
        interface_radar.enabled = 0;
        return iInterfaceRadarRemove();
    }
    return visible;
}

uintptr iInterfaceRadarAdd(void)
{
    uint32 idx;
    RENDER_PRIMITIVE *quad;
    LIST_NODE *node;
    FUNCTION_MARKER(0x8003C8F0, "SCUS_942.40");
    EGSDisplayAddPoly(views.interface_view, interface_panel_fill);
    EGSDisplayAddPoly(views.interface_view, interface_panel_fill + 1);
    EGSDisplayAddPoly(views.interface_view, &interface_panel_wedge);
    for (idx = 0; idx < 5; ++idx)
    {
        EGSDisplayAddPoly(views.interface_view, interface_panel_outline + idx);
    }
    if (interface_radar.heading.node == 0)
        EGSDisplayAddPoly(views.interface_view, &interface_radar.heading);
    for (idx = 0; idx < 2; ++idx)
    {
        quad = interface_panel_direction + idx;
        if (quad->node == 0)
            EGSDisplayAddPoly(views.interface_view, quad);
    }
    if (interface_radar.target.v[0] != 0 || interface_radar.target.v[1] != 0 || interface_radar.target.v[2] != 0)
    {
        node = interface_radar.chase.node;
        if (node)
            return (uintptr)node;
        return (uint32)EGSDisplayAddPoly(views.interface_view, &interface_radar.chase);
    }
    return 0;
}

static void InterfaceRadarTurnOn(void)
{
    FUNCTION_MARKER(0x8003CA38, "SCUS_942.40");
    if ((uint32)interface_radar.enabled == 0)
    {
        interface_radar.enabled = 1;
        iInterfaceRadarAdd();
        return;
    }
    return;
}

uint32 InterfaceRadarIsOn(void)
{
    FUNCTION_MARKER(0x8003CA68, "SCUS_942.40");
    return interface_radar.enabled;
}

static uintptr InterfaceSetChasePointerTarget(const VEC3 *target)
{
    uint32 x, y, z;
    LIST_NODE *node;
    FUNCTION_MARKER(0x8003FC44, "SCUS_942.40");
    x = target->v[0];
    interface_radar.target.v[0] = x;
    y = target->v[1];
    interface_radar.target.v[1] = y;
    z = target->v[2];
    interface_radar.target.v[2] = z;
    if (!x && !y && !z)
        interface_radar.target.v[1] = 1;
    node = interface_radar.chase.node;
    if (node)
        return (uintptr)node;
    if (interface_radar.enabled)
        return (uint32)EGSDisplayAddPoly(views.interface_view, &interface_radar.chase);
    return 0;
}

static void InterfaceChasePointerOff(void)
{
    LIST_NODE *node;
    FUNCTION_MARKER(0x8003FCD4, "SCUS_942.40");
    node = interface_radar.chase.node;
    interface_radar.target.v[0] = 0;
    interface_radar.target.v[1] = 0;
    interface_radar.target.v[2] = 0;
    if (node)
        EGSDisplayDeletePoly(views.interface_view, &interface_radar.chase);
}

static sint32 radar_marker_negate(sint32 value)
{
    return (sint32)(0u - value);
}

static sint32 radar_marker_magnitude(sint32 value)
{
    return value < 0 ? radar_marker_negate(value) : value;
}

static uint32 radar_marker_pack(sint32 x, sint32 y)
{
    return ((uint16)(x + 0xFF67u)) | (uint32)(uint16)(y + 0x50u) << 16;
}

static sint32 radar_marker_scale(sint32 value)
{
    sint32 product = ((uint32)value << 5) - (uint32)value;
    if (product < 0)
        return radar_marker_negate(radar_marker_negate(product) >> 12);
    return product >> 12;
}

static void interface_update_radar_marker(sint32 idx, const VECTOR *pos)
{
    FUNCTION_MARKER(0x8003C0B0, "SCUS_942.40");
    sint32 tick = interface_control.transition_ticks[1];
    sint32 half_w, half_h;
    sint32 x = pos->vx;
    sint32 y = pos->vy;
    sint16 endpoints[2][2];
    sint16 cap[2];
    sint32 vertices = 4;
    INTERFACE_RADAR_SLOT *slot;
    sint32 angle;
    sint32 vertex, edge, axis;
    slot = interface_radar_slot(idx);
    if (tick >= 12)
    {
        half_w = 24;
        half_h = 20;
    }
    else
    {
        half_w = (uint32)tick << 1;
        half_h = ((sint32)((tick * 5u) << 2)) / 12;
    }
    if (x > half_w)
        x = half_w;
    else if (x < radar_marker_negate(half_w))
        x = radar_marker_negate(half_w);
    if (y > half_h)
        y = half_h;
    else if (y < radar_marker_negate(half_h))
        y = radar_marker_negate(half_h);
    if (player_actor->target->target_identity == slot->id && target_tracking.locked != 0)
        vertices = 8;
    /* original eight-entry table at 80011CD8 selects these stores */
    for (vertex = 0; vertex < vertices; ++vertex)
    {
        sint32 radius = vertex < 4 ? 1 : 2;
        sint32 px, py;
        uint32 xy;
        if (vertex & 1)
        {
            px = (uint32)x + (uint32)radius;
            if (px > half_w)
                px = half_w;
        }
        else
        {
            px = (uint32)x - (uint32)radius;
            if (px < radar_marker_negate(half_w))
                px = radar_marker_negate(half_w);
        }
        if (vertex & 2)
        {
            py = (uint32)y + (uint32)radius;
            if (py > half_h)
                py = half_h;
        }
        else
        {
            py = (uint32)y - (uint32)radius;
            if (py < radar_marker_negate(half_h))
                py = radar_marker_negate(half_h);
        }
        xy = radar_marker_pack(px, py);
        if (vertex < 4)
            slot->marker.packet.f4.p[vertex].xy = xy;
        else
            interface_radar.selected.packet.f4.p[vertex - 4].xy = xy;
    }
    if (slot->threat < 0xE66)
        return;
    angle = ratan2(y, x);
    slot->glow.packet.g4.p[0].xy.xy = 0x0050FF67;
    for (edge = 0; edge < 2; ++edge)
    {
        sint32 edge_angle = angle + (edge == 0 ? 170 : 0 - 170u);
        sint32 s = rsin(edge_angle);
        sint32 c = rcos(edge_angle);
        if (s == 0)
        {
            endpoints[edge][1] = 0;
            endpoints[edge][0] = c > 0 ? 24 : -24;
        }
        else if (c == 0)
        {
            endpoints[edge][0] = 0;
            endpoints[edge][1] = s > 0 ? 20 : -20;
        }
        else
        {
            sint32 reach_x = 98304 / c;
            sint32 reach_y = 81920 / s;
            /* both divisors are nonzero and fixed positive numerators cannot overflow */
            if (radar_marker_magnitude(reach_x) < radar_marker_magnitude(reach_y))
            {
                endpoints[edge][1] = (sint16)radar_marker_scale(s);
                endpoints[edge][0] = c > 0 ? 24 : -24;
            }
            else
            {
                endpoints[edge][0] = (sint16)radar_marker_scale(c);
                endpoints[edge][1] = s > 0 ? 20 : -20;
            }
        }
    }
    if (endpoints[0][0] == endpoints[1][0] || endpoints[0][1] == endpoints[1][1])
    {
        cap[0] = (sint16)((endpoints[0][0] + endpoints[1][0]) / 2);
        cap[1] = (sint16)((endpoints[0][1] + endpoints[1][1]) / 2);
    }
    else
    {
        for (axis = 0; axis < 2; ++axis)
        {
            cap[axis] = radar_marker_magnitude(endpoints[0][axis]) < radar_marker_magnitude(endpoints[1][axis]) ? endpoints[1][axis] : endpoints[0][axis];
        }
    }
    slot->glow.packet.g4.p[1].xy.xy = radar_marker_pack(endpoints[0][0], endpoints[0][1]);
    slot->glow.packet.g4.p[2].xy.xy = radar_marker_pack(endpoints[1][0], endpoints[1][1]);
    slot->glow.packet.g4.p[3].xy.xy = radar_marker_pack(cap[0], cap[1]);
}

sint32 InterfaceRemoveNPC(sint32 id)
{
    GAME_OBJECT *actor;
    NPC_STATE *npc;
    INTERFACE_RADAR_SLOT *slot;
    sint32 idx;
    FUNCTION_MARKER(0x8003CCD8, "SCUS_942.40");
    actor = level_object_at(id)->actor;
    npc = actor->state;
    if (!npc)
        return 0;
    idx = (sint8)npc->movement_slot;
    slot = interface_radar_slot(idx);
    if (slot->id != -1)
        slot->id = -1;
    slot->threat = 0;
    return 4 * idx;
}

static uint32 pulse(void)
{
    uint32 cur, prev, idx;
    RENDER_PRIMITIVE *glow;
    INTERFACE_RADAR_SLOT *slot;
    FUNCTION_MARKER(0x8003BD80, "SCUS_942.40");
    cur = game_update_clock % 6;
    prev = cur == 0 ? 5 : cur - 1;
    for (idx = 0; idx < 6; ++idx)
    {
        slot = interface_radar_slot(idx);
        glow = &slot->glow;
        if (cur == idx && slot->threat >= 3686)
        {
            if (glow->node == 0)
                EGSDisplayAddPoly(views.interface_view, glow);
        }
        else if (idx != prev)
        {
            if (glow->node != 0)
                EGSDisplayDeletePoly(views.interface_view, glow);
        }
    }
    return 0;
}

#include "character.h"

INTERFACE_RETICLE interface_reticle;
static HD_CURSOR cursor_lines[36];
static VEC3 cursor_target;

const HD_CURSOR *interface_cursor_history(const void *visual)
{
    if (!interface_reticle.mode)
    {
        return NULL;
    }
    uintptr offset = (uintptr)visual - (uintptr)interface_lines;
    uint32 count = interface_reticle.mode == 1 ? 36 : 30;
    if (offset >= count * sizeof(*interface_lines) || offset % sizeof(*interface_lines))
    {
        return NULL;
    }
    return &cursor_lines[offset / sizeof(*interface_lines)];
}

static void cursor_copy(const RENDER_PRIMITIVE *destination, const RENDER_PRIMITIVE *source)
{
    if (!cursor_lines[source - interface_lines].ready || !cursor_lines[source - interface_lines].opacity)
    {
        hd_cursor_hide(&cursor_lines[destination - interface_lines]);
        return;
    }
    cursor_lines[destination - interface_lines] = cursor_lines[source - interface_lines];
}

static void cursor_clear(const RENDER_PRIMITIVE *line)
{
    hd_cursor_hide(&cursor_lines[line - interface_lines]);
}

static void cursor_capture(const VEC3 *center)
{
    VECTORF target = {cursor_target.v[0], -(float)cursor_target.v[1], cursor_target.v[2]};
    for (uint32 i = 0; i < 12; ++i)
    {
        float offsets[2][2];
        for (uint32 end = 0; end < 2; ++end)
        {
            uint32 xy = interface_lines[i].packet.line_f.p[end].xy;
            offsets[end][0] = (float)(sint16)xy - center->v[0];
            offsets[end][1] = (float)(sint16)(xy >> 16) - center->v[1];
        }
        hd_cursor_capture(&cursor_lines[i], game_camera.view, &target, offsets, center->v[2] > 0);
    }
}

static sint32 reticle_start(sint8 locked)
{
    CAMERA *camera;
    uint32 idx, count;
    VIEW *view;
    RENDER_PRIMITIVE *line;
    FUNCTION_MARKER(0x8003E6E0, "SCUS_942.40");
    camera = &game_camera;
    view = camera->view;
    if (interface_lines[0].node)
        return 0;
    memset(cursor_lines, 0, sizeof(cursor_lines));
    count = (uint8)locked ? 36 : 30;
    line = interface_lines;
    for (idx = 0; idx < count; ++idx)
    {
        if (!line->node)
            EGSDisplayAddPoly(view, line);
        ++line;
    }
    interface_lines_build(interface_lines, 12, 0x40FF40, 0);
    if (locked)
    {
        interface_lines_build(interface_lines + 12, 8, 0x1EC01E, 0);
        interface_lines_build(interface_lines + 20, 8, 0x19A019, 0);
        interface_lines_build(interface_lines + 28, 8, 0x148014, 0);
        interface_reticle.mode = 1;
    }
    else
    {
        interface_lines_build(interface_lines + 12, 6, 0x1EC01E, 0);
        interface_lines_build(interface_lines + 18, 6, 0x19A019, 0);
        interface_lines_build(interface_lines + 24, 6, 0x148014, 0);
        interface_reticle.mode = 2;
    }
    return 1;
}

uintptr iDeleteTargetCursor(void)
{
    CAMERA *camera;
    uint32 idx;
    uintptr camera_code;
    VIEW *view;
    RENDER_PRIMITIVE *line;
    FUNCTION_MARKER(0x8003E87C, "SCUS_942.40");
    camera = &game_camera;
    view = camera->view;
    camera_code = (uintptr)camera;
    if (interface_reticle.mode)
    {
        line = interface_lines;
        for (idx = 0; idx < 36; ++idx)
        {
            if (line->node)
                EGSDisplayDeletePoly(view, line);
            ++line;
        }
        camera_code = 0;
        interface_reticle.mode = 0;
    }
    interface_reticle.scale = 0;
    memset(cursor_lines, 0, sizeof(cursor_lines));
    return camera_code;
}

static sint32 reticle_advance(sint32 delta)
{
    uint32 scale;
    FUNCTION_MARKER(0x8003E908, "SCUS_942.40");
    if (delta < 0)
    {
        if (interface_reticle.scale == 0)
            return 0;
        scale = interface_reticle.scale + delta;
        interface_reticle.scale = scale;
        if ((sint32)scale <= 0)
            iDeleteTargetCursor();
    }
    else
    {
        if ((sint32)interface_reticle.scale < 4)
        {
            scale = interface_reticle.scale + delta;
            interface_reticle.scale = scale;
            if ((sint32)scale >= 5)
                interface_reticle.scale = 4;
        }
    }
    return (sint32)interface_reticle.scale;
}

static sint32 reticle_draw_trail(const VEC3 *pos, sint32 advance_trail)
{
    FUNCTION_MARKER(0x8003E984, "SCUS_942.40");
    RENDER_PRIMITIVE *line;
    uint32 idx, x, y, xy0, xy1, trail_depth, size, x_twice;
    sint32 y_span, y_half, x_span, x_third, depth;
    line = interface_lines + 35;
    for (idx = 0; idx < 16; ++idx)
    {
        xy0 = line[-8].packet.line_f.p[0].xy;
        trail_depth = line[-8].depth + 4;
        xy1 = line[-8].packet.line_f.p[1].xy;
        line->packet.line_f.p[0].xy = xy0;
        line->packet.line_f.p[1].xy = xy1;
        line->depth = trail_depth;
        cursor_copy(line, line - 8);
        --line;
    }
    line = interface_lines + 20;
    if (advance_trail != 0)
    {
        for (idx = 0; idx < 9; ++idx)
        {
            xy0 = line[-8].packet.line_f.p[0].xy;
            trail_depth = line[-8].depth + 4;
            xy1 = line[-8].packet.line_f.p[1].xy;
            line->packet.line_f.p[0].xy = xy0;
            line->packet.line_f.p[1].xy = xy1;
            line->depth = trail_depth;
            cursor_copy(line, line - 8);
            --line;
        }
    }
    else
    {
        for (idx = 0; idx < 9; ++idx)
        {
            line->packet.line_f.p[1].xy = 0x04000400;
            line->packet.line_f.p[0].xy = 0x04000400;
            cursor_clear(line);
            --line;
        }
    }
    if (pos->v[2] <= 0)
    {
        for (idx = 0; idx < 12; ++idx)
        {
            line = interface_lines + idx;
            line->packet.line_f.p[1].xy = 0x04000400;
            line->packet.line_f.p[0].xy = 0x04000400;
            cursor_clear(line);
        }
        return 0;
    }
    size = 60u * game_camera.view->projection / pos->v[2];
    if (size < 4)
        size = 4;
    y_span = ((sint32)(size * interface_reticle.scale)) / 4;
    y_half = y_span / 2;
    x_span = ((sint32)(y_span * interface_reticle.scale)) / 4;
    x_twice = (uint32)x_span << 1;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[0].packet.line_f.p[0].xy = x - x_twice & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[0].packet.line_f.p[1].xy = x - x_span & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[1].packet.line_f.p[0].xy = x + x_span & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[1].packet.line_f.p[1].xy = x + x_twice & 0xFFFF | y << 16;
    x_third = x_span / 3;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[2].packet.line_f.p[0].xy = x | (y - y_span) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[2].packet.line_f.p[1].xy = x | (y - y_half) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[3].packet.line_f.p[0].xy = x | (y + y_half) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[3].packet.line_f.p[1].xy = x | (y + y_span) << 16;
    {
        uint32 x_inset = x_span - (uint32)x_third;
        const uint32 x_offsets[16] = {
            0u - x_third,
            (uint32)x_third,
            0u - x_third,
            (uint32)x_third,
            0u - x_span,
            0u - x_span,
            (uint32)x_span,
            (uint32)x_span,
            0u - x_span,
            0 - x_inset,
            0u - x_span,
            0 - x_inset,
            (uint32)x_span,
            x_inset,
            (uint32)x_span,
            x_inset,
        };
        const uint32 y_offsets[16] = {
            0u - y_half,
            0u - y_half,
            (uint32)y_half,
            (uint32)y_half,
            0u - y_half,
            (uint32)y_half,
            0u - y_half,
            (uint32)y_half,
            0u - y_half,
            0u - y_half,
            (uint32)y_half,
            (uint32)y_half,
            0u - y_half,
            0u - y_half,
            (uint32)y_half,
            (uint32)y_half,
        };
        for (idx = 0; idx < 16; ++idx)
        {
            if (idx == 0)
            {
                y = pos->v[1];
                x = pos->v[0];
            }
            else
            {
                x = pos->v[0];
                y = pos->v[1];
            }
            interface_lines[4 + idx / 2].packet.line_f.p[idx % 2].xy = x + x_offsets[idx] & 0xFFFF | (y + y_offsets[idx]) << 16;
        }
    }
    depth = (pos->v[2] >> 3) - 10;
    if (depth <= 0)
        depth = 1;
    for (idx = 0; idx < 12; ++idx)
    {
        interface_lines[11 - idx].depth = depth;
    }
    return depth;
}

static uint32 reticle_draw_variant(const VEC3 *pos, sint32 advance_trail, sint32 depth_bias)
{
    FUNCTION_MARKER(0x8003EE3C, "SCUS_942.40");
    RENDER_PRIMITIVE *line;
    uint32 idx, x, y, xy0, xy1, trail_depth, size;
    sint32 x_span, y_span, y_half, y_quarter, core_h, depth;
    line = interface_lines + 29;
    for (idx = 0; idx < 12; ++idx)
    {
        xy0 = line[-6].packet.line_f.p[0].xy;
        trail_depth = line[-6].depth + 4;
        xy1 = line[-6].packet.line_f.p[1].xy;
        line->packet.line_f.p[0].xy = xy0;
        line->packet.line_f.p[1].xy = xy1;
        line->depth = trail_depth;
        cursor_copy(line, line - 6);
        --line;
    }
    line = interface_lines + 17;
    for (idx = 0; idx < 6; ++idx)
    {
        if (advance_trail != 0)
        {
            xy0 = line[-8].packet.line_f.p[0].xy;
            trail_depth = line[-8].depth + 4;
            xy1 = line[-8].packet.line_f.p[1].xy;
            line->packet.line_f.p[0].xy = xy0;
            line->packet.line_f.p[1].xy = xy1;
            line->depth = trail_depth;
            cursor_copy(line, line - 8);
        }
        else
        {
            line->packet.line_f.p[1].xy = 0x04000400;
            line->packet.line_f.p[0].xy = 0x04000400;
            cursor_clear(line);
        }
        --line;
    }
    if (pos->v[2] <= 0)
    {
        for (idx = 0; idx < 12; ++idx)
        {
            line = interface_lines + idx;
            line->packet.line_f.p[1].xy = 0x04000400;
            line->packet.line_f.p[0].xy = 0x04000400;
            cursor_clear(line);
        }
        return 0;
    }
    size = 30u * game_camera.view->projection / pos->v[2];
    if (size < 4)
        size = 4;
    x_span = (sint32)(size * interface_reticle.scale) / 4;
    y_span = ((sint32)(x_span * interface_reticle.scale)) / 4;
    y_half = y_span / 2;
    y_quarter = y_half / 2;
    core_h = y_half / 6;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[0].packet.line_f.p[0].xy = x + (0 - 2u * x_span) & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[0].packet.line_f.p[1].xy = x + (0u - x_span) & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[1].packet.line_f.p[0].xy = x + x_span & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[1].packet.line_f.p[1].xy = x + 2u * x_span & 0xFFFF | y << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[2].packet.line_f.p[0].xy = x & 0xFFFF | (y + (0u - y_span)) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[2].packet.line_f.p[1].xy = x & 0xFFFF | (y + (0u - y_half)) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[3].packet.line_f.p[0].xy = x & 0xFFFF | (y + y_half) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[3].packet.line_f.p[1].xy = x & 0xFFFF | (y + y_span) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[4].packet.line_f.p[0].xy = x + (0u - x_span) & 0xFFFF | (y + (0u - y_half)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[4].packet.line_f.p[1].xy = x + x_span & 0xFFFF | (y + (0u - y_half)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[5].packet.line_f.p[0].xy = x + (0u - x_span) & 0xFFFF | (y + y_half) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[5].packet.line_f.p[1].xy = x + x_span & 0xFFFF | (y + y_half) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[6].packet.line_f.p[0].xy = x + (0u - x_span) & 0xFFFF | (y + (0u - y_half)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[6].packet.line_f.p[1].xy = x + (0u - x_span) & 0xFFFF | (y + (0u - y_quarter)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[7].packet.line_f.p[0].xy = x + (0u - x_span) & 0xFFFF | (y + y_half) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[7].packet.line_f.p[1].xy = x + (0u - x_span) & 0xFFFF | (y + y_quarter) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[8].packet.line_f.p[0].xy = x + x_span & 0xFFFF | (y + (0u - y_half)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[8].packet.line_f.p[1].xy = x + x_span & 0xFFFF | (y + (0u - y_quarter)) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[9].packet.line_f.p[0].xy = x + x_span & 0xFFFF | (y + y_half) << 16;
    x = pos->v[0];
    y = pos->v[1];
    interface_lines[9].packet.line_f.p[1].xy = x + x_span & 0xFFFF | (y + y_quarter) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[10].packet.line_f.p[0].xy = x & 0xFFFF | (y + (0u - core_h)) << 16;
    y = pos->v[1];
    x = ((uint16)pos->v[0]);
    interface_lines[10].packet.line_f.p[1].xy = x & 0xFFFF | (y + core_h) << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[11].packet.line_f.p[0].xy = x + -(x_span / 8) & 0xFFFF | y << 16;
    x = pos->v[0];
    y = ((uint16)pos->v[1]);
    interface_lines[11].packet.line_f.p[1].xy = x + x_span / 8 & 0xFFFF | y << 16;
    depth = (uint32)(pos->v[2] >> 3) + (uint32)depth_bias - 18;
    if (depth < 0)
        depth = 0;
    for (idx = 0; idx < 12; ++idx)
    {
        interface_lines[11 - idx].depth = depth;
    }
    return depth;
}

static sint32 reticle_clamp(VEC3 *pos)
{
    FUNCTION_MARKER(0x8003F4B0, "SCUS_942.40");
    uint32 dx, dy, dz, z;
    sint32 len;
    dx = pos->v[0] - (uint32)interface_reticle.pos.v[0];
    dy = pos->v[1] - (uint32)interface_reticle.pos.v[1];
    dz = pos->v[2] - (uint32)interface_reticle.pos.v[2];
    len = EGSMath_SquareRoot0(dx * dx + dy * dy + dz * dz);
    if (len < 321)
        return 1;
    pos->v[0] = (uint32)interface_reticle.pos.v[0] + (sint32)(320 * dx) / len;
    pos->v[1] = (uint32)interface_reticle.pos.v[1] + (sint32)(320 * dy) / len;
    z = (uint32)interface_reticle.pos.v[2] + (sint32)(320 * dz) / len;
    pos->v[2] = z;
    return (sint32)z;
}

sint32 reticle_update(void)
{
    uint32 locked = 0, manual = 0, advance_trail = 0;
    LEVEL_OBJECT_TABLE objects;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    GAME_OBJECT *player, *actor;
    CHARACTER_ANIMATION *anim;
    CAMERA *camera;
    uint32 weapon, noise, rgbc;
    const VEC4 *hit;
    sint32 id, mode, scale, scr_y, target = -1, depth_bias, idx;
    VEC4 pos;
    FUNCTION_MARKER(0x8003F634, "SCUS_942.40");
    if (target_tracking.locked)
    {
        locked = player_actor->target->target_identity >= 0;
    }
    if (player_aim.mode != 1)
        goto process;
    player = player_actor;
    anim = player->character_animation;
    if (anim->mode.kind != 8)
        goto enable;
    if (!(anim->flags[0] & 0x200000))
        goto process;
    id = player->identity;
    if ((uint32)id == player_actor_index)
    {
        if (player_weapon_kind == 19)
            goto process;
    }
    else
    {
        objects = level_object_table();
        desc = level_object_from(objects, id);
        weapon = (uint8)desc->flags;
        if (weapon)
        {
            if (weapon == 19)
                goto process;
        }
        else if ((desc->flags & 0x3000) == 0x1000)
            goto process;
    }
    id = player_actor->identity;
    if ((uint32)id == player_actor_index)
    {
        if (player_weapon_kind == 20)
            goto process;
        goto enable;
    }
    objects = level_object_table();
    desc = level_object_from(objects, id);
    weapon = (uint8)desc->flags;
    if (weapon)
    {
        if (weapon == 20)
            goto process;
    }
    else
    {
        if ((desc->flags & 0x3000) == 0x2000)
            goto process;
    }
enable:
    manual = 1;
process:
    if ((locked || manual) && (sint16)player_actor->parameters->health > 0)
    {
        if (interface_reticle.mode == 0)
            reticle_start((sint8)locked);
        else if (interface_reticle.mode == (locked ? 2 : 1))
        {
            iDeleteTargetCursor();
            reticle_start((sint8)locked);
        }
        if (!interface_reticle.mode)
        {
            DEBUG_OUTPUT(fprintf(stderr, "8003F634: reticle initialization did not produce a live mode\n"));
            abort();
        }
        reticle_advance(1);
        if (locked)
            aimpoint(&pos);
        else
        {
            hit = SniperGetTarget(&target);
            pos.v[0] = hit->u[0];
            pos.v[1] = hit->u[1];
            pos.v[2] = hit->u[2];
        }
        if (locked && (sint32)interface_reticle.scale >= 4)
            reticle_clamp(&pos.xyz);
        if (pos.v[0] - (uint32)interface_reticle.pos.v[0] + 16 >= 33 || pos.v[1] - (uint32)interface_reticle.pos.v[1] + 16 >= 33 || pos.v[2] - (uint32)interface_reticle.pos.v[2] + 16 >= 33)
        {
            interface_reticle.pos.v[0] = (sint16)(uint16)pos.v[0];
            interface_reticle.pos.v[1] = (sint16)(uint16)pos.v[1];
            interface_reticle.pos.v[2] = (sint16)(uint16)pos.v[2];
            advance_trail = 1;
        }
        else if ((sint32)interface_reticle.scale < 4)
            advance_trail = 1;
    }
    else
    {
        scale = reticle_advance(-1);
        advance_trail = 1;
        if (!scale)
            return scale;
        pos.v[0] = interface_reticle.pos.v[0];
        pos.v[1] = interface_reticle.pos.v[1];
        pos.v[2] = interface_reticle.pos.v[2];
    }
    camera = &game_camera;
    cursor_target = pos.xyz;
    view_project_point(&pos.xyz, camera->view, &pos.xyz);
    scr_y = 0u - pos.v[1];
    mode = interface_reticle.mode;
    pos.v[1] = scr_y;
    if (!mode)
        return scr_y;
    if (mode == 1)
        reticle_draw_trail(&pos.xyz, advance_trail);
    else
    {
        depth_bias = 0;
        if (target >= 0)
        {
            objects = level_object_table();
            actor = level_object_from(objects, target)->actor;
            depth_bias = (sint16)animation_render_depth(actor->animation);
        }
        reticle_draw_variant(&pos.xyz, (sint32)advance_trail, depth_bias);
    }
    cursor_capture(&pos.xyz);
    noise = randPSX() & 31;
    rgbc = (noise + 33) << 16 | (noise | 0xE0) << 8 | noise + 33 | 0x40000000;
    for (idx = 11; idx >= 0; --idx)
    {
        interface_lines[idx].packet.line_f.rgbc.rgbc = rgbc;
    }
    return -24;
}

INTERFACE_SPRITES interface_sprites = {.ammo_text = 0xFFFF};

typedef struct
{
    uint32 due_tick;
    uint16 target_text;
    uint16 prev_proj;
    uint8 zoom_reported;
    uint8 target_part;
} INTERFACE_SNIPER_FEEDBACK;

static INTERFACE_SNIPER_FEEDBACK sniper_feedback = {
    .due_tick = 0xFFFFFFFF,
    .target_text = 0xFFFF,
};

static const INTERFACE_ICON_DEFINITION interface_icon_definitions[INTERFACE_ICON_GROUP_COUNT] = {
    {255, 0},
    {0,   2},
    {2,   2},
    {4,   2},
    {6,   3},
    {9,   3},
    {12,  3},
    {15,  3},
    {18,  3},
    {21,  2},
    {23,  2},
    {25,  3},
    {28,  3},
    {31,  2},
    {33,  2},
    {35,  2},
    {37,  3},
    {43,  2},
    {40,  2},
    {42,  1},
    {59,  2},
    {61,  1},
    {62,  2},
};

void interface_require_icon_group(uint32 idx)
{
    if (idx >= INTERFACE_ICON_GROUP_COUNT)
    {
        DEBUG_OUTPUT(fprintf(stderr, "SF: interface icon group outside catalogue: %u\n", idx));
        abort();
    }
}

const INTERFACE_ICON_DEFINITION *interface_icon_definition(uint32 idx)
{
    interface_require_icon_group(idx);
    return interface_icon_definitions + idx;
}

uint32 interface_carousel_build(uint32 weapon)
{
    uint32 idx, spr_count, spr_idx, icon;
    SPRITE *sprs, *src;
    SPRITE_GROUP *carousel;
    const INTERFACE_ICON_DEFINITION *desc;
    sint16 x = -294;
    FUNCTION_MARKER(0x80040328, "SCUS_942.40");
    for (idx = 0; idx < 3; ++idx)
    {
        weapon = WeaponGetPreviousID(weapon);
    }
    for (idx = 0; idx < INTERFACE_CAROUSEL_GROUP_COUNT; ++idx)
    {
        icon = weapon_profile((weapon << 5) >> 5)->icon;
        desc = interface_icon_definition(icon);
        sprs = SpriteGetTemporary(6);
        if (!sprs)
        {
            EGSDebugAssert(1, NULL, diagnostic_file_intrface, 2847);
            /* authorized sf-interface-carousel-block-lifecycle repair */
            DEBUG_OUTPUT(fprintf(stderr, "SF: carousel temporary sprite allocation failed\n"));
            abort();
        }
        src = SpriteGet(desc->first);
        spr_count = desc->count;
        for (spr_idx = 0; spr_idx < spr_count; ++spr_idx)
        {
            sprs[spr_idx] = *src;
            sprs[spr_idx].depth = 0;
            sprs[spr_idx].node = NULL;
            ++src;
        }
        carousel = interface_sprites.carousel + idx;
        SpriteCreateMulti(carousel, spr_count, sprs);
        SpriteShowMulti(views.interface_view, carousel);
        SpriteSetMultiXY(carousel, x, -80);
        weapon = WeaponGetNextID((sint32)weapon);
        x = (sint16)(x + 98);
    }
    return 0;
}

uint32 interface_carousel_clear(void)
{
    uint32 idx;
    SPRITE_GROUP *carousel;
    FUNCTION_MARKER(0x800404D0, "SCUS_942.40");
    for (idx = 0; idx < INTERFACE_CAROUSEL_GROUP_COUNT; ++idx)
    {
        carousel = interface_sprites.carousel + idx;
        SpriteHideMulti(views.interface_view, carousel);
        SpriteDisposeTemporary(carousel->sprites);
        SpriteClearMulti(carousel);
        /* authorized sf-interface-carousel-block-lifecycle repair */
        carousel->sprites = NULL;
    }
    return 0;
}

uint32 interface_carousel_move(uint32 weapon, sint32 dir)
{
    uint32 idx;
    FUNCTION_MARKER(0x80040548, "SCUS_942.40");
    interface_carousel_clear();
    if (dir > 0)
        weapon = WeaponGetNextID((sint32)weapon);
    else
        weapon = WeaponGetPreviousID(weapon);
    interface_carousel_build(weapon);
    for (idx = 0; idx < 7; ++idx)
    {
        SpriteSetMultiXY(interface_sprites.carousel + idx, (sint16)(98 * (idx - 3 + dir)), -80);
    }
    return 0;
}

uint32 interface_dir_setup(sint32 mode)
{
    uint32 x, y, idx;
    SPRITE *vertical, *src, *spr;
    LIST_NODE *node;
    FUNCTION_MARKER(0x80040BA8, "SCUS_942.40");
    if (mode == 2)
    {
        x = interface_scope_bounds.x - 27;
        y = interface_scope_bounds.y + interface_scope_bounds.h + 25;
    }
    else if (mode == 3)
    {
        y = 0 - 60u;
        x = 150;
    }
    else
        return 3;
    vertical = SpriteGetTemporary(INTERFACE_VERTICAL_DIRECTION_COUNT);
    interface_sprites.vertical_dir = vertical;
    if (!vertical)
    {
        EGSDebugAssert(1, NULL, diagnostic_file_intrface, 3149);
        /* authorized sf-interface-direction-null-blocks repair */
        DEBUG_OUTPUT(fprintf(stderr, "SF: direction temporary sprite allocation failed\n"));
        abort();
    }
    src = SpriteGet(53);
    vertical = interface_sprites.vertical_dir;
    vertical[4] = *src;
    vertical[0] = vertical[4];
    src = SpriteGet(52);
    vertical = interface_sprites.vertical_dir;
    vertical[3] = *src;
    vertical[1] = vertical[3];
    src = SpriteGet(51);
    vertical = interface_sprites.vertical_dir;
    vertical[2] = *src;
    for (idx = 0; idx < INTERFACE_VERTICAL_DIRECTION_COUNT; ++idx)
    {
        node = EGSListAdd(&views.interface_view->sprites, interface_sprites.vertical_dir + idx);
        spr = interface_sprites.vertical_dir + idx;
        spr->node = node;
        spr->image.x = (sint16)x;
    }
    for (idx = 0; idx < INTERFACE_HORIZONTAL_DIRECTION_COUNT; ++idx)
    {
        node = EGSListAdd(&views.interface_view->sprites, interface_sprites.horizontal_dir + idx);
        spr = interface_sprites.horizontal_dir + idx;
        spr->node = node;
        spr->image.y = (sint16)y;
    }
    return 0;
}

uint32 interface_dir_clear(void)
{
    uint32 idx, release_code;
    SPRITE *sprs;
    FUNCTION_MARKER(0x80040E7C, "SCUS_942.40");
    for (idx = 0; idx < INTERFACE_VERTICAL_DIRECTION_COUNT; ++idx)
    {
        sprs = interface_sprites.vertical_dir;
        if (!sprs)
            break;
        EGSDisplayDeleteSprite(views.interface_view, sprs + idx);
    }
    for (idx = 0; idx < INTERFACE_HORIZONTAL_DIRECTION_COUNT; ++idx)
    {
        sprs = interface_sprites.horizontal_dir;
        if (!sprs)
            break;
        EGSDisplayDeleteSprite(views.interface_view, sprs + idx);
    }
    release_code = SpriteDisposeTemporary(interface_sprites.vertical_dir);
    interface_sprites.vertical_dir = NULL;
    return release_code;
}

uint32 interface_dir_animate(uint32 tick)
{
    uint32 step, idx;
    SPRITE *spr;
    sint32 coord;
    FUNCTION_MARKER(0x80040F04, "SCUS_942.40");
    step = 180 - 15 * tick;
    for (idx = 0; idx < INTERFACE_VERTICAL_DIRECTION_COUNT; ++idx)
    {
        if (!interface_sprites.vertical_dir)
            break;
        spr = interface_sprites.vertical_dir + idx;
        EGSTextureSetSpriteTransparency(spr, 1);
        coord = spr->image.y;
        if (coord >= -255)
            spr->image.y = (sint16)(coord + step);
    }
    for (idx = 0; idx < INTERFACE_HORIZONTAL_DIRECTION_COUNT; ++idx)
    {
        if (!interface_sprites.horizontal_dir)
            break;
        spr = interface_sprites.horizontal_dir + idx;
        EGSTextureSetSpriteTransparency(spr, 1);
        coord = spr->image.x;
        if (coord >= -255)
            spr->image.x = (sint16)(coord - step);
    }
    return 0;
}

sint32 InterfaceSetSniperDoodads(sint32 pitch, sint32 yaw, sint32 proj)
{
    uint32 idx, proj_sq;
    const char *label, *message;
    sint32 w, h, right, left, bottom, top, spacing;
    sint32 dy, dx, center, y, offset, wrap, x, filled, id;
    sint32 marker, prev_proj, reported, zoom;
    SPRITE *spr;
    RENDER_PRIMITIVE *bar;
    uint8 window, part;
    char text[16];
    FUNCTION_MARKER(0x80044968, "SCUS_942.40");
    if (interface_control.mode == 2)
    {
        w = (sint16)(uint16)interface_scope_bounds.w;
        h = interface_scope_bounds.h;
        right = w / 2;
        left = -w / 2;
    }
    else if (interface_control.mode == 3)
    {
        right = 0;
        left = -140;
        h = 100;
    }
    else
        return 3;
    spacing = 3 * (right - left) / 10;
    center = (right + left) / 2;
    dy = (sint32)(pitch * 60u) / -1024;
    spr = interface_sprites.vertical_dir;
    if (spr)
    {
        bottom = h / 2;
        top = -h / 2;
        for (idx = 0; idx < INTERFACE_VERTICAL_DIRECTION_COUNT; ++idx)
        {
            y = dy - 60u + 30 * idx;
            spr->image.y = (sint16)(y > bottom || y < top ? -256 : y);
            ++spr;
        }
    }
    dx = (sint32)(((uint32)yaw << 3) * (uint32)spacing) / -4096;
    wrap = (uint32)spacing << 3;
    spr = interface_sprites.horizontal_dir;
    offset = 0;
    for (idx = 0; idx < INTERFACE_HORIZONTAL_DIRECTION_COUNT; ++idx)
    {
        x = (uint32)dx + (uint32)offset + (uint32)center;
        if (x > right)
        {
            x = (uint32)x - (uint32)wrap;
            dx = (uint32)dx - (uint32)wrap;
        }
        spr->image.x = (sint16)(x > right || x < left ? -256 : x);
        ++spr;
        offset = (uint32)offset + (uint32)spacing;
    }
    if (interface_control.mode == 3)
    {
        filled = 8u - (sint32)((proj - 215u) << 3) / 612;
        bar = interface_window.quads + 8;
        for (idx = 0; idx < 8; ++idx)
        {
            bar->packet.f4.rgbc.rgbc = (sint32)idx < filled ? 0x2840FF40 : 0x28106010;
            ++bar;
        }
        return 0;
    }
    id = (sint16)sniper_aim.hit_identity;
    if (id < 0 || level_object_at(id)->actor->runtime_flags[2] != 2)
    {
        if (TextIsStringShowing(sniper_feedback.target_text))
            TextRemoveString(sniper_feedback.target_text);
        sniper_feedback.target_text = 0xFFFF;
        sniper_feedback.due_tick = 0xFFFFFFFF;
        sniper_feedback.target_part = 0;
    }
    else
    {
        if (sniper_feedback.due_tick == 0xFFFFFFFF)
            sniper_feedback.due_tick = game_update_clock + 10;
        else
        {
            if (sniper_feedback.due_tick == game_update_clock)
            {
                window = interface_control.text_window;
                TextAddString(window, "Target Lock", 60, (TEXT_GLYPH_BUFFER){0});
            }
            else if (game_update_clock >= sniper_feedback.due_tick + 10)
            {
                if (sniper_aim.hit_mask & 1)
                {
                    part = 1;
                    label = "head";
                }
                else if (sniper_aim.hit_mask & 0x8000)
                {
                    part = 5;
                    label = "weapon";
                }
                else if (sniper_aim.hit_mask & 0x104)
                {
                    part = 3;
                    label = "hand";
                }
                else if (sniper_aim.hit_mask & 0x6000)
                {
                    part = 2;
                    label = "body";
                }
                else
                {
                    part = 4;
                    label = "limb";
                }
                message = NULL;
                if (sniper_feedback.target_part != part)
                {
                    message = label;
                    sniper_feedback.target_part = part;
                }
                if (message)
                {
                    snprintf(text, sizeof(text), "tgt: %s", message);
                    if (TextIsStringShowing(sniper_feedback.target_text))
                        TextRemoveString(sniper_feedback.target_text);
                    marker = TextAddString(interface_control.text_window, text, -1, (TEXT_GLYPH_BUFFER){0});
                    sniper_feedback.target_text = (uint16)marker;
                }
                sniper_feedback.due_tick = 0xFFFFFFFE;
            }
        }
    }
    prev_proj = sniper_feedback.prev_proj;
    if (proj != prev_proj)
    {
        sniper_feedback.prev_proj = (uint16)proj;
        sniper_feedback.zoom_reported = 0;
        return prev_proj;
    }
    reported = sniper_feedback.zoom_reported;
    if (reported)
        return reported;
    proj_sq = proj * (uint32)proj;
    if (!proj_sq)
        xport_mips_break(7);
    zoom = 683929 / (sint32)proj_sq;
    sniper_feedback.zoom_reported = 1;
    snprintf(text, sizeof(text), "zoom %dx", zoom);
    return TextAddString(interface_control.text_window, text, 50, (TEXT_GLYPH_BUFFER){0});
}

sint32 InterfaceWeaponDisplayUpdate(void)
{
    sint32 marker;
    FUNCTION_MARKER(0x8003FDD0, "SCUS_942.40");
    marker = WeaponMakeRoundsString(interface_sprites.ammo_text, player_weapon_kind);
    interface_sprites.ammo_text = (uint16)marker;
    return marker;
}

sint32 WeaponMakeRoundsString(uint16 marker, sint32 kind)
{
    uint32 reserve, loaded, flags, capacity, idx, shown;
    uint32 weapon = kind;
    char text[7];
    FUNCTION_MARKER(0x80047D34, "SCUS_942.40");
    reserve = player_ammo_at(weapon)->reserve;
    loaded = player_ammo_at(weapon)->loaded;
    if (marker == 0xFFFF)
        return 0xFFFF;
    shown = kind == 24;
    if (!shown)
    {
        flags = weapon_profile((32 * weapon) >> 5)->flags;
        capacity = weapon_profile((32 * weapon) >> 5)->capacity;
        shown = capacity * ((flags & 7) + 1) != 0;
    }
    if (!shown || kind == 14)
        return (uint16)TextReplaceString(marker, " ");
    if (loaded >= 100)
        loaded = 99;
    text[0] = (char)(loaded / 10 + '0');
    text[1] = (char)(loaded % 10 + '0');
    if (!reserve)
        text[2] = 0;
    else
    {
        text[2] = '/';
        idx = 3;
        if (reserve >= 100)
        {
            text[3] = (char)(uint8)(reserve / 100 + '0');
            reserve %= 100;
            idx = 4;
        }
        text[idx + 2] = 0;
        text[idx] = (char)(reserve / 10 + '0');
        text[idx + 1] = (char)(reserve % 10 + '0');
    }
    return (uint16)TextReplaceString(marker, text);
}

INTERFACE_WINDOW interface_window;

static const uint32 interface_animation_blocked = 0;

/* scope geometry from MAIN 80115f2c */
const PSX_RECT interface_scope_bounds = {-100, -45, 200, 90};

static uint32 window_animation_point(uint32 x, uint32 y)
{
    return x & 0xFFFF | y << 16;
}

static sint32 window_animation_noise(sint32 h)
{
    sint32 range = h + 1;
    sint32 roll = randPSX();
    if (!range)
        _break(7, 0);
    if (range == -1 && roll == (sint32)0x80000000)
        _break(6, 0);
    return roll % range - h / 2;
}

uint32 interface_scope_animate(uint32 enabled)
{
    RENDER_PRIMITIVE *line;
    uint32 tick, idx, window;
    const char *label;
    RENDER_PRIMITIVE *quad;
    VIEW *view;
    uint32 x_scaled, y_scaled, w_scaled, h_scaled;
    uint32 xy, right, bottom, window_x, origin_x, origin_y, tick_y, arrow_x, path_x;
    sint32 dx, dy, w, h, x, y, outer_x, outer_y, inner_x, inner_y;
    sint32 scope_x, scope_y, scope_w, scope_bottom, noise_y, ruler_y, ruler_x, path_y;
    sint32 short_x, long_x, tick_left, tick_s;
    SPRITE *spr;
    uint8 active = (uint8)enabled;
    FUNCTION_MARKER(0x80041830, "SCUS_942.40");
    if (interface_control.transition_ticks[2] < 0)
    {
        if (interface_animation_blocked || interface_lines[0].node)
            return interface_control.mode == 2;
    }
    if (!(uint8)interface_transition_advance(active, &interface_control.transition_ticks[2]))
        return 0;
    tick = interface_control.transition_ticks[2];
    if (!active)
    {
        window = interface_control.text_window;
        if (window != 255)
        {
            TextRemoveWindowNow((uint8)window);
            interface_control.text_window = 255;
        }
        if ((sint32)tick < 0)
        {
            interface_dir_clear();
            for (idx = 0; idx < 2; ++idx)
            {
                EGSDisplayDeletePoly(views.interface_view, interface_window.triangles + idx);
            }
            spr = SpriteGet(45);
            EGSDisplayDeleteSprite(views.interface_view, spr);
            for (idx = 0; idx < 26; ++idx)
            {
                EGSDisplayDeletePoly(views.interface_view, interface_lines + idx);
            }
            for (idx = 0; idx < 14; ++idx)
            {
                EGSDisplayDeletePoly(views.interface_view, interface_window.quads + idx);
            }
            return 0;
        }
    }
    else
    {
        if (interface_control.text_window == 255)
        {
            window_x = (uint16)interface_scope_bounds.x;
            window_x += (uint16)interface_scope_bounds.w;
            window = (uint8)TextAddWindow((sint16)(window_x + 11), -2, 100, 100);
            interface_control.text_window = (uint8)window;
            TextSetWindowMini((uint8)window, 1);
            TextSetWindowColor(interface_control.text_window, 16, 96, 16);
            window = interface_control.text_window;
            label = interface_scope_text[0];
            TextAddString((uint8)window, label, 30, (TEXT_GLYPH_BUFFER){0});
            window = interface_control.text_window;
            label = interface_scope_text[1];
            TextAddString((uint8)window, label, 20, (TEXT_GLYPH_BUFFER){0});
            window = interface_control.text_window;
            label = interface_scope_text[2];
            TextAddString((uint8)window, label, 20, (TEXT_GLYPH_BUFFER){0});
            window = interface_control.text_window;
            label = interface_scope_text[3];
            TextAddString((uint8)window, label, 25, (TEXT_GLYPH_BUFFER){0});
        }
        if (!tick)
        {
            spr = SpriteGet(45);
            view = views.interface_view;
            spr->image.y = 0;
            spr->image.x = 0;
            spr->node = EGSListAdd(&view->sprites, spr);
            interface_lines_build(interface_lines, 26, 0x40FF40, 1);
            for (idx = 0; idx < 14; ++idx)
            {
                quad = interface_window.quads + idx;
                quad->packet.f4.rgbc.rgbc = 0x2840FF40;
                quad->packet.f4.rgbc.code = (uint8)(idx < 8 ? quad->packet.f4.rgbc.code & 0xFD : quad->packet.f4.rgbc.code | 2);
                EGSDisplayAddPoly(views.interface_view, quad);
            }
            for (idx = 0; idx < 2; ++idx)
            {
                EGSDisplayAddPoly(views.interface_view, interface_window.triangles + idx);
            }
            interface_dir_setup((sint32)interface_control.mode);
        }
    }
    spr = SpriteGet(45);
    x_scaled = interface_scope_bounds.x * tick;
    y_scaled = interface_scope_bounds.y * tick;
    w_scaled = interface_scope_bounds.w * tick;
    h_scaled = interface_scope_bounds.h * tick;
    spr->image.scalex = (sint16)((sint32)(tick << 12) / 12);
    dx = (sint32)x_scaled / 12;
    origin_x = ((uint16)gs_projection_center()[0]);
    sniper_camera_rect.x = (sint16)(uint16)(origin_x + dx);
    dy = (sint32)y_scaled / 12;
    origin_y = ((uint16)gs_projection_center()[1]);
    sniper_camera_rect.y = (sint16)(uint16)(origin_y + dy);
    w = (sint32)w_scaled / 12;
    h = (sint32)h_scaled / 12;
    sniper_camera_rect.w = (sint16)(uint16)(w || h ? w + 1 : 0);
    sniper_camera_rect.h = (sint16)(uint16)(w || h ? h + 1 : 0);
    for (idx = 0; idx < 4; ++idx)
    {
        x = idx & 1 ? dx : dx + w + 1;
        y = idx & 2 ? dy : dy + h + 1;
        outer_x = x + (idx & 1 ? 20 : -20);
        outer_y = y + (idx & 2 ? 15 : -15);
        inner_x = x + (idx & 1 ? 3 : -3);
        inner_y = y + (idx & 2 ? 2 : -2);
        if (idx & 1)
        {
            if (outer_x > 0)
                outer_x = 0;
            if (inner_x > 0)
                inner_x = 0;
        }
        else
        {
            if (outer_x < 0)
                outer_x = 0;
            if (inner_x < 0)
                inner_x = 0;
        }
        if (idx & 2)
        {
            if (outer_y > 0)
                outer_y = 0;
            if (inner_y > 0)
                inner_y = 0;
        }
        else
        {
            if (outer_y < 0)
                outer_y = 0;
            if (inner_y < 0)
                inner_y = 0;
        }
        quad = interface_window.quads + 2 * idx;
        xy = window_animation_point(x, y);
        quad[1].packet.f4.p[0].xy = xy;
        quad->packet.f4.p[0].xy = xy;
        xy = window_animation_point(inner_x, inner_y);
        quad[1].packet.f4.p[2].xy = xy;
        quad->packet.f4.p[1].xy = xy;
        quad[1].packet.f4.p[3].xy = window_animation_point(outer_x, inner_y);
        quad->packet.f4.p[2].xy = window_animation_point(x, outer_y);
        quad->packet.f4.p[3].xy = window_animation_point(inner_x, outer_y);
        quad[1].packet.f4.p[1].xy = window_animation_point(outer_x, y);
    }
    scope_bottom = interface_scope_bounds.y + interface_scope_bounds.h;
    right = dx + w + 1;
    bottom = dy + h;
    interface_window.quads[8].packet.f4.p[3].xy = window_animation_point(right, (uint32)(scope_bottom + 16));
    interface_window.quads[9].packet.f4.p[0].xy = window_animation_point(dx, (uint32)(scope_bottom + 9));
    interface_window.quads[8].packet.f4.p[2].xy = window_animation_point(dx, (uint32)(scope_bottom + 16));
    interface_window.quads[9].packet.f4.p[1].xy = window_animation_point((uint32)(dx + 2), (uint32)(scope_bottom + 9));
    interface_window.quads[9].packet.f4.p[3].xy = window_animation_point((uint32)(dx + 2), (uint32)(scope_bottom + 15));
    interface_window.quads[8].packet.f4.p[0].xy = window_animation_point(dx, (uint32)(scope_bottom + 15));
    interface_window.quads[9].packet.f4.p[2].xy = window_animation_point(dx, (uint32)(scope_bottom + 15));
    interface_window.quads[10].packet.f4.p[1].xy = window_animation_point(right, (uint32)(scope_bottom + 9));
    scope_x = interface_scope_bounds.x;
    interface_window.quads[8].packet.f4.p[1].xy = window_animation_point(right, (uint32)(scope_bottom + 15));
    interface_window.quads[10].packet.f4.p[0].xy = window_animation_point((uint32)(dx + w - 1), (uint32)(scope_bottom + 9));
    interface_window.quads[10].packet.f4.p[2].xy = window_animation_point((uint32)(dx + w - 1), (uint32)(scope_bottom + 15));
    interface_window.quads[10].packet.f4.p[3].xy = window_animation_point(right, (uint32)(scope_bottom + 15));
    interface_window.quads[11].packet.f4.p[0].xy = window_animation_point((uint32)(scope_x - 19), dy);
    interface_window.quads[11].packet.f4.p[1].xy = window_animation_point((uint32)(scope_x - 17), dy);
    interface_window.quads[12].packet.f4.p[0].xy = window_animation_point((uint32)(scope_x - 17), dy);
    interface_window.quads[12].packet.f4.p[1].xy = window_animation_point((uint32)(scope_x - 10), dy);
    interface_window.quads[11].packet.f4.p[2].xy = window_animation_point((uint32)(scope_x - 19), bottom + 1);
    interface_window.quads[12].packet.f4.p[3].xy = window_animation_point((uint32)(scope_x - 10), (uint32)(dy + 1));
    interface_window.quads[13].packet.f4.p[1].xy = window_animation_point((uint32)(scope_x - 10), bottom);
    interface_window.quads[11].packet.f4.p[3].xy = window_animation_point((uint32)(scope_x - 17), bottom + 1);
    interface_window.quads[12].packet.f4.p[2].xy = window_animation_point((uint32)(scope_x - 17), (uint32)(dy + 1));
    interface_window.quads[13].packet.f4.p[0].xy = window_animation_point((uint32)(scope_x - 17), bottom);
    interface_window.quads[13].packet.f4.p[2].xy = window_animation_point((uint32)(scope_x - 17), bottom + 1);
    interface_window.quads[13].packet.f4.p[3].xy = window_animation_point((uint32)(scope_x - 10), bottom + 1);
    if (w < 101)
    {
        noise_y = window_animation_noise(h);
        interface_lines[0].packet.line_f.p[0].xy = window_animation_point(dx, noise_y);
        interface_lines[0].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w), noise_y);
        noise_y = window_animation_noise(h);
        interface_lines[1].packet.line_f.p[0].xy = window_animation_point(dx, noise_y);
        interface_lines[1].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w), noise_y);
    }
    else
    {
        interface_lines[0].packet.line_f.p[0].xy = window_animation_point((uint32)(dx + 40), dy);
        interface_lines[0].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w - 40), dy);
        interface_lines[1].packet.line_f.p[0].xy = window_animation_point((uint32)(dx + 40), bottom);
        interface_lines[1].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w - 40), bottom);
    }
    if (h < 71)
    {
        noise_y = window_animation_noise(h);
        interface_lines[2].packet.line_f.p[0].xy = window_animation_point(dx, noise_y);
        interface_lines[2].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w), noise_y);
        noise_y = window_animation_noise(h);
        interface_lines[3].packet.line_f.p[0].xy = window_animation_point(dx, noise_y);
        interface_lines[3].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w), noise_y);
    }
    else
    {
        interface_lines[2].packet.line_f.p[0].xy = window_animation_point(dx, (uint32)(dy + 30));
        interface_lines[2].packet.line_f.p[1].xy = window_animation_point(dx, bottom - 30);
        interface_lines[3].packet.line_f.p[0].xy = window_animation_point((uint32)(dx + w), (uint32)(dy + 30));
        interface_lines[3].packet.line_f.p[1].xy = window_animation_point((uint32)(dx + w), bottom - 30);
    }
    short_x = interface_scope_bounds.x - 18 + (sint32)(5 * tick) / 12;
    long_x = interface_scope_bounds.x - 18 + (sint32)(7 * tick) / 12;
    tick_s = tick;
    tick_left = interface_scope_bounds.x - (tick_s / 3 + 18);
    for (idx = 0; idx < 9; ++idx)
    {
        ruler_y = (sint32)((uint32)((sint32)idx - 4) * (uint32)h) / 10;
        line = interface_lines + 4 + idx;
        line->packet.line_f.p[0].xy = window_animation_point((idx & 1 ? short_x : long_x), ruler_y);
        line->packet.line_f.p[1].xy = window_animation_point(tick_left, ruler_y);
    }
    scope_bottom = interface_scope_bounds.y + interface_scope_bounds.h;
    for (idx = 0; idx < 9; ++idx)
    {
        ruler_x = (sint32)((uint32)((sint32)idx - 4) * (uint32)w) / 10;
        line = interface_lines + 13 + idx;
        line->packet.line_f.p[0].xy = window_animation_point(ruler_x, (uint32)(scope_bottom + tick_s / 4 + 15));
        tick_y = (uint32)(scope_bottom + 15) - (uint32)(idx & 1 ? tick_s / 3 : tick_s / 2);
        line->packet.line_f.p[1].xy = window_animation_point(ruler_x, tick_y);
    }
    scope_x = interface_scope_bounds.x;
    scope_bottom = interface_scope_bounds.y + interface_scope_bounds.h;
    interface_window.triangles[0].packet.f3.p[0].xy = (uint16)(scope_x - 17);
    interface_window.triangles[1].packet.f3.p[0].xy = (uint32)(scope_bottom + 15) << 16;
    arrow_x = (uint16)(scope_x + (sint32)(9 * tick) / 12 - 17);
    interface_window.triangles[0].packet.f3.p[1].xy = arrow_x | 0x30000;
    interface_window.triangles[0].packet.f3.p[2].xy = arrow_x | 0xFFFD0000;
    xy = ((uint32)(scope_bottom + 15) - (uint32)((sint32)(7 * tick) / 12)) << 16;
    interface_window.triangles[1].packet.f3.p[1].xy = xy | 4;
    interface_window.triangles[1].packet.f3.p[2].xy = xy | 0xFFFC;
    interface_dir_animate(tick);
    switch (tick)
    {
        case 0:
            interface_lines[22].packet.line_f.p[0].xy = 0;
            break;
        case 3:
            interface_lines[23].packet.line_f.p[1].xy = 0x04000400;
            interface_lines[23].packet.line_f.p[0].xy = 0x04000400;
            // fall through
        case 1:
        case 2:
            path_y = interface_scope_bounds.y - 20;
            path_y = (sint32)(path_y * tick) / 4;
            interface_lines[22].packet.line_f.p[1].xy = (uint32)path_y << 16;
            break;
        case 4:
            xy = (uint32)(interface_scope_bounds.y - 20) << 16;
            interface_lines[22].packet.line_f.p[1].xy = xy;
            interface_lines[23].packet.line_f.p[1].xy = xy | 1;
            interface_lines[23].packet.line_f.p[0].xy = xy | 1;
            break;
        case 6:
            interface_lines[24].packet.line_f.p[1].xy = 0x04000400;
            interface_lines[24].packet.line_f.p[0].xy = 0x04000400;
            // fall through
        case 5:
            xy = (uint32)(interface_scope_bounds.y - 20) << 16;
            interface_lines[23].packet.line_f.p[1].xy = 25 * (tick - 4) & 0xFFFF | xy;
            break;
        case 7:
            scope_y = interface_scope_bounds.y;
            path_x = (uint16)(interface_scope_bounds.x + interface_scope_bounds.w + 16);
            interface_lines[23].packet.line_f.p[1].xy = path_x | (uint32)(scope_y - 20) << 16;
            xy = path_x | (uint32)(scope_y - 19) << 16;
            interface_lines[24].packet.line_f.p[1].xy = xy;
            interface_lines[24].packet.line_f.p[0].xy = xy;
            break;
        case 8:
            scope_x = interface_scope_bounds.x;
            scope_w = interface_scope_bounds.w;
            interface_lines[25].packet.line_f.p[1].xy = 0x04000400;
            interface_lines[25].packet.line_f.p[0].xy = 0x04000400;
            xy = (uint32)((interface_scope_bounds.y - 20) / 2) << 16;
            interface_lines[24].packet.line_f.p[1].xy = (uint16)(scope_x + scope_w + 16) | xy;
            break;
        case 9:
            xy = (uint16)(interface_scope_bounds.x + interface_scope_bounds.w + 16) | 0xFFFA0000;
            interface_lines[25].packet.line_f.p[1].xy = xy;
            interface_lines[25].packet.line_f.p[0].xy = xy;
            interface_lines[24].packet.line_f.p[1].xy = xy;
            break;
        case 10:
            scope_x = interface_scope_bounds.x;
            scope_w = interface_scope_bounds.w;
            interface_lines[25].packet.line_f.p[0].xy = (uint16)(scope_x + scope_w + 11) | 0xFFFB0000;
            interface_lines[25].packet.line_f.p[1].xy = (uint16)(scope_x + scope_w + 41) | 0xFFFB0000;
            break;
    }
    interface_lines[22].packet.line_f.p[0].xy = (uint32)(dy - 1) << 16;
    return 1;
}

static uint32 side_panel_point(uint32 x, uint32 y)
{
    return x & 0xFFFF | y << 16;
}

sint32 interface_side_panel_animate(uint32 enabled)
{
    RENDER_PRIMITIVE *line, *prim, *meter_line;
    uint32 tick, idx, half_w0, half_w1, pivot, w0, w2, tick_x0, tick_x1, arrow_x;
    VIEW *view;
    uint32 scale, xy;
    sint32 bottom, top, tip_bottom, tip_top, y, edge_y, tip_y;
    sint32 x_edge, x_inner, x_outer, x_tip, x_axis, tick_y, tick_x, short_inset, long_inset;
    sint32 ruler_top, short_y, long_y, bar_top, bar_h;
    SPRITE *sprs, *spr;
    uint8 active = (uint8)enabled;
    FUNCTION_MARKER(0x800426A0, "SCUS_942.40");
    sprs = SpriteGet(46);
    if (interface_control.transition_ticks[3] < 0)
    {
        if (interface_animation_blocked)
            goto occupied;
        for (idx = 0; idx < 2; ++idx)
        {
            if (interface_window.triangles[idx].node)
                goto occupied;
        }
        for (idx = 0; idx < 18; ++idx)
        {
            if (interface_lines[idx].node)
                goto occupied;
        }
        for (idx = 0; idx < 16; ++idx)
        {
            if (interface_window.quads[idx].node)
                goto occupied;
        }
    }
    if (!(uint8)interface_transition_advance(active, &interface_control.transition_ticks[3]))
        return 0;
    tick = interface_control.transition_ticks[3];
    if (!active && (sint32)tick < 0)
    {
        interface_dir_clear();
        for (idx = 0; idx < 2; ++idx)
        {
            EGSDisplayDeletePoly(views.interface_view, interface_window.triangles + idx);
        }
        for (idx = 0; idx < 18; ++idx)
        {
            EGSDisplayDeletePoly(views.interface_view, interface_lines + idx);
        }
        for (idx = 0; idx < 16; ++idx)
        {
            EGSDisplayDeletePoly(views.interface_view, interface_window.quads + idx);
        }
        for (idx = 0; idx < 5; ++idx)
        {
            EGSDisplayDeleteSprite(views.interface_view, sprs + idx);
        }
        EGSDisplayInfraredOff(game_camera.view);
        interface_panel_set_colours(0x503028, 0xE77E6B, 0xD0D0D0);
        interface_countdown.colour_phase = 5;
        for (idx = 25; idx < 28; ++idx)
        {
            spr = SpriteGet((sint32)idx);
            spr->image.b = 128;
            spr->image.g = 128;
            spr->image.r = 128;
        }
        for (idx = 0; idx < 4; ++idx)
        {
            meter_line = interface_meter.lines + idx;
            meter_line->packet.line_f.rgbc.rgbc = 0x40E77E6B;
            meter_line->packet.line_f.rgbc.code |= 2;
        }
        return 0;
    }
    if (active && !tick)
    {
        interface_dir_setup((sint32)interface_control.mode);
        sprs[1].image.mx = (sint16)0xFFFF;
        pivot = (sprs[3].image.w >> 1) + 0xFFFF;
        w0 = sprs[0].image.w;
        w2 = sprs[2].image.w;
        sprs[0].image.mx = (sint16)w0;
        half_w0 = sprs[3].image.w >> 1;
        half_w1 = sprs[3].image.w >> 1;
        sprs[2].image.mx = (sint16)(w2 + pivot);
        sprs[3].image.mx = (sint16)(half_w0 - 1);
        sprs[4].image.mx = (sint16)(1 - half_w1);
        for (idx = 0; idx < 5; ++idx)
        {
            spr = sprs + idx;
            spr->image.b = 32;
            spr->image.g = 32;
            spr->image.r = 32;
            view = views.interface_view;
            spr->image.y = 0;
            spr->image.x = 0;
            spr->node = EGSListAdd(&view->sprites, spr);
        }
        for (idx = 0; idx < 16; ++idx)
        {
            prim = interface_window.quads + idx;
            prim->packet.f4.rgbc.rgbc = 0x28106010;
            prim->packet.f4.rgbc.code |= 2;
            EGSDisplayAddPoly(views.interface_view, prim);
        }
        interface_lines_build(interface_lines, 18, 0x106010, 1);
        for (idx = 0; idx < 2; ++idx)
        {
            prim = interface_window.triangles + idx;
            prim->packet.f3.rgbc.code |= 2;
            EGSDisplayAddPoly(views.interface_view, prim);
        }
        EGSDisplayInfraredOn(game_camera.view, 0);
        interface_panel_set_colours(0x285030, 0x40FF40, 0x20D020);
        interface_countdown.colour_phase = 5;
        for (idx = 25; idx < 28; ++idx)
        {
            spr = SpriteGet((sint32)idx);
            spr->image.b = 32;
            spr->image.r = 32;
            spr->image.g = 160;
        }
    }
    scale = (sint32)(tick << 12) / 12;
    bottom = (sint32)(50 * tick) / 12;
    top = (sint32)(0 - 50 * tick) / 12;
    tip_bottom = (sint32)(31 * tick) / 12;
    tip_top = (sint32)(0 - 31 * tick) / 12;
    sprs[1].image.scalex = (sint16)scale;
    sprs[0].image.scalex = (sint16)scale;
    sprs[4].image.scaley = (sint16)scale;
    sprs[3].image.scaley = (sint16)scale;
    sprs[2].image.scaley = (sint16)scale;
    for (idx = 0; idx < 2; ++idx)
    {
        y = idx ? bottom : top;
        edge_y = y + (idx ? 2 : -2);
        tip_y = idx ? tip_bottom : tip_top;
        x_edge = idx ? 140 : -140;
        x_inner = idx ? 137 : -137;
        x_outer = idx ? 155 : -155;
        x_axis = idx ? -1 : 1;
        x_tip = idx ? 2 : -2;
        prim = interface_window.quads + 4 * idx;
        prim->packet.f4.p[0].xy = side_panel_point(x_axis, y);
        xy = side_panel_point(x_edge, y);
        prim[1].packet.f4.p[3].xy = xy;
        prim->packet.f4.p[1].xy = xy;
        prim->packet.f4.p[2].xy = side_panel_point(x_axis, edge_y);
        prim->packet.f4.p[3].xy = side_panel_point(x_edge, edge_y);
        prim[1].packet.f4.p[2].xy = side_panel_point(x_inner, y);
        prim[1].packet.f4.p[1].xy = side_panel_point(x_edge, 0 - (uint32)y);
        prim[2].packet.f4.p[0].xy = side_panel_point(x_inner, 0 - (uint32)edge_y);
        prim[2].packet.f4.p[3].xy = side_panel_point(x_outer, 0 - (uint32)y);
        prim[2].packet.f4.p[1].xy = side_panel_point(x_outer, 0 - (uint32)edge_y);
        prim[3].packet.f4.p[0].xy = side_panel_point(x_tip, tip_y);
        prim[3].packet.f4.p[1].xy = side_panel_point(x_axis, tip_y);
        prim[3].packet.f4.p[3].xy = side_panel_point(x_axis, y);
        xy = side_panel_point(x_inner, 0 - (uint32)y);
        prim[1].packet.f4.p[0].xy = xy;
        prim[2].packet.f4.p[2].xy = xy;
        prim[3].packet.f4.p[2].xy = side_panel_point(x_tip, y);
    }
    short_inset = (sint32)(5 * tick) / 12;
    long_inset = (sint32)(8 * tick) / 12;
    for (idx = 0; idx < 9; ++idx)
    {
        tick_y = (sint32)(((sint32)idx - 4) * (10 * tick)) / 12;
        line = interface_lines + idx;
        tick_x0 = 139 - (uint32)(idx & 1 ? short_inset : long_inset);
        line->packet.line_f.p[0].xy = side_panel_point(tick_x0, tick_y);
        tick_x1 = 139 + (uint32)((sint32)tick / 3);
        line->packet.line_f.p[1].xy = side_panel_point(tick_x1, tick_y);
    }
    ruler_top = (sint32)(0 - 55 * tick) / 12;
    long_y = (sint32)(0 - 46 * tick) / 12;
    short_y = (sint32)(0 - 48 * tick) / 12;
    for (idx = 0; idx < 9; ++idx)
    {
        tick_x = -140 * ((sint32)idx + 1) / 10;
        line = interface_lines + 9 + idx;
        line->packet.line_f.p[0].xy = side_panel_point(tick_x, ruler_top);
        line->packet.line_f.p[1].xy = side_panel_point(tick_x, (idx & 1 ? short_y : long_y));
    }
    bar_top = 52;
    for (idx = 0; idx < 8; ++idx)
    {
        bar_h = 2 * (sint32)idx + 4;
        bar_top -= 2 + bar_h;
        prim = interface_window.quads + 8 + idx;
        xy = (uint32)bar_top << 16;
        prim->packet.f4.p[0].xy = xy | 0xFF6B;
        prim->packet.f4.p[1].xy = xy | 0xFF70;
        xy = (uint32)(bar_top + (sint32)(bar_h * tick) / 12) << 16;
        prim->packet.f4.p[2].xy = xy | 0xFF6B;
        prim->packet.f4.p[3].xy = xy | 0xFF70;
    }
    interface_window.triangles[0].packet.f3.p[0].xy = (uint16)(140 - (sint32)tick / 4);
    arrow_x = 140 - tick & 0xFFFF;
    interface_window.triangles[0].packet.f3.p[1].xy = arrow_x | 0x30000;
    interface_window.triangles[0].packet.f3.p[2].xy = arrow_x | 0xFFFD0000;
    interface_window.triangles[1].packet.f3.p[0].xy = (uint32)top << 16 | 0xFFBA;
    xy = (uint32)((sint32)(0 - 43 * tick) / 12) << 16;
    interface_window.triangles[1].packet.f3.p[1].xy = xy | 0xFFBE;
    interface_window.triangles[1].packet.f3.p[2].xy = xy | 0xFFB6;
    interface_dir_animate(tick);
    return 1;
occupied:
    return interface_control.mode == 3;
}
