#include "mission.h"
#include "interface.h"
#include "game.h"
#include "text.h"
#include "system.h"
#include "hd.h"
#include "psx_gpu.h"

// original INIT:8014c17c; packed signed screen coordinates
static const uint32 loading_strip_points[18][2] = {
    {0x0047004B, 0x0055004C},
    {0x00410051, 0x004D0054},
    {0x0041009F, 0x004D00A0},
    {0x003900A7, 0x004100AC},
    {0xFFAC00A7, 0xFFA100AC},
    {0xFFA3009E, 0xFF9700A2},
    {0xFFA3FF62, 0xFF97FF5E},
    {0xFFACFF59, 0xFFA1FF54},
    {0x0039FF59, 0x0041FF54},
    {0x0041FF61, 0x004DFF60},
    {0x0041FFAF, 0x004DFFAC},
    {0x0047FFB5, 0x0051FFB0},
    {0x004CFFC8, 0x0055FFB4},
    {0x0054FFC8, 0x0059FFB8},
    {0x00540038, 0x00590048},
    {0x00500038, 0x0055004C},
    {0x004C0038, 0x0047004B},
    {0x004CFFC8, 0x0047FFB5},
};

static struct
{
    RENDER_PRIMITIVE strip[17];
    RENDER_PRIMITIVE outline[34];
    RENDER_PRIMITIVE grid[43];
    RENDER_PRIMITIVE markers[3];
} mission_loading_primitives;

// original INIT:801546a0..801546fb
uint16 mission_loading_prompt_handle = 0xFFFF;

static struct
{
    uint32 ticks;
    uint32 active;
} mission_loading_progress;

static const uint32 mission_loading_expected_ticks[MISSION_BRIEFING_LEVEL_COUNT] = {
    82, 67, 57, 68, 59, 72, 72, 73, 63, 60, 69, 73, 68, 68, 72, 75, 66, 63, 58, 70, 82,
};

void mission_loading_module_reset(void)
{
    mission_loading_prompt_handle = 0xFFFF;
    mission_loading_progress.ticks = 0;
    mission_loading_progress.active = 0;
    memset(&mission_loading_primitives, 0, sizeof(mission_loading_primitives));
}

sint32 loading_marker(sint16 offset)
{
    uint32 idx;
    FUNCTION_MARKER(0x8014D4F4, "FULL.INIT.OVL");
    if (interface_control.phase != 6)
        return 6;
    for (idx = 0; idx < 3; ++idx)
    {
        RENDER_PRIMITIVE *marker = &mission_loading_primitives.markers[idx];
        if (!marker->node)
            EGSDisplayAddPoly(views.overlay_view, marker);
        marker->packet.line_f.p[1].xy = ((uint16)(offset - 50)) | (idx + 79) << 16;
    }
    return 0;
}

static sint32 loading_draw(uint8 enabled, sint32 progress)
{
    uint32 xy0, xy1, xy2, xy3;
    sint32 idx, count, y;
    uint16 x;
    uint8 window;
    FUNCTION_MARKER(0x8014E1B8, "FULL.INIT.OVL");
    XASSERT(progress >= -1 && progress <= 12 && (!enabled || progress >= 0));
    if (progress < -1 || progress > 12 || enabled && progress < 0)
        abort();
    if (progress <= 0 && enabled)
    {
        for (idx = 0; idx < 17; ++idx)
        {
            RENDER_PRIMITIVE *quad = &mission_loading_primitives.strip[idx];
            RENDER_PRIMITIVE *line = &mission_loading_primitives.outline[idx * 2];
            xy2 = loading_strip_points[idx + 1][0];
            xy3 = loading_strip_points[idx + 1][1];
            EGSDisplayBuildPoly4F(quad, 0x005A281E, loading_strip_points[idx][0], loading_strip_points[idx][1], xy2, xy3);
            quad->depth = 2;
            xy0 = loading_strip_points[idx][0];
            if (idx + 1 < 17)
                mission_loading_primitives.strip[idx + 1].node = NULL;
            else
                mission_loading_primitives.outline[0].node = NULL;
            EGSDisplayBuildLineF(line, 0x00B4645A, xy0, xy2);
            line->depth = 1;
            xy1 = loading_strip_points[idx][1];
            mission_loading_primitives.outline[idx * 2 + 1].node = NULL;
            line = &mission_loading_primitives.outline[idx * 2 + 1];
            EGSDisplayBuildLineF(line, 0x00B4645A, xy1, xy3);
            line->depth = 1;
            if (idx + 1 < 17)
                mission_loading_primitives.outline[idx * 2 + 2].node = NULL;
            else
                mission_loading_primitives.grid[0].node = NULL;
        }
        loading_marker(0);
        x = (uint16)-156;
        for (idx = 0; idx < 27; ++idx)
        {
            RENDER_PRIMITIVE *grid = &mission_loading_primitives.grid[idx];
            EGSDisplayBuildLineF(grid, 0x00461E28, x | 0xFFA30000, x | ((uint32)(idx - 9) < 9 ? 83 : 70) << 16);
            grid->depth = 7;
            x += 12;
            mission_loading_primitives.grid[idx + 1].node = NULL;
        }
        y = -88;
        for (idx = 0; idx < 16; ++idx)
        {
            RENDER_PRIMITIVE *grid = &mission_loading_primitives.grid[idx + 27];
            uint32 row_y = (uint32)y << 16;
            EGSDisplayBuildLineF(grid, 0x00461E28, row_y | 0xFF59, row_y | 0xA7);
            grid->depth = 7;
            y += 10;
            // authorized sf-loading-marker-node-sentinel-overwrite repair
            if (idx + 28 < 43)
                mission_loading_primitives.grid[idx + 28].node = NULL;
        }
        for (idx = 0; idx < 3; ++idx)
        {
            uint32 marker_xy = (idx + 79) << 16 | 0xFFCE;
            EGSDisplayBuildLineF(&mission_loading_primitives.markers[idx], 0x00FFB478, marker_xy, marker_xy);
        }
    }
    if (enabled)
    {
        count = (uint32)progress * 17 / 12;
        for (idx = 0; idx < count; ++idx)
        {
            RENDER_PRIMITIVE *quad = &mission_loading_primitives.strip[idx];
            RENDER_PRIMITIVE *line = &mission_loading_primitives.outline[idx * 2];
            if (!quad->node)
                EGSDisplayAddPoly(views.overlay_view, quad);
            quad->packet.f4.rgbc.rgbc = 0x285A281E;
            if (!line->node && idx != 11)
                EGSDisplayAddPoly(views.overlay_view, line);
            line = &mission_loading_primitives.outline[idx * 2 + 1];
            if (!line->node && idx != 15)
                EGSDisplayAddPoly(views.overlay_view, line);
        }
        if (idx < 17)
        {
            RENDER_PRIMITIVE *quad = &mission_loading_primitives.strip[idx];
            EGSDisplayAddPoly(views.overlay_view, quad);
            quad->packet.f4.rgbc.rgbc = 0x28FFB478;
        }
        count = (sint32)((uint32)progress * 43) / 12;
        for (idx = 0; idx < count; ++idx)
        {
            RENDER_PRIMITIVE *grid = &mission_loading_primitives.grid[idx];
            if (!grid->node)
                EGSDisplayAddPoly(views.overlay_view, grid);
            grid->packet.line_f.rgbc.rgbc = 0x40461E28;
        }
        if (idx < 43)
        {
            RENDER_PRIMITIVE *grid = &mission_loading_primitives.grid[idx];
            EGSDisplayAddPoly(views.overlay_view, grid);
            grid->packet.line_f.rgbc.rgbc = 0x40F0B478;
        }
    }
    else
    {
        window = interface_control.text_window;
        if (window != 255)
        {
            TextRemoveWindowNow(window);
            interface_control.text_window = 255;
        }
        count = (uint32)progress * 17 / 12;
        for (idx = count; idx < 17; ++idx)
        {
            RENDER_PRIMITIVE *quad = &mission_loading_primitives.strip[idx];
            RENDER_PRIMITIVE *line = &mission_loading_primitives.outline[idx * 2];
            if (quad->node)
                EGSDisplayDeletePoly(views.overlay_view, quad);
            if (line->node)
                EGSDisplayDeletePoly(views.overlay_view, line);
            line = &mission_loading_primitives.outline[idx * 2 + 1];
            if (line->node)
                EGSDisplayDeletePoly(views.overlay_view, line);
        }
        count = (sint32)((uint32)progress * 43) / 12;
        for (idx = count; idx < 43; ++idx)
        {
            // authorized sf-loading-grid-negative-close-index repair
            if (idx < 0)
                continue;
            RENDER_PRIMITIVE *grid = &mission_loading_primitives.grid[idx];
            if (grid->node)
                EGSDisplayDeletePoly(views.overlay_view, grid);
        }
        for (idx = 0; idx < 3; ++idx)
        {
            RENDER_PRIMITIVE *line = &mission_loading_primitives.markers[idx];
            if (line->node)
                EGSDisplayDeletePoly(views.overlay_view, line);
        }
    }
    return 1;
}

void loading_update(void)
{
    uint32 expected, elapsed, numerator;
    sint32 percent;
    FUNCTION_MARKER(0x8014D3A8, "FULL.INIT.OVL");
    if (mission_loading_progress.active)
        return;
    mission_loading_progress.active = 1;
    elapsed = game_update_clock;
    mission_loading_progress.ticks += 1;
    game_update_clock = elapsed + 1;
    TextUpdate();
    if (interface_control.phase == 9)
        InterfaceAnimate();
    uint32 level = (uint32)(sint16)level_metadata.selected_level;
    XASSERT(level < MISSION_BRIEFING_LEVEL_COUNT);
    if (level >= MISSION_BRIEFING_LEVEL_COUNT)
        abort();
    expected = mission_loading_expected_ticks[level];
    if (expected + 1 >= mission_loading_progress.ticks)
    {
        numerator = mission_loading_progress.ticks * 100;
        if (!expected)
            _break(7, 0);
        if (expected == 0xFFFFFFFF && numerator == 0x80000000)
            _break(6, 0);
        percent = (sint32)numerator / (sint32)expected;
        if (percent < 101)
            loading_marker((sint16)percent);
        uint8 handoff = hd_begin(1);
        if (handoff)
        {
            hd_reset();
        }
        hd_models_begin();
        EGSDisplaySort(1, 0x7FFFFFFF);
        if (handoff && gpu_get_raster())
        {
            gs_publish_display_buffer();
        }
        hd_loading();
    }
    mission_loading_progress.active = 0;
    return;
}

