#include "game_draft.h"
#include "psx_gpu.h"
#include <string.h>
#include <stdlib.h>

uint32 sub_800EC8D4(uint32 destination, uint32 source, uint32 size)
{
    /* BIOS A0 service 2A uses the encoded destination as its return value */
    memcpy(sf_draft_guest_ptr(destination), sf_draft_guest_ptr(source), size);
    return destination;
}

void sf_native_cd_poll(void);
void sf_native_continuation_safepoint(void);
void sf_native_continuation_enter(void);
void sf_native_continuation_leave(void);

static PsxVideoTiming sf_video;
static uint64 sf_video_last_us;
static uint64 sf_video_fraction;
static uint32 sf_video_counter;
static uint32 sf_video_status;
static uint32 sf_video_bound;
static uint32 sf_video_polling;

/* The caller supplies reviewed display timing and initial field phase */
sint32 sf_native_video_bind(const PsxCrtcState *initial, uint32 status)
{
    PsxVideoTiming next;
    if (!initial || sf_video_polling)
        return 0;
    memset(&next, 0, sizeof(next));
    next.crtc = *initial;
    next.irq.lines = (initial->scanline < initial->vertical_start || initial->scanline >= initial->vertical_end) ? 1u : 0u;
    if (!psx_video_timing_validate(&next))
        return 0;
    sf_video = next;
    sf_video_last_us = xport_timer_get();
    sf_video_fraction = 0u;
    sf_video_counter = 0u;
    sf_video_status = status;
    sf_video_bound = 1u;
    w_u32(0x8010F378u, 0u);
    w_u32(0x8010E248u, 0u);
    w_u32(0x8010E24Cu, 0u);
    return 1;
}

void sf_native_video_poll(void)
{
    uint64 now, elapsed, ticks;
    uint32 present_field = 0u;
    if (!sf_video_bound)
    {
        fprintf(stderr, "Unbound native video timing\n");
        abort();
    }
    if (sf_video_polling)
        return;
    sf_native_continuation_enter();
    sf_video_polling = 1u;
    xport_poll();
    now = xport_timer_get();
    elapsed = now >= sf_video_last_us ? now - sf_video_last_us : 0u;
    sf_video_last_us = now;
    ticks = elapsed / 1000000u * 33868800u;
    sf_video_fraction += elapsed % 1000000u * 33868800u;
    ticks += sf_video_fraction / 1000000u;
    sf_video_fraction %= 1000000u;
    while (ticks)
    {
        PsxCrtcStep step;
        uint32 until, amount;
        if (!psx_crtc_until_vblank(&sf_video.crtc, &until))
            abort();
        amount = ticks < until ? (uint32)ticks : until;
        if (!amount || !psx_video_timing_advance(&sf_video, amount, &step))
            abort();
        ticks -= amount;
        sf_video_counter = (sf_video_counter + step.hblanks) & 0xFFFFu;
        if (step.vblanks)
        {
            present_field = 1u;
            if (sf_video_status & 0x400000u)
                sf_video_status ^= 0x80000000u;
            /* Canonical delivery owns audio, pads and the registered native callback */
            psx_vblank_signal();
            if (psx_vblank_failed())
                abort();
        }
    }
    if (present_field && !gpu_present())
    {
        fprintf(stderr, "SF: Native frame presentation failed\n");
        abort();
    }
    sf_video_polling = 0u;
    sf_native_cd_poll();
    sf_native_mdec_poll();
    sf_native_continuation_leave();
}

sint32 sf_native_video_timing_sample(uint32 *timer1, uint32 *gpu_status)
{
    if (!sf_video_bound || !timer1 || !gpu_status)
        return 0;
    sf_native_video_poll();
    *timer1 = sf_video_counter;
    *gpu_status = sf_video_status;
    return 1;
}

