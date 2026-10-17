#ifndef SF_GAME_DRAFT_H
#define SF_GAME_DRAFT_H

#include "psx.h"
#include "xport.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* TODO Resolve guest memory adapters during integration */
uint32 sf_debug_fast_path_enabled(void);
void sf_debug_flow_update(void);
void *sf_draft_guest_ptr(uint32 address);
void *sf_draft_native_pointer(uint32 address);
uint32 sf_draft_guest_address(const void *pointer);
uint32 sf_draft_carry_add(uint64 left, uint64 right, uint32 width);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
uint32 sf_native_assertion_result(sint8 condition, uint32 text, uint32 file, sint32 line);
void sf_native_cancelled_file_position(uint32 file, uint8 position[3]);
void sf_native_inactive_camera_components(uint32 owner, uint32 camera, uint32 property, uint32 components[2]);
void sf_native_arithmetic_exception(uint32 owner, uint32 site);
void sub_800C2234(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 mode);
uint32 sub_8003EE3C(const sint32 *position, sint32 changed, sint32 kind);
uint32 sub_8002FF6C(sint32 actor);
uint32 sf_native_target_query_input(sint32 actor, uint32 camera, uint32 component);
uint32 sub_8007EFD0(uint32 entity);
uint16 sf_native_model_jitter_padding(uint32 entity, uint32 slot);
void sub_800549DC(uint32 effect);
uint32 sub_800540DC(uint32 effect);
void sub_80025204(sint32 actor, sint32 event);
void sf_native_reticle_position_input(sint32 position[3]);
uint32 sf_native_camera_sequence_input(uint32 camera, uint32 stage, uint32 component);
uint32 sf_native_radial_position_padding(sint16 owner, uint32 subject);
uint32 sf_native_tracking_target_padding(uint32 actor, sint32 target);
uint32 sf_native_motion_direction_input(uint32 owner, uint32 component);
uint32 sf_native_intro_camera_input(uint32 entity, uint32 group, uint32 component);
uint32 sf_native_aim_model_input(uint32 request, uint32 component);
uint32 sf_native_route_transition_input(uint32 entity, uint32 branch, uint32 endpoint);
uint32 sf_native_zero_event_result(void);
uint32 sf_native_effect_velocity_padding(uint32 effect, sint32 node);
uint32 sf_native_effect_size_padding(uint32 position, sint32 size, sint32 mode);
uint32 sf_native_effect_spawn_extent_padding(uint32 position, sint32 magnitude, sint32 mode);
uint32 sf_native_directional_impact_padding(uint32 position, uint32 direction);
sint32 sf_native_restore_height_input(uint32 event_address, uint32 entity);
uint32 sf_native_route_local_input(uint32 object, uint32 slot, uint32 component);
uint32 sf_native_particle_camera_input(uint32 effect);
uint32 sf_native_object_label_input(uint32 record, uint32 component);
uint32 sf_native_grab_direction_input(uint32 actor, uint32 target);
uint32 sf_native_secondary_render_matrix_input(uint32 scene, uint32 component);
uint32 sf_native_ai_route_update_input(uint32 actor, uint32 endpoint);
uint32 sf_native_camera_mode_request_input(sint32 mode, uint32 component);
uint32 sf_native_route_contact_input(uint32 actor, uint32 component);
uint32 sf_native_camera_relative_padding(uint32 actor);
uint32 sf_native_actor_trace_input(sint32 actor, uint32 group, uint32 component);
uint32 sf_native_overlay_camera_input(void);
void sf_native_movie_request_padding(uint32 name, uint8 *request);
uint32 sf_native_lowest_point_input(uint32 object, uint32 component);
uint32 sf_native_point_list_input(uint32 object, uint32 component);
uint32 sf_native_tracking_position_padding(uint32 actor, sint32 slot);
uint32 sf_native_camera_update_input(uint32 camera, uint32 component);
uint32 sf_native_camera_follow_input(uint32 camera, uint32 component);
void sf_native_polygon_missing_vertices(uint32 entity, uint32 polygon, sint32 count, sint32 *packet);
void sf_native_segment_query_inputs(uint32 request, uint8 *query);
void sf_native_path_endpoint_padding(uint32 entity, uint32 output[2]);
uint32 sf_native_actor_effect_position_padding(uint32 entity, uint32 index);
uint32 sf_native_particle_impact_padding(uint32 effect, sint32 node);
uint32 sf_native_colour_script_base(uint32 object, sint32 identity);
uint32 sf_native_colour_script_accumulator(uint32 object, sint32 identity);
uint32 sf_native_object_endpoint_padding(uint32 request);
uint32 sf_native_directed_effect_padding(uint32 player, uint32 point_index);
uint32 sf_native_list_release_noop_result(uint32 head);
uint32 sf_native_segment_extent_padding(uint32 first, uint32 second, uint32 extent);
void sf_native_linked_position_padding(uint32 entity, uint32 owner, sint32 output[2]);
void sf_native_short_event_payload(uint32 event, uint32 mode, sint32 subject, sint32 owner, sint32 output[4]);
uint32 sf_character_event_read(uint32 address, uint32 width);
uint32 sf_native_paired_particle_extent_input(sint32 identity, uint32 first, uint32 second);
uint32 sf_native_textured_particle_extent_input(sint32 entity, uint32 first, uint32 second);
void sf_character_event_write(uint32 address, uint32 value, uint32 width);
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_gte_color_02(void);
sint32 sf_gte_execute(uint32 command);
__declspec(noreturn) void _break(uint32 code, uint32 subcode);
__declspec(noreturn) void sf_draft_unbound_stack_field(uint32 function, uint32 offset);