const char mission_briefing_updated_text[] = "Briefing Updated";
static const char briefing_subway_location[] = "Washington DC";
static const char briefing_subway_site[] = "Georgia Street";
static const char briefing_subway_timestamp[] = "08/23 22:45\n";
static const char briefing_subway_paragraph_0[] = "AGENCY DIRECTIVE:\n\nOur FBI informant has pinpointed the terrorist viral attack in the DC subway system.  Our contacts within US Defense and Interpol confirm the identities of the terrorists.  We will drop you in after CBDC (US Army Chemical and Biological Defense Command) operations begin.\n";
static const char briefing_subway_paragraph_1[] = "Your targets are Rhoemer, Kravitch, Aramov and Girdeux.  SATCOM has intercepted coded microwave traffic.  Rhoemer must have an uplink station in the area.  Assist CBDC if needed.  Avoid collateral casualties if possible.  Check your objectives onsite for more information.";
static const char *const briefing_subway_paragraphs[2] = {briefing_subway_paragraph_0, briefing_subway_paragraph_1};

/* original FULL.SUBWAY.OVL:801497D4 */
static const MISSION_BRIEFING briefing_subway = {
    {briefing_subway_location, briefing_subway_site, briefing_subway_timestamp},
    2,
    briefing_subway_paragraphs,
};

static const char briefing_subway2_location[] = "Washington DC";
static const char briefing_subway2_site[] = "Destroyed subway";
static const char briefing_subway2_timestamp[] = "08/23 23:45\n";
static const char briefing_subway2_paragraph_0[] = "INCOMING FROM BENTON:\n\nYou're lucky to be alive.  Ten square blocks of downtown D.C. just sank 20 feet into the ground.  It looks like Rhoemer had the entire subway wired to explode as part of his escape plan.  \n";
static const char briefing_subway2_paragraph_1[] = "It's likely you've cut his time table short, and that he's still down there with you.  Aramov and Girdeux also remain unaccounted for.  Don't let Rhoemer escape that terminal, and be aware that you're now completely cut off from all reinforcements.";
static const char *const briefing_subway2_paragraphs[2] = {briefing_subway2_paragraph_0, briefing_subway2_paragraph_1};

/* original FULL.SUBWAY2.OVL:8014784C */
static const MISSION_BRIEFING briefing_subway2 = {
    {briefing_subway2_location, briefing_subway2_site, briefing_subway2_timestamp},
    2,
    briefing_subway2_paragraphs,
};

static const char briefing_subway3_location[] = "Washington DC";
static const char briefing_subway3_site[] = "Main subway line";
static const char briefing_subway3_timestamp[] = "08/24 00:30\n";
static const char briefing_subway3_paragraph_0[] = "INCOMING FROM BENTON:\n\nLogan, intel indicates Rhoemer has fled the scene.  Jenkins is meeting heavy resistance in the Washington Park area and DCPD reports fifteen officers down.  We fear an agency leak has given his position away.\n";
static const char briefing_subway3_paragraph_1[] = "Mara Aramov's identity has been confirmed by Interpol.  Do not let her escape.  Caution:  FEMA is using the east bound tracks to shuttle emergency personnel:  do not use explosives of any kind in the tunnel or you will cause a derailment.";
static const char *const briefing_subway3_paragraphs[2] = {briefing_subway3_paragraph_0, briefing_subway3_paragraph_1};

/* original FULL.SUBWAY3.OVL:80148A5C */
static const MISSION_BRIEFING briefing_subway3 = {
    {briefing_subway3_location, briefing_subway3_site, briefing_subway3_timestamp},
    2,
    briefing_subway3_paragraphs,
};

static const char briefing_park_location[] = "Washington DC";
static const char briefing_park_site[] = "Washington Park";
static const char briefing_park_timestamp[] = "08/24 00:45\n";
static const char briefing_park_paragraph_0[] = "INCOMING FROM BENTON:\n\nMission Redirect:  CBDC has requested direct intervention and assistance.  Your new orders are to: locate viral bombs, plant homing beacons, wait for the arrival of CBDC, and provide covering fire.  The bombs are set to detonate within the hour.\n";
static const char briefing_park_paragraph_1[] = "Terrorist resistance is heavy.  Agency intel reports that Anton Girdeux is leading the park operation.  Exercise caution.  We have lost all communication from Jenkins' team.";
static const char *const briefing_park_paragraphs[2] = {briefing_park_paragraph_0, briefing_park_paragraph_1};

/* original FULL.PARK.OVL:80148B90 */
static const MISSION_BRIEFING briefing_park = {
    {briefing_park_location, briefing_park_site, briefing_park_timestamp},
    2,
    briefing_park_paragraphs,
};

static const char briefing_park2_location[] = "Washington DC";
static const char briefing_park2_site[] = "Freedom Memorial";
static const char briefing_park2_timestamp[] = "08/24 01:15\n";
static const char briefing_park2_paragraph_0[] = "FORWARDED FROM AGENCY INTEL:\n\nSpysat has completed a detailed analysis of Girdeux's body armor:  it is impervious to all conventional weapons.  Our armor specialists are working on it, but your agent may have to improvise to find a weak point.\n";
static const char briefing_park2_paragraph_1[] = "Our demolition expert has noted that the use of any explosive device will trigger the viral bomb.";
static const char *const briefing_park2_paragraphs[2] = {briefing_park2_paragraph_0, briefing_park2_paragraph_1};

/* original FULL.PARK2.OVL:80148D64 */
static const MISSION_BRIEFING briefing_park2 = {
    {briefing_park2_location, briefing_park2_site, briefing_park2_timestamp},
    2,
    briefing_park2_paragraphs,
};

static const char briefing_museum_location[] = "New York City";
static const char briefing_museum_site[] = "Expo Center Reception";
static const char briefing_museum_timestamp[] = "08/25 19:00\n";
static const char briefing_museum_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nI've approved your request for access to the FBI files on Jonathan Phagan.  I think your suspicions may be correct.  The PHARCOM reception may be a cover for a meeting between Phagan and Rhoemer.  Follow Phagan closely.\n";
static const char briefing_museum_paragraph_1[] = "Obviously, you must not be seen or captured.  You are authorized to eliminate any of Phagan's security, but use silenced weapons only.  Once you've observed the meeting, use whatever means necessary to capture Phagan alive.  Officially, the agency knows nothing about this.";
static const char *const briefing_museum_paragraphs[2] = {briefing_museum_paragraph_0, briefing_museum_paragraph_1};

/* original FULL.MUSEUM.OVL:80147C04 */
static const MISSION_BRIEFING briefing_museum = {
    {briefing_museum_location, briefing_museum_site, briefing_museum_timestamp},
    2,
    briefing_museum_paragraphs,
};

static const char briefing_museum2_location[] = "New York City";
static const char briefing_museum2_site[] = "Expo Center Dinorama";
static const char briefing_museum2_timestamp[] = "08/25 19:15\n";
static const char briefing_museum2_paragraph_0[] = "INCOMING FROM LIAN:\n\nAramov is interrogating Phagan near the dinosaur exhibit.  I'm losing the audio feeds, but she keeps saying something about Syphon Filter.\n";
static const char briefing_museum2_paragraph_1[] = "Both Aramov and Phagan have information we need... you must stop Aramov from killing Phagan, but without killing her.";
static const char *const briefing_museum2_paragraphs[2] = {briefing_museum2_paragraph_0, briefing_museum2_paragraph_1};

/* original FULL.MUSEUM2.OVL:80147AFC */
static const MISSION_BRIEFING briefing_museum2 = {
    {briefing_museum2_location, briefing_museum2_site, briefing_museum2_timestamp},
    2,
    briefing_museum2_paragraphs,
};

static const char briefing_baseext_location[] = "Rozovka, Kazakhstan";
static const char briefing_baseext_site[] = "Rhoemer's Base";
static const char briefing_baseext_timestamp[] = "09/01 21:00\n";
static const char briefing_baseext_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nI know that this type of military operation is usually carried out by our agents within the Army Rangers, but for obvious reasons I am assigning it to you:  find and inventory the base's missile arsenal,  plant C4 charges at key locations, and eliminate Gabrek, the base CO.\n";
static const char briefing_baseext_paragraph_1[] = "You will also have to disable the base's anti-aircraft radar dish before Lian can initiate evac.  Once your explosives are set, you will only have a limited amount of time for pickup.";
static const char *const briefing_baseext_paragraphs[2] = {briefing_baseext_paragraph_0, briefing_baseext_paragraph_1};

/* original FULL.BASEEXT.OVL:8014AE34 */
static const MISSION_BRIEFING briefing_baseext = {
    {briefing_baseext_location, briefing_baseext_site, briefing_baseext_timestamp},
    2,
    briefing_baseext_paragraphs,
};