/* Display updates preserve SDK counters and the running field phase */
sint32 sf_native_video_configure(uint32 horizontal_start, uint32 horizontal_end, uint32 vertical_start, uint32 vertical_end, uint32 interlace)
{
    PsxVideoTiming next;
    if (!sf_video_bound || sf_video_polling || interlace > 1u)
        return 0;
    sf_native_video_poll();
    next = sf_video;
    next.crtc.horizontal_start = horizontal_start;
    next.crtc.horizontal_end = horizontal_end;
    next.crtc.vertical_start = vertical_start;
    next.crtc.vertical_end = vertical_end;
    next.irq.lines = (next.crtc.scanline < vertical_start || next.crtc.scanline >= vertical_end) ? 1u : 0u;
    if (!psx_video_timing_validate(&next))
        return 0;
    sf_video = next;
    sf_video_status = (sf_video_status & ~0x400000u) | (interlace << 22);
    return 1;
}

static void sf_native_video_wait(uint32 target)
{
    sf_native_video_poll();
    while ((sint32)r_u32(0x8010F378u) < (sint32)target)
    {
        xport_poll();
        xport_timer_wait_frame(FIELD_RATE);
        sf_native_video_poll();
    }
}

uint32 sub_800E3F54(sint32 mode)
{
    uint32 elapsed, target, saved_status;
    sf_native_video_poll();
    elapsed = (sf_video_counter - r_u32(0x8010E248u)) & 0xFFFFu;
    if (mode < 0)
        return r_u32(0x8010F378u);
    if (mode == 1)
        return elapsed;
    target = r_u32(0x8010E24Cu) + (mode > 0 ? (uint32)mode - 1u : 0u);
    sf_native_video_wait(target);
    saved_status = sf_video_status;
    sf_native_video_wait(r_u32(0x8010F378u) + 1u);
    while ((saved_status & 0x400000u) && !((saved_status ^ sf_video_status) & 0x80000000u))
        sf_native_video_wait(r_u32(0x8010F378u) + 1u);
    w_u32(0x8010E24Cu, r_u32(0x8010F378u));
    w_u32(0x8010E248u, sf_video_counter);
    return elapsed;
}

/* The original sprite sorter links a guest packet and advances its cursor */
static uint32 sf_native_sort_box_packet(uint32 packet, uint32 ordering_table, uint16 depth, uint8 words)
{
    sint32 index = (sint32)((uint32)depth - r_u32(ordering_table + 8u));
    uint32 slot;
    if (index < 0)
        sub_800EC914((const char *)sf_draft_guest_ptr(0x80013CCCu));
    slot = r_u32(ordering_table + 4u) + 4u * (uint32)index;
    w_u32(packet, r_u32(slot));
    w_u8(packet + 3u, words);
    w_u32(slot, packet);
    w_u8(slot + 3u, 0u);
    return packet + 4u * words + 4u;
}

void sub_800E81D4(uint32 box, uint32 ordering_table, uint16 depth)
{
    uint32 flags = *SF_DRAFT_PTR(uint32, box);
    uint32 packet;
    if ((sint32)flags < 0)
        return;
    packet = r_u32(0x8012C8A0u);
    w_u32(packet + 4u, ((flags >> 17) & 0x180u) | ((flags >> 23) & 0x60u) | 0xE1000200u);
    w_u8(packet + 8u, *SF_DRAFT_PTR(uint8, box + 12u));
    w_u8(packet + 9u, *SF_DRAFT_PTR(uint8, box + 13u));
    w_u8(packet + 11u, (uint8)(((flags >> 29) & 2u) | 0x60u));
    w_u8(packet + 10u, *SF_DRAFT_PTR(uint8, box + 14u));
    w_u16(packet + 12u, (uint16)(*SF_DRAFT_PTR(uint16, box + 4u) + r_u16(0x8012F9F8u)));
    w_u16(packet + 14u, (uint16)(*SF_DRAFT_PTR(uint16, box + 6u) + r_u16(0x8012F9FAu)));
    w_u16(packet + 16u, *SF_DRAFT_PTR(uint16, box + 8u));
    w_u16(packet + 18u, *SF_DRAFT_PTR(uint16, box + 10u));
    w_u32(0x8012C8A0u, sf_native_sort_box_packet(packet, ordering_table, depth, 4u));
}