#define SF_DRAFT_GP 0x80115C68u
#define SF_DRAFT_PTR(type, address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#define BOOL sint32
#define _BYTE uint8
#define _WORD uint16
#define _DWORD uint32
#define _QWORD uint64
#define _BOOL1 uint8
#define _BOOL2 uint16
#define _BOOL4 uint32
#define BYTEn(value, index) (((uint8 *)&(value))[index])
#define WORDn(value, index) (((uint16 *)&(value))[index])
#define DWORDn(value, index) (((uint32 *)&(value))[index])
#ifdef LOBYTE
    #undef LOBYTE
#endif
#ifdef HIBYTE
    #undef HIBYTE
#endif
#ifdef LOWORD
    #undef LOWORD
#endif
#ifdef HIWORD
    #undef HIWORD
#endif
#define LOBYTE(value) BYTEn(value, 0)
#define HIBYTE(value) BYTEn(value, sizeof(value) - 1)
#define LOWORD(value) WORDn(value, 0)
#define HIWORD(value) WORDn(value, sizeof(value) / 2 - 1)
#define LODWORD(value) DWORDn(value, 0)
#define HIDWORD(value) DWORDn(value, 1)
#define BYTE1(value) BYTEn(value, 1)
#define BYTE2(value) BYTEn(value, 2)
#define BYTE3(value) BYTEn(value, 3)
#define WORD1(value) WORDn(value, 1)
#define WORD2(value) WORDn(value, 2)
#define SLOBYTE(value) (*((sint8 *)&(value)))
#define SLOWORD(value) (*((sint16 *)&(value)))
#define SLODWORD(value) (*((sint32 *)&(value)))
#define SBYTE2(value) (((sint8 *)&(value))[2])
#define SHIBYTE(value) (((sint8 *)&(value))[sizeof(value) - 1])
#define SHIWORD(value) (((sint16 *)&(value))[sizeof(value) / 2 - 1])
#define SHIDWORD(value) (((sint32 *)&(value))[1])
#define __CFADD__(left, right) sf_draft_carry_add((uint64)(left), (uint64)(right), sizeof(left))
#define __PAIR64__(high, low) (((uint64)(uint32)(high) << 32) | (uint32)(low))
#define __PAIR32__(high, low) (((uint32)(uint16)(high) << 16) | (uint16)(low))

#include "game_draft_signatures.h"

#endif