static const char briefing_bunker_site[] = "Base Bunker";
static const char briefing_bunker_timestamp[] = "09/01 21:30\n";
static const char briefing_bunker_paragraph_0[] = "INCOMING FROM LIAN:\n\nGabe, all the explosive charges you set are primed and ready for detonation.  All you have to do now is catalog the SS-23s and get to the roof.  As you check each one, I'll be transmiting the firing codes to HQ.  So keep your channel open.\n";
static const char briefing_bunker_paragraph_1[] = "Entering the bunker triggered a silent alarm.  The base is on alert now, so you're not going to be able to get back to the surface the way you came.  Satellite photos indicate that there's a freight elevator on the roof, and it's likely connected to the bunker.  That's your exit strategy.";
static const char *const briefing_bunker_paragraphs[2] = {briefing_bunker_paragraph_0, briefing_bunker_paragraph_1};

/* original FULL.BASEEXT.OVL:8014AE50 */
static const MISSION_BRIEFING briefing_bunker = {
    {briefing_baseext_location, briefing_bunker_site, briefing_bunker_timestamp},
    2,
    briefing_bunker_paragraphs,
};

static const char briefing_chopper_location[] = "Rozovka, Kazakhstan";
static const char briefing_chopper_site[] = "Base Tower";
static const char briefing_chopper_timestamp[] = "09/01 21:40\n";
static const char briefing_chopper_paragraph_0[] = "INCOMING FROM LIAN:\n\nRhoemer's patrols have discovered my location and I'm coming under heavy fire.  You better disable that radar soon or I won't be able to dust off.  It's control panel should be somewhere at its base.\n";
static const char briefing_chopper_paragraph_1[] = "I'm having Markinson's team stand by in case something happens.  Hurry Gabe.";
static const char *const briefing_chopper_paragraphs[2] = {briefing_chopper_paragraph_0, briefing_chopper_paragraph_1};

/* original FULL.CHOPPER.OVL:8014AF40 */
static const MISSION_BRIEFING briefing_chopper = {
    {briefing_chopper_location, briefing_chopper_site, briefing_chopper_timestamp},
    2,
    briefing_chopper_paragraphs,
};

static const char briefing_baseext2_site[] = "Base Escape";
static const char briefing_baseext2_timestamp[] = "09/01 21:45\n";
static const char briefing_baseext2_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nThe timers on the explosives you planted have been triggered.  When they go off, it will leave a crater a mile wide.  Our chopper will pick you up at the main gate, if you get here in time.  Our window for escaping ground zero is short, so you had better hurry.\n";
static const char briefing_baseext2_paragraph_1[] = "I have sent a team to Lian's rendezvous point.  They found nothing but a burning pile of debris.  Rhoemer will pay dearly, soon enough.";
static const char *const briefing_baseext2_paragraphs[2] = {briefing_baseext2_paragraph_0, briefing_baseext2_paragraph_1};

/* original FULL.BASEEXT.OVL:8014AE6C */
static const MISSION_BRIEFING briefing_baseext2 = {
    {briefing_baseext_location, briefing_baseext2_site, briefing_baseext2_timestamp},
    2,
    briefing_baseext2_paragraphs,
};

static const char briefing_church_location[] = "Uzhhorod, Ukraine";
static const char briefing_church_site[] = "Rhoemer's Stronghold";
static const char briefing_church_timestamp[] = "09/07 06:30\n";
static const char briefing_church_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nYou have to find your way down to the catacombs, where Phagan is being held.  Eliminate any PHARCOM scientists you find on the way: I want to shut down this entire operation.\n";
static const char briefing_church_paragraph_1[] = "Our labs have prepared an antigen which fights the effects of the virus.  You must stop and administer it to any human test subjects you find.  The agency needs these subjects alive, so do everything in your power to insure their safety.";
static const char *const briefing_church_paragraphs[2] = {briefing_church_paragraph_0, briefing_church_paragraph_1};

/* original FULL.LEVSPEC.OVL:801475A8 */
static const MISSION_BRIEFING briefing_church = {
    {briefing_church_location, briefing_church_site, briefing_church_timestamp},
    2,
    briefing_church_paragraphs,
};

static const char briefing_church2_site[] = "Stronghold lower level";
static const char briefing_church2_timestamp[] = "09/07 07:15\n";
static const char briefing_church2_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nThe Kazakhstan incident is blowing up at the State Department, and the UN council is furious.  The agency is shifting blame towards NATO command, of course.  You are now at the mid-point of Rhoemer's stronghold.  Interpol schematics suggest that the catacomb's entrance is probably in the Rose chapel.  Find your way there.\n";
static const char briefing_church2_paragraph_1[] = "All mission objectives remain in force: eliminate PHARCOM's scientists, administer the antigen to test subjects, and find Phagan.";
static const char *const briefing_church2_paragraphs[2] = {briefing_church2_paragraph_0, briefing_church2_paragraph_1};

/* original FULL.LEVSPEC.OVL:801475C4 */
static const MISSION_BRIEFING briefing_church2 = {
    {briefing_church_location, briefing_church2_site, briefing_church2_timestamp},
    2,
    briefing_church2_paragraphs,
};

static const char briefing_catacomb_location[] = "Uzhhorod, Ukraine";
static const char briefing_catacomb_site[] = "Stronghold catacombs";
static const char briefing_catacomb_timestamp[] = "09/07 08:00\n";
static const char briefing_catacomb_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nIf these catacombs are like the ones we shut down beneath Paris, then Rhoemer is using a palm print activation system for security.  You will have to follow one of Rhoemer's guards or lab workers to Phagan's cell, and wait for them to open the cell door.  Remember, I need Phagan alive.\n";
static const char briefing_catacomb_paragraph_1[] = "The agency has broken off contact with the State Department.  Do not acknowledge any communications you might receive from other agency members.  We are running out of time.";
static const char *const briefing_catacomb_paragraphs[2] = {briefing_catacomb_paragraph_0, briefing_catacomb_paragraph_1};

/* original FULL.CATACOMB.OVL:80147AE8 */
static const MISSION_BRIEFING briefing_catacomb = {
    {briefing_catacomb_location, briefing_catacomb_site, briefing_catacomb_timestamp},
    2,
    briefing_catacomb_paragraphs,
};

static const char briefing_whouse_location[] = "Almaty, Kazakhstan";
static const char briefing_whouse_site[] = "PHARCOM warehouses";
static const char briefing_whouse_timestamp[] = "09/08 03:00\n";
static const char briefing_whouse_paragraph_0[] = "INCOMING FROM LIAN:\n\nRhoemer's men are attacking Phagan's warehouse district in force.  You have to get the silo's mainframe computers before they do.  The agency's satellites are down, but Aramov assures me the silo can only be accessed via service elevators in warehouse 76.  Erikson has the computer's access codes, so you'll need to find him first.\n";
static const char briefing_whouse_paragraph_1[] = "This warehouse was PHARCOM's clearing house for the bodies they were using to transport the virus.  You have to plant beacons on any bodies you find so the agency can retrieve them for disposal at a level 5 containment facility.";
static const char *const briefing_whouse_paragraphs[2] = {briefing_whouse_paragraph_0, briefing_whouse_paragraph_1};

/* original FULL.WHOUSE.OVL:801484A4 */
static const MISSION_BRIEFING briefing_whouse = {
    {briefing_whouse_location, briefing_whouse_site, briefing_whouse_timestamp},
    2,
    briefing_whouse_paragraphs,
};

static const char briefing_whouse2_site[] = "PHARCOM elite guards";
static const char briefing_whouse2_timestamp[] = "09/08 03:25\n";
static const char briefing_whouse2_paragraph_0[] = "INCOMING FROM LIAN:\n\nI still can't contact Markinson but I've hacked into the agency's European computer system.  Bad news... You're probably going up against PHARCOM's elite guards, extremely well trained and armed.  Even Rhoemer's men haven't broken through their perimeter yet.  \n";
static const char briefing_whouse2_paragraph_1[] = "Avoid any direct fire fights if you can.  Warehouse 76 should be south of your present position.  Where the hell is our agency back-up?  NATO thinks a civil war is breaking out, but we're getting no support.";
static const char *const briefing_whouse2_paragraphs[2] = {briefing_whouse2_paragraph_0, briefing_whouse2_paragraph_1};

/* original FULL.WHOUSE.OVL:801484C0 */
static const MISSION_BRIEFING briefing_whouse2 = {
    {briefing_whouse_location, briefing_whouse2_site, briefing_whouse2_timestamp},
    2,
    briefing_whouse2_paragraphs,
};

static const char briefing_inwhouse_site[] = "Warehouse 76";
static const char briefing_inwhouse_timestamp[] = "09/08 04:00\n";
static const char briefing_inwhouse_paragraph_0[] = "INCOMING FROM LIAN:\n\nThe entire warehouse district is going up in flames.  You have to find the freight elevator before Warehouse 76 collapses around you.   Aramov says it's located in the south east corner of the building.  You don't have much time.\n";
static const char briefing_inwhouse_paragraph_1[] = "I've done a spot analysis of the serum that Markinson was having you administer to the test subjects in Rhoemer's stronghold.  Gabe, it wasn't a vaccine.  It was some form of concentrated potassium chloride, used in lethal injections.  Markinson was having you kill those men.";
static const char *const briefing_inwhouse_paragraphs[2] = {briefing_inwhouse_paragraph_0, briefing_inwhouse_paragraph_1};

/* original FULL.WHOUSE.OVL:801484DC */
static const MISSION_BRIEFING briefing_inwhouse = {
    {briefing_whouse_location, briefing_inwhouse_site, briefing_inwhouse_timestamp},
    2,
    briefing_inwhouse_paragraphs,
};

static const char briefing_cave_location[] = "Almaty, Kazakhstan";
static const char briefing_cave_site[] = "Silo access tunnels";
static const char briefing_cave_timestamp[] = "09/08 04:15\n";
static const char briefing_cave_paragraph_0[] = "INCOMING FROM LIAN:\n\nAccording to Aramov, the silo's entrance is down there somewhere.  She says to follow the main tunnel, it dead-ends at the silo elevator, but because of the fire above, some elevators may be off-line.\n";
static const char briefing_cave_paragraph_1[] = "I'm picking up frantic radio traffic from NATO command, but  I still can't contact anyone within the agency.";
static const char *const briefing_cave_paragraphs[2] = {briefing_cave_paragraph_0, briefing_cave_paragraph_1};