/* The original signed-angle wrapper uses the PsyQ scalar quarter table */
sint32 sub_800EA3A4(sint32 angle)
{
    return rsin(angle);
}

uint32 sub_800E90D4(uint32 parent, uint32 output)
{
    uint32 first = r_u32(0x80130110u);
    uint32 second = r_u32(0x80130114u);
    uint32 third = r_u32(0x80130118u);
    *SF_DRAFT_PTR(uint32, output + 4u) = first;
    *SF_DRAFT_PTR(uint32, output + 8u) = second;
    *SF_DRAFT_PTR(uint32, output + 12u) = third;
    first = r_u32(0x8013011Cu);
    second = r_u32(0x80130120u);
    third = r_u32(0x80130124u);
    *SF_DRAFT_PTR(uint32, output + 16u) = first;
    *SF_DRAFT_PTR(uint32, output + 20u) = second;
    *SF_DRAFT_PTR(uint32, output + 24u) = third;
    first = r_u32(0x80130128u);
    second = r_u32(0x8013012Cu);
    *SF_DRAFT_PTR(uint32, output + 28u) = first;
    *SF_DRAFT_PTR(uint32, output + 32u) = second;
    *SF_DRAFT_PTR(uint32, output + 72u) = parent;
    *SF_DRAFT_PTR(uint32, output) = 0u;
    if (parent >= 2u)
    {
        first = *SF_DRAFT_PTR(uint32, output + 72u);
        *SF_DRAFT_PTR(uint32, first + 76u) = output;
    }
    return first;
}

static sint32 sf_native_rotation_product(sint32 left, sint32 right)
{
    uint32 value = (uint32)left * (uint32)right;
    return (sint32)((value >> 12) | ((value & 0x80000000u) ? 0xFFF00000u : 0u));
}

static void sf_native_rotation_trig(sint16 angle, sint32 *sine, sint32 *cosine)
{
    uint32 index = angle < 0 ? 0u - (uint32)(sint32)angle : (uint32)angle;
    uint32 packed = r_u32(0x801103F8u + 4u * (index & 0xFFFu));
    *sine = (sint16)packed;
    if (angle < 0)
        *sine = -*sine;
    *cosine = (sint16)(packed >> 16);
}

uint32 sub_800EBE94(uint32 angles, uint32 output)
{
    sint32 sx, cx, sy, cy, sz, cz, intermediate;
    sint16 z;
    uint8 *matrix = SF_DRAFT_PTR(uint8, output);
    sf_native_rotation_trig(*SF_DRAFT_PTR(sint16, angles), &sx, &cx);
    sf_native_rotation_trig(*SF_DRAFT_PTR(sint16, angles + 2u), &sy, &cy);
    z = *SF_DRAFT_PTR(sint16, angles + 4u);
    xport_store_le16(matrix + 10u, (uint16)(0u - (uint32)sx));
    xport_store_le16(matrix + 4u, (uint16)sf_native_rotation_product(sy, cx));
    xport_store_le16(matrix + 16u, (uint16)sf_native_rotation_product(cy, cx));
    sf_native_rotation_trig(z, &sz, &cz);
    xport_store_le16(matrix + 6u, (uint16)sf_native_rotation_product(sz, cx));
    xport_store_le16(matrix + 8u, (uint16)sf_native_rotation_product(cz, cx));
    intermediate = sf_native_rotation_product(sy, sx);
    xport_store_le16(matrix, (uint16)((uint32)sf_native_rotation_product(cy, cz) + (uint32)sf_native_rotation_product(intermediate, sz)));
    xport_store_le16(matrix + 2u, (uint16)((uint32)sf_native_rotation_product(intermediate, cz) - (uint32)sf_native_rotation_product(cy, sz)));
    intermediate = sf_native_rotation_product(cy, sx);
    xport_store_le16(matrix + 14u, (uint16)((uint32)sf_native_rotation_product(sy, sz) + (uint32)sf_native_rotation_product(intermediate, cz)));
    xport_store_le16(matrix + 12u, (uint16)((uint32)sf_native_rotation_product(intermediate, sz) - (uint32)sf_native_rotation_product(sy, cz)));
    return output;
}

// FUNCTION_MARKER: SCUS_942.40.DEP 0x800CB5B8
void sub_800CB5B8(sint16 depth, sint32 config)
{
    w_u32(0x80116458u, ((uint32)config << 16) + (uint32)(sint32)depth);
}

uint32 sf_native_assertion_result(sint8 condition, uint32 text, uint32 file, sint32 line)
{
    sub_800DDC34(condition, text, file, line);
    /* Missing assertion-result adapter must not invent a successful return */
    fprintf(stderr, "Missing native assertion-result adapter after800DDC34 at %08X:%d\n", file, line);
    abort();
}

void sf_native_cancelled_file_position(uint32 file, uint8 position[3])
{
    /* TODO Supply original cancellation location through a native adapter */
    fprintf(stderr, "Missing cancelled-file position adapter for %08X into %p\n", file, (void *)position);
    abort();
}

void sf_native_inactive_camera_components(uint32 owner, uint32 camera, uint32 property, uint32 components[2])
{
    /* TODO Supply consumed inactive camera components through a native adapter */
    fprintf(stderr, "Missing inactive camera input adapter at %08X for %08X+%X into %p\n", owner, camera, property, (void *)components);
    abort();
}

uint32 sf_native_zero_event_result(void)
{
    fprintf(stderr, "Missing native zero-event return adapter for 80015364\n");
    abort();
}

uint32 sf_native_effect_velocity_padding(uint32 effect, sint32 node)
{
    /* TODO Supply the consumed fourth effect velocity component */
    fprintf(stderr, "Missing native effect velocity component for 8004FD20: effect=%08X node=%d\n", effect, node);
    abort();
}

uint32 sf_native_effect_size_padding(uint32 position, sint32 size, sint32 mode)
{
    /* TODO Supply fourth size component consumed by the effect initializer */
    fprintf(stderr, "Missing native effect size input for 8005123C: position=%08X size=%d mode=%d\n", position, size, mode);
    abort();
}

uint32 sf_native_effect_spawn_extent_padding(uint32 position, sint32 magnitude, sint32 mode)
{
    /* TODO Supply the consumed unwritten fourth extent word */
    fprintf(stderr, "Missing native effect extent input for 8004F378: position=%08X magnitude=%d mode=%d\n", position, magnitude, mode);
    abort();
}

uint32 sf_native_directional_impact_padding(uint32 position, uint32 direction)
{
    /* TODO Supply the consumed unwritten fourth impact origin word */
    fprintf(stderr, "Missing native impact origin input for 8004F048: position=%08X direction=%08X\n", position, direction);
    abort();
}

sint32 sf_native_restore_height_input(uint32 event_address, uint32 entity)
{
    /* TODO Bind the original unwritten restore height input */
    fprintf(stderr, "Missing native restore height input for 80090624: event=%08X entity=%08X\n", event_address, entity);
    abort();
}

uint32 sf_native_route_local_input(uint32 object, uint32 slot, uint32 component)
{
    /* TODO Bind route fourth words or failed-neighbour X/Z components */
    fprintf(stderr, "Missing native route local input for 800654F4: object=%08X slot=%u component=%u\n", object, slot, component);
    abort();
}

uint32 sf_native_particle_camera_input(uint32 effect)
{
    /* TODO Bind the camera output left unwritten by a null camera */
    fprintf(stderr, "Missing native particle camera input for 8004C7B0: effect=%08X\n", effect);
    abort();
}

uint32 sf_native_overlay_camera_input(void)
{
    /* TODO Bind the model output left unwritten by a null camera */
    fprintf(stderr, "Missing native camera model input for 80021FC4\n");
    abort();
}