/* original FULL.CAVE.OVL:80149C3C */
static const MISSION_BRIEFING briefing_cave = {
    {briefing_cave_location, briefing_cave_site, briefing_cave_timestamp},
    2,
    briefing_cave_paragraphs,
};

static const char briefing_cave2_site[] = "Tunnel blackout";
static const char briefing_cave2_timestamp[] = "09/08 04:45\n";
static const char briefing_cave2_paragraph_0[] = "INCOMING FROM LIAN:\n\nThe entire power grid to the tunnels is now off-line so the laser fields should be gone.  The silo has it's own power supply so you should still be able to access the mainframe computers and download PHARCOM's DNA sequencing data.\n";
static const char briefing_cave2_paragraph_1[] = "You should have a clear line to the silo from there, if you can find a way out of that power room.  And Gabe, you're still outnumbered by Rhoemer's men.  Maybe you can use the blackout to your advantage.";
static const char *const briefing_cave2_paragraphs[2] = {briefing_cave2_paragraph_0, briefing_cave2_paragraph_1};

/* original FULL.CAVE.OVL:80149C58 */
static const MISSION_BRIEFING briefing_cave2 = {
    {briefing_cave_location, briefing_cave2_site, briefing_cave2_timestamp},
    2,
    briefing_cave2_paragraphs,
};

static const char briefing_silo_site[] = "Missile Silo";
static const char briefing_silo_timestamp[] = "09/08 05:00\n";
static const char briefing_silo_paragraph_0[] = "INCOMING FROM LIAN:\n\nYou were right.  The Devyatka's launch sequence has already begun and we have no way of stopping it.  You'll have to find the missile's self-destruct codes somewhere on the fuselage itself and enter them into the main launch computer.  We can then detonate it in the upper atmosphere.\n";
static const char briefing_silo_paragraph_1[] = "The command computer mainframe room is also where you'll find the genetic codes for the Syphon Filter virus.";
static const char *const briefing_silo_paragraphs[2] = {briefing_silo_paragraph_0, briefing_silo_paragraph_1};

/* original FULL.CAVE.OVL:80149C74 */
static const MISSION_BRIEFING briefing_silo = {
    {briefing_cave_location, briefing_silo_site, briefing_silo_timestamp},
    2,
    briefing_silo_paragraphs,
};

static const char chopper_updated_briefing_site[] = "Rhoemer's Base";
static const char chopper_updated_briefing_timestamp[] = "09/01 21:41\n";
static const char chopper_updated_briefing_paragraph_0[] = "INCOMING FROM MARKINSON:\n\nLogan, I am sorry about Lian, but she knew the risks she was taking, as well as you.  \n";
static const char chopper_updated_briefing_paragraph_1[] = "The attack chopper they've sent after you is an old Russian prototype Ki-33, built primarily for troop transport.  It was never put into production because of its weak armor plating, necessary for high speeds and heavy payloads.  You should be able to take it out if you're careful... and fast.  ";
static const char *const chopper_updated_briefing_paragraphs[2] = {chopper_updated_briefing_paragraph_0, chopper_updated_briefing_paragraph_1};

/* original FULL.CHOPPER.OVL:8014AF5C */
const MISSION_BRIEFING chopper_updated_briefing = {
    {briefing_chopper_location, chopper_updated_briefing_site, chopper_updated_briefing_timestamp},
    2,
    chopper_updated_briefing_paragraphs,
};

static const char cave_updated_briefing_timestamp[] = "09/08 05:15\n";
static const char cave_updated_briefing_paragraph_0[] = "INCOMING FROM LIAN:\n\nGabe you did it!  The missile self-destructed harmlessly in the upper atmosphere.  The chances of any trace virus particles reaching sea level are almost non-existent.  Now there's just you and Rhoemer...\n";
static const char cave_updated_briefing_paragraph_1[] = "He's in there with you and he's armed with a M-79, his weapon of choice.  What's worse, his dossier indicates he always wears an advanced polymer body armor that you can't penetrate with any conventional weapon, even your K3G4.  You'll have to find something down there to beat him.  Watch your back.";
static const char *const cave_updated_briefing_paragraphs[2] = {cave_updated_briefing_paragraph_0, cave_updated_briefing_paragraph_1};

/* original FULL.CAVE.OVL:80149C90 */
const MISSION_BRIEFING cave_updated_briefing = {
    {briefing_cave_location, briefing_silo_site, cave_updated_briefing_timestamp},
    2,
    cave_updated_briefing_paragraphs,
};

/* original INIT:80154648, including entry20 shared with entry0 */
const MISSION_BRIEFING *const mission_briefings[MISSION_BRIEFING_LEVEL_COUNT] = {
    &briefing_subway, &briefing_subway2, &briefing_subway3, &briefing_park, &briefing_park2, &briefing_museum, &briefing_museum2, &briefing_baseext, &briefing_bunker, &briefing_chopper, &briefing_baseext2, &briefing_church, &briefing_church2, &briefing_catacomb, &briefing_whouse, &briefing_whouse2, &briefing_inwhouse, &briefing_cave, &briefing_cave2, &briefing_silo, &briefing_subway,
};

const MISSION_BRIEFING *mission_briefing_active;

const char mission_loading_prompt[] = "Press %x to continue";

// the largest briefing pair plus the continuation prompt bounds every loading screen
enum
{
    MISSION_LOADING_GLYPHS = sizeof(briefing_whouse_paragraph_0) + sizeof(briefing_whouse_paragraph_1) + sizeof(mission_loading_prompt) - 3
};

static SPRITE mission_loading_glyphs[MISSION_LOADING_GLYPHS];
TEXT_GLYPH_BUFFER mission_loading_text;

void mission_loading_text_begin(void)
{
    mission_loading_text = (TEXT_GLYPH_BUFFER){mission_loading_glyphs, MISSION_LOADING_GLYPHS};
}

void mission_briefing_display_loading(void)
{
    char heading[96];
    const MISSION_BRIEFING *briefing;
    const char *paragraph;
    uint32 glyph_count = 0, used_glyphs;
    TEXT_GLYPH_BUFFER cursor;
    uint8 window;
    sint32 count, idx;
    uint16 handle;
    FUNCTION_MARKER(0x8014D5A0, "FULL.INIT.OVL");
    InterfaceSetMode(6);
    window = TextAddWindow(-155, -90, 310, 170);
    interface_control.text_window = window;
    TextSetWindowColor(window, 110, 130, 200);
    briefing = mission_briefing_active;
    snprintf(heading, sizeof(heading), "%s:  %s\n", briefing->headings[0], briefing->headings[1]);
    TextAddString(interface_control.text_window, heading, -1, (TEXT_GLYPH_BUFFER){0});
    if (!mission_loading_text.data)
        return;
    briefing = mission_briefing_active;
    count = briefing->paragraph_count;
    if (count >= 3)
        count = 2;
    for (idx = 0; idx < count; ++idx)
    {
        briefing = mission_briefing_active;
        paragraph = briefing->paragraphs[idx];
        glyph_count += (uint32)strlen(paragraph);
    }
    cursor = mission_loading_text;
    TextSpriteInitialize(text_glyph_range(cursor, 0, glyph_count), glyph_count);
    for (idx = 0; idx < count;)
    {
        briefing = mission_briefing_active;
        window = interface_control.text_window;
        paragraph = briefing->paragraphs[idx];
        ++idx;
        handle = TextAddString(window, paragraph, -1, cursor);
        TEXT_REQUEST *request = text_request_from_handle(handle);
        if (request)
            request->glyphs.capacity = request->glyph_count;
        used_glyphs = TextStringLength(handle, 0);
        cursor.data = text_glyph_range(cursor, used_glyphs, 0);
        cursor.capacity -= used_glyphs;
    }
    mission_loading_text = cursor;
    return;
}

sint32 loading_transition(uint8 enabled)
{
    FUNCTION_MARKER(0x80044780, "SCUS_942.40");
    if ((uint8)interface_transition_advance(enabled, &interface_control.transition_ticks[6]) == 0)
        return 0;
    return (uint8)loading_draw(enabled, interface_control.transition_ticks[6]);
}

#include <stddef.h>
#include <string.h>

#include "events.h"
#include "timer.h"
#include "damage.h"
#include "movie.h"
#include "object.h"
#include "runtime.h"
#include "voice.h"
#include "level.h"
#include "pickup.h"
#include "subway.h"
#include "save.h"

static sint32 StringObjectiveMsg(char output[32], uint8 objective, uint8 complete);
static uint32 objective_notice(void);
static uint32 StringReplaceContactMeiXingMsg(const char *text);
static sint32 failure_fade(void);

static sint32 PlayerFailMission(void);
static sint32 begin_failure(void);

static const TIMER_CALLBACK fading = {.kind = TIMER_CALLBACK_SINT32, .function.sint32_function = begin_failure};

static intptr movie(void);
static sint32 finish(void);
static const TIMER_CALLBACK ending;

const char mission_objective_added_text[] = "Objective Added";
const char mission_level_alerted_text[] = "Level alerted";
const char mission_failure_text[] = "Mission Failed";
const char mission_checkpoint_text[] = "Checkpoint";
const char mission_objectives_incomplete_text[] = "Objectives Incomplete";
MISSION_CONTACT_NOTICE mission_contact_notice = {.text_handle = 0xFFFF};

static const TIMER_CALLBACK objective_added_timer = {
    .kind = TIMER_CALLBACK_UINT32,
    .function.uint32_function = objective_notice,
};