void sf_native_movie_request_padding(uint32 name, uint8 *request)
{
    /* TODO Fill only untouched path padding and request bytes 138 through 155 */
    fprintf(stderr, "Missing native movie request padding for 800173EC: name=%08X request=%p\n", name, (void *)request);
    abort();
}

uint32 sf_native_lowest_point_input(uint32 object, uint32 component)
{
    /* TODO Bind the unwritten matrix padding or published fourth point word */
    fprintf(stderr, "Missing native lowest point input for 80048D58: object=%08X component=%u\n", object, component);
    abort();
}

uint32 sf_native_point_list_input(uint32 object, uint32 component)
{
    /* TODO Bind empty-list result, matrix padding or fourth point word */
    fprintf(stderr, "Missing native point list input for 800498B4: object=%08X component=%u\n", object, component);
    abort();
}

uint32 sf_native_tracking_position_padding(uint32 actor, sint32 slot)
{
    /* TODO Bind the unwritten fourth tracking position word */
    fprintf(stderr, "Missing native tracking position input for 8007E848: actor=%08X slot=%d\n", actor, slot);
    abort();
}

uint32 sf_native_camera_update_input(uint32 camera, uint32 component)
{
    /* TODO Bind inactive camera position, rotation or published orientation word */
    fprintf(stderr, "Missing native camera update input for 80020258: camera=%08X component=%u\n", camera, component);
    abort();
}

uint32 sf_native_camera_follow_input(uint32 camera, uint32 component)
{
    /* TODO Bind inactive rotation Y/Z or the unsnapped position fourth word */
    fprintf(stderr, "Missing native camera follow input for 8001E350: camera=%08X component=%u\n", camera, component);
    abort();
}

void sf_native_polygon_missing_vertices(uint32 entity, uint32 polygon, sint32 count, sint32 *packet)
{
    /* TODO Fill only missing XYZ among the first three polygon vertices */
    fprintf(stderr, "Missing native polygon vertices for 8008836C: entity=%08X polygon=%08X count=%d packet=%p\n", entity, polygon, count, (void *)packet);
    abort();
}

void sf_native_segment_query_inputs(uint32 request, uint8 *query)
{
    /* TODO Fill only originally unwritten query fields and vector fourth words */
    fprintf(stderr, "Missing native collision query inputs for 8003A3C8: request=%08X query=%p\n", request, (void *)query);
    abort();
}

uint32 sf_native_segment_extent_padding(uint32 first, uint32 second, uint32 extent)
{
    /* TODO Supply fourth extent word consumed by the segment initializer */
    fprintf(stderr, "Missing native segment extent input for 8004C414: first=%08X second=%08X extent=%08X\n", first, second, extent);
    abort();
}

void sf_native_linked_position_padding(uint32 entity, uint32 owner, sint32 output[2])
{
    /* TODO Supply fourth words consumed by the linked position query */
    fprintf(stderr, "Missing native linked position inputs for 80020BC0: entity=%08X owner=%08X output=%p\n", entity, owner, (void *)output);
    abort();
}

void sf_native_short_event_payload(uint32 event, uint32 mode, sint32 subject, sint32 owner, sint32 output[4])
{
    fprintf(stderr, "Missing native short-event payload adapter: event=%u mode=%u subject=%08X owner=%08X output=%p\n", event, mode, (uint32)subject, (uint32)owner, (void *)output);
    abort();
}

void sf_native_path_endpoint_padding(uint32 entity, uint32 output[2])
{
    /* TODO Supply two unwritten fourth words copied by the path endpoint handler */
    fprintf(stderr, "Missing native path endpoint inputs: entity=%08X output=%p\n", entity, (void *)output);
    abort();
}

uint32 sf_native_actor_effect_position_padding(uint32 entity, uint32 index)
{
    /* TODO Supply the unwritten fourth effect position word */
    fprintf(stderr, "Missing native effect position input for 80058BC0: entity=%08X index=%u\n", entity, index);
    abort();
}

void sf_native_arithmetic_exception(uint32 owner, uint32 site)
{
    /* Missing original MIPS exception service must fail fast */
    fprintf(stderr, "Missing arithmetic exception adapter at %08X in %08X\n", site, owner);
    abort();
}

uint32 sf_native_target_query_input(sint32 actor, uint32 camera, uint32 component)
{
    /* TODO Supply original unwritten target query or inactive vector input */
    fprintf(stderr, "Missing native target query input for 8002FF6C: actor=%d camera=%08X component=%u\n", actor, camera, component);
    abort();
}

uint16 sf_native_model_jitter_padding(uint32 entity, uint32 slot)
{
    /* TODO Supply the unwritten matrix halfword before model publication */
    fprintf(stderr, "Missing native matrix input for 8007EFD0: entity=%08X slot=%u\n", entity, slot);
    abort();
}

void sf_native_reticle_position_input(sint32 position[3])
{
    /* TODO Supply mode-zero coordinates with no original local producer */
    fprintf(stderr, "Missing native position input for 8003F634: output=%p\n", (void *)position);
    abort();
}

uint32 sf_native_camera_sequence_input(uint32 camera, uint32 stage, uint32 component)
{
    /* TODO Supply an unwritten camera payload or persistent orientation word */
    fprintf(stderr, "Missing native camera sequence input for 8001E8A4: camera=%08X stage=%u component=%u\n", camera, stage, component);
    abort();
}

uint32 sf_native_radial_position_padding(sint16 owner, uint32 subject)
{
    /* TODO Supply the unwritten fourth radial query coordinate */
    fprintf(stderr, "Missing native radial position input for 8006A4B8: owner=%d subject=%08X\n", owner, subject);
    abort();
}

uint32 sf_native_tracking_target_padding(uint32 actor, sint32 target)
{
    /* TODO Supply the unwritten fourth target publication coordinate */
    fprintf(stderr, "Missing native tracking target input for 80062220: actor=%08X target=%d\n", actor, target);
    abort();
}

uint32 sf_native_motion_direction_input(uint32 owner, uint32 component)
{
    /* TODO Supply an inactive camera angle or unwritten direction word */
    fprintf(stderr, "Missing native direction input for 800382B0: owner=%08X component=%u\n", owner, component);
    abort();
}

uint32 sf_native_intro_camera_input(uint32 entity, uint32 group, uint32 component)
{
    /* TODO Supply an inactive intro camera snapshot coordinate */
    fprintf(stderr, "Missing native intro camera input for 8002134C: entity=%08X group=%u component=%u\n", entity, group, component);
    abort();
}

uint32 sf_native_aim_model_input(uint32 request, uint32 component)
{
    /* TODO Supply an unwritten angle word or parent matrix component */
    fprintf(stderr, "Missing native aim model input for 8007F650: request=%08X component=%u\n", request, component);
    abort();
}

uint32 sf_native_route_transition_input(uint32 entity, uint32 branch, uint32 endpoint)
{
    /* TODO Supply the unwritten fourth route transition publication word */
    fprintf(stderr, "Missing native route transition input for 8006090C: entity=%08X branch=%u endpoint=%u\n", entity, branch, endpoint);
    abort();
}

uint32 sf_native_particle_impact_padding(uint32 effect, sint32 node)
{
    /* TODO Supply the unwritten fourth particle impact position word */
    fprintf(stderr, "Missing native particle impact input for 800546F0: effect=%08X node=%d\n", effect, node);
    abort();
}

uint32 sf_native_colour_script_base(uint32 object, sint32 identity)
{
    /* TODO Supply colour base consumed before the first script selector */
    fprintf(stderr, "Missing native colour script base for 800C67CC: object=%08X identity=%d\n", object, identity);
    abort();
}