/* original mission text spans retain same-address and interior aliases */
static const char objective_texts[][87] = {
    "Escape through main gate",
    "Reach missile bunker",
    "Disable power to motion sensors",
    "Eliminate Gabrek and collect cardkey",
    ".",
    "Get out of base before timer runs out on explosives",
    "Do not damage the missiles",
    "Do not damage the explosive charges",
    "Reach comm. building roof",
    "Get Lian Xing out of the catacombs",
    "Follow Phagan to Lian Xing's cell",
    "Find Phagan",
    "Do not allow Lian Xing to die",
    "Do not leave Phagan unguarded or allow him to die",
    "Do not be spotted until the scientist has opened Phagan's cell",
    "Find missile silo",
    "Shut down power room",
    "Reroute power to elevator",
    ".",
    "Access missile command computer",
    "Retrieve missile destruct codes",
    "Command computer must be accessed within 3 minutes after launch",
    "Destruct codes must be retrieved before the missile launches",
    "Do not shoot at the missile",
    "Shoot down attack helicopter",
    "Disable radar tracking",
    "Find entrance to catacombs",
    ".",
    "Do not kill any human test subjects",
    "Capture Phagan alive",
    ".",
    "Shadow Phagan to secret meeting",
    "Do not allow yourself to be spotted until you reach the meeting.  Do not shoot Phagan.",
    "Capture Aramov and Phagan alive",
    ".",
    "Do not kill Aramov",
    "Do not allow Phagan to die",
    "",
    "Reach Freedom Memorial",
    "Eliminate trigger man Marcos",
    "Secure terrorist comm. array",
    "Rescue CBDC hostages",
    "Do not damage the comm. array",
    "All bombs must be defused in under 20 minutes",
    "Do not damage any bomb",
    "Do not kill any member of the strike team",
    "Kill Girdeux",
    "Do not use grenades or Girdeux's bomb may be damaged",
    ".",
    "Tag bomb in terminal",
    "Turn off power to terminal security doors",
    "Protect CBDC bomb squad",
    "Eliminate Kravitch and destroy comm. array",
    "Avoid damaging viral delivery systems or explosive bombs",
    "Do not eliminate any CBDC agent",
    ".",
    "Blow open passage to street and protect CBDC agent",
    "Locate explosives cache",
    "Do not damage any bomb",
    "Do not kill any CBDC agent",
    "Eliminate Aramov",
    "Do not use grenades or train lines may be damaged",
    "",
    "Get to warehouse 76",
    "Turn off power to electric fences",
    "Find and interrogate Erikson",
    "Do not kill Erikson before you've gotten the computer codes",
    "Get to freight elevator",
    "Get out before the building collapses in 15 minutes",
};

static const char *const baseext_objective_names_0[] = {
    objective_texts[4],
    objective_texts[3],
    objective_texts[2],
    objective_texts[1],
    objective_texts[0],
};

static const char *const baseext_condition_names_0[] = {
    objective_texts[7],
    objective_texts[6],
    objective_texts[5],
};

static const char *const baseext_objective_names_1[] = {
    objective_texts[4],
    objective_texts[8],
};

static const char *const baseext_condition_names_1[] = {
    objective_texts[6],
};

const MISSION_OBJECTIVE_CONFIG baseext_objective_configs[2] = {
    {
     {5, baseext_objective_names_0},
     {3, baseext_condition_names_0},
     },
    {
     {2, baseext_objective_names_1},
     {1, baseext_condition_names_1},
     },
};

static const char *const catacomb_objective_names_0[] = {
    objective_texts[11],
    objective_texts[10],
    objective_texts[9],
};

static const char *const catacomb_condition_names_0[] = {
    objective_texts[14],
    objective_texts[13],
    objective_texts[12],
};

const MISSION_OBJECTIVE_CONFIG catacomb_objective_configs[1] = {
    {
     {3, catacomb_objective_names_0},
     {3, catacomb_condition_names_0},
     },
};

static const char *const cave_objective_names_0[] = {
    objective_texts[17],
    objective_texts[16],
    objective_texts[15],
};

static const char *const cave_objective_names_1[] = {
    objective_texts[20],
    objective_texts[19],
    objective_texts[18],
};

static const char *const cave_condition_names_1[] = {
    objective_texts[23],
    objective_texts[22],
    objective_texts[21],
};

const MISSION_OBJECTIVE_CONFIG cave_objective_configs[2] = {
    {
     {3, cave_objective_names_0},
     {0, NULL},
     },
    {
     {3, cave_objective_names_1},
     {3, cave_condition_names_1},
     },
};

static const char *const chopper_objective_names_0[] = {
    objective_texts[25],
    objective_texts[24],
};

const MISSION_OBJECTIVE_CONFIG chopper_objective_configs[1] = {
    {
     {2, chopper_objective_names_0},
     {0, NULL},
     },
};

static const char *const levspec_objective_names_0[] = {
    objective_texts[27],
    objective_texts[27],
    objective_texts[27],
    objective_texts[26],
};

static const char *const levspec_condition_names_0[] = {
    objective_texts[28],
};

const MISSION_OBJECTIVE_CONFIG levspec_objective_configs[1] = {
    {
     {4, levspec_objective_names_0},
     {1, levspec_condition_names_0},
     },
};

static const char *const museum_objective_names_0[] = {
    objective_texts[31],
    objective_texts[30],
    objective_texts[29],
};

static const char *const museum_condition_names_0[] = {
    objective_texts[32],
};

const MISSION_OBJECTIVE_CONFIG museum_objective_configs[1] = {
    {
     {3, museum_objective_names_0},
     {1, museum_condition_names_0},
     },
};

static const char *const museum2_objective_names_0[] = {
    objective_texts[34],
    objective_texts[33],
};

static const char *const museum2_condition_names_0[] = {
    objective_texts[36],
    objective_texts[35],
};

const MISSION_OBJECTIVE_CONFIG museum2_objective_configs[1] = {
    {
     {2, museum2_objective_names_0},
     {2, museum2_condition_names_0},
     },
};

static const char *const park_objective_names_0[] = {
    objective_texts[37],
    objective_texts[41],
    objective_texts[40],
    objective_texts[39],
    objective_texts[38],
};

static const char *const park_condition_names_0[] = {
    objective_texts[45],
    objective_texts[44],
    objective_texts[43],
    objective_texts[42],
};

const MISSION_OBJECTIVE_CONFIG park_objective_configs[1] = {
    {
     {5, park_objective_names_0},
     {4, park_condition_names_0},
     },
};

static const char *const park2_objective_names_0[] = {
    objective_texts[46],
};

static const char *const park2_condition_names_0[] = {
    objective_texts[47],
};

const MISSION_OBJECTIVE_CONFIG park2_objective_configs[1] = {
    {
     {1, park2_objective_names_0},
     {1, park2_condition_names_0},
     },
};

static const char *const subway_objective_names_0[] = {
    objective_texts[52],
    objective_texts[51],
    objective_texts[50],
    objective_texts[49],
    objective_texts[48],
};

static const char *const subway_condition_names_0[] = {
    objective_texts[54],
    objective_texts[53],
};

const MISSION_OBJECTIVE_CONFIG subway_objective_configs[1] = {
    {
     {5, subway_objective_names_0},
     {2, subway_condition_names_0},
     },
};

static const char *const subway2_objective_names_0[] = {
    objective_texts[57],
    objective_texts[56],
    objective_texts[55],
};

static const char *const subway2_condition_names_0[] = {
    objective_texts[59],
    objective_texts[58],
};

const MISSION_OBJECTIVE_CONFIG subway2_objective_configs[1] = {
    {
     {3, subway2_objective_names_0},
     {2, subway2_condition_names_0},
     },
};

static const char *const subway3_objective_names_0[] = {
    objective_texts[60],
};

static const char *const subway3_condition_names_0[] = {
    objective_texts[61],
};

const MISSION_OBJECTIVE_CONFIG subway3_objective_configs[1] = {
    {
     {1, subway3_objective_names_0},
     {1, subway3_condition_names_0},
     },
};

static const char *const whouse_objective_names_0[] = {
    objective_texts[67],
};

static const char *const whouse_condition_names_0[] = {
    objective_texts[68],
};

static const char *const whouse_objective_names_1[] = {
    objective_texts[65],
    objective_texts[64],
    objective_texts[62],
    objective_texts[63],
};

static const char *const whouse_condition_names_1[] = {
    objective_texts[66],
};

const MISSION_OBJECTIVE_CONFIG whouse_objective_configs[2] = {
    {
     {1, whouse_objective_names_0},
     {1, whouse_condition_names_0},
     },
    {
     {4, whouse_objective_names_1},
     {1, whouse_condition_names_1},
     },
};

static const char *baseext_objective_names_0_live[] = {
    objective_texts[4],
    objective_texts[3],
    objective_texts[2],
    objective_texts[1],
    objective_texts[0],
};

static const char *baseext_condition_names_0_live[] = {
    objective_texts[7],
    objective_texts[6],
    objective_texts[5],
};

static const char *baseext_objective_names_1_live[] = {
    objective_texts[4],
    objective_texts[8],
};

static const char *baseext_condition_names_1_live[] = {
    objective_texts[6],
};

static const char *catacomb_objective_names_0_live[] = {
    objective_texts[11],
    objective_texts[10],
    objective_texts[9],
};

static const char *catacomb_condition_names_0_live[] = {
    objective_texts[14],
    objective_texts[13],
    objective_texts[12],
};

static const char *cave_objective_names_0_live[] = {
    objective_texts[17],
    objective_texts[16],
    objective_texts[15],
};

static const char *cave_objective_names_1_live[] = {
    objective_texts[20],
    objective_texts[19],
    objective_texts[18],
};

static const char *cave_condition_names_1_live[] = {
    objective_texts[23],
    objective_texts[22],
    objective_texts[21],
};

static const char *chopper_objective_names_0_live[] = {
    objective_texts[25],
    objective_texts[24],
};

static const char *levspec_objective_names_0_live[] = {
    objective_texts[27],
    objective_texts[27],
    objective_texts[27],
    objective_texts[26],
};