uint32 sf_native_colour_script_accumulator(uint32 object, sint32 identity)
{
    /* TODO Supply accumulator consumed by trapping signed colour addition */
    fprintf(stderr, "Missing native colour script accumulator for 800C67CC: object=%08X identity=%d\n", object, identity);
    abort();
}

uint32 sf_native_object_endpoint_padding(uint32 request)
{
    /* TODO Supply the unwritten fourth object endpoint word */
    fprintf(stderr, "Missing native object endpoint input for 8003A8BC: request=%08X\n", request);
    abort();
}

uint32 sf_native_directed_effect_padding(uint32 player, uint32 point_index)
{
    /* TODO Supply unwritten fourth position word in the player effect path */
    fprintf(stderr, "Missing native directed effect input for 8004D278: player=%08X point=%u\n", player, point_index);
    abort();
}

uint32 sf_native_list_release_noop_result(uint32 head)
{
    /* TODO Bind the prior result consumed by native no-op list release callers */
    fprintf(stderr, "Missing native no-op list release result for 800DE6E0: head=%08X\n", head);
    abort();
}

uint32 sf_native_paired_particle_extent_input(sint32 identity, uint32 first, uint32 second)
{
    /* TODO Supply the unwritten fourth extent word copied by C38C */
    fprintf(stderr, "Missing native paired particle extent for 80052EF8: identity=%d first=%08X second=%08X\n", identity, first, second);
    abort();
}

uint32 sf_native_object_label_input(uint32 record, uint32 component)
{
    /* TODO Supply hidden label X or the unwritten missing-camera output */
    fprintf(stderr, "Missing native object label input for 80083DF8: record=%08X component=%u\n", record, component);
    abort();
}

uint32 sf_native_textured_particle_extent_input(sint32 entity, uint32 first, uint32 second)
{
    /* TODO Supply the supplementary constructor's unwritten fourth extent */
    fprintf(stderr, "Missing native textured particle extent for 80052480: entity=%08X first=%08X second=%08X\n", (uint32)entity, first, second);
    abort();
}

uint32 sf_native_grab_direction_input(uint32 actor, uint32 target)
{
    /* TODO Supply the fourth zero-direction word copied by E098C */
    fprintf(stderr, "Missing native grab direction for 80046A74: actor=%08X target=%08X\n", actor, target);
    abort();
}

uint32 sf_native_secondary_render_matrix_input(uint32 scene, uint32 component)
{
    /* TODO Supply missing basis or parent-transform matrix fields */
    fprintf(stderr, "Missing native secondary render matrix for 800CDE88: scene=%08X component=%u\n", scene, component);
    abort();
}

uint32 sf_native_ai_route_update_input(uint32 actor, uint32 endpoint)
{
    /* TODO Supply the unwritten fourth source or destination route word */
    fprintf(stderr, "Missing native AI route input for 8005DE18: actor=%08X endpoint=%u\n", actor, endpoint);
    abort();
}

uint32 sf_native_camera_mode_request_input(sint32 mode, uint32 component)
{
    /* TODO Supply the unwritten camera position or request component */
    fprintf(stderr, "Missing native camera mode request for 8001B584: mode=%d component=%u\n", mode, component);
    abort();
}

uint32 sf_native_route_contact_input(uint32 actor, uint32 component)
{
    /* TODO Supply the unwritten contact, normal or tangent fourth word */
    fprintf(stderr, "Missing native route contact for 8006FED0: actor=%08X component=%u\n", actor, component);
    abort();
}

uint32 sf_native_camera_relative_padding(uint32 actor)
{
    /* TODO Supply the unwritten fourth relative camera request word */
    fprintf(stderr, "Missing native relative camera request for 80036A1C: actor=%08X\n", actor);
    abort();
}

uint32 sf_native_actor_trace_input(sint32 actor, uint32 group, uint32 component)
{
    /* TODO Supply the unwritten fourth point or direction word for tracing */
    fprintf(stderr, "Missing native actor trace for 80063B5C: actor=%08X group=%u component=%u\n", (uint32)actor, group, component);
    abort();
}