static const char *levspec_condition_names_0_live[] = {
    objective_texts[28],
};

static const char *museum_objective_names_0_live[] = {
    objective_texts[31],
    objective_texts[30],
    objective_texts[29],
};

static const char *museum_condition_names_0_live[] = {
    objective_texts[32],
};

static const char *museum2_objective_names_0_live[] = {
    objective_texts[34],
    objective_texts[33],
};

static const char *museum2_condition_names_0_live[] = {
    objective_texts[36],
    objective_texts[35],
};

static const char *park_objective_names_0_live[] = {
    objective_texts[37],
    objective_texts[41],
    objective_texts[40],
    objective_texts[39],
    objective_texts[38],
};

static const char *park_condition_names_0_live[] = {
    objective_texts[45],
    objective_texts[44],
    objective_texts[43],
    objective_texts[42],
};

static const char *park2_objective_names_0_live[] = {
    objective_texts[46],
};

static const char *park2_condition_names_0_live[] = {
    objective_texts[47],
};

static const char *subway_objective_names_0_live[] = {
    objective_texts[52],
    objective_texts[51],
    objective_texts[50],
    objective_texts[49],
    objective_texts[48],
};

static const char *subway_condition_names_0_live[] = {
    objective_texts[54],
    objective_texts[53],
};

static const char *subway2_objective_names_0_live[] = {
    objective_texts[57],
    objective_texts[56],
    objective_texts[55],
};

static const char *subway2_condition_names_0_live[] = {
    objective_texts[59],
    objective_texts[58],
};

static const char *subway3_objective_names_0_live[] = {
    objective_texts[60],
};

static const char *subway3_condition_names_0_live[] = {
    objective_texts[61],
};

static const char *whouse_objective_names_0_live[] = {
    objective_texts[67],
};

static const char *whouse_condition_names_0_live[] = {
    objective_texts[68],
};

static const char *whouse_objective_names_1_live[] = {
    objective_texts[65],
    objective_texts[64],
    objective_texts[62],
    objective_texts[63],
};

static const char *whouse_condition_names_1_live[] = {
    objective_texts[66],
};

MISSION_OBJECTIVE_STATE baseext_objective_states[2] = {
    {{5, baseext_objective_names_0_live}, {3, baseext_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
    {{2, baseext_objective_names_1_live}, {1, baseext_condition_names_1_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE catacomb_objective_states[1] = {
    {{3, catacomb_objective_names_0_live}, {3, catacomb_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE cave_objective_states[2] = {
    {{3, cave_objective_names_0_live}, {0, NULL},                        0, 0, 0, 0, 0, 0},
    {{3, cave_objective_names_1_live}, {3, cave_condition_names_1_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE chopper_objective_states[1] = {
    {{2, chopper_objective_names_0_live}, {0, NULL}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE levspec_objective_states[1] = {
    {{4, levspec_objective_names_0_live}, {1, levspec_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE museum_objective_states[1] = {
    {{3, museum_objective_names_0_live}, {1, museum_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE museum2_objective_states[1] = {
    {{2, museum2_objective_names_0_live}, {2, museum2_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE park_objective_states[1] = {
    {{5, park_objective_names_0_live}, {4, park_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE park2_objective_states[1] = {
    {{1, park2_objective_names_0_live}, {1, park2_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE subway_objective_states[1] = {
    {{5, subway_objective_names_0_live}, {2, subway_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE subway2_objective_states[1] = {
    {{3, subway2_objective_names_0_live}, {2, subway2_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE subway3_objective_states[1] = {
    {{1, subway3_objective_names_0_live}, {1, subway3_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE whouse_objective_states[2] = {
    {{1, whouse_objective_names_0_live}, {1, whouse_condition_names_0_live}, 0, 0, 0, 0, 0, 0},
    {{4, whouse_objective_names_1_live}, {1, whouse_condition_names_1_live}, 0, 0, 0, 0, 0, 0},
};

MISSION_OBJECTIVE_STATE *mission_objectives_active;

char objective_cardkey_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char objective_target_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char baseext_fuel_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char baseext_missile_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char levspec_scientist_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char levspec_subject_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char whouse_carrier_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];
char park_bomb_objective_text[MISSION_OBJECTIVE_TEXT_CAPACITY];

const TIMER_CALLBACK level_advance_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = GameSysEOL};

static void objective_records_reset(MISSION_OBJECTIVE_STATE *states, const MISSION_OBJECTIVE_CONFIG *configs, uint32 count)
{
    uint32 rec, idx;
    for (rec = 0; rec < count; ++rec)
    {
        MISSION_OBJECTIVE_STATE *state = states + rec;
        const MISSION_OBJECTIVE_CONFIG *cfg = configs + rec;
        state->objectives.count = cfg->objectives.count;
        state->conditions.count = cfg->conditions.count;
        for (idx = 0; idx < cfg->objectives.count; ++idx)
        {
            state->objectives.names[idx] = cfg->objectives.names[idx];
        }
        for (idx = 0; idx < cfg->conditions.count; ++idx)
        {
            state->conditions.names[idx] = cfg->conditions.names[idx];
        }
        state->objectives_completed = 0;
        state->objectives_failed = 0;
        state->objectives_active = 0;
        state->objectives_new = 0;
        state->conditions_failed = 0;
        state->conditions_active = 0;
    }
}

void mission_objectives_module_reset(GAME_MODULE_ID module)
{
    if (module == GAME_MODULE_BASEEXT)
    {
        objective_records_reset(baseext_objective_states, baseext_objective_configs, 2);
        baseext_objectives_reset();
        memset(baseext_fuel_objective_text, 0, sizeof(baseext_fuel_objective_text));
        memset(baseext_missile_objective_text, 0, sizeof(baseext_missile_objective_text));
    }
    else if (module == GAME_MODULE_CATACOMB)
    {
        objective_records_reset(catacomb_objective_states, catacomb_objective_configs, 1);
    }
    else if (module == GAME_MODULE_CAVE)
    {
        objective_records_reset(cave_objective_states, cave_objective_configs, 2);
    }
    else if (module == GAME_MODULE_CHOPPER)
    {
        objective_records_reset(chopper_objective_states, chopper_objective_configs, 1);
    }
    else if (module == GAME_MODULE_LEVSPEC)
    {
        objective_records_reset(levspec_objective_states, levspec_objective_configs, 1);
        levspec_objectives_reset();
        memset(levspec_scientist_objective_text, 0, sizeof(levspec_scientist_objective_text));
        memset(levspec_subject_objective_text, 0, sizeof(levspec_subject_objective_text));
    }
    else if (module == GAME_MODULE_MUSEUM)
    {
        objective_records_reset(museum_objective_states, museum_objective_configs, 1);
    }
    else if (module == GAME_MODULE_MUSEUM2)
    {
        objective_records_reset(museum2_objective_states, museum2_objective_configs, 1);
    }
    else if (module == GAME_MODULE_PARK)
    {
        objective_records_reset(park_objective_states, park_objective_configs, 1);
        park_objectives_reset();
        memset(park_bomb_objective_text, 0, sizeof(park_bomb_objective_text));
    }
    else if (module == GAME_MODULE_PARK2)
    {
        objective_records_reset(park2_objective_states, park2_objective_configs, 1);
    }
    else if (module == GAME_MODULE_SUBWAY)
    {
        objective_records_reset(subway_objective_states, subway_objective_configs, 1);
        subway_trains_reset();
    }
    else if (module == GAME_MODULE_SUBWAY2)
    {
        objective_records_reset(subway2_objective_states, subway2_objective_configs, 1);
        subway2_module_reset();
    }
    else if (module == GAME_MODULE_SUBWAY3)
    {
        objective_records_reset(subway3_objective_states, subway3_objective_configs, 1);
        subway3_actor_reset();
        subway3_trains_reset();
    }
    else if (module == GAME_MODULE_WHOUSE)
    {
        objective_records_reset(whouse_objective_states, whouse_objective_configs, 2);
        whouse_objectives_reset();
        memset(whouse_carrier_objective_text, 0, sizeof(whouse_carrier_objective_text));
    }
}

uint32 mission_objectives_restore(MISSION_OBJECTIVE_STATE *objectives, uint32 *timer_ret)
{
    uint32 countdown, reply;
    FUNCTION_MARKER(0x80092308, "SCUS_942.40");
    mission_objectives_active = objectives;
    if (objectives)
    {
        objectives->objectives_completed = mission_checkpoint.objectives_completed;
        objectives->objectives_failed = mission_checkpoint.objectives_failed;
        objectives->objectives_active = mission_checkpoint.objectives_active;
        objectives->objectives_new = mission_checkpoint.objectives_new;
        objectives->conditions_failed = mission_checkpoint.conditions_failed;
        objectives->conditions_active = mission_checkpoint.conditions_active;
    }
    countdown = mission_checkpoint.countdown;
    if (countdown == 0)
        reply = InterfaceCountdownAbort();
    else
    {
        reply = 0x7FFFFFFF;
        if (countdown != 0x7FFFFFFF)
            InterfaceCountdownReset(countdown);
    }
    if (timer_ret)
    {
        reply = mission_checkpoint.internal_timer;
        *timer_ret = reply;
    }
    return reply;
}

sint32 LevelMissionCtrMsg(const char *text, sint32 duration)
{
    uint8 window;
    uint16 handle;
    FUNCTION_MARKER(0x80017530, "SCUS_942.40");
    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    handle = (uint16)TextAddString(window, text, duration, (TEXT_GLYPH_BUFFER){0});
    TextSetStringIntensity(handle, 255, 255, 255);
    TextStringMakeNoise(handle, 1);
    return duration;
}

uint32 LevelMissionFailed(sint16 id, sint32 voice, uint8 objective)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 *failure;
    uint32 flags, mask, prev = 0;
    sint32 health, duration;
    char text[32];
    FUNCTION_MARKER(0x80017970, "SCUS_942.40");
    health = (sint16)player_actor->parameters->health;
    if (health <= 0)
        return health;
    objectives = mission_objectives_active;
    if (objectives)
    {
        failure = objective ? &objectives->objectives_failed : &objectives->conditions_failed;
        flags = *failure;
        mask = 1u << ((uint32)id & 31);
        if (flags & mask)
            return flags | mask;
        *failure = flags | mask;
    }
    if (!level_mission.failure_pending)
        level_mission.failure_pending = 1;
    if (!level_mission.transition_requested)
        level_mission.transition_requested = 1;
    if (voice != -1)
    {
        if ((uint8)SysSoundIsXAPlaying())
            SysStopXA();
        if (voice == -2)
        {
            if ((uint32)level_metadata.selected_level - 10 < 2 || (uint32)level_metadata.selected_level - 12 < 2)
                PlayerFailMission();
            else
                SysPlayXA(269, 0, 1);
        }
        else
            SysPlayXA(voice, 0, 1);
    }
    StringObjectiveMsg(text, objective, 0);
    if (level_mission.failure_message_deadline < scene_update_clock)
    {
        duration = LevelMissionCtrMsg(text, 200);
        level_mission.failure_message_deadline = scene_update_clock + duration + 16;
        prev = SetNextTickAllowMsgLongText(level_mission.failure_message_deadline);
    }
    return SysExeTickQueueTimer(&fading, 200, 0, prev);
}

static uint32 LevelObjectivesIncomplete(const char *text)
{
    uint32 clock = scene_update_clock;
    uint32 deadline = level_mission.status_message_deadline;
    uint32 duration;
    FUNCTION_MARKER(0x80017B38, "SCUS_942.40");
    if (deadline >= clock)
        return 0;
    duration = (uint32)strlen(text) << 1;
    duration += 24;
    deadline = scene_update_clock + duration + 16;
    level_mission.status_message_deadline = deadline;
    SetNextTickAllowMsgLongText(deadline);
    return TextStatusMessage(text, (sint32)duration);
}

uint32 objectives_report(void)
{
    FUNCTION_MARKER(0x80017BB0, "SCUS_942.40");
    if (level_mission.failure_pending)
        return StringMissionCompletedMsg();
    if ((uint32)level_metadata.selected_level - 10 >= 2 && (uint32)level_metadata.selected_level - 12 >= 2)
        SysPlayXA(76, 0, 1);
    return LevelObjectivesIncomplete(mission_objectives_incomplete_text);
}

uint32 LevelObjectiveComplete(uint32 objective)
{
    MISSION_OBJECTIVE_STATE *objectives;
    GAME_OBJECT *player;
    uint32 mask, len;
    uint8 failed;
    sint16 id;
    sint32 health, duration;
    char text[32];
    FUNCTION_MARKER(0x80017C24, "SCUS_942.40");
    health = (sint16)player_actor->parameters->health;
    if (health <= 0)
        return health;
    id = (sint16)objective;
    objectives = mission_objectives_active;
    if (objectives)
    {
        mask = 1u << ((uint32)id & 31);
        if (!(objectives->objectives_active & mask))
            LevelObjectiveAdd(id, -1, 0);
        objectives = mission_objectives_active;
        objectives->objectives_completed |= mask;
    }
    StringObjectiveMsg(text, 1, 1);
    duration = 2 * ((uint32)strlen(text)) + 24;
    SetNextTickAllowMsgLongText(scene_update_clock + duration + 16);
    TextStatusMessage(text, duration);
    failed = level_mission.failure_pending;
    if (failed)
        return failed;
    player = player_actor;
    health = (sint16)player->parameters->health;
    if (health <= 0)
        return health;
    if (player->character_animation->mode.kind == 6)
        return 6;
    len = (uint32)strlen(mission_checkpoint_text);
    LevelMissionCtrMsg(mission_checkpoint_text, (sint32)(2 * len + 24));
    return SaveCreateContinue();
}

static sint32 StringObjectiveMsg(char dst[32], uint8 objective, uint8 complete)
{
    FUNCTION_MARKER(0x8008B8DC, "SCUS_942.40");
    if (objective && complete)
        return snprintf(dst, 32, "%s %s", "Objective", "Complete");
    return snprintf(dst, 32, "%s %s %s", "Mission", objective ? "Objective" : "Parameter", complete ? "Complete" : "Failed");
}

uint32 StringMissionCompletedMsg(void)
{
    FUNCTION_MARKER(0x8008B974, "SCUS_942.40");
    return LevelObjectivesIncomplete(mission_failure_text);
}

typedef struct
{
    uint16 text_handle;
    const char *format;
} OBJECTIVE_MESSAGE;

static OBJECTIVE_MESSAGE interaction_messages[2];

uint32 objective_interaction_message(const char *format, uint32 count)
{
    FUNCTION_MARKER(0x8008B9B4, "SCUS_942.40");
    char text[128];
    uint32 idx, slot = 2, handle;
    OBJECTIVE_MESSAGE *message;
    snprintf(text, sizeof(text), format, (sint32)count, count == 1 ? "" : "s");
    for (idx = 0; idx < 2; ++idx)
    {
        message = interaction_messages + idx;
        if (!TextIsStringShowing(message->text_handle))
            slot = idx;
        else if (message->format == format)
            TextRemoveString(message->text_handle);
    }
    if (slot == 2)
        return 2;
    message = interaction_messages + slot;
    message->format = format;
    handle = TextStatusMessage(text, 0);
    message->text_handle = handle;
    return handle;
}

typedef struct
{
    const PsxFormatArgument *args;
    uint32 count;
    uint32 idx;
} OBJECTIVE_FORMAT_ARGUMENTS;

static sint32 objective_format_argument(void *context, PsxFormatArgumentKind kind, PsxFormatArgument *arg)
{
    OBJECTIVE_FORMAT_ARGUMENTS *cursor = context;
    if (cursor->idx >= cursor->count)
        return 0;
    *arg = cursor->args[cursor->idx++];
    return 1;
}

static sint32 objective_text_format(char *dst, const char *format, const PsxFormatArgument *args, uint32 count)
{
    static const uint32 defaults[3] = {0, 0, 0};
    OBJECTIVE_FORMAT_ARGUMENTS cursor = {args, count, 0};
    return psx_format_arguments_bounded(xport_host_ref(dst), MISSION_OBJECTIVE_TEXT_CAPACITY, xport_host_ref((void *)format), xport_host_ref((void *)defaults), objective_format_argument, &cursor);
}

sint32 objective_remaining_text(char *dst, const char *format, const char *unit, const char *detail, uint32 completed, uint32 total)
{
    uint32 remaining = completed == total ? total : total - completed;
    PsxFormatArgument args[4] = {0};
    FUNCTION_MARKER(0x8008BAB8, "SCUS_942.40");
    args[0].value = remaining;
    args[1].reference = xport_host_ref((void *)(remaining == total ? "" : unit));
    args[2].reference = xport_host_ref((remaining == 1 ? "" : "s"));
    args[3].reference = xport_host_ref((void *)detail);
    return objective_text_format(dst, format, args, 4);
}

sint32 objective_messages_init(void)
{
    uint32 idx;
    PsxFormatArgument args[2] = {0};
    FUNCTION_MARKER(0x8008BB2C, "SCUS_942.40");
    for (idx = 0; idx < 2; ++idx)
    {
        interaction_messages[idx].text_handle = 0xFFFF;
        interaction_messages[idx].format = NULL;
    }
    args[0].reference = xport_host_ref("Cardkey");
    args[1].reference = xport_host_ref((level_pickup_progress.total == 1 ? "" : "s"));
    objective_text_format(objective_cardkey_text, "Find security %s%s", args, 2);
    args[0].reference = xport_host_ref("Rhoemer");
    return objective_text_format(objective_target_text, "Eliminate %s", args, 1);
}

static OBJECTIVE_INSTRUCTION_CALLBACK objective_instruction_callback;

OBJECTIVE_INSTRUCTION_CALLBACK objective_on_instruction(OBJECTIVE_INSTRUCTION_CALLBACK callback)
{
    OBJECTIVE_INSTRUCTION_CALLBACK prev = objective_instruction_callback;
    FUNCTION_MARKER(0x8001747C, "SCUS_942.40");
    objective_instruction_callback = callback;
    return prev;
}

uint32 LevelAddingObjectiveInstruction(void)
{
    OBJECTIVE_INSTRUCTION_CALLBACK callback;
    const char *text;
    uint16 handle;
    FUNCTION_MARKER(0x80017D78, "SCUS_942.40");
    callback = objective_instruction_callback;
    text = callback ? callback() : NULL;
    if (!text)
        return 0;
    handle = (uint16)TextStatusMessage(text, 100);
    if (handle == 65535)
        return 65535;
    return TextStringMakeNoise(handle, 1);
}

static uint32 objective_notice(void)
{
    uint16 handle;
    uint32 reply;
    FUNCTION_MARKER(0x80017DD4, "SCUS_942.40");
    handle = (uint16)TextStatusMessage(mission_objective_added_text, 0);
    reply = 65535;
    if (handle != 65535)
        reply = TextStringMakeNoise(handle, 1);
    mission_contact_notice.objective_pending = 0;
    return reply;
}

static uint32 objective_wait(void)
{
    FUNCTION_MARKER(0x80017E18, "SCUS_942.40");
    if (game_session.scripted != 0)
        return SysExeTickQueueTimer(&mission_defer_objective_notice_timer, 1, 0, 0);
    return objective_notice();
}

const TIMER_CALLBACK mission_defer_objective_notice_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = objective_wait};

void LevelRemoveContactMeiXingMsgForRadio(void)
{
    FUNCTION_MARKER(0x80017E60, "SCUS_942.40");
    StringReplaceContactMeiXingMsg(NULL);
    if (mission_contact_notice.objective_pending != 0)
    {
        mission_contact_notice.objective_pending = 0;
        SysExeTickQueueTimer(&mission_defer_objective_notice_timer, 40, 0, 0);
    }
}

static uint32 contact_notice(void)
{
    const char *text;
    FUNCTION_MARKER(0x80017EA4, "SCUS_942.40");
    if ((uint32)mission_contact_notice.objective_pending == 0)
        return 0;
    text = mission_objective_added_text;
    mission_contact_notice.objective_pending = 0;
    return StringReplaceContactMeiXingMsg(text);
}

const TIMER_CALLBACK contact_timer = {.kind = TIMER_CALLBACK_UINT32, .function.uint32_function = contact_notice};

uint32 StringContactMeiXingMsg(void)
{
    uint32 idx;
    const char *button = "";
    const char *contact;
    char text[31];
    uint16 handle;
    FUNCTION_MARKER(0x8008BBCC, "SCUS_942.40");
    for (idx = 0; idx < 9; ++idx)
    {
        if (controller_bindings[idx] == 1)
        {
            button = controller_button_labels[idx];
            break;
        }
    }
    if ((uint32)level_metadata.selected_level - 10 < 2 || (uint32)level_metadata.selected_level - 12 < 2)
        contact = "Markinson";
    else
        contact = "Lian Xing";
    snprintf(text, sizeof(text), "Press %s to Contact %s", button, contact);
    handle = (uint16)TextStatusMessage(text, 100);
    mission_contact_notice.text_handle = handle;
    SysExeTickQueueTimer(&contact_timer, 99, 0xE0C00000, handle);
    TextStringMakeNoise(mission_contact_notice.text_handle, 1);
    return mission_contact_notice.text_handle;
}

static uint32 StringReplaceContactMeiXingMsg(const char *text)
{
    FUNCTION_MARKER(0x8008BCAC, "SCUS_942.40");
    if (TextIsStringShowing(mission_contact_notice.text_handle))
        TextRemoveString(mission_contact_notice.text_handle);
    if (text)
    {
        TextStringMakeNoise(((uint16)TextStatusMessage(text, 0)), 1);
    }
    mission_contact_notice.text_handle = 0xFFFF;
    return 0xFFFF;
}

uint32 LevelObjectiveAdd(uint32 objective, sint16 actor_id, uint32 fallback)
{
    MISSION_OBJECTIVE_STATE *objectives;
    uint32 bit, active_flags, new_flags, prev_tick, tick;
    const TIMER_CALLBACK *callback;
    uint16 handle;
    FUNCTION_MARKER(0x80017ED8, "SCUS_942.40");
    objectives = mission_objectives_active;
    if (!objectives)
        return fallback;
    bit = 1u << (objective & 31);
    active_flags = objectives->objectives_active | bit;
    if (objectives->objectives_active & bit)
        return active_flags;
    objectives->objectives_active = active_flags;
    prev_tick = mission_contact_notice.objective_tick;
    tick = scene_update_clock;
    new_flags = objectives->objectives_new | bit;
    objectives->objectives_new = new_flags;
    if (prev_tick == tick)
        return new_flags;
    if (mission_contact_notice.objective_pending)
        contact_notice();
    mission_contact_notice.objective_pending = 0;
    handle = actor_id == -1 ? 0xFFFF : ObjectDoQuip(actor_id);
    if (handle == 0xFFFF)
    {
        if (game_session.scripted)
        {
            mission_contact_notice.objective_pending = 1;
            callback = &mission_defer_objective_notice_timer;
        }
        else
            callback = &objective_added_timer;
        SysExeTickQueueTimer(callback, 1, 0, 1);
    }
    else
        mission_contact_notice.objective_pending = 1;
    tick = scene_update_clock;
    mission_contact_notice.objective_tick = tick;
    return tick;
}

static void failure_start(void);

sint32 mission_stop(void)
{
    FUNCTION_MARKER(0x80017778, "SCUS_942.40");
    SysStopXA();
    InterfaceForceOff();
    return SysHalt(3);
}

uint32 LevelDoEOL(uint32 force)
{
    FUNCTION_MARKER(0x80017698, "SCUS_942.40");
    LEVEL_END_CALLBACK callback;
    GAME_OBJECT *player;
    sint32 capacity;
    if ((uint8)force == 0)
    {
        callback = level_end_callback;
        if (callback && (uint8)callback() == 0)
            return 0;
    }
    if (level_mission.transition_started || level_mission.transition_requested)
        return 0;
    level_mission.transition_requested = 1;
    level_mission.transition_started = 1;
    InterfaceSetMode(0);
    player = player_actor;
    capacity = (sint16)player->parameters->capacity;
    level_mission.saved_health = (sint32)((sint16)player->parameters->health);
    level_mission.saved_capacity = capacity;
    EGSDeviceControllerVibrate(2, 0, 0);
    player_input_block_pause(1);
    EGSDisplayFade(1, 4, finish);
    return 1;
}

void failure_request(void)
{
    FUNCTION_MARKER(0x80017904, "SCUS_942.40");
    if (!level_mission.transition_started && !level_mission.transition_requested)
        failure_start();
}

static void failure_start(void)
{
    FUNCTION_MARKER(0x80017890, "SCUS_942.40");
    uint8 requested;
    uint32 fade_reply;
    if (level_mission.transition_started)
        return;
    requested = level_mission.transition_requested;
    level_mission.transition_started = 1;
    if (!requested)
    {
        uint32 len = (uint32)strlen(mission_failure_text);
        LevelMissionCtrMsg(mission_failure_text, (sint32)((len << 1) + 224));
    }
    fade_reply = failure_fade();
    SysExeTickQueueTimer(&fading, 0, 0, fade_reply);
}

static sint32 failure_fade(void)
{
    FUNCTION_MARKER(0x80017844, "SCUS_942.40");
    uint8 started = level_mission.failure_fade_started;
    if (started)
        return started;
    level_mission.failure_fade_started = 1;
    InterfaceDeleteBomb();
    InterfaceSetMode(0);
    return EGSDisplayFade(1, 8, mission_stop);
}

uint32 mission_warning(sint16 id)
{
    uint32 played;
    LEVEL_OBJECT_DESCRIPTOR *desc;
    uint32 def_idx;
    FUNCTION_MARKER(0x80091AEC, "SCUS_942.40");
    played = level_mission.warning_played;
    if (played)
        return played;
    desc = level_object_at(id);
    if (desc->actor->flags[1] & 0x80 || id == 666)
        return 666;
    def_idx = desc->definition_index;
    if (((sint16)(uint16)level_definition_read(def_idx).classification) != 46)
        return 1;
    level_mission.warning_played = 1;
    return SysPlayXA(106, 0, 1);
}

static intptr movie(void)
{
    FUNCTION_MARKER(0x800175C8, "SCUS_942.40");
    if ((uint8)SysSoundIsXAPlaying())
        return EGSDisplayQueueInterrupt(&ending, 1, 0xE0C00000);
    if (((sint16)level_metadata.selected_level) == 19)
        SysStopSong(3, 0);
    return LevelDoEOLMovie();
}

static sint32 finish(void)
{
    FUNCTION_MARKER(0x80017630, "SCUS_942.40");
    if ((sint16)player_actor->parameters->health <= 0)
        return mission_stop();
    game_mode.ending = 1;
    SysStatePush(5);
    return EGSDisplayQueueInterrupt(&ending, 1, 0xE0C00000);
}

static const TIMER_CALLBACK ending = {.kind = TIMER_CALLBACK_INTPTR, .function.intptr_function = movie};

uint32 mission_fail(sint16 id, uint32 voice, uint8 objective)
{
    uint32 pending;
    FUNCTION_MARKER(0x80091B9C, "SCUS_942.40");
    if (!level_mission.failure_voice_set)
    {
        level_mission.failure_voice = voice;
        level_mission.failure_voice_set = 1;
    }
    pending = level_mission.failure_pending;
    level_mission.failure_started = 1;
    if (!pending)
    {
        level_mission.failure_pending = 1;
        LevelMissionFailed(id, -1, objective);
    }
    return DamageKillAllPeople(player_actor_index, 18);
}

uint32 GameSysEOL(void)
{
    FUNCTION_MARKER(0x80016BFC, "SCUS_942.40");
    EGSDeviceControllerVibrate(2, 0, 0);
    TextInitialize(0);
    if (((sint16)level_metadata.selected_level) < 19)
    {
        GAME_OBJECT *player = player_actor;
        OBJECT_PARAMETERS *params = player->parameters;
        if ((sint16)params->health <= 0)
        {
            params->health = (uint16)level_mission.saved_health;
            params = player->parameters;
            params->capacity = (uint16)level_mission.saved_capacity;
        }
        level_metadata.selected_level = (uint16)(level_metadata.selected_level + 1);
        SysChangeLevel((sint16)level_metadata.selected_level);
        SavePlayerPreserve();
        return SysSaveScreen();
    }
    GameSysSetLetterBoxMode(3);
    InterfaceForceOff();
    EGSDisplayStopLevel();
    return SysHalt(5);
}

static sint32 PlayerFailMission(void)
{
    FUNCTION_MARKER(0x80027DA4, "SCUS_942.40");
    return voice_play(&main_random_voices[4]);
}

static sint32 begin_failure(void)
{
    FUNCTION_MARKER(0x8001793C, "SCUS_942.40");
    player_input_block_pause(1);
    return failure_fade();
}

sint32 PlayerConfirmOrders(void)
{
    uint32 actor_id;
    FUNCTION_MARKER(0x80027D3C, "SCUS_942.40");
    SysStopXA();
    voice_play(&main_random_voices[3]);
    if (!game_session.scripted)
        return 0;
    actor_id = player_actor_index;
    return (sint32)SysPostMessage(44, 4, (sint32)actor_id, (sint32)actor_id, 0, 0, 0, 0);
}
