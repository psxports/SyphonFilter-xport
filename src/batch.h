#ifndef SF_BATCH_H
#define SF_BATCH_H

#include "xport.h"
#include "psx.h"
#include "game_diagnostics.h"
uint32 sub_800F3024(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F4774(sint16 sequence, sint16 separation);
uint32 sub_800F4A54(sint16 sequence, sint16 separation);
uint32 sub_800F3474(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F3B54(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F3BE4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F3CA4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F3D34(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F3DC4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F3F74(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4034(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F40E4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4194(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4244(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4304(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F43B4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4464(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F4544(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
uint32 sub_800F45E4(sint16 bank, sint16 program, sint16 tone, VagAtr attributes, uint8 value);
sint32 sub_800F9BE4(sint32 enabled);
uint32 sub_800F33A4(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F3544(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F2FA4(sint16 sequence, sint16 separation);
uint32 sub_800F39B4(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F3A24(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F36E4(sint16 sequence, sint16 separation, uint8 value);
sint32 sub_800F9AA4(sint16 left, sint16 right);
void sf_native_pad_enable_analog(void);
void sf_native_spu_dma_complete(void);
void sf_native_spu_dma_dispatch(void);
void sub_800F1C14(void);
uint32 sub_800FF3E8(uint32 callback);
sint32 sub_800FF410(uint32 callback);
void sf_sequence_publish_callbacks_native(void);

/* existing declarations remain in their preserved registry fragment */
#include "game_draft_signatures.h"
#include <stdarg.h>

sint32 sf_data_mount_native(void);
sint32 sf_data_file_info_native(const char *path, CdlFILE *output);

typedef void (*SF_STREAM_CALLBACK)(void);
void sf_native_cd_dma_dispatch(void);
void sf_native_cd_bind_ready_callback(void);
SF_STREAM_CALLBACK sf_stream_complete_callback_native(uint32 target);
SF_STREAM_CALLBACK sf_stream_limit_callback_native(uint32 target);

typedef struct SF_ACTOR_COLLISION_QUERY
{
    const sint32 *origin;
    const sint32 *vector;
    uint32 actor, excluded;
    sint32 length;
    uint8 *status;
    uint32 point, normal, metadata;
    uint8 *collection_status;
    uint32 *collection;
} SF_ACTOR_COLLISION_QUERY;

uint32 sf_actor_collision_segment_native(const SF_ACTOR_COLLISION_QUERY *query);
uint32 sf_actor_collision_direction_native(const SF_ACTOR_COLLISION_QUERY *query);

uint32 sf_projectile_collision_native(const uint32 origin[4], const uint32 endpoint[4], uint32 actor, uint8 *status, uint32 point[4], uint32 normal[3]);
uint32 sf_projectile_trail_native(const uint32 position[4]);

sint32 sub_80025B90(sint16 identity, sint32 event);
uint32 sub_80028720(uint32 actor, sint32 previous_index, sint32 next_index);

typedef struct SF_LOCAL_EVENT
{
    uint16 kind, mode;
    sint32 subject, owner;
    sint32 payload[4];
} SF_LOCAL_EVENT;

uint32 sf_event_local_dispatch_native(uint32 callback, SF_LOCAL_EVENT *event);

void sf_camera_transition_native(const SF_LOCAL_EVENT *event);
uint32 sf_path_completion_native(uint32 entity, uint32 request, uint32 mode, uint8 *complete, uint8 *changed);

sint32 sub_800C2900(uint32 resource, sint16 voice);

sint32 sf_bounds_vertices_guest_native(uint32 vertices, sint32 count, uint32 bounds[8]);
void sf_bounds_overlap_xz_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint32 output);
void sf_point_bounds_xyz_native(uint32 point, const uint32 bounds[8], sint32 margin, uint32 output);
void sf_point_bounds_xz_native(uint32 point, const uint32 bounds[8], sint32 margin, uint32 output);
sint32 sf_camera_move_native(const uint32 input[3], uint32 output);
sint32 sub_800E2CD8(uint32 first, sint32 first_count, uint32 second, sint32 second_count, sint32 margin, uint32 output);
sint32 sub_800E2D54(uint32 first, sint32 first_count, uint32 second, sint32 second_count, sint32 margin, uint32 output);
sint32 sub_800E2DD0(uint32 point, uint32 vertices, sint32 count, sint32 margin, uint32 output);
sint32 sub_800E2E34(uint32 point, uint32 vertices, sint32 count, sint32 margin, uint32 output);

uint32 sf_level_position_native(sint32 index, uint32 position[3]);
sint32 sf_level_transform_native(sint32 index, uint32 matrix[8]);
sint32 sf_static_model_create_native(uint32 records, uint32 link, uint32 flags, uint32 *output);

uint32 sf_archive_names_match_native(uint32 first, uint32 second);
sint32 sub_800DFEB0(uint32 archive, uint32 name);
uint32 sub_800E0070(uint32 header, uint32 name, uint32 output_offset, uint32 output_length);

sint32 sf_actor_model_create_native(uint32 records, sint32 request, uint32 mode, uint32 *output, sint32 trailing);

void sf_inverse_orientation_matrix_native(uint32 x, uint32 y, uint32 z, MATRIX *matrix);
void sf_native_video_resume_after_movie(void);
sint32 sub_800DC678(uint32 object);
sint32 sf_model_matrix_set_native(uint32 object, uint32 reference, MATRIX *matrix);

void sf_sweep_minmax_native(const uint32 first[3], const uint32 second[3], uint32 bounds[8]);
void sf_sweep_overlap_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint32 flag);

void sf_plane_signed_distance_guest_native(uint32 point, uint32 plane, uint32 *distance);

void sf_apply_transpose_rotation_native(const MATRIX *matrix, const sint32 input[3], sint32 output[3]);
void sf_apply_transpose_rotation_native_guest(const MATRIX *matrix, uint32 input, uint32 output);
void sf_vector_unorient_native(const sint32 vector[3], const uint32 orientation[3], sint32 output[3]);

void sf_vector_normalize_guest_output_native(uint32 input, sint32 output[3]);
sint32 sf_direction_twisted_basis_native(const sint32 direction[3], sint32 twist, uint32 output);
sint32 sf_direction_basis_native(const sint32 direction[3], sint16 output[3][3]);
void sf_vector_yz_fixed_length_guest_native(uint32 vector, sint32 *length);

uint32 sub_800C5FF4(void);
sint32 sub_800C602C(void);

uint32 sub_80056D40(sint32 identity, sint32 activate);
void sub_80057B14(sint32 first, sint32 second);

sint32 sub_800346D0(uint32 record);

uint32 sub_8001D018(uint8 enabled, uint32 context, uint8 mode);

uint32 sf_effect_impact_native(sint16 identity, const uint32 position[3], sint32 magnitude, sint32 mode);

uint32 sub_8002DE00(uint32 actor);

uint32 sub_800C6AC0(uint32 object, sint32 identity, uint32 add, uint32 palette_base);
void sub_800C67CC(uint32 object, sint32 identity, uint32 palette_base, sint32 colour_sum);

uint32 sub_80066B08(sint16 object_index, sint16 other_index, sint32 linked_index, uint32 event, uint32 mode);
uint32 sub_80091B9C(sint16 event, uint32 context, uint8 mode);
void sf_task_enqueue_position_native(uint32 slot, sint32 priority, sint32 type, uint32 payload, uint32 external_transform, const uint32 position[3]);
uint32 sub_8002AAEC(uint32 actor, sint32 ticks);

typedef struct
{
    uint32 (*sub_80146958)(uint32 actor, uint16 health);
} SF_PARK2_BATCH_80;

extern const SF_PARK2_BATCH_80 sf_park2_batch_80;

typedef struct
{
    uint32 (*sub_80146AA0)(sint16 object_index, sint16 other_index);
} SF_SUBWAY2_BATCH_78;

typedef struct
{
    uint32 (*sub_80146A88)(sint16 object_index, sint16 other_index);
    uint32 (*sub_80146AC0)(sint16 object_index);
} SF_PARK2_BATCH_78;

extern const SF_SUBWAY2_BATCH_78 sf_subway2_batch_78;
extern const SF_PARK2_BATCH_78 sf_park2_batch_78;

/* overlay entries keep local original names and explicit image ownership */
typedef struct
{
    sint32 (*sub_801470A0)(void);
    uint32 (*sub_801470F4)(sint16 object_index, sint16 context_index);
    sint32 (*sub_80148D1C)(void);
} SF_BASEEXT_BATCH_1;

typedef struct
{
    sint32 (*sub_80146B68)(void);
    sint32 (*sub_80146BBC)(void);
} SF_LEVSPEC_BATCH_1;

extern const SF_BASEEXT_BATCH_1 sf_baseext_batch_1;
extern const SF_LEVSPEC_BATCH_1 sf_levspec_batch_1;

/* src/batch_2.c */
uint32 sub_800CC790(uint32 duration);

void sub_8004027C(uint32 timer);

/* reviewed scalar and native temporary boundaries, bodies remain in this pass */
uint32 sub_8002A9A8(sint16 object_index, uint32 position[3], sint32 scale, sint32 priority, uint32 duration);
uint32 sub_80017970(sint16 event, sint32 sound, uint8 mode);
uint32 sub_80050AB0(void);
uint32 sub_8006A398(sint32 context_index, sint16 mode);

typedef struct
{
    sint32 (*sub_801471B4)(uint32 object);
    uint32 (*sub_80147210)(sint16 event);
    uint32 (*sub_801472A0)(sint16 object_index, sint16 event);
} SF_BASEEXT_BATCH_3;

extern const SF_BASEEXT_BATCH_3 sf_baseext_batch_3;

typedef struct
{
    uint32 (*sub_8014731C)(sint16 object_index, sint16 context_index, sint16 event);
    uint32 (*sub_80147524)(sint16 object_index, sint16 context_index);
    uint32 (*sub_801476CC)(uint32 object);
    sint32 (*sub_801477B8)(void);
    sint32 (*sub_801477E4)(uint32 mode);
    uint32 (*sub_80147A10)(void);
    uint32 (*sub_80147A18)(uint32 deadline);
} SF_BASEEXT_BATCH_4;

extern const SF_BASEEXT_BATCH_4 sf_baseext_batch_4;

uint32 sub_80017BB0(void);
uint32 sub_8008B974(void);
uint32 sub_80017B38(uint32 text);

typedef struct
{
    uint32 (*sub_80147A54)(sint16 object_index, sint16 flag_index);
    uint32 (*sub_80147AF0)(void);
    uint32 (*sub_80147AF8)(uint32 pending);
    sint32 (*sub_80147B58)(void);
} SF_BASEEXT_BATCH_5;

extern const SF_BASEEXT_BATCH_5 sf_baseext_batch_5;

uint32 sub_8008B9B4(uint32 format, uint32 count);
uint32 sub_80045458(uint32 index);
uint32 sub_800453A4(uint32 index);
void sub_800923E8(uint32 deadline);
sint32 sub_80017530(uint32 text, sint32 width);
uint32 sub_80092808(void);
uint32 sub_80017C24(uint32 mode);

typedef struct
{
    uint32 (*sub_8014A424)(void);
    uint32 (*sub_8014A59C)(uint32 previous_result);
} SF_BASEEXT_SWITCHES;

extern const SF_BASEEXT_SWITCHES sf_baseext_switches;

typedef struct
{
    uint32 (*sub_80147B7C)(sint16 object_index);
    uint32 (*sub_80147D50)(uint32 object);
    uint32 (*sub_80147DBC)(sint16 object_index);
    uint32 (*sub_80147F28)(sint16 object_index);
    uint32 (*sub_80147F98)(sint16 object_index);
} SF_BASEEXT_BATCH_6;

extern const SF_BASEEXT_BATCH_6 sf_baseext_batch_6;

void sub_8005653C(uint8 flag);
uint32 sub_80022AE8(uint32 object, uint32 state);

typedef struct
{
    uint32 (*sub_801480C8)(void);
    void (*sub_801480D0)(uint8 flag);
    uint32 (*sub_801480F0)(void);
    uint32 (*sub_80148120)(sint16 object_index);
    uint32 (*sub_801481BC)(void);
    uint32 (*sub_801481C4)(uint32 pending);
    uint32 (*sub_801481F8)(uint32 mode);
    uint32 (*sub_80148824)(void);
    uint32 (*sub_8014882C)(uint32 disabled);
} SF_BASEEXT_BATCH_7;

extern const SF_BASEEXT_BATCH_7 sf_baseext_batch_7;

typedef struct
{
    uint32 (*sub_80148928)(sint16 object_index, sint16 context_index);
    uint32 (*sub_80148958)(uint32 mode);
    uint32 (*sub_80148B58)(uint32 actor);
    uint32 (*sub_80148D70)(sint16 event);
    uint32 (*sub_80148D78)(sint16 event, uint32 controller);
    uint32 (*sub_80148BD4)(uint32 actor);
} SF_BASEEXT_BATCH_8;

extern const SF_BASEEXT_BATCH_8 sf_baseext_batch_8;

typedef struct
{
    uint32 (*sub_80148E5C)(sint16 object_index, sint16 context_index);
    uint32 (*sub_80148F10)(sint16 object_index);
    uint32 (*sub_80148FFC)(sint16 object_index);
    uint32 (*sub_80149100)(sint16 object_index);
} SF_BASEEXT_BATCH_9;

extern const SF_BASEEXT_BATCH_9 sf_baseext_batch_9;

void sub_8006D3BC(uint32 kind);

typedef struct
{
    uint32 (*sub_80149234)(uint32 unused, sint16 event);
    uint32 (*sub_8014927C)(sint16 object_index);
    uint32 (*sub_801493CC)(uint32 mode);
    uint32 (*sub_80149658)(uint32 unused, uint32 object);
} SF_BASEEXT_BATCH_10;

extern const SF_BASEEXT_BATCH_10 sf_baseext_batch_10;

uint32 sub_800CD790(uint32 object);
uint32 sub_8004C06C(uint32 object, uint32 previous_result);
void sf_effect_bounds_native(const uint32 position[3], const uint32 bounds[4]);
void sf_effect_velocity_native(const uint32 velocity[4], sint32 spread, sint32 mode);

typedef struct
{
    uint32 (*sub_80149734)(uint32 actor);
    sint32 (*sub_8014A2C4)(void);
    sint32 (*sub_8014A2CC)(sint32 angle);
    sint32 (*sub_8014A394)(uint32 object);
    uint32 (*sub_8014A42C)(uint32 existing);
    uint32 (*sub_8014A5A4)(uint32 object, uint32 previous_result);
    uint32 (*sub_8014A5D0)(uint32 effect);
} SF_BASEEXT_BATCH_11;

extern const SF_BASEEXT_BATCH_11 sf_baseext_batch_11;

uint32 sf_path_record_native(sint32 index, uint32 *auxiliary, uint32 *vertices);
uint32 sub_80022D10(uint32 entity, uint32 request, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint8 *changed);
uint32 sf_path_record_native_guest(sint32 index, uint32 *auxiliary, uint32 vertices);
uint32 sf_model_object_native(uint32 object, uint32 *model);
uint32 sf_model_transform_native(uint32 object, uint32 *transform);
uint32 sub_80066768(sint32 identity);
sint32 sf_model_position_native(uint32 model, uint32 relative, sint32 position[3]);
void sf_vector_distance_native(const sint32 position[3], const sint32 target[3], sint32 *distance);
void sf_vector_distance_guest_native(uint32 first, uint32 second, sint32 *distance);
sint32 sf_vector_flat_distance_guest_native(uint32 first, uint32 second);
sint32 sf_vector_flat_distance_native_guest(const uint32 first[3], uint32 second);
void sf_vector_planar_length_guest_native(uint32 first, uint32 second, sint32 *length);
void sf_vector_planar_length_native(const uint32 first[3], const uint32 second[3], sint32 *length);
void sf_vector_planar_length_native_guest(const uint32 first[3], uint32 second, sint32 *length);
void sf_vector_normalize_native(sint32 vector[3]);
sint32 sf_vector_normalize_guest_native(const uint32 vector[3], uint32 output);
sint32 sf_actor_point_direction_native(uint32 context, const sint32 point[3], uint32 output);
sint32 sf_actor_view_native(sint32 identity, uint32 origin, const sint32 direction[3], sint32 range, sint32 angle, const uint32 reference[3]);
sint32 sf_actor_view_guest_native(sint32 identity, uint32 origin, const sint32 direction[3], sint32 range, sint32 angle, uint32 reference);

uint32 sub_800CD734(uint32 object);
uint32 sub_800DD464(uint32 model, uint32 transform, uint32 body, uint32 mode);

typedef struct
{
    uint32 (*sub_8014C94C)(sint16 object_index, uint32 mode);
    uint32 (*sub_8015389C)(uint32 actor, uint8 mode);
} SF_INIT_SHARED;

extern const SF_INIT_SHARED sf_init_shared;

typedef struct
{
    uint32 (*sub_80149A64)(uint32 event);
} SF_BASEEXT_BATCH_12;

extern const SF_BASEEXT_BATCH_12 sf_baseext_batch_12;

typedef struct
{
    uint32 (*sub_801496A0)(uint32 actor);
} SF_BASEEXT_PENDING;

extern const SF_BASEEXT_PENDING sf_baseext_pending;

typedef struct
{
    uint32 (*sub_80149790)(uint32 event);
    uint32 (*sub_8014A098)(uint32 event);
} SF_BASEEXT_BATCH_13;

extern const SF_BASEEXT_BATCH_13 sf_baseext_batch_13;

uint32 sf_effect_spawn_native(sint32 unused, const uint32 position[3], uint32 count, uint32 mode, sint32 link, sint32 scale, sint32 spread);

typedef struct
{
    uint32 (*sub_8014AB64)(uint32 object_index);
} SF_BASEEXT_BATCH_14;

extern const SF_BASEEXT_BATCH_14 sf_baseext_batch_14;

uint32 sub_8006CC94(uint32 text, uint32 actor);

typedef struct
{
    uint32 (*sub_80146978)(uint32 mode, uint32 previous_result);
    uint32 (*sub_80146ACC)(void);
    uint32 (*sub_80146AD4)(uint32 enabled);
    uint32 (*sub_80146B34)(sint16 object_index, sint16 context_index);
    uint32 (*sub_80146C30)(void);
    uint32 (*sub_80146C38)(uint32 controller);
} SF_CATACOMB_BATCH_15;

extern const SF_CATACOMB_BATCH_15 sf_catacomb_batch_15;

uint32 sub_8006A2B8(sint16 mode, sint32 object_index);
void sf_vector_planar_distance_native(const uint32 first[4], const uint32 second[4], uint32 *distance);

typedef struct
{
    uint32 (*sub_80146CA4)(sint16 object_index);
    uint32 (*sub_80146D7C)(uint32 actor);
    uint32 (*sub_80146E70)(sint16 object_index);
    uint32 (*sub_80146EA4)(sint16 object_index);
    uint32 (*sub_80146ED8)(sint16 object_index);
    uint32 (*sub_80146FCC)(void);
} SF_CATACOMB_BATCH_16;

extern const SF_CATACOMB_BATCH_16 sf_catacomb_batch_16;

uint32 sub_8002A2A0(uint32 resource, sint32 delay, uint32 first, uint32 last);

typedef struct
{
    uint32 (*sub_80146FF8)(void);
    uint32 (*sub_8014701C)(void);
    uint32 (*sub_80147024)(uint32 pending);
    uint32 (*sub_801470BC)(sint16 object_index);
    uint32 (*sub_80147100)(uint32 value);
    uint32 (*sub_80147130)(uint32 value);
    uint32 (*sub_801471AC)(sint16 object_index);
    uint32 (*sub_80147288)(sint16 object_index);
    uint32 (*sub_80147290)(sint16 object_index, uint32 pending);
} SF_CATACOMB_BATCH_17;

extern const SF_CATACOMB_BATCH_17 sf_catacomb_batch_17;

uint32 sub_80082044(uint32 resource);
uint32 sub_8002CFAC(sint16 object_index, uint32 resource);
uint32 sub_8002A784(sint16 original, sint16 kind);
sint32 sf_player_relocate_native(const uint32 position[3], const uint32 direction[3], sint32 identity);
sint32 sf_player_relocate_position_native(const uint32 position[3], sint32 identity);

typedef struct
{
    uint32 (*sub_80147398)(sint16 object_index);
    uint32 (*sub_80147574)(uint32 unused, sint16 flag_index);
    uint32 (*sub_801475C4)(uint32 mode);
} SF_CATACOMB_BATCH_18;

extern const SF_CATACOMB_BATCH_18 sf_catacomb_batch_18;

uint32 sub_800208A4(uint32 slot, uint32 payload);
uint32 sub_80017698(uint32 value);

typedef struct
{
    uint32 (*sub_80147060)(uint32 actor);
    uint32 (*sub_801471D0)(void);
    uint32 (*sub_801471FC)(void);
    uint32 (*sub_80147238)(uint32 actor, uint8 mode);
    uint32 (*sub_80147294)(sint16 object_index);
} SF_CAVE_BATCH_19;

extern const SF_CAVE_BATCH_19 sf_cave_batch_19;

typedef struct
{
    uint32 (*sub_801473BC)(sint16 object_index);
    uint32 (*sub_801475F0)(sint16 object_index);
    uint32 (*sub_80147668)(sint16 object_index);
    sint32 (*sub_801476C4)(void);
    uint32 (*sub_801476CC)(void);
    uint32 (*sub_801476DC)(sint16 object_index, sint16 event);
    uint32 (*sub_801477BC)(uint32 mode);
} SF_CAVE_BATCH_20;

extern const SF_CAVE_BATCH_20 sf_cave_batch_20;

typedef struct
{
    uint32 (*sub_80147A94)(void);
    uint32 (*sub_80147B3C)(uint32 previous_result);
} SF_CAVE_BATCH_21;

extern const SF_CAVE_BATCH_21 sf_cave_batch_21;

uint32 sub_8002A890(sint16 object_index, sint32 event, sint32 mode);

typedef struct
{
    uint32 (*sub_80147D48)(void);
    uint32 (*sub_801480D8)(sint32 initial_count);
} SF_CAVE_PENDING;

extern const SF_CAVE_PENDING sf_cave_pending;

typedef struct
{
    uint32 (*sub_80147AB8)(sint16 object_index);
    uint32 (*sub_80147B44)(uint32 unused, sint16 event);
    uint32 (*sub_80147B68)(uint32 mode);
    uint32 (*sub_80147E14)(uint32 actor);
    uint32 (*sub_80147E68)(void);
    uint32 (*sub_80147E70)(uint32 actor);
    uint32 (*sub_80147EE4)(void);
} SF_CAVE_BATCH_22;

extern const SF_CAVE_BATCH_22 sf_cave_batch_22;

typedef struct
{
    uint32 (*sub_80147F10)(void);
    uint32 (*sub_80147F18)(uint32 controller);
    uint32 (*sub_80147F58)(void);
    uint32 (*sub_80147F60)(sint32 initial_count);
    uint32 (*sub_801480D0)(void);
} SF_CAVE_BATCH_23;

extern const SF_CAVE_BATCH_23 sf_cave_batch_23;

sint32 sf_path_position_native(uint32 actor, uint32 point, sint32 position[3]);
uint32 sub_8008BEA0(sint16 identity);

typedef struct
{
    uint32 (*sub_801481F4)(void);
    uint32 (*sub_801481FC)(uint32 already_started);
    uint32 (*sub_801484FC)(void);
} SF_CAVE_BATCH_24;

extern const SF_CAVE_BATCH_24 sf_cave_batch_24;

uint32 sf_effect_trail_native(sint32 object_index, const uint32 position[3], sint32 scale, uint32 extra);

typedef struct
{
    uint32 (*sub_80148544)(void);
    uint32 (*sub_80148588)(uint32 actor);
    uint32 (*sub_80148730)(uint32 object_word, sint16 level);
    uint32 (*sub_80148964)(void);
    uint32 (*sub_80148990)(void);
} SF_CAVE_BATCH_25;

extern const SF_CAVE_BATCH_25 sf_cave_batch_25;

uint32 sub_8004024C(void);

typedef struct
{
    uint32 (*sub_801487E4)(sint16 object_index);
    uint32 (*sub_801489C0)(sint16 object_index);
    uint32 (*sub_801489C8)(sint16 object_index, uint32 disabled);
    uint32 (*sub_80148A18)(sint16 object_index);
    uint32 (*sub_80148B20)(sint16 object_index);
} SF_CAVE_BATCH_26;

extern const SF_CAVE_BATCH_26 sf_cave_batch_26;

typedef struct
{
    uint32 (*sub_80148B8C)(sint16 object_index);
    uint32 (*sub_80148D5C)(sint16 object_index);
    sint32 (*sub_80148F04)(void);
    uint32 (*sub_80148F0C)(sint16 object_index, sint16 event);
    uint32 (*sub_80149000)(uint32 unused, sint16 event);
} SF_CAVE_BATCH_27;

extern const SF_CAVE_BATCH_27 sf_cave_batch_27;

typedef struct
{
    uint32 (*sub_80149034)(uint32 mode);
} SF_CAVE_BATCH_28;

extern const SF_CAVE_BATCH_28 sf_cave_batch_28;

uint32 sf_actor_position_setup_native(uint32 actor, const sint32 position[3]);
uint32 sf_effect_burst_native(sint32 object_index, const uint32 position[3], sint32 scale, uint32 mode);
uint32 sf_model_translation_native(uint32 model, uint32 relative, const sint32 position[3]);
void sub_800208CC(uint32 slot);
uint32 sub_8006A330(uint32 actor, uint32 target, uint32 event);

typedef struct
{
    uint32 (*sub_8014960C)(uint32 event);
} SF_CAVE_BATCH_29;

extern const SF_CAVE_BATCH_29 sf_cave_batch_29;

uint32 sf_model_point_target_native(uint32 model, uint32 reference, const uint32 point[3], uint32 twist);
uint32 sf_actor_target_native(uint32 actor, const uint32 target[3], uint32 mode);

typedef struct
{
    uint32 (*sub_80146A78)(const uint32 target[3]);
    uint32 (*sub_80146B0C)(void);
    uint32 (*sub_80146B50)(void);
    uint32 (*sub_80146B90)(void);
    uint32 (*sub_80146BBC)(void);
    uint32 (*sub_80146CEC)(void);
    uint32 (*sub_80146D30)(void);
    uint32 (*sub_80146D38)(uint32 controller);
    uint32 (*sub_80146DF8)(void);
    uint32 (*sub_80146E7C)(void);
    uint32 (*sub_80146F2C)(void);
    uint32 (*sub_80146F34)(uint32 actor);
} SF_CHOPPER_BATCH_30;

extern const SF_CHOPPER_BATCH_30 sf_chopper_batch_30;

typedef struct
{
    uint32 (*sub_801472EC)(uint32 actor);
} SF_CHOPPER_PENDING;

extern const SF_CHOPPER_PENDING sf_chopper_pending;

typedef struct
{
    uint32 (*sub_80146F88)(uint32 object_index);
    uint32 (*sub_801472E4)(void);
    uint32 (*sub_80146FEC)(uint32 object_index);
} SF_CHOPPER_BATCH_31;

extern const SF_CHOPPER_BATCH_31 sf_chopper_batch_31;

void sf_vector_shift_native(const sint32 input[3], uint32 shift, sint32 output[3]);

typedef struct
{
    uint32 (*sub_8014923C)(uint8 aiming);
    uint32 (*sub_80149244)(uint8 aiming, uint32 active);
    uint32 (*sub_80149968)(void);
    uint32 (*sub_80149970)(uint32 enabled);
} SF_CHOPPER_BATCH_32;

extern const SF_CHOPPER_BATCH_32 sf_chopper_batch_32;

typedef struct
{
    uint32 (*sub_80149F20)(void);
    uint32 (*sub_80149F28)(uint32 initialized);
    uint32 (*sub_8014A0AC)(void);
    uint32 (*sub_8014A0B4)(uint32 active);
    uint32 (*sub_8014A154)(sint16 object_index);
    uint32 (*sub_8014A2A4)(void);
    uint32 (*sub_8014A2C4)(sint16 object_index);
    uint32 (*sub_8014A338)(void);
} SF_CHOPPER_BATCH_33;

extern const SF_CHOPPER_BATCH_33 sf_chopper_batch_33;

typedef struct
{
    uint32 (*sub_8014A348)(void);
    uint32 (*sub_8014AC70)(uint32 object_index);
} SF_CHOPPER_BATCH_34;

extern const SF_CHOPPER_BATCH_34 sf_chopper_batch_34;

sint32 sf_format_words_bounded_native(char *output, uint32 capacity, uint32 format, const uint32 *arguments, uint32 count);
uint32 sf_mission_message_native(const char *text);
sint32 sf_item_message_native(const char *text, sint32 index);
sint32 sf_sprintf_two_strings_native(char *output, uint32 format, uint32 first, uint32 second);
sint32 sf_sprintf_one_string_native(char *output, uint32 format, uint32 argument);
uint32 sub_8014C834(void);
uint32 sf_archive_find_native(uint32 archive, uint32 name, uint32 *result);
uint32 sf_archive_find_data_native(uint32 data, uint32 name, uint32 *result);

sint32 sf_text_add_native(uint8 window, const char *text, sint32 lifetime, sint32 supplied_packets);
uint32 sf_text_update_native(uint16 handle, const char *text);
uint32 sub_80040328(uint32 mode);
uint32 sub_800404D0(void);
uint32 sub_80040548(uint32 mode, sint32 direction);
uint32 sub_800459F8(uint32 mode);
uint32 sub_800CFC9C(uint32 model, sint32 mode);
uint32 sub_800CFD84(uint32 model);

/* src/batch_35.c */
uint32 sub_8014D3A8(void);
uint32 sub_8014E0B4(uint32 previous_result);

uint32 sub_8014EBD4(sint16 index);
uint32 sub_8015050C(sint16 entity_index);

/* src/batch_36.c */
uint32 sub_8014EDBC(uint32 record);
uint32 sub_80152D58(void);

void sf_strcpy_guest_native(char *output, uint32 source);
uint32 sf_archive_find_text_native(uint32 archive, const char *name, uint32 *result);
uint32 sf_named_resource_native(uint32 name, uint32 *result);

/* src/batch_37.c */
uint32 sub_8014FCA0(uint32 entity);
uint32 sub_801502F0(uint32 entity);

typedef struct
{
    uint32 (*sub_80146C10)(sint16 object_index, sint16 context_index);
    uint32 (*sub_80146E60)(sint16 object_index);
    uint32 (*sub_80146F88)(sint16 object_index);
    uint32 (*sub_80146FD4)(uint32 unused, sint16 event);
    uint32 (*sub_80147008)(uint32 unused, sint16 event);
} SF_LEVSPEC_BATCH_38;

extern const SF_LEVSPEC_BATCH_38 sf_levspec_batch_38;

typedef struct
{
    uint32 (*sub_801470F4)(sint16 object_index);
    uint32 (*sub_8014717C)(sint16 object_index);
    uint32 (*sub_80147234)(void);
} SF_LEVSPEC_BATCH_39;

extern const SF_LEVSPEC_BATCH_39 sf_levspec_batch_39;

struct CdlFILE;
sint32 sf_find_data_file_native(uint32 filename, struct CdlFILE *metadata);
sint32 sf_movie_source_exists_native(const char *filename);

typedef struct SF_MOVIE_REQUEST
{
    char path[128];
    sint16 width, height, x, y;
    uint8 flag, event, padding[2];
    uint32 data0, data1, data2, data3;
} SF_MOVIE_REQUEST;

uint32 sf_movie_request_native(const SF_MOVIE_REQUEST *request);
sint32 sf_camera_offset_position_native(uint32 position[4]);
uint32 sf_camera_collision_native(const uint32 origin[4], const uint32 displacement[3], const uint32 normal[3], uint32 target[4]);
sint32 sf_collision_segment_query_native(uint8 query[292], sint8 mode, uint8 player);
void sf_collision_segment_collect_native(uint8 query[292]);
sint32 sf_segment_vectors_query_native(uint32 request, const uint32 origin[4], const uint32 endpoint[4]);
void sf_radial_segment_query_native(const uint32 origin[4], const uint32 endpoint[4]);
void sf_vector_rotate_angles_guest_native(uint32 vector[4], uint32 angles);
sint32 sf_camera_mode_vectors_native(uint8 enabled, uint32 subtype, uint32 entity, uint32 other, const uint32 first[4], const uint32 second[4], uint32 payload, uint8 flag);
uint32 sf_movie_start_native(const char *filename, sint32 x, sint32 y, sint32 limit, uint32 end_token, uint32 workspace, uint32 capacity);
uint32 sf_movie_close_native(void);
uint32 sf_movie_set_format_native(uint8 format);
uint32 sf_movie_set_repeat_native(uint8 repeat);
uint32 sf_movie_pause_native(void);
uint32 sf_movie_resume_native(void);
sint32 sf_movie_tick_native(void);

typedef uint32 (*SF_MENU_MAP_FUNCTION)(sint32 region, const sint32 *position, uint32 *output);

typedef struct
{
    uint32 (*sub_8013DF54)(void);
    SF_MENU_MAP_FUNCTION sub_8013DF9C;
    SF_MENU_MAP_FUNCTION sub_8013E180;
    SF_MENU_MAP_FUNCTION sub_8013E1E0;
    SF_MENU_MAP_FUNCTION sub_8013E240;
    SF_MENU_MAP_FUNCTION sub_8013E2A4;
    SF_MENU_MAP_FUNCTION sub_8013E304;
    SF_MENU_MAP_FUNCTION sub_8013E374;
    SF_MENU_MAP_FUNCTION sub_8013E3D8;
    SF_MENU_MAP_FUNCTION sub_8013E43C;
    SF_MENU_MAP_FUNCTION sub_8013E4A0;
    SF_MENU_MAP_FUNCTION sub_8013E50C;
    SF_MENU_MAP_FUNCTION sub_8013E570;
} SF_MENU_BATCH_40;

extern const SF_MENU_BATCH_40 sf_menu_batch_40;

uint32 sub_80084BD8(uint8 window);
uint32 sub_80084CC0(uint8 window, sint32 mode);
uint32 sub_800864F8(uint16 item, sint32 property);
sint32 sub_80017778(void);
uint32 sub_80145418(void);

typedef struct
{
    uint32 (*sub_8013E9A8)(uint32 first, uint32 second);
    uint32 (*sub_8013EB30)(uint32 x, uint32 y, uint32 width, uint32 height);
    uint32 (*sub_8013EC20)(uint32 rectangle);
    uint32 (*sub_8013F0D0)(void);
    uint32 (*sub_8013F118)(void);
    uint32 (*sub_8013F298)(uint32 owner, uint32 first_selected, uint32 focused);
    uint32 (*sub_8013F3C4)(uint32 packets, uint32 y, sint32 width, uint32 endpoint);
    uint32 (*sub_8013F558)(uint32 packets, uint32 selected);
    uint32 (*sub_8013F5FC)(uint32 packets, uint32 delta);
} SF_MENU_BATCH_41;

extern const SF_MENU_BATCH_41 sf_menu_batch_41;

uint32 sub_8014057C(uint32 selection);
uint32 sub_8013EF1C(uint32 menu);
uint32 sub_8013F188(uint32 text, uint32 mode, uint32 selection, uint32 callback);
uint32 sub_8013F020(void);
uint32 sub_8014573C(uint32 count);
uint32 sub_800177CC(uint32 mode);
uint32 sub_80047C0C(void);
uint32 sub_800934DC(void);

typedef struct
{
    uint32 (*sub_8013F670)(uint32 packets);
    uint32 (*sub_8013F778)(void);
    uint32 (*sub_8013F7A0)(void);
    uint32 (*sub_8013F948)(void);
    uint32 (*sub_8013FA58)(void);
    uint32 (*sub_8013FD44)(void);
    uint32 (*sub_8013FD78)(void);
    uint32 (*sub_8013FDB8)(sint32 index);
    uint32 (*sub_8013FE80)(sint32 selection);
} SF_MENU_BATCH_42;

extern const SF_MENU_BATCH_42 sf_menu_batch_42;

uint32 sub_8006B818(void);

typedef struct
{
    uint32 (*sub_80140DB4)(uint32 selection);
    uint32 (*sub_80140E2C)(uint32 previous_result);
    uint32 (*sub_80140FC4)(void);
    uint32 (*sub_8014118C)(void);
    uint32 (*sub_801411F8)(void);
    uint32 (*sub_801412E4)(void);
    uint32 (*sub_80141338)(void);
    uint32 (*sub_801413BC)(sint32 selection);
    uint32 (*sub_8014167C)(sint32 selection);
    uint32 (*sub_8014191C)(void);
    uint32 (*sub_80141964)(void);
} SF_MENU_BATCH_43;

extern const SF_MENU_BATCH_43 sf_menu_batch_43;

uint32 sub_8006B7EC(uint32 mode);
uint32 sub_801419F4(uint32 delta);
uint32 sub_80141858(void);

typedef struct
{
    uint32 (*sub_80141A98)(uint32 delta);
    uint32 (*sub_80141DE0)(void);
    uint32 (*sub_80141E44)(void);
} SF_MENU_BATCH_44;

extern const SF_MENU_BATCH_44 sf_menu_batch_44;

uint32 sub_80144994(void);
uint32 sub_800396F8(void);

typedef struct
{
    uint32 (*sub_80144594)(void);
    uint32 (*sub_80144628)(void);
    uint32 (*sub_801447DC)(void);
    uint32 (*sub_801448D0)(void);
    uint32 (*sub_8014497C)(void);
    uint32 (*sub_80141B9C)(uint32 selection);
    uint32 (*sub_80144AF0)(void);
} SF_MENU_BATCH_45;

extern const SF_MENU_BATCH_45 sf_menu_batch_45;

uint32 sub_80145354(void);
uint32 sub_80145ACC(void);
uint32 sub_80144F1C(void);
uint32 sub_8013E664(void);
uint32 sub_80144C18(void);
uint32 sub_80142950(void);

typedef struct
{
    uint32 (*sub_80144004)(void);
    uint32 (*sub_80144340)(void);
} SF_MENU_BATCH_47;

extern const SF_MENU_BATCH_47 sf_menu_batch_47;

uint32 sub_8013EC60(uint32 menu);
uint32 sub_80140058(uint32 requested);
void sf_menu_cleanup_native(uint32 callback);
uint32 sf_menu_selection_native(uint32 callback, uint32 selection, uint32 previous_result);

uint32 sub_801469F0(uint32 event, uint32 context);

typedef struct SF_MUSEUM_BATCH_50
{
    uint32 (*sub_80146A78)(uint32 event, uint32 context);
    uint32 (*sub_80146BB4)(uint32 object, sint16 context);
    uint32 (*sub_80146C10)(uint32 object);
    uint32 (*sub_80146CCC)(void);
    uint32 (*sub_80146CF8)(void);
    uint32 (*sub_80146DA0)(sint16 object_index);
} SF_MUSEUM_BATCH_50;

extern const SF_MUSEUM_BATCH_50 sf_museum_batch_50;

typedef struct SF_MUSEUM_BATCH_51
{
    uint32 (*sub_80146EA8)(sint16 object_index);
    sint32 (*sub_80147068)(sint16 object_index);
    uint32 (*sub_801470AC)(sint16 object_index);
    uint32 (*sub_80147134)(sint16 object_index, sint16 mode);
    uint32 (*sub_80147974)(uint32 previous_result);
} SF_MUSEUM_BATCH_51;

extern const SF_MUSEUM_BATCH_51 sf_museum_batch_51;

typedef struct SF_MUSEUM_BATCH_52
{
    uint32 (*sub_80147398)(uint32 mode);
} SF_MUSEUM_BATCH_52;

extern const SF_MUSEUM_BATCH_52 sf_museum_batch_52;

typedef struct SF_MUSEUM_BATCH_53
{
    uint32 (*sub_80147200)(sint16 object_index);
} SF_MUSEUM_BATCH_53;

extern const SF_MUSEUM_BATCH_53 sf_museum_batch_53;

typedef struct SF_MUSEUM_BATCH_54
{
    uint32 (*sub_8014797C)(uint32 event);
} SF_MUSEUM_BATCH_54;

extern const SF_MUSEUM_BATCH_54 sf_museum_batch_54;

uint32 sub_80146B50(void);

typedef struct SF_MUSEUM2_BATCH_55
{
    uint32 (*sub_801468E8)(void);
    uint32 (*sub_80146924)(void);
    uint32 (*sub_80146964)(void);
    uint32 (*sub_801469A4)(void);
    uint32 (*sub_801469E4)(void);
    uint32 (*sub_80146A24)(uint32 sound);
    uint32 (*sub_80146C30)(sint16 object_index);
    uint32 (*sub_80146C74)(void);
    uint32 (*sub_80146CA0)(void);
    uint32 (*sub_80146D30)(sint16 object_index);
    uint32 (*sub_80146D64)(void);
    uint32 (*sub_80146E68)(sint16 object_index);
} SF_MUSEUM2_BATCH_55;

extern const SF_MUSEUM2_BATCH_55 sf_museum2_batch_55;

uint32 sub_8014713C(void);
#ifdef SF_BASEEXT_LOCAL_801470A0
static sint32 sub_801470A0(void);
#else
uint32 sub_801470A0(void);

#endif

typedef struct SF_MUSEUM2_BATCH_56
{
    uint32 (*sub_80146F1C)(void);
    uint32 (*sub_80146F2C)(sint16 object_index, sint16 mode);
    uint32 (*sub_80147210)(sint16 object_index, uint16 flags);
    uint32 (*sub_80147354)(sint16 object_index);
    uint32 (*sub_80147404)(sint16 object_index);
} SF_MUSEUM2_BATCH_56;

extern const SF_MUSEUM2_BATCH_56 sf_museum2_batch_56;

typedef struct SF_MUSEUM2_BATCH_57
{
    uint32 (*sub_80147450)(uint32 mode);
} SF_MUSEUM2_BATCH_57;

extern const SF_MUSEUM2_BATCH_57 sf_museum2_batch_57;

typedef struct SF_MUSEUM2_BATCH_58
{
    uint32 (*sub_801478C8)(uint32 event);
} SF_MUSEUM2_BATCH_58;

extern const SF_MUSEUM2_BATCH_58 sf_museum2_batch_58;

uint32 sub_80146CC0(void);

typedef struct SF_PARK_BATCH_59
{
    uint32 (*sub_80146CF4)(void);
    uint32 (*sub_80147108)(void);
    uint32 (*sub_80147138)(void);
    uint32 (*sub_801474F8)(sint16 object_index);
    uint32 (*sub_80147590)(sint16 object_index);
    uint32 (*sub_801476B0)(sint16 mode);
} SF_PARK_BATCH_59;

extern const SF_PARK_BATCH_59 sf_park_batch_59;

uint32 sub_80147E2C(void);

typedef struct SF_PARK_BATCH_60
{
    uint32 (*sub_80147EFC)(uint32 object);
    uint32 (*sub_80147F8C)(void);
} SF_PARK_BATCH_60;

extern const SF_PARK_BATCH_60 sf_park_batch_60;

uint32 sub_8006C2E4(uint32 request);

typedef struct SF_MUSEUM2_BATCH_61
{
    uint32 (*sub_80146DAC)(sint16 object_index);
} SF_MUSEUM2_BATCH_61;

extern const SF_MUSEUM2_BATCH_61 sf_museum2_batch_61;

typedef struct SF_PARK_BATCH_62
{
    uint32 (*sub_80148804)(uint32 variant);
} SF_PARK_BATCH_62;

extern const SF_PARK_BATCH_62 sf_park_batch_62;

typedef struct SF_PARK2_BATCH_63
{
    uint32 (*sub_801468D8)(uint32 actor);
    uint32 (*sub_80146E1C)(void);
    uint32 (*sub_80146E44)(uint32 actor, uint32 mode);
    uint32 (*sub_80147630)(void);
} SF_PARK2_BATCH_63;

extern const SF_PARK2_BATCH_63 sf_park2_batch_63;

uint32 sub_8006CD10(uint32 data, uint32 actor, uint32 previous_result);

typedef struct SF_PARK2_BATCH_64
{
    uint32 (*sub_80146A5C)(uint32 actor, uint32 previous_result);
    uint32 (*sub_80146CA8)(void);
} SF_PARK2_BATCH_64;

extern const SF_PARK2_BATCH_64 sf_park2_batch_64;

typedef struct SF_SUBWAY_SAVED
{
    uint32 (*sub_80146CF0)(uint32 near_range, uint32 far_range, sint32 duration, sint32 mode, sint32 rate);
    uint32 (*sub_80146DA0)(uint32 entity);
    uint32 (*sub_80147C68)(void);
} SF_SUBWAY_SAVED;

extern const SF_SUBWAY_SAVED sf_subway_saved;

typedef struct SF_SUBWAY_BATCH_65
{
    uint32 (*sub_80146FF8)(void);
    uint32 (*sub_80147A18)(uint32 group, uint8 emit_event);
    uint32 (*sub_80147B68)(uint8 force);
} SF_SUBWAY_BATCH_65;

extern const SF_SUBWAY_BATCH_65 sf_subway_batch_65;

typedef struct SF_SUBWAY_SAVED_2
{
    uint32 (*sub_80148590)(void);
} SF_SUBWAY_SAVED_2;

extern const SF_SUBWAY_SAVED_2 sf_subway_saved_2;

typedef struct SF_SUBWAY_BATCH_66
{
    sint32 (*sub_80148548)(void);
    uint32 (*sub_8014860C)(sint16 object_index);
} SF_SUBWAY_BATCH_66;

extern const SF_SUBWAY_BATCH_66 sf_subway_batch_66;

typedef struct SF_SUBWAY_BATCH_67
{
    uint32 (*sub_801487C4)(sint16 object_index);
    uint32 (*sub_80148B5C)(void);
    uint32 (*sub_80148C98)(sint16 event);
} SF_SUBWAY_BATCH_67;

extern const SF_SUBWAY_BATCH_67 sf_subway_batch_67;

void sf_planar_distance_native_guest(const uint32 first[4], uint32 second, uint32 *distance);

typedef struct SF_SUBWAY_BATCH_68
{
    uint32 (*sub_801486DC)(uint32 actor);
    uint32 (*sub_80148CBC)(uint32 actor, const uint32 position[3]);
    uint32 (*sub_80148DB4)(sint16 object_index, sint16 event);
} SF_SUBWAY_BATCH_68;

extern const SF_SUBWAY_BATCH_68 sf_subway_batch_68;

typedef struct SF_SUBWAY2_BATCH_69
{
    sint32 (*sub_80146BF8)(void);
    sint32 (*sub_80146C38)(void);
    uint32 (*sub_80146D20)(void);
    uint32 (*sub_80146D48)(sint16 object_index);
    uint32 (*sub_80146E9C)(sint16 object_index);
    uint32 (*sub_80146FD8)(sint16 object_index);
    uint32 (*sub_801471F8)(sint16 object_index);
    uint32 (*sub_801472B0)(void);
    uint32 (*sub_801472C0)(sint16 object_index, sint16 event);
    uint32 (*sub_8014736C)(uint32 phase);
} SF_SUBWAY2_BATCH_69;

extern const SF_SUBWAY2_BATCH_69 sf_subway2_batch_69;

typedef struct SF_SUBWAY3_BATCH_70
{
    uint32 (*sub_80146948)(uint32 near_range, uint32 far_range, sint32 duration, sint32 mode, sint32 rate);
    uint32 (*sub_801469F8)(uint32 actor);
    uint32 (*sub_80146DC4)(void);
    sint32 (*sub_801486F8)(void);
    uint32 (*sub_80148724)(void);
    sint32 (*sub_80148750)(void);
} SF_SUBWAY3_BATCH_70;

extern const SF_SUBWAY3_BATCH_70 sf_subway3_batch_70;

typedef struct SF_SUBWAY3_BATCH_71
{
    uint32 (*sub_80147800)(uint32 group);
    uint32 (*sub_801479AC)(uint32 group, uint8 fast);
} SF_SUBWAY3_BATCH_71;

extern const SF_SUBWAY3_BATCH_71 sf_subway3_batch_71;

typedef struct SF_SUBWAY3_BATCH_72
{
    uint32 (*sub_80147C48)(uint32 group);
    uint32 (*sub_80147DC0)(uint32 group);
} SF_SUBWAY3_BATCH_72;

extern const SF_SUBWAY3_BATCH_72 sf_subway3_batch_72;

typedef struct SF_WHOUSE_BATCH_73
{
    uint32 (*sub_80146EB0)(void);
    uint32 (*sub_80146F54)(void);
    sint32 (*sub_80146F8C)(void);
    sint32 (*sub_80147128)(void);
    uint32 (*sub_8014717C)(uint32 object, sint16 other);
    uint32 (*sub_80147220)(sint16 object_index);
} SF_WHOUSE_BATCH_73;

extern const SF_WHOUSE_BATCH_73 sf_whouse_batch_73;

typedef struct SF_WHOUSE_BATCH_74
{
    uint32 (*sub_80147334)(sint16 object_index);
    uint32 (*sub_80147538)(sint16 object_index);
    uint32 (*sub_80147690)(sint16 object_index);
    sint32 (*sub_801477C8)(void);
    uint32 (*sub_801477E8)(void);
    uint32 (*sub_801477F8)(sint16 event);
} SF_WHOUSE_BATCH_74;

extern const SF_WHOUSE_BATCH_74 sf_whouse_batch_74;

void sub_800D0D9C(uint32 model);

typedef struct SF_WHOUSE_BATCH_75
{
    uint32 (*sub_80147848)(void);
    uint32 (*sub_80147C70)(sint16 event);
    uint32 (*sub_80147C90)(void);
} SF_WHOUSE_BATCH_75;

extern const SF_WHOUSE_BATCH_75 sf_whouse_batch_75;

sint32 sf_planar_distance_value_native(const uint32 first[3], const uint32 second[3]);
sint32 sf_planar_distance_value_native_guest(const uint32 first[3], uint32 second);

typedef struct SF_SUBWAY3_BATCH_76
{
    uint32 (*sub_80146C50)(uint32 group, uint32 actor);
    uint32 (*sub_80147A5C)(uint32 group, uint8 emit_event);
} SF_SUBWAY3_BATCH_76;

extern const SF_SUBWAY3_BATCH_76 sf_subway3_batch_76;

sint16 sub_80040288(void);
uint32 sub_80066A74(sint16 object_index);

typedef struct SF_DEPENDENCY_OWNERS_BATCH_77
{
    uint32 (*whouse_sub_80146FBC)(uint32 phase);
    uint32 (*subway2_sub_80146A44)(sint16 object_index, sint16 other);
    uint32 (*subway_sub_80147E48)(sint16 object_index, sint16 other);
} SF_DEPENDENCY_OWNERS_BATCH_77;

extern const SF_DEPENDENCY_OWNERS_BATCH_77 sf_dependency_owners_batch_77;

/* src/batch_81.c */
uint32 sub_8002AAB4(uint32 subject);
uint32 sub_8002AB2C(uint32 previous_result);

/* src/batch_82.c */
uint32 sub_8002BCC4(sint32 mode, uint32 previous_result);

/* src/batch_83.c */
uint32 sub_8002D424(sint32 expected_type, uint32 objects, uint32 reference);

/* src/batch_84.c */
uint32 sub_8002DD98(sint32 sound);
uint32 sub_8002DDBC(uint32 actor);

/* src/batch_85.c */
sint32 sub_8001CE5C(uint8 enabled, uint32 context, uint8 mode);

/* src/batch_86.c */
sint32 sub_8002FAFC(uint32 disabled);

/* src/batch_87.c */
sint32 sub_80031858(uint32 actor);

void sf_transform_axis_native(uint32 transform, uint32 reference, uint32 axis[3]);
sint32 sf_project_position_native(uint32 position, uint32 camera, sint32 output[3]);
sint32 sf_project_position_inplace_native(sint32 position[3], uint32 camera);
sint32 sf_reticle_position_native(sint32 position[4]);
sint32 sf_reticle_clamp_native(sint32 position[3]);
sint32 sf_reticle_trail_native(const sint32 position[3], sint32 changed);
void sf_spatial_distance_native_guest(const uint32 first[3], uint32 second, uint32 *distance);
void sf_spatial_distance_native(const uint32 first[3], const uint32 second[3], uint32 *distance);
void sf_effect_marker_native(sint16 identity, const uint32 position[3], sint32 scale);
void sf_decode_inventory_flags_native(uint32 flags, sint16 *variant, sint16 *kind);
uint32 sf_inventory_slot_native(sint32 entity, uint32 *index);
void sf_vector_flat_length_native(const uint32 first[3], const uint32 second[3], uint32 *distance);
void sf_vector_orient_native(const sint32 vector[3], const uint32 orientation[3], sint32 output[3]);
uint32 sf_camera_effect_position_native(uint8 enabled, uint32 property, const uint32 position[3], uint32 payload, uint8 flag);
uint32 sub_80068720(uint16 identity);
sint32 sub_800FF1A4(uint32 low1, uint32 high1, uint32 low2, uint32 high2);
void sf_vector_heading_native(const uint32 vector[3], sint32 *heading);
void sf_actor_motion_request_native(uint32 entity, const uint32 request[3]);
sint32 sf_motion_state_init_native(uint32 state, const uint32 position[4]);
sint32 sf_motion_state_update_native(uint32 state, const uint32 position[4]);
sint32 sf_actor_pose_native(uint32 actor, uint32 position[4]);
sint32 sf_matrix_angles_native(const uint16 rotation[9], uint32 angles[3]);
sint32 sf_model_bounds_native(uint32 model, uint32 bounds[8]);
sint32 sf_bounds_corners_native(const uint32 bounds[8], sint16 points[8][3], const uint32 matrix[8]);
uint32 sub_800DCF64(uint32 model, uint32 target, uint32 mode);

/* src/batch_89.c */
sint32 sub_80034C00(void);
sint32 sub_800355EC(uint32 actor);

/* D9580: three guest input words and one native output word */
void sf_vector_length_guest_native(uint32 vector, sint32 *length);

/* E1480: scalar angles and two distinct native output words */
void sf_angle_step_native(sint32 from, sint32 target, sint32 factor, uint8 mode, sint32 *applied, sint32 *remaining);

void sub_8004AB0C(uint32 actor, uint32 position, uint32 direction, uint32 payload);
void sub_8004ABB4(uint32 actor, uint32 position, uint32 target, uint32 payload);

/* src/batch_90.c */
uint32 sub_80039600(uint32 actor, uint32 position, uint32 direction, uint32 payload);
uint32 sub_8003966C(uint32 actor, uint32 position, uint32 target, uint32 payload);

/* src/batch_91.c */
void sub_800398A0(uint32 state);

/* src/batch_92.c */
uint32 sub_8003C8C4(void);
uint32 sub_8003CA38(void);
uint32 sub_8003CA68(void);
uint32 sub_8003CDCC(sint32 identity);
uint32 sub_8003CE88(void);
void sf_interface_orientation_native(const MATRIX *rotation);
void sf_marker_shape_native(sint32 index, const VECTOR *position);
sint32 sf_marker_indicator_native(const VECTOR *position);
uint32 sub_8003EE3C(uint32 position, sint32 changed, sint32 kind);
uint32 sf_reticle_variant_native(const sint32 position[3], sint32 changed, sint32 kind);

/* src/batch_93.c */
sint32 sub_8003FC44(uint32 direction);
sint32 sub_8003FCD4(void);

/* src/batch_94.c */
uint32 sub_8003FE00(uint32 disabled);

/* src/batch_97.c */
uint32 sub_800478D0(uint32 output);

/* src/batch_98.c */
uint32 sub_80047EC8(uint32 entity, uint32 direction, uint32 mode);
uint32 sub_80047F74(uint32 entity, uint32 target, uint32 mode);
uint32 sub_80047FB8(uint32 entity, uint32 target, uint32 mode);
uint32 sub_80047FF4(uint32 entity, uint32 target_matrix, uint32 mode);
uint32 sub_80048108(uint32 entity, uint32 target_position, uint32 mode);

/* src/batch_99.c */
uint32 sub_800484A8(uint32 entity, uint32 position);
uint32 sub_800484E8(uint32 entity, uint32 position);
uint32 sub_80048528(uint32 entity);
uint32 sub_80048568(uint32 entity);
uint32 sub_800485A8(uint32 entity, uint32 target);
uint32 sub_800485E8(uint32 entity, uint32 target);

sint32 sf_model_set_position_native(uint32 model, uint32 reference, const uint32 position[3]);
uint32 sf_model_set_angles_native(uint32 model, uint32 reference, const uint32 angles[3]);

sint32 sub_800DBD18(uint32 model, uint32 reference, uint32 input);
sint32 sub_800DBDF8(uint32 model, uint32 reference, uint32 input);
sint32 sub_800DC9D8(uint32 model, uint32 reference, uint32 input);
sint32 sub_800DBEFC(uint32 model, uint32 input);
sint32 sub_800DBF38(uint32 model, uint32 input);
sint32 sub_800DCA90(uint32 model, uint32 input);

uint32 sub_8004AC64(sint16 identity);

void sf_vector_length_native(const uint32 vector[3], sint32 *length);

uint32 sf_actor_turn_direction_native(uint32 actor, uint32 output[4]);
uint32 sf_player_turn_direction_native(uint32 output[4]);

uint32 sub_8004B87C(sint16 identity);

uint32 sf_effect_origin_native(const uint32 position[4]);
sint32 sf_shadow_bounds_native(uint32 actor, uint32 center[3], uint32 vertices[8][3], sint32 count);
sint32 sf_shadow_colour_native(uint32 actor, uint8 colour[3]);
uint32 sf_shadow_draw_native(uint32 packets, const uint32 center[3], const uint32 vertices[][3], sint32 count, const uint8 colour[3]);
void sf_project_world_native(const uint32 position[3], uint32 output[3]);
void sf_project_world_guest_native(uint32 position, uint32 output[3]);
uint32 sf_effect_ray_native(sint32 unused, const uint32 position[4], uint32 direction, uint32 colour);

void sf_spatial_distance_guest_native(uint32 first, uint32 second, uint32 *distance);

uint32 sub_8004FB1C(sint32 unused, uint32 position, sint32 unused_third, sint32 magnitude, sint32 mode);
sint32 sub_80050114(sint16 identity);
sint32 sub_80050178(sint16 identity);

/* src/batch_103.c */
uint32 sub_8004FBA0(sint32 unused, uint32 position, sint32 magnitude, sint32 colour, sint32 red, sint32 green, sint32 blue);

/* src/batch_104.c */
sint32 sub_8004F6DC(sint32 identity, uint32 position, sint32 unused, sint32 magnitude, sint32 enabled);

sint32 sub_8005042C(sint16 identity);

void sf_effect_inward_velocity_native(const sint32 velocity[3], sint32 spread, sint32 mode);
void sf_effect_bounds_guest_native(uint32 position, const uint32 bounds[4]);
uint32 sub_80050DD4(uint32 position);

/* src/batch_106.c */
sint32 sub_80050D1C(sint32 unused, uint32 position, sint32 direction, sint32 colour);

/* src/batch_107.c */
sint32 sub_80050ED8(sint32 identity, uint32 position);
sint32 sub_800510E4(sint32 identity, uint32 position);
sint32 sub_80051104(sint32 unused, uint32 position, uint32 velocity);

uint32 sf_effect_ray_vectors_native(sint32 unused, const uint32 position[4], const sint32 direction[3], sint32 colour);
uint32 sf_effect_ray_guest_native(sint32 unused, uint32 position, const sint32 direction[3], sint32 colour);

/* src/batch_108.c */
void sub_800513AC(uint32 position, sint32 size, sint32 colour, sint32 count);
sint32 sub_80051430(uint32 position, sint32 colour);
sint32 sub_80051684(uint32 position);
sint32 sf_effect_player_spark_native(const uint32 position[4]);

sint32 sub_80051778(sint32 unused, uint32 position, sint32 colour);

/* src/batch_109.c */
sint32 sub_80051878(sint32 unused, sint32 identity, uint32 position);

/* src/batch_110.c */
sint32 sub_80055ACC(uint32 effect);

/* src/batch_111.c */
uint32 sub_80058B28(sint32 identity);

/* src/batch_112.c */
sint32 sub_800591FC(sint32 mode);

/* src/batch_113.c */
sint32 sub_8005AB10(sint32 identity, sint32 enabled);

/* src/batch_114.c */
uint32 sub_8005B4F4(uint32 actor);
uint32 sub_8005B640(uint32 actor);
uint32 sub_8005B718(uint32 actor);

/* src/batch_115.c */
uint32 sub_8005B7B0(uint32 actor);

/* src/batch_116.c */
uint32 sub_8005BB74(uint32 actor);

sint32 sub_80059574(sint32 a1, sint32 a2);
sint32 sub_80045F84(sint32 a1, uint8 a2);
uint32 sub_80028F3C(sint32 identity, sint32 event);

/* src/batch_117.c */
sint32 sub_80061328(sint32 identity);

/* src/batch_118.c */
void sub_80062218(void);

uint32 sub_8008D6E8(uint32 actor);

/* src/batch_119.c */
uint32 sub_80066934(sint32 identity);
uint32 sub_800669F4(sint32 identity, sint32 target_identity);

/* src/batch_120.c */
sint32 sub_80066EFC(sint32 identity);

/* src/batch_121.c */
uint32 sub_8006A080(sint16 identity, sint16 source_identity);

/* src/batch_122.c */
void sub_8006ACEC(uint32 state);

/* src/batch_123.c */
uint32 sub_8006AE14(sint32 identity, uint32 position, uint8 enabled);
void sf_actor_impact_queue_native(sint32 identity, uint32 position, const uint32 direction[3], sint32 mode);
void sf_actor_impact_queue_vectors_native(sint32 identity, const uint32 position[4], const uint32 direction[3], sint32 mode);
sint32 sf_facing_quad_vectors_native(const uint32 position[3], const uint32 axis[3], const uint32 normal[3], uint32 texture, sint32 mode);
sint32 sf_target_range_native(sint32 identity, const uint32 origin[3], const uint32 direction[3], sint32 range, sint32 angle_limit, const uint32 target[3]);
sint32 sf_collision_polygon_2d_native(const uint32 point[2], sint32 count, const uint32 vertices[][2], sint32 radius);
sint32 sf_actor_polygon_point_native(uint32 actor, const uint32 point[3], uint32 position[3], uint32 direction[3]);
sint32 sf_facing_quad_guest_native(uint32 position, uint32 axis, const uint32 normal[3], uint32 texture, sint32 mode);

/* src/batch_124.c */
void sub_8006C204(uint32 request);

/* src/batch_125.c */
sint32 sub_8006CA48(void);
uint32 sub_8006CB3C(void);

/* src/batch_126.c */
uint32 sub_8006CD78(sint16 identity, sint32 event);

/* src/batch_127.c */
sint32 sub_8006D3C8(void);

sint32 sf_actor_animation_state_native(sint32 actor, uint32 *state);

/* src/batch_128.c */
sint32 sub_8006E4A4(sint32 actor, uint32 output);
sint32 sub_8006E5A8(uint32 node, uint32 head_address);
sint32 sub_8006E60C(uint32 node, sint32 ordinal, uint32 head_address);

/* src/batch_129.c */
sint32 sub_8006EB60(uint32 actor, uint32 request);
sint32 sub_8006EC64(uint32 actor, uint32 request);

/* src/batch_130.c */
sint32 sub_8006F818(uint32 actor, uint32 request);
sint32 sub_8006F854(sint16 identity);

void sf_trigger_prefilter_native(uint32 callback, uint32 group_payload, uint32 query_payload, uint8 *accepted);
void sf_trigger_test_native(uint32 callback, uint32 guest_item, uint32 *native_item, uint32 query_payload, uint8 *accepted);
void sf_trigger_action_native(uint32 callback, uint32 guest_item, uint32 *native_item, uint32 mode, uint32 payload);
sint32 sf_trigger_record_native(uint32 record);

typedef struct SF_TRIGGER_VOLUME
{
    uint32 callback;
    uint32 context;
    uint32 position[4];
    uint32 actor;
    sint32 radius;
} SF_TRIGGER_VOLUME;

typedef struct SF_TRIGGER_QUERY
{
    uint16 sector;
    uint32 mode;
    uint8 stop_on_accept;
    SF_TRIGGER_VOLUME prefilter;
    SF_TRIGGER_VOLUME test;
} SF_TRIGGER_QUERY;

sint32 sf_trigger_query_native(SF_TRIGGER_QUERY *query);
sint32 sub_80088154(uint32 actor);

/* src/batch_131.c */
sint32 sub_80075E80(void);

/* src/batch_132.c */
sint32 sub_8007619C(uint32 first_output, uint32 second_output);

sint32 sf_load_image_native(PSX_RECT *rectangle, uint32 pixels);

/* src/batch_133.c */
void sub_80080750(uint32 object);

/* guest EADF4 matrix and three in-place native vector words */
void sf_rotate_guest_matrix_native(uint32 matrix, uint32 vector[3]);
/* native EBAD0 XYZ inputs and three guest output words */
void sf_cross_native_guest(const uint32 first[3], const uint32 second[3], uint32 output);
void sf_outer_product12_native(const uint32 first[3], const uint32 second[3], uint32 output[3]);
void sf_outer_product12_native_guest(const uint32 first[3], const uint32 second[3], uint32 output);
void sf_outer_product0_native(const sint32 first[3], const sint32 second[3], sint32 output[3]);
sint32 sub_800C720C(uint32 input, uint32 output);
sint32 sub_800DB244(uint32 input, uint32 output);
uint32 sub_800DB3C4(uint32 input, uint32 output);

/* 79A70: two native XYZ inputs and the raw signed distance carrier */
sint32 sf_contact_distance_native(const uint32 first[3], const uint32 second[3]);
/* 76630: partial writes to the native 72-byte bounds mesh */
void sf_bounds_mesh_guest_native(uint8 geometry[72], uint32 bounds, sint32 amount, sint8 option);
/* 77278: native mesh and 80-byte projection with a numeric guest auxiliary pointer */
void sf_triangle_normalize_native(uint32 vector[3]);
void sf_triangle_transform_native(uint8 vertices[24], uint32 matrix);
uint32 sf_triangle_contact_native(uint32 ray, uint8 vertices[24], uint32 position[4], uint32 normal[3]);
sint32 sf_projected_triangle_native(const uint8 geometry[72], uint32 output[20], uint32 first, uint32 second, uint32 third, uint32 matrix, uint8 explicit_matrix);
sint32 sf_box_projection_native(const uint8 geometry[72], sint32 threshold, uint32 output[20], uint32 segment);
sint32 sf_box_projection_matrix_native(const uint8 geometry[72], sint32 threshold, uint32 output[20], uint32 segment, uint32 matrix);
sint32 sub_80075F98(uint32 model);
void sub_80077BFC(uint32 matrix);

/* one native byte is the complete 7E6CC mode input/output span */
sint32 sf_aim_record_admit_native(uint32 actor, uint8 *mode);
sint32 sf_aim_position_native(uint32 actor, const uint32 position[4], uint8 mode, uint8 flag);
uint32 sf_actor_query_origin_native(uint32 actor, uint32 position[3]);
void sf_target_position_override_native(const uint32 position[3]);

/* parent DC99C consumes exactly three native translation words */
sint32 sf_model_parent_translation_native(uint32 object, const uint32 position[3]);

sint32 sf_model_rotation_native(uint32 object, uint32 relative, const uint16 rotation[9]);

/* src/batch_134.c */
sint32 sub_80081E80(sint32 identity);
sint32 sub_80081F6C(sint32 destination, sint32 source);
uint32 sub_800820B8(uint32 identity);
sint32 sub_800820D4(sint32 identity);

/* src/batch_135.c */
sint32 sub_80082178(uint32 position, sint32 identity);
sint32 sub_800821D4(uint32 position, uint32 direction, sint32 identity);

/* src/batch_136.c */
uint32 sub_80082568(uint32 destination, uint32 source, sint32 length, uint32 payload, uint32 callback);
sint32 sub_8008260C(uint32 filename, uint32 destination, uint32 capacity, uint32 payload, uint32 callback);
sint32 sub_800827A4(uint32 filename, uint32 directory);

uint32 sf_archive_range_native(uint32 archive, uint32 name, uint32 *offset, uint32 *length);

/* src/batch_137.c */
sint32 sub_800827FC(uint32 name, uint32 destination, uint32 capacity, uint32 payload, uint32 callback);

uint32 sub_80080580(void);

void sf_model_primitives_native(uint32 object, uint32 *count, uint32 *records);

uint32 sf_clip_horizontal_native(uint32 first, uint32 second, const uint32 slope[2], const uint32 flags[2]);
uint32 sf_clip_vertical_native(uint32 first, uint32 second, const uint32 slope[2], const uint32 flags[2]);
uint32 sf_label_segment_clip_native(uint32 first[3], uint32 second[3]);
sint32 sub_80083DF8(uint32 record, sint32 index);

/* src/batch_138.c */
uint32 sub_80084E18(uint8 enabled);

uint32 sf_text_position_native(uint32 window, uint16 *x, uint16 *y);
sint32 sf_text_layout_native(uint32 region, uint32 text, uint32 lifetime, uint32 supplied_packets, uint16 *x, uint16 *y);

/* src/batch_139.c */
uint32 sub_800859A0(uint8 index, sint32 string_count, uint32 strings, uint32 lifetime, uint32 packets, uint32 handles);

/* src/batch_140.c */
uint32 sub_8008616C(uint16 item, uint16 value);

uint32 sub_80087E74(uint32 object, uint32 input, uint8 flag);

sint32 sf_axis_limits_guest_native(uint32 actor, sint32 radius, sint32 alternate, uint32 offset, uint32 point, uint32 axis, uint8 *first, uint8 *second, uint32 correction);
uint32 sf_geometry_packet_guest_native(uint32 object, const uint32 input[20], uint8 flag);
sint32 sf_geometry_flip_model(uint32 model, uint8 restore);
sint32 sub_8008B7C8(uint32 output, sint16 item, uint8 flag, uint8 flag2);
sint32 sub_8008B8B0(uint32 output);

/* src/batch_142.c */
sint32 sub_8008B8DC(uint32 output, uint32 unused, uint8 first, uint8 second);
uint32 sub_8008BCAC(uint32 text);

/* src/batch_143.c */
uint32 sub_8008BE60(uint32 deadline);

/* src/batch_144.c */
uint32 sub_8008C720(void);

uint32 sub_8008CA44(sint16 identity);
uint32 sub_8008CB5C(sint16 identity);
sint32 sf_sound_play_position_native(sint32 channel, uint32 sound, uint32 actor, const uint32 position[3]);

/* src/batch_145.c */
uint32 sub_8008D56C(sint16 identity, sint16 message);
uint32 sub_8008D8F0(uint32 actor);

/* src/batch_146.c */
uint32 sub_8008E280(uint32 actor, sint32 identity);
uint32 sub_8008E3BC(uint32 actor);

/* src/batch_147.c */
sint32 sub_8008E3F0(uint32 actor);
sint32 sub_8008E51C(uint32 actor);

/* src/batch_148.c */
uint32 sub_8008E5D4(uint32 actor);

uint32 sf_model_direction_native(uint32 model, uint32 relative, const uint32 direction[3], uint32 twist);

/* src/batch_149.c */
uint32 sub_8008D990(uint32 event);

uint32 sub_8008E764(uint32 actor, sint32 type);
uint32 sf_model_rotate_native(uint32 model, const uint32 angles[3]);
uint32 sub_8008F964(uint32 actor, sint32 type);

/* src/batch_150.c */
uint32 sub_8008F8B0(uint32 actor, sint32 type);

uint32 sub_80022B6C(uint32 actor, uint32 other, sint16 first, sint16 last, uint8 fallback);
uint32 sub_80090CDC(uint32 event);

/* src/batch_151.c */
void sub_80091230(uint32 actor);

uint32 sub_800912A4(uint32 event_address);

uint32 sub_80091AEC(sint16 identity);
uint32 sub_80091C14(uint32 actor);
uint32 sf_effect_colour_native(sint32 unused, const uint32 position[3], sint32 magnitude, sint32 colour, sint32 red, sint32 green, sint32 blue);

uint32 sub_80091D08(uint32 event);
uint32 sub_800669B4(sint32 identity);

uint32 sub_800924D0(void);

uint32 sub_800258B4(sint16 identity, sint32 mode);
uint32 sub_800923F8(sint32 mode);
uint32 sub_80092428(void);
uint32 sub_8009268C(void);

uint32 sub_80092834(void);

uint32 sub_80092FF8(void);
uint32 sub_800932DC(void);

sint32 sub_800937DC(uint32 object, uint32 output);

typedef struct
{
    uint32 flags;
    sint16 x, y;
    uint16 width, height, clut_x, clut_y;
} SF_QUAD_TEXTURE;

void sf_quad_build_native(uint32 primitive, uint32 xy0, uint32 xy1, uint32 xy3, uint32 xy2, uint32 colour, const SF_QUAD_TEXTURE *texture, sint32 blend);
uint32 sub_800938CC(uint32 primitive, uint32 metric, uint32 vertices, sint32 count, uint32 colour);

sint32 sf_actor_ground_contact_native(uint32 actor, uint8 *found, uint32 *polygon, uint32 *height, sint32 *distance);
void sf_polygon_contains_xz_native(const uint32 point[3], sint32 count, const sint32 vertices[][3], uint8 *inside);
void sf_polygon_height_native(const uint32 point[3], const sint32 vertices[][3], uint8 *valid, sint32 *height);
void sf_plane_height_native(const uint32 point[3], const uint32 plane[8], uint8 *valid, uint32 *height);
void sf_vector_rescale_native(const uint32 input[3], sint32 scale, uint32 output[3]);
sint32 sf_vector_rescale_guest_native(uint32 input, sint32 scale, uint32 output[3]);
sint32 sub_8009498C(uint32 direction, uint32 output);
sint32 sf_plane_aligned_matrix_native(const sint32 direction[4], uint32 output);
sint32 sub_8006FED0(uint32 actor);
sint32 sf_actor_list_request_native(const uint32 request[5], uint32 head);
sint32 sub_80073CD8(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sub_80073D30(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sf_paired_motion_native(uint32 actor, uint32 other, uint32 relative[4], uint32 velocity[4]);
sint32 sf_actor_axis_offsets_native(uint32 actor, uint32 properties, uint32 first[4], uint32 second[4]);
sint32 sf_contact_projection_native(const uint32 input[4], uint32 residual[4], uint32 direction[3], sint32 *length, uint32 contacts, sint32 *count);
uint32 sf_contact_vector_projection_native(const uint32 input[3], uint32 contacts, sint32 count, const uint32 axis[3], uint32 output[3], sint32 *length);
sint32 sf_contact_magnitude_native(uint32 descriptor, sint32 *magnitude);
sint32 sf_contact_resistance_native(uint32 input, sint32 amount, uint32 output[3]);
uint32 sf_contact_separation_native(uint32 properties, uint32 contacts, sint32 count, uint32 response[3]);
sint32 sf_motion_accumulate_native(uint32 actor, const uint32 response[3]);
sint32 sub_800734E4(sint32 actor, sint32 other, uint32 properties, sint32 contacts, sint32 count, uint32 hysteresis);
uint32 sub_80015364(uint32 event, uint32 mode, sint32 first, sint32 second, sint32 fifth, sint32 sixth, sint32 seventh, sint32 eighth);
sint32 sub_80074D54(uint32 request, uint32 params, uint32 output);

// bounded private collision spans; implementations follow at final integration
void sf_swept_bounds_native(const uint32 center[3], sint32 radius, sint32 lower_y, sint32 upper_y, const uint32 velocity[3], sint32 horizontal_step, sint32 vertical_step, uint32 lower[3], uint32 upper[3]);
uint8 sf_contact_query_native(const uint32 center[3], sint32 radius, const uint32 velocity[3], uint32 polygon, sint32 motion_limit, sint32 tolerance, sint32 projection_radius, sint32 separation_limit, uint32 correction[3]);
void sf_vector_metric_native(const uint32 vector[3], uint32 *metric);
sint32 sub_80096A90(uint32 actor, uint32 state, sint32 maximum, uint32 contacts, uint32 output_count);
uint32 sub_80097F98(uint32 actor);
sint32 sub_80097ED8(uint32 polygon, uint32 output);

typedef struct SF_NATIVE_CONTACT
{
    const uint32 *center;
    const uint32 *velocity;
    sint32 radius, separation_limit, tolerance, projection_radius, motion_limit;
    uint32 polygon;
    uint8 valid;
    uint32 distance, amount;
    uint32 intersection[3];
    uint32 correction[3];
    uint32 response[3];
    uint32 residual[3];
} SF_NATIVE_CONTACT;

sint32 sf_contact_plane_native(SF_NATIVE_CONTACT *query);
sint32 sf_contact_finish_native(SF_NATIVE_CONTACT *query);
sint32 sf_collision_polygon_point_native(const uint32 point[3], uint32 polygon, sint32 radius);
uint8 sf_contact_response_native(const uint32 center[3], sint32 radius, const uint32 velocity[3], uint32 polygon, sint32 motion_limit, sint32 tolerance, sint32 projection_radius, sint32 separation_limit, sint32 *distance, uint32 response[3], uint32 residual[3]);

/* src/batch_157.c */
uint32 sub_800BED24(uint32 header, uint32 source, uint32 bytes);

uint32 sub_800F5204(uint32 data, sint16 bank);

uint32 sub_800F7494(sint16 sequence);
void sub_800F2750(sint16 sequence);
void sub_800F2774(sint16 sequence);
void sub_800F7E54(void);
void sub_800FDB94(uint16 bank);
void sub_800F29E4(void);

/* src/batch_158.c */
void sub_800BF814(void);

void sub_800F5994(void);

/* src/batch_159.c */
void sub_800BFBFC(void);

void sf_audio_mix_native(sint16 volume, sint16 pan, sint16 *left, sint16 *right, sint16 bus);
uint32 sub_800F79B4(uint32 bank_program, uint32 note_fine, uint32 left, uint32 right);
sint32 sub_800FED54(uint32 voice, sint32 bank_program, sint16 note);
uint32 sub_800F5914(sint16 sequence, sint8 mode, sint16 repeats);
uint32 sub_800F7A94(sint16 sequence, uint16 left, uint16 right);
uint32 sub_800F8794(uint16 voice, sint16 bank, sint16 program, sint16 note, sint16 left, sint16 right);
uint32 sub_800F903C(uint16 voice);

/* src/batch_160.c */
sint32 sub_800C03CC(sint32 identity, sint16 index, sint16 volume, sint16 pan);
sint32 sub_800C0440(uint32 bank, sint16 index, sint16 volume, sint16 pan);

/* src/batch_161.c */
sint32 sub_800C06EC(uint32 resource, sint16 track, sint16 volume, sint16 pan, sint16 group, sint32 repeat, sint32 mode, uint32 state);
sint32 sub_800C0760(uint32 identity, sint16 track, sint16 volume, sint16 pan, sint16 group, sint32 repeat, sint32 mode);
sint32 sub_800C0808(uint32 identity, sint16 track, sint16 volume, sint16 pan, sint16 group, sint32 repeat, sint32 mode, uint32 state);
uint32 sub_800C30AC(uint32 identity);

/* src/batch_162.c */
sint32 sub_800C0A14(sint32 identity, sint16 index, sint16 volume, sint16 pan);

uint32 sub_800F2C24(sint16 sequence, sint16 track);
uint32 sub_800F58E8(sint16 sequence, sint16 track);
uint32 sub_800F5B18(sint16 sequence, sint16 track);

/* src/batch_163.c */
void sub_800C0EB0(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode);

/* src/batch_164.c */
void sub_800C18E8(sint32 identity, sint16 index, sint16 target, sint16 duration, sint16 mode);
void sub_800C1964(uint32 bank, sint16 index, sint16 target, sint16 duration, sint16 mode);
sint32 sub_800C1A98(sint32 identity, sint16 index, sint16 field);
sint32 sub_800C1AF8(uint32 bank, sint16 index, sint16 field);

void sf_voice_mix_native(uint32 resource, sint16 program, sint16 tone, sint16 left, sint16 right, sint16 *output_left, sint16 *output_right);

/* src/batch_165.c */
sint32 sub_800C3754(sint16 direction, sint16 current, sint16 target);

sint32 sub_800F8864(sint16 voice, sint16 bank, sint16 program, sint16 original_note, sint32 unused, uint16 note, uint16 fine);

/* src/batch_166.c */
void sub_800C214C(sint32 identity, sint16 index, sint16 target, sint16 direction, sint16 steps);
void sub_800C21C8(uint32 bank, sint16 index, sint16 target, sint16 direction, sint16 steps);
void sub_800C2694(sint32 identity, sint16 index, sint16 target, sint16 duration, sint16 mode);
void sub_800C2710(uint32 bank, sint16 index, sint16 target, sint16 duration, sint16 mode);

/* src/batch_167.c */
sint32 sub_800C2844(sint32 identity, sint16 index, sint16 field);
sint32 sub_800C28A4(uint32 bank, sint16 index, sint16 field);

/* src/batch_168.c */
sint32 sub_800C2DB4(sint32 duration);

uint32 sub_800FDB74(void);

/* src/batch_169.c */
sint32 sub_800C37C4(sint16 angle, sint16 delta);

/* src/batch_170.c */
sint32 sub_800C3ADC(void);
sint32 sub_800C60CC(void);
sint32 sub_800C60D8(void);

/* src/batch_171.c */
uint32 sub_800C4910(void);

/* src/batch_172.c */
sint32 sub_800C7AA4(uint32 owner, uint32 object);
sint32 sub_800C7AD8(uint32 owner, uint32 object);

void sf_display_dimensions_native(uint16 *width, uint16 *height);

/* src/batch_173.c */
sint32 sub_800C7FB0(uint32 packet, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour0, uint32 colour1, uint32 colour2, uint32 colour3, uint32 texture, uint32 blend);

sint32 sf_view_matrix_native(uint32 view, const sint16 rotation[9], const uint32 translation[3]);

/* src/batch_174.c */
sint32 sub_800C8E28(uint32 view, uint32 matrix);

sint32 sf_tangent_native(sint32 angle, sint32 *tangent);

/* src/batch_175.c */
sint32 sub_80027DA4(void);
sint32 sub_800DC6E0(uint32 model, uint32 reference);
sint32 sub_800DC708(uint32 model, uint32 reference);
uint32 sub_80149300(void);

sint32 sf_projection_scale_native(sint32 angle, sint32 *scale);

void sf_camera_matrix_native(uint32 model, uint32 matrix[8]);
void sf_transform_matrix_native_guest(uint32 position, const uint32 matrix[8], uint32 output);

/* src/batch_176.c */
uint32 sub_800CB664(uint32 object, sint32 identity, uint8 flags);

/* src/batch_177.c */
uint32 sub_800CB948(uint32 object, sint32 identity, uint32 flags, uint32 channel);
uint32 sub_800CB96C(uint32 object, sint32 identity, uint32 flags);

/* src/batch_178.c */
sint32 sub_800CC878(uint32 object);
sint32 sub_800CC8C0(uint32 object);
uint32 sub_800CC908(uint32 object, uint32 coordinates, sint32 count);

void sub_800CDAF0(uint32 view);

/* src/batch_179.c */
void sub_800DE784(uint32 head);

sint32 sf_facing_quad_native(const uint32 position[3], uint32 axis, const uint32 normal[3], uint32 texture, sint32 mode);

/* src/batch_180.c */
uint32 sub_800CD588(uint32 object);

uint32 sub_800CDB80(void);
uint32 sub_800CDE04(uint32 first, uint32 second);

void sub_800CDD04(uint32 object);
uint32 sf_region_at_native(const uint32 position[3]);
void sf_region_colour_accumulate_native(uint32 colours, const sint16 coordinates[3], uint32 totals[4]);

/* src/batch_181.c */
uint32 sub_800CFA70(uint32 object, uint32 animation, sint32 steps);

uint32 sub_800D0E94(uint32 angle, uint32 target);
void sub_800D37FC(uint32 matrix, uint32 base_matrix);
void sub_800D3C6C(uint32 matrix);
uint32 sub_800D3B8C(uint32 packed_color, uint32 packed_xy, sint32 depth, uint32 falloff, sint32 intensity, sint32 threshold, uint32 light_mask, uint32 channel_mask);
void sf_scene_reject_polygon(uint32 scratch);
uint32 sf_polygon_checked_add(uint32 left, uint32 right, uint32 site);
uint32 sf_polygon_midpoint_xy(uint32 first, uint32 second);
uint32 sf_polygon_midpoint_uv(uint32 first, uint32 second);
uint32 sf_polygon_midpoint_rgb(uint32 first, uint32 second);

/* src/batch_182.c */
sint32 sub_800D777C(void);
sint32 sub_800D7A6C(sint32 mode);

uint32 sub_800E8934(uint16 width, uint16 height, uint16 flags, uint16 dither, uint16 rgb24);

/* src/batch_183.c */
uint32 sub_800D8548(uint32 slot, uint32 output);
uint32 sub_800D86A4(void);

/* src/batch_184.c */
uint32 sub_800D8A70(sint16 samples);

/* src/batch_185.c */
sint32 sub_800D90CC(uint32 object);

/* src/batch_186.c */
sint32 sub_800D9374(sint32 value, uint32 output);
sint32 sub_800D93A4(sint32 value, uint32 output);
sint32 sub_800D93D4(sint32 y, sint32 x, uint32 output);
sint32 sub_800D9404(sint32 angle, uint32 output);
sint32 sub_800D9434(sint32 angle, uint32 output);

uint32 sub_800D990C(uint32 vector, sint32 scale, uint32 output);

/* src/batch_187.c */
sint32 sub_800D99C8(uint32 vector, sint32 scale, uint32 output);
sint32 sub_800D9AD0(uint32 vector, sint32 scale, uint32 output);
sint32 sf_vector_clamp_native(const uint32 input[4], sint32 limit, uint32 output[4]);

/* src/batch_188.c */
sint32 sub_800D9C90(uint32 input, uint32 output);
sint32 sub_800D9E64(uint32 input, uint32 output);

void sf_apply_transpose_matrix_lv_guest_native(uint32 matrix, uint32 vector, uint32 output[3]);

/* src/batch_189.c */
sint32 sub_800D9EA8(uint32 matrix, uint32 reference, uint32 output, uint32 vector);
sint32 sub_800D9F5C(uint32 matrix, uint32 reference, uint32 output, uint32 vector);
sint32 sub_800DA004(uint32 vector, uint32 matrix, uint32 output);

/* src/batch_190.c */
sint32 sub_800DA108(uint32 vector, uint32 output);
sint32 sub_800DA1C0(uint32 vector, uint32 output);
sint32 sub_800DA214(uint32 vector, uint32 output);
sint32 sub_800DA278(uint32 vector, uint32 output);
sint32 sub_800DA2CC(uint32 vector, uint32 output);

void sf_inverse_matrix_guest_native(uint32 matrix, MATRIX *output);
sint32 sf_inverse_matrix_native(const MATRIX *input, MATRIX *output);
void sf_rotate_matrix_native(const MATRIX *matrix, uint32 point[3]);

/* src/batch_191.c */
sint32 sub_800DA330(uint32 input, uint32 output);

uint32 sf_scalar_reduction_shift(sint32 value);
sint32 sf_solve_three_rows_native_guest(const uint32 matrix[12], uint32 output);

sint32 sf_six_word_coefficients_native_guest(const uint32 input[6], uint32 output);

/* src/batch_192.c */
sint32 sub_800DBED8(uint32 object, uint32 angles);
sint32 sub_800DBF74(uint32 object, uint32 angles);

sint32 sf_relative_rotation_guest_native(uint32 first, uint32 second, MATRIX *output);
sint32 sf_relative_transform_local_native(const uint32 first[9], uint32 second, MATRIX *output);

/* src/batch_193.c */
sint32 sub_800DC610(uint32 object);
sint32 sub_800DC978(uint32 object, uint32 position);
sint32 sub_800DCA6C(uint32 object, uint32 position);

sint32 sf_relative_transform_guest_native(uint32 first, uint32 second, MATRIX *output);
sint32 sf_transform_position_guest_native(uint32 position, uint32 first, uint32 second, uint32 output[3]);
sint32 sf_transform_position_native(uint32 first, uint32 second, const uint32 position[3], uint32 output[3]);

/* src/batch_194.c */
sint32 sub_800DCACC(uint32 first, uint32 second, uint32 output);

sint32 sf_transform_direction_guest_native(uint32 vector, uint32 first, uint32 second, uint32 output[3]);
sint32 sf_transform_direction_native(uint32 first, uint32 second, const uint32 vector[3], uint32 output[3]);
sint32 sf_local_transform_set_position_native(uint32 transform[9], uint32 reference, const uint32 position[3]);
sint32 sf_local_transform_set_direction_native(uint32 transform[9], uint32 reference, const uint32 direction[3], sint32 twist);
sint32 sf_local_model_rotation_native(uint32 transform[9], uint32 reference, const uint16 rotation[9]);
sint32 sf_transform_position_local_native(const uint32 transform[9], const uint32 position[3], uint32 output[3]);

/* src/batch_195.c */
sint32 sub_800DCC6C(uint32 object, uint32 reference, uint32 input);
sint32 sub_800DCD38(uint32 object, uint32 reference, uint32 input);
sint32 sub_800DCE10(uint32 object, uint32 reference, uint32 input);

sint32 sf_model_direction_basis_native(uint32 model, uint32 reference, const sint32 forward[3], const sint32 right[3], uint32 twist);

/* src/batch_197.c */
sint32 sf_model_direction_up_native(uint32 model, uint32 reference, const uint32 direction[3], uint32 upper_axis, uint32 twist);
sint32 sub_800DD290(uint32 model, uint32 reference, uint32 direction, uint32 upper_axis, uint32 twist);
sint32 sub_800DD018(uint32 model, uint32 target, uint32 upper_axis, uint32 twist);

/* src/batch_198.c */
sint32 sub_800DD508(uint32 model, uint32 reference, uint32 point, uint32 upper_axis, uint32 twist);

/* src/batch_199.c */
sint32 sub_800DD5BC(uint32 matrix, uint32 scale);
sint32 sub_800DD9A8(uint32 pair, uint32 first, uint32 second, uint32 output);
sint32 sub_800DDA48(uint32 pair, uint32 first, uint32 second, uint32 output);
sint32 sub_800DDAE8(uint32 pair, uint32 first, uint32 second, uint32 output);

/* src/batch_200.c */
sint32 sub_800DDD88(uint32 object, uint32 coordinates);

/* src/batch_201.c */
sint32 sub_800DE058(uint32 object);

/* src/batch_202.c */
sint32 sub_800E03F8(uint32 point, uint32 line, uint32 output);

void sf_vector_fit_native(const uint32 input[3], sint32 output[3]);
void sf_vector_fit_guest_native(uint32 input, sint32 output[3]);

/* src/batch_203.c */
sint32 sub_800E055C(uint32 point, uint32 plane, uint32 output);
sint32 sub_800E060C(uint32 point, uint32 origin, uint32 normal, uint32 output);
sint32 sub_800E06B8(uint32 point, uint32 plane, uint32 output);
sint32 sub_800E0798(uint32 vector, uint32 normal, uint32 output);
sint32 sub_800E0890(uint32 vector, uint32 normal, uint32 output);

/* src/batch_204.c */
sint32 sub_800E0C54(uint32 vector, uint32 output);
sint32 sub_800E0D54(uint32 vector, uint32 output);
sint32 sub_800E0D90(uint32 vector, uint32 output);
sint32 sub_800E0DD0(uint32 vector, uint32 output);
sint32 sub_800E0E0C(uint32 vector, uint32 output);
sint32 sub_800E0E4C(uint32 vector, uint32 output);

/* src/batch_205.c */
sint32 sub_800E0F90(uint32 vector, uint32 output);

/* src/batch_206.c */
sint32 sub_800E130C(sint32 current, sint32 target, sint32 rate, uint32 mode, uint32 step, uint32 remaining);
sint32 sub_800E13B8(uint32 current, uint32 target, uint32 rate, uint32 mode, uint32 step, uint32 remaining);
sint32 sub_800E154C(uint32 vector, uint32 axis, uint32 parallel, uint32 perpendicular);
sint32 sub_800E1708(uint32 vector, uint32 axis, uint32 parallel);

/* src/batch_207.c */
sint32 sub_800E17C0(uint32 vector, uint32 axis, uint32 output);
sint32 sub_800E18B4(uint32 first, uint32 second, uint32 output);
sint32 sub_800E19F0(uint32 vector, uint32 axis, uint32 output);

/* src/batch_208.c */
sint32 sub_800E1B60(uint32 vector, uint32 output);
sint32 sub_800E1D18(uint32 polygon);
sint32 sub_800E1D6C(uint32 polygon);

/* src/batch_209.c */
sint32 sub_800E2310(uint32 vector, uint32 matrix, uint32 output);
sint32 sub_800E2360(uint32 input, uint32 matrix, uint32 output);
sint32 sub_800E247C(uint32 input, uint32 matrix, uint32 output);
sint32 sub_800E2528(uint32 input, uint32 matrix, uint32 output);
void sf_transform_segment_guest_matrix_native(uint32 segment[8], uint32 matrix);
void sf_transform_segment_matrix_native(uint32 segment[8], const MATRIX *matrix);
sint32 sub_800E23EC(uint32 input, uint32 matrix, uint32 output);
sint32 sub_800E2508(uint32 input, uint32 matrix, uint32 output);
sint32 sub_800E25B4(uint32 input, uint32 matrix, uint32 output);

/* src/batch_210.c */
sint32 sub_800E25D4(uint32 first, uint32 second, sint32 margin, uint32 output);
sint32 sub_800E267C(uint32 first, uint32 second, sint32 margin, uint32 output);
sint32 sub_800E26F4(uint32 point, uint32 bounds, sint32 margin, uint32 output);
sint32 sub_800E279C(uint32 point, uint32 bounds, sint32 margin, uint32 output);

sint32 sub_800E29B0(uint32 bounds, uint32 output, uint32 matrix);

/* src/batch_211.c */
void sub_800E3EC4(void);

/* src/batch_212.c */
sint32 sub_800E35F4(uint32 input, uint32 bounds, sint32 margin, uint32 output);

/* src/batch_213.c */
uint32 sub_800E5D8C(uint32 packet, uint32 texture_window);
uint32 sub_800E5E44(uint32 packet, uint32 offset);

/* src/batch_214.c */
void sub_800E9170(uint32 matrix);
void sub_800EB744(uint32 matrix);
void sub_800EB774(uint32 matrix);

/* src/batch_215.c */
void sub_800E919C(uint32 matrix);
void sub_800E9230(uint32 matrix);
void sub_800E9D64(void);

/* src/batch_216.c */
uint32 sub_800FA314(void);

void sf_bind_audio_vm(void);
uint32 sub_800F7974(uint32 bank_program, uint32 note_volume);
uint32 sub_800F6AC4(sint16 sequence, sint16 separation);

/* src/batch_217.c */
uint32 sub_800FB854(sint16 bank, sint16 program, uint16 note);

uint32 sub_800FA7E4(sint32 mode, uint32 voices, uint32 low_register, uint32 high_register);

/* src/batch_218.c */
uint32 sub_800FC2B4(uint32 voice);

/* src/batch_219.c */
uint32 sub_800FA7B4(sint32 mode, uint32 voices);
uint32 sub_800FAAA4(sint32 mode, uint32 voices);

/* src/batch_220.c */
sint32 sub_800FDFC8(uint32 header, sint16 bank, uint32 spu_base);

/* src/batch_221.c */
uint32 sub_80102754(uint32 buffer0, uint32 size0, uint32 buffer1, uint32 size1);
uint32 sub_80102764(void);
uint32 sub_80102774(void);
uint32 sub_80102784(uint32 type, uint32 destination);

/* src/batch_222.c */
uint32 sub_80102670(void);
uint32 sub_80102710(void);

/* src/batch_223.c */
uint32 sub_80102470(uint32 type, uint32 destination, uint32 unused0, uint32 unused1);
uint32 sub_80102500(uint32 buffer0, uint32 size0, uint32 buffer1, uint32 size1);
uint32 sub_80102590(void);
uint32 sub_801025C0(void);

void sub_80016A58(void);
void sub_80018008(void);
void sub_80017FE4(uint32 value);
sint32 sub_80016AE0(sint32 origin, uint32 duration);
uint32 sub_80016AFC(void);

/* src/batch_224.c */
sint32 sub_80015CD0(void);
sint32 sub_80015CE0(void);
void sub_80017FF0(uint32 value);

sint32 sub_80014CF0(void);
sint32 sub_80014D24(uint32 level);
sint32 sub_80016184(sint8 mode);
uint32 sub_80016160(void);
sint32 sub_8001625C(void);
sint32 sub_800D85BC(sint32 mode, uint32 first, uint32 second);
sint32 sub_8006BF1C(void);
sint32 sub_8006B868(void);
void sub_80016020(uint32 mode);
sint32 sub_80084698(sint32 mode);
void sub_80015E80(uint32 mode, sint32 push);
void sub_80082EC0(void);
void sub_80016094(void);

/* src/batch_225.c */
void sub_800160F4(uint32 mode);
void sub_80016220(void);

sint32 sub_80016A14(sint32 identity);
void sub_80016F88(void);
sint32 sub_800EC124(sint32 x, sint32 z);

/* src/batch_226.c */
sint32 sub_80016CEC(uint32 position, uint32 angle);

sint32 sub_80017244(sint32 name, sint32 output);
sint32 sub_80017270(sint32 name, uint32 output);
sint32 sub_800DFD64(sint32 archive, sint32 name, uint32 output);
sint32 sub_80017778(void);
void sub_80017904(void);
sint32 sub_80017844(void);
void sub_80017890(void);
void sub_8003558C(sint8 enabled);
sint32 sub_8006C7CC(void);
uint32 sub_8003B030(void);

/* src/batch_227.c */
sint32 sub_800177A8(uint32 owner);
sint32 sub_8001793C(void);

uint32 sub_80017DD4(void);
uint32 sub_80017E18(void);
uint32 sub_80017EA4(void);
sint32 sub_80085D04(uint32 text, sint32 index);
uint32 sub_800861AC(uint16 item, uint8 enabled);
uint32 sub_80016834(uint32 callback, sint32 ticks, uint32 subject, uint32 previous_result);

/* src/batch_228.c */
void sub_80017E60(void);

sint32 sub_80018964(sint32 owner, sint32 source);
sint32 sub_80018A70(sint32 mode, uint32 owner, sint32 property, sint32 settings);
uint32 sub_80018BCC(uint32 mode, uint32 source, sint32 unused, uint32 format, uint32 output);
sint32 sub_80018CFC(uint32 source, sint32 unused, uint32 format, uint32 output);
uint32 sub_80018EF4(uint32 owner, uint32 settings);
uint32 sub_800193EC(uint32 owner, uint32 settings);
sint32 sub_80018C0C(sint32 mode, sint32 source, sint32 related, sint32 format, sint32 output);
sint32 sub_80018C6C(sint32 mode, sint32 owner, sint32 settings);

sint32 sub_80018E78(sint32 owner, uint32 output);
sint32 sub_80018F3C(sint32 owner, uint32 output);
sint32 sub_80018D68(uint32 source, uint32 related, uint32 format, sint32 output);
sint32 sub_80018FB8(uint32 owner, sint32 output);
sint32 sub_8001902C(uint32 owner, sint32 output);
sint32 sub_800191F0(uint32 owner, sint32 output);
uint32 sub_80019550(uint32 owner, uint32 output);
uint32 sub_80019580(uint32 owner, uint32 output);
sint32 sub_800195D8(uint32 owner, uint32 output);

sint32 sub_800196E4(uint32 owner, uint32 axis);

void sf_apply_transpose_matrix_lv_native_guest(const uint32 matrix[8], uint32 input, uint32 output);

sint32 sub_80019630(sint32 angle, uint32 output);
sint32 sub_800196AC(sint32 angle, sint32 reference, uint32 output);
sint32 sf_remainder_native(sint32 value, sint32 period, sint32 *output);

sint32 sub_800E0C00(uint32 vector, uint32 output);
sint32 sub_800C6D4C(sint32 left, sint32 right);
void sf_vector_planar_fixed_length_guest_native(uint32 vector, sint32 *length);
void sf_vector_fixed_pitch_native_guest(const uint32 vector[3], uint32 output);
uint32 sf_vector_fixed_pitch_native(const uint32 vector[3]);
void sf_apply_transpose_matrix_lv_to_native(const uint32 matrix[8], uint32 input, uint32 output[3]);

sint32 sub_80019768(sint32 mode, uint32 source, sint32 property, uint32 output);
sint32 sub_8001987C(sint32 mode, uint32 source, sint8 writable, uint32 output);
sint32 sub_800198CC(sint32 mode, uint32 source, sint8 writable, uint32 output);

sint32 sub_80019A3C(uint32 owner, uint32 input, sint8 vector_mode);
sint32 sub_800D94C8(uint32 input, uint32 output);

sint32 sub_80019F24(sint32 context);
sint32 sub_8001A0A4(sint32 record);
sint32 sub_800C6E48(uint32 destination, uint32 source, sint32 size);

sint32 sub_8001A7AC(uint32 state);
sint32 sub_8001A924(uint32 state);
sint32 sub_8001ABE4(uint32 state);

sint32 sf_scalar_integrator_native(uint32 state[9]);

sint32 sub_8001AF64(void);
sint32 sub_8001B040(void);
sint32 sub_8001B120(uint32 context);
sint32 sub_800DBBD4(uint32 first, uint32 second, uint32 output);
sint32 sub_800DC40C(uint32 matrix, uint32 reference, sint32 input);
sint32 sub_80019954(sint32 context);
uint32 sf_camera_event_gate_coordinates_native(uint8 *enabled, uint32 kind, const uint32 coordinates[4], uint32 payload);
uint32 sf_camera_vectors_store_native(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, const uint32 first[4], const uint32 second[4], uint8 flag);
sint32 sf_camera_mode_record_native(sint32 kind, uint32 subtype, uint32 entity, uint32 other, const uint32 first[4], const uint32 second[4], uint32 payload, uint8 enabled, uint8 flag);
uint32 sf_camera_event_gate_native(uint8 *enabled, uint32 kind, uint32 coordinates, uint32 payload);

/* src/batch_230.c */
sint32 sub_8001D4DC(uint8 flag);

uint32 sf_motion_setup_callback_native(uint32 callback, uint32 object);
sint32 sf_motion_object_create_native(uint32 object, uint32 model, const uint32 position[4], const uint32 angles[4], sint32 projection, uint32 ordering, uint8 layer, uint32 distance, uint32 descriptor, uint32 defaults, uint8 register_object, uint8 visible);

uint32 sub_80020224(uint8 enabled);

sint32 sf_transform_allocate_native(uint32 *output);
uint32 sub_800224AC(uint32 entity);

/* src/batch_231.c */
sint32 sub_80022418(uint32 entity, sint32 scale, uint8 enabled);

/* src/batch_232.c */
sint32 sub_80022674(sint32 amount, uint32 vector, sint32 mode, uint32 normal, uint32 output);

sint32 sf_init_player_native(uint32 actor, uint32 *model);
sint32 sf_actor_text_native(uint16 identity, const char *text, uint32 lifetime, uint32 packets);

uint32 sub_80024190(uint8 enabled);
uint32 sf_visibility_callback_native(uint32 callback, uint8 enabled);

sint32 sf_transform_quad_native(uint32 transform, uint32 texture, const uint32 vector[3]);

uint32 sf_axis_limits_native(uint32 actor, sint32 radius, sint32 alternate, const uint32 offset[3], uint32 point, uint32 axis, uint8 *first, uint8 *second, uint32 correction[3]);

uint32 sf_actor_target_from_position_native(uint32 actor, uint32 position, const uint32 target[3], uint32 payload);

sint32 sub_80027584(uint32 actor, uint32 target, sint32 reach, sint32 jitter, uint32 point);
sint32 sf_ballistic_vector_native(const uint32 first[3], const uint32 second[3], sint32 reach, sint32 limit, uint32 output[3]);
sint32 sf_ballistic_target_native(uint32 first, const uint32 second[3], sint32 reach, sint32 limit, uint32 output);
void sf_actor_reset_native(uint32 actor, const uint32 request[2]);

/* src/batch_234.c */
uint32 sub_800246C0(uint32 entity, uint32 kind);

/* src/batch_235.c */
uint32 sub_80024C40(sint16 identity, uint32 kind);
uint32 sub_80024CD8(sint16 identity, uint32 event, uint32 variant);

/* src/batch_236.c */
sint32 sub_80024E84(sint16 identity);

/* src/batch_237.c */
uint32 sub_80024F94(sint16 identity, uint32 event);
uint32 sub_80024FFC(uint32 actor, uint32 object, uint32 payload, sint32 identity);

sint32 sub_8008CDE4(sint32 identity);

uint32 sub_80025204(sint32 actor, sint32 event);

void sf_profile_counts_native(uint32 profile, uint32 *available, uint32 *reserve);
uint32 sf_camera_profile_value_native(void);
void sf_actor_pair_callback_native(uint32 callback, sint16 identity, uint32 mode);

/* src/batch_238.c */
sint32 sub_80026608(sint16 identity);

void sf_vector_integer_pitch_native(const uint32 vector[3], sint32 *pitch);
sint32 sf_camera_angle_adjust_native(uint32 angles[4]);

typedef struct
{
    const uint32 *origin;
    const uint32 *vector;
    uint32 actor;
    uint32 excluded;
    sint32 length;
    uint32 status;
    uint32 point;
    uint32 normal;
    uint32 metadata;
    uint32 collection_status;
    uint32 collection;
} SF_TARGET_RAY;

uint8 sf_target_direction_ray_native(const SF_TARGET_RAY *request);
uint8 sf_target_angle_ray_native(const SF_TARGET_RAY *request);
sint32 sf_sprite_position_native(uint32 sprite, uint16 position[2]);
sint32 sf_controller_vector_guest_native(uint32 movement, sint32 direction[3], uint8 mode);
sint32 sf_controller_vector_native(sint32 movement[3], sint32 direction[3], uint8 mode);
sint32 sf_actor_motion_mode_native(uint32 actor, const sint32 direction[4], sint32 mode);

void sf_vector_integer_pitch_guest_native(uint32 vector, sint32 *pitch);

void sf_model_event_callback_native(uint32 callback, sint16 identity, uint8 frame, uint32 index);

/* src/batch_239.c */
uint32 sub_80028B20(sint32 identity, uint32 kind_output, uint32 data_output);

/* src/batch_240.c */
uint32 sub_80028B98(sint32 identity, sint32 animation, sint32 target);

uint32 sf_action_condition_native(uint32 actor, uint32 data, uint8 selector, sint32 parameter);

/* src/batch_241.c */
uint32 sub_8002A254(void);

/* src/batch_242.c */
uint32 sub_8002A438(uint32 actor);

/* src/batch_244.c */
void sub_8002B820(uint32 event_address);

void sub_8002D58C(uint32 event);
uint32 sf_actor_identity_callback_native(uint32 callback, sint16 identity);
void sf_trigger_payload_callback_native(uint32 callback, uint32 payload, uint32 enabled);
uint32 sf_explosion_native(sint32 identity, const uint32 position[3], uint8 enabled);
uint32 sf_persistent_explosion_native(sint32 identity, const uint32 position[3], uint8 enabled);
uint32 sf_area_damage_native(sint16 identity, const uint32 position[3], uint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 cause, uint8 enabled);
void sub_8002E6F4(uint32 entity, sint16 type, sint32 source);
sint32 sub_8002A404(uint32 object);
uint32 sub_800489F8(sint32 actor);

/* src/batch_245.c */
void sub_8002DEB8(uint32 actor, sint16 type, sint32 source, uint32 dispose);

void sf_actor_random_impulse_native(uint32 actor, sint16 type, sint32 source, uint8 *dispose);
void sub_8002EB38(uint32 event_address);

typedef struct SF_TEXTURE_RESOURCE
{
    uint32 data;
    uint32 mode;
    PSX_RECT pixels;
    uint32 pixel_data;
    PSX_RECT palette;
    uint32 palette_data;
    uint32 extra;
    uint8 state;
    uint8 uploaded;
} SF_TEXTURE_RESOURCE;

uint32 sf_texture_find_native(uint32 archive, uint32 name, SF_TEXTURE_RESOURCE *output);
uint32 sf_texture_find_data_native(uint32 data, uint32 name, SF_TEXTURE_RESOURCE *output);
sint32 sf_texture_find_data_guest(uint32 data, uint32 name, uint32 output);
sint32 sf_texture_decode_native(uint32 data, SF_TEXTURE_RESOURCE *output);
uint32 sf_interface_textures_data_native(uint32 archive_data);
sint32 sf_texture_groups_data_native(uint32 archive_data, sint16 count, uint32 groups);
sint32 sf_texture_pair_data_native(uint32 archive_data);
sint32 sf_texture_upload_native(SF_TEXTURE_RESOURCE *texture);
sint32 sf_sprite_texture_native(const SF_TEXTURE_RESOURCE *texture, uint32 sprite, sint32 x, sint32 y, uint32 width, uint16 height);
void sf_interface_palette_native(const SF_TEXTURE_RESOURCE *texture);
void sf_delayed_callback_native(uint32 callback);
sint32 sub_80146DE8(uint8 enabled, sint32 progress);
sint32 sf_sprintf_one_signed_native(char *output, uint32 format, sint32 argument);
void sf_actor_motion_buffers_native(uint32 actor, const uint32 *request, const uint32 position[3], const uint32 direction[3]);
uint32 sf_player_actor_relocate_native(uint32 actor, const uint32 position[3], const uint32 direction[3], uint32 payload);
void sf_actor_motion_request4_native(uint32 actor, const uint32 request[4]);
void sf_actor_reposition_native(uint32 actor, const uint32 position[3], const uint32 direction[3], uint32 payload);
void sf_actor_reposition_guest_native(uint32 actor, uint32 position, const uint32 direction[3], uint32 payload);
void sf_sound_request_callback_native(uint32 callback, uint32 request);
uint8 sf_sound_script_predicate_native(uint32 predicate, uint32 request);
void sub_800C2234(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode);
sint32 sf_sound_pitch_restore_native(uint32 resource, sint16 index, sint32 previous_result);
uint32 sf_file_load_native(uint32 filename, uint32 *output, sint32 limit);
sint32 sf_archive_open_native(uint32 filename, sint32 mode, uint32 *output);
sint32 sf_archive_load_native(uint32 descriptor, uint32 *output, uint32 supplied, uint32 capacity);
sint32 sf_archive_open_text_native(const char *filename, sint32 mode, uint32 *output);
sint32 sf_archive_close_native(uint32 *archive);
sint32 sf_archive_header_load_native(uint32 filename, uint32 *output);
sint32 sf_terrain_page_relocate_native(sint32 terrain);
sint32 sf_terrain_pages_native(uint32 identity, uint32 descriptor, uint32 records[4]);
sint32 sub_80081A30(sint32 terrain, uint8 immediate);
sint32 sf_actor_pose_initialize_native(uint32 actor, uint32 mode);
sint32 sf_animation_request_native(uint32 output, const uint32 request[15], uint32 actor);
sint32 sf_animation_insert_native(uint32 node, sint32 ordinal, uint32 *head);
uint32 sf_actor_matrix_setup_native(uint32 actor, uint32 matrix[8], uint8 properties);
uint32 sf_text_chain_handles_native(uint8 window, sint32 count, uint32 strings, uint32 lifetime, uint32 packets, uint16 *handles);
sint32 sf_archive_file_request_text_native(const char *name, uint32 destination, uint32 capacity, uint32 payload, uint32 callback);
sint32 sf_fog_load_text_native(const char *filename);
void sf_sound_bank_load_text_native(const char *filename, sint32 bank);
sint32 sf_periodic_callback_native(uint32 callback, uint32 interval, uint32 *output);
sint32 sf_archive_entry_native(uint32 archive, sint32 index, uint32 *output);
sint32 sf_archive_name_native(uint32 archive, sint32 index, uint32 *output);

typedef struct
{
    uint32 (*sub_80146A78)(uint32 identity, uint32 pending);
    uint32 (*sub_80146B58)(uint32 pending);
    uint32 (*sub_80146CCC)(uint32 blocked);
    uint32 (*sub_80146FF8)(uint32 current, uint32 previous);
    uint32 (*sub_801470B0)(sint32 linked_index, sint32 current_index);
} SF_MUSEUM2_BATCH_251;

extern const SF_MUSEUM2_BATCH_251 sf_museum2_batch_251;

typedef struct
{
    uint32 (*sub_80147144)(sint32 identity);
} SF_MUSEUM2_BATCH_252;

extern const SF_MUSEUM2_BATCH_252 sf_museum2_batch_252;

typedef struct
{
    uint32 (*sub_801469F0)(uint32 event, uint32 context);
    uint32 (*sub_80146A00)(sint32 object_index, uint32 objects);
    uint32 (*sub_80146D1C)(void);
    uint32 (*sub_80146D24)(uint32 pending);
    uint32 (*sub_80146D54)(uint32 identity);
    uint32 (*sub_80146D5C)(uint32 identity, uint32 pending);
    uint32 (*sub_80146F20)(uint32 identity);
    uint32 (*sub_80146F28)(uint32 identity, uint32 pending);
    uint32 (*sub_80146F98)(uint32 identity);
    uint32 (*sub_80146FA0)(uint32 identity, sint32 object_index);
    uint32 (*sub_80147344)(uint32 context);
    uint32 (*sub_8014734C)(uint32 context, uint32 pending);
} SF_MUSEUM_BATCH_253;

extern const SF_MUSEUM_BATCH_253 sf_museum_batch_253;

typedef struct
{
    sint32 (*sub_80146A08)(uint32 count, uint32 completed, uint32 format, uint32 unit);
    uint32 (*sub_80146A64)(void);
    uint32 (*sub_80146A6C)(uint32 controller);
    uint32 (*sub_80146B94)(sint16 identity, sint16 context);
    uint32 (*sub_80146CC0)(void);
    uint32 (*sub_80146CC8)(uint32 actor);
} SF_PARK_BATCH_254;

extern const SF_PARK_BATCH_254 sf_park_batch_254;

typedef struct
{
    uint32 (*sub_80146DAC)(uint32 identity, sint16 context);
    uint32 (*sub_8014708C)(void);
    uint32 (*sub_80147094)(uint32 pending);
    uint32 (*sub_80147170)(uint32 identity);
    uint32 (*sub_80147178)(uint32 identity, uint32 pending);
    uint32 (*sub_801471D0)(sint16 identity, sint16 context);
    uint32 (*sub_801473F4)(void);
    uint32 (*sub_801473FC)(uint32 controller);
    void (*sub_80147690)(uint8 flag);
} SF_PARK_BATCH_255;

extern const SF_PARK_BATCH_255 sf_park_batch_255;

typedef struct
{
    uint32 (*sub_80147E2C)(void);
    sint32 (*sub_80147E34)(sint32 angle);
} SF_PARK_BATCH_256;

extern const SF_PARK_BATCH_256 sf_park_batch_256;

typedef struct
{
    uint32 (*sub_80146C58)(sint16 context);
    uint32 (*sub_80146C60)(sint16 context, uint32 pending);
    uint32 (*sub_80146F18)(void);
    uint32 (*sub_80146F20)(uint32 player);
} SF_PARK2_BATCH_257;

extern const SF_PARK2_BATCH_257 sf_park2_batch_257;

typedef struct
{
    sint32 (*sub_801477E0)(sint32 index, uint32 position, uint32 owner);
} SF_PARK2_BATCH_258;

extern const SF_PARK2_BATCH_258 sf_park2_batch_258;

typedef struct
{
    uint32 (*sub_80147A94)(uint32 resource);
} SF_PARK2_PENDING;

extern const SF_PARK2_PENDING sf_park2_pending;
sint32 sf_park2_effect_queue_position_native(sint32 index, const uint32 position[3], uint32 owner);
uint32 sub_80147A8C(void);

uint32 sub_80146C18(void);

typedef struct
{
    uint32 (*sub_80146C18)(void);
    uint32 (*sub_80146C20)(uint32 active);
    uint32 (*sub_80146C88)(void);
    uint32 (*sub_80146C90)(uint32 active);
    uint32 (*sub_801484CC)(void);
    uint32 (*sub_801484D4)(uint32 pending);
} SF_SUBWAY_BATCH_260;

extern const SF_SUBWAY_BATCH_260 sf_subway_batch_260;

sint32 sub_80147D88(uint32 entity_index);

typedef struct
{
    sint32 (*sub_80147D88)(uint32 entity_index);
    sint32 (*sub_80147D90)(void);
    uint32 (*sub_801485B8)(sint16 entity_index);
    uint32 (*sub_80148AC0)(void);
} SF_SUBWAY_BATCH_261;

extern const SF_SUBWAY_BATCH_261 sf_subway_batch_261;

typedef struct SF_SUBWAY_BATCH_263
{
    uint32 (*sub_801488C8)(sint16 entity_index);
} SF_SUBWAY_BATCH_263;

extern const SF_SUBWAY_BATCH_263 sf_subway_batch_263;
uint32 sub_80148BAC(sint16 entity_index);
uint32 sub_80148ED0(void);

typedef struct SF_SUBWAY2_BATCH_264
{
    uint32 (*sub_80146C68)(void);
    uint32 (*sub_80146C70)(uint32 pending);
} SF_SUBWAY2_BATCH_264;

extern const SF_SUBWAY2_BATCH_264 sf_subway2_batch_264;

typedef struct SF_SUBWAY2_BATCH_265
{
    uint32 (*sub_80146930)(void);
} SF_SUBWAY2_BATCH_265;

extern const SF_SUBWAY2_BATCH_265 sf_subway2_batch_265;

typedef struct SF_SUBWAY3_BATCH_266
{
    uint32 (*sub_80148618)(sint16 identity);
    uint32 (*sub_80148620)(sint16 identity, uint32 pending);
    uint32 (*sub_801486A8)(sint16 context);
    uint32 (*sub_801486B0)(sint16 context, uint32 pending);
} SF_SUBWAY3_BATCH_266;

extern const SF_SUBWAY3_BATCH_266 sf_subway3_batch_266;

typedef struct SF_SUBWAY3_PENDING
{
    uint32 (*sub_801480B4)(uint32 actor);
} SF_SUBWAY3_PENDING;

extern const SF_SUBWAY3_PENDING sf_subway3_pending;

typedef struct SF_SUBWAY3_PATH_327
{
    sint32 (*sub_80147E60)(uint32 output);
    uint32 (*sub_80147F08)(uint32 group, uint32 position);
} SF_SUBWAY3_PATH_327;

extern const SF_SUBWAY3_PATH_327 sf_subway3_path_327;

typedef struct SF_SUBWAY3_BATCH_267
{
    uint32 (*sub_801480AC)(void);
    uint32 (*sub_80148774)(uint32 phase);
} SF_SUBWAY3_BATCH_267;

extern const SF_SUBWAY3_BATCH_267 sf_subway3_batch_267;

typedef struct SF_WHOUSE_BATCH_268
{
    uint32 (*sub_80147708)(void);
    uint32 (*sub_80147718)(sint16 identity, sint16 resource);
    uint32 (*sub_80147C18)(void);
    uint32 (*sub_80147C20)(uint32 controller);
} SF_WHOUSE_BATCH_268;

extern const SF_WHOUSE_BATCH_268 sf_whouse_batch_268;

typedef struct SF_WHOUSE_BATCH_269
{
    uint32 (*sub_80147E68)(uint32 event);
} SF_WHOUSE_BATCH_269;

extern const SF_WHOUSE_BATCH_269 sf_whouse_batch_269;

uint32 sub_80014F9C(uint32 source);
void sf_event_packet_callback_native(uint32 callback, uint32 event);
sint32 sf_strcmp_cstr_guest_native(const char *first, uint32 second);
void sf_strcpy_cstr_guest_native(uint32 destination, const char *source);
uint32 sf_overlay_load_guest_native(uint32 filename, uint32 destination, uint8 buffered);
uint32 sf_scene_callback_native(uint32 callback);
uint32 sf_file_completion_callback_native(uint32 callback, uint32 payload);
void sub_800848D4(uint32 packet, uint32 count);
uint32 sf_resource_stop_all_result_native(uint32 resource, uint32 empty_result);
void sf_sector_position_native(uint32 sector, uint8 position[3]);
void sf_audio_transport_command_native(uint8 command, const uint8 position[4]);
sint32 sub_800C64C0(uint8 command, sint32 sector);
void sf_file_queue_stop_native(void);
sint32 sf_file_queue_read_status_native(uint32 status);
sint32 sf_file_queue_ready_status_native(uint32 status);
void sf_file_queue_submit_native(uint32 request);
uint32 sf_list_release_result_native(uint32 head, uint32 node, uint32 previous_result);
uint32 sub_8008294C(uint8 skip_submit);
uint32 sub_800212E4(uint32 callback);
void sub_800145B4(void);
void sf_native_main_sprintf(char *destination, uint32 format_address, uint32 level_address);
uint32 sub_80015850(const char *filename, uint32 destination_slot_guest, uint32 size);
uint32 sub_800DE414(uint32 bytes);
uint32 sub_800DF43C(uint32 error);
void sf_file_path_native(char *output, const char *filename, uint32 variant);
const char *sf_file_string_native(uint32 address);
sint32 sf_regular_file_info_native(const char *filename, uint32 *logical_size);
sint32 sf_regular_file_read_native(const char *filename, uint32 destination, uint32 requested, uint32 logical_size);
sint32 sf_timed_text_native(const char *text, sint32 duration);
sint32 sf_text_notice_native(const char *text, sint32 duration);
uint32 sub_80083584(uint16 handle);
sint32 sub_80084998(sint16 x, sint16 y, sint16 width, sint16 height);
sint32 sub_8006C180(void);
sint32 sub_8006C620(uint32 track, sint32 actor_address, sint32 queue);
uint32 sub_80017ED8(uint32 event, sint16 object_index, uint32 previous_result);
uint32 sub_80017D78(void);

uint32 sub_80016128(void);
uint32 sub_80016BFC(void);

typedef struct
{
    uint32 (*sub_80147F5C)(uint32 actor, sint16 context);
} SF_SUBWAY_PENDING;

extern const SF_SUBWAY_PENDING sf_subway_pending;

typedef struct
{
    uint32 (*sub_80148168)(sint16 entity_index, sint16 context);
} SF_SUBWAY_BATCH_262;

extern const SF_SUBWAY_BATCH_262 sf_subway_batch_262;

/* src/batch_247.c */
uint32 sub_80056F0C(sint32 index);

/* src/batch_248.c */
void sub_8006C1A0(uint32 request);
uint32 sub_8006C280(uint32 request);

/* src/batch_249.c */
uint32 sub_80146E08(uint32 blocked);
uint32 sub_80146E00(void);
uint32 sub_801472DC(uint32 blocked);
uint32 sub_801472D4(void);

/* src/batch_250.c */
uint32 sub_8014704C(uint32 current, uint32 previous);
uint32 sub_8014703C(void);

/* src/batch_251.c */
uint32 sub_80146A70(uint32 identity);
uint32 sub_80146CC4(void);
uint32 sub_80146FE8(void);

/* src/batch_288.c */
uint32 sub_800E9A8C(uint32 matrix);

uint32 sub_801414A0(void);
uint32 sub_801414A8(uint32 selection);
uint32 sub_80141590(void);
uint32 sub_80141598(uint32 selection);
void sub_8005A67C(uint32 enabled);
uint32 sub_8005ABC8(uint32 enabled);

uint32 sub_80140584(sint32 selection, uint32 owner);
uint32 sub_801406CC(sint32 selection);
uint32 sub_801406D4(sint32 selection, uint32 mode);

uint32 sub_80141014(void);
uint32 sub_8014101C(sint32 state);

uint32 sub_8013E66C(sint32 selection);

uint32 sub_801407D8(uint32 selection);
uint32 sub_801407E0(uint32 selection, sint32 state);
uint32 sub_801402CC(uint32 selection);

uint32 sub_801402DC(uint32 requested, uint32 previous, uint32 menu);

uint32 sub_8013F148(void);
uint32 sub_8013FBB8(void);
uint32 sub_8013FCB4(void);
uint32 sf_menu_action_native(uint32 callback, uint32 argument);

uint32 sub_80142790(sint32 action);

uint32 sub_80143628(void);

uint32 sub_80142960(uint32 frame, uint32 deadline);
uint32 sf_controller_record_native(uint32 *output, uint32 port);
void sf_menu_command_native(uint32 callback);
uint32 sub_80141E88(uint16 buttons);
uint32 sub_80141E90(uint16 buttons, sint32 entry_selection);

uint32 sub_80143780(sint32 count);

uint32 sub_80017FFC(void);
sint32 sub_800E530C(uint32 rectangle, sint32 pixels);
sint32 sf_archive_directory_native(const char *filename, uint32 directory);

uint32 sub_80143C6C(void);
void sub_800828F8(void);

uint32 sub_8013F8EC(void);

/* src/batch_309.c */
sint32 sub_800E9460(uint32 matrix);

/* src/batch_310.c */
sint32 sub_800E0CC4(uint32 vector, uint32 output);
sint32 sub_800E1290(uint32 object, sint32 twist, uint32 output);

/* src/batch_311.c */
sint32 sub_800E1650(uint32 point, uint32 plane, uint32 output);

/* src/batch_312.c */
sint32 sub_800E2E98(const uint32 motion[8], const uint32 bounds[8], sint32 margin, uint32 flag, uint32 point[3], sint32 normal[3]);

/* src/batch_313.c */
sint32 sub_800E5D5C(void);

/* src/batch_319.c */
uint32 sub_80147858(uint8 *facing);

/* src/batch_320.c */
uint32 sub_8014A738(uint32 event);

/* src/batch_322.c */
uint32 sub_80140E34(sint32 requested);

/* src/batch_324.c */
uint32 sub_801432F8(uint32 payload);
uint32 sub_80143B50(uint32 payload);

/* src/batch_325.c */
uint32 sub_801480E4(uint32 request);

/* src/batch_327.c */
sint32 sf_subway3_path_position_native(uint32 output[3]);
uint32 sf_subway3_group_near_native(uint32 group, const uint32 position[3]);

/* src/batch_328.c */
uint32 sub_8001748C(void);

/* src/batch_330.c */
uint32 sub_8002CE64(uint32 event);

/* src/batch_331.c */
sint32 sub_80039A28(uint32 group);

/* src/batch_332.c */
sint32 sub_8003ACA0(sint32 input);

/* src/batch_333.c */
sint32 sub_8003A9B4(sint32 input);
sint32 sub_8003AA50(sint32 input);
sint32 sub_8003AAB0(sint32 input);
sint32 sub_8003AB88(sint32 input);

/* src/batch_334.c */
sint32 sub_80047A0C(uint32 input);

void sub_80049854(void);
void sub_80049ACC(void);
void sub_80049DCC(void);
void sub_800498B4(void);

sint32 sf_segment_bounds_native(const uint32 midpoint[3], const uint32 extent[4]);

sint32 sf_inventory_world_position_native(uint32 actor, uint32 position[3]);

void sf_spatial_distance_guest_vector_native(uint32 first, const uint32 second[3], uint32 *distance);

uint32 sub_80050980(uint32 effect);

sint32 sf_texture_metrics_native(uint32 geometry, uint16 output[6]);
sint32 sf_segment_extent_native(const uint32 first[4], const uint32 second[4], const uint32 extent[4]);
sint32 sf_segment_extent_guest_native(uint32 first, uint32 second, const uint32 extent[4]);
uint32 sf_effect_grid_particle_native(uint32 particle, const uint32 position[3], const uint32 delta[3], const uint32 center[3], sint32 kind, uint32 textured);

uint32 sf_effect_object_callback_native(uint32 callback, uint32 effect);

uint32 sf_actor_effect_position_native(sint16 identity, const uint32 position[4]);

uint32 sub_8005C96C(uint32 owner, sint32 index);
uint32 sf_actor_sequence_callback_native(uint32 callback, uint32 owner);
void sf_animation_movement_callback_native(uint32 callback, uint32 actor, uint32 payload);

sint32 sub_8005EC90(uint32 source);

sint32 sub_80061874(uint32 record);
uint32 sub_800663A8(sint32 identity, uint8 mode, uint32 flags, uint8 node);

sint32 sub_8005DE18(uint32 entity);

sint32 sub_800654F4(uint32 object, uint32 slot);

void sub_80066F90(uint32 entity);

void sub_8006784C(sint32 source, uint32 actor, sint32 effect, uint32 position, uint32 direction);
uint32 sf_part_light_local_native(uint32 model, sint32 index, uint32 output[4], uint32 descriptor);
sint32 sf_set_flat_light_native(sint32 light, const GsF_LIGHT *descriptor);
uint32 sf_part_light_world_native(uint32 owner, sint32 index, uint32 output[4], uint32 point, const uint32 native_point[3]);
sint32 sf_actor_reaction_part_native(uint32 model, const uint32 direction[3], uint32 *selection, sint32 *count);
uint32 sf_model_part_hit_vectors_native(uint32 model, sint32 part, uint32 direction[4], uint32 point[3], uint8 mode);
uint32 sf_model_part_hit_direction_native(uint32 model, sint32 part, uint32 direction[4], uint32 point, uint8 mode);
uint32 sf_directed_impact_direction_native(sint32 source, sint32 identity, uint32 position, const uint32 direction[3]);
uint32 sf_directed_impact_position_native(sint32 source, sint32 identity, const uint32 position[4], uint32 direction);
void sf_model_box_axes_native(uint32 model, uint32 axes[4][3]);
sint32 sf_vertex_bounds_native(const uint32 points[][4], sint32 count, uint32 bounds[8]);
uint32 sf_paired_effect_grid_native(sint32 source, sint32 identity, const uint32 first[4], const uint32 second[4]);
uint32 sf_effect_grid_bounds_native(sint32 source, uint32 actor, const uint32 first[4], const uint32 second[4], uint32 direction);
uint32 sf_actor_class_effect_native(sint32 source, sint32 identity, const uint32 position[4]);

void sf_actor_impact_vectors_native(sint32 source, uint32 actor, sint32 effect, const uint32 position[4], const uint32 direction[3]);
void sf_actor_damage_vectors_native(sint16 identity, sint16 source, sint16 effect, sint32 damage, uint32 mode, uint32 enabled, const uint32 position[4], const uint32 direction[3]);

void sub_80068770(sint16 victim, sint16 source, sint16 effect, sint32 damage, sint32 impact, uint32 enabled, uint32 position, uint32 direction);
sint32 sf_actor_death_route_native(sint16 victim, sint16 source, sint32 impulse[3]);
sint32 sf_actor_relative_position_native(uint32 position, uint32 actor, sint32 output[3]);
sint32 sf_actor_aim_direction_native(uint32 actor, const sint32 direction[4], uint8 mode);
uint32 sf_actor_damage_callback_native(uint32 callback, sint16 victim, sint16 effect);

sint32 sub_80069224(sint16 victim);
void sf_actor_damage_direction_native(sint16 victim, sint16 source, sint16 effect, sint32 damage, sint32 impact, uint32 enabled, uint32 position, const sint32 direction[3]);

sint32 sub_80069CB0(sint16 source, sint16 context, sint16 victim, sint16 damage, uint16 effect);

/* src/batch_337.c */
void sub_8006F288(uint32 actor, uint32 request);

/* src/batch_338.c */
sint32 sub_80073FC8(uint32 request, uint32 params, uint32 output);

uint32 sub_800C9140(sint32 x, sint32 y, sint32 shape, sint32 depth, uint32 ordering, uint8 unscaled);
void sf_render_matrix_setup_native(const uint32 matrix[8]);

sint32 sub_800D0F08(uint32 owner, uint32 sequence, uint8 publish);
void sf_animation_rotation_native(uint32 angles, uint16 rotation[9]);

sint32 sub_800CBA34(uint32 a1, sint32 a2);

uint32 sub_800DEB50(uint32 metadata, uint32 filename);

sint32 sub_800DEC7C(uint32 filename);
sint32 sf_file_read_buffer_native(uint32 handle, void *buffer, uint32 requested, uint32 *transferred);

sint32 sub_800DEDB4(uint32 descriptor);
sint32 sf_file_prepare_read_native(uint32 descriptor);
sint32 sf_host_file_seek_native(uint32 descriptor, uint32 offset, sint32 origin);

/* src/batch_343.c */
sint32 sub_800DEE4C(uint32 descriptor, uint32 offset);

sint32 sub_800DEEF4(uint32 filename, uint32 output_slot);
sint32 sf_file_open_text_native(const char *filename, uint32 output_slot);
sint32 sf_file_open_text_output_native(const char *filename, uint32 *output);
sint32 sf_find_data_file_text_native(const char *filename, struct CdlFILE *metadata);

sint32 sub_800DF32C(uint32 a1);

/* src/batch_344.c */
sint32 sub_800DF084(uint32 prefix, uint32 suffix, uint32 output_slot);

sint32 sub_800DF198(uint32 descriptor, uint32 destination, uint32 requested, uint32 transferred);
sint32 sf_file_read_guest_native(uint32 descriptor, uint32 destination, uint32 requested, uint32 *transferred);
sint32 sf_file_read_sectors_native(uint32 descriptor, uint32 destination, void *native_buffer, uint32 capacity, uint32 sectors);

sint32 sf_file_open_native(uint32 filename, uint32 *output);
sint32 sf_file_close_native(uint32 *handle);
void sf_file_release_stream_native(uint32 descriptor);

sint32 sub_800DF99C(uint32 filename, sint32 unused, uint32 output);

sint32 sub_800DF83C(uint32 descriptor, sint32 unused, uint32 output, uint32 supplied, uint32 capacity);
sint32 sf_file_length_native(uint32 descriptor, uint32 *output);

sint32 sub_800DFB74(uint32 filename, sint32 unused, uint32 output);
sint32 sf_file_open_parts_native(uint32 prefix, uint32 suffix, uint32 *output);

/* src/batch_345.c */
sint32 sub_800DFAE4(uint32 filename, sint32 unused, uint32 output, uint32 supplied, uint32 capacity);
sint32 sub_800DFBEC(uint32 prefix, uint32 suffix, sint32 unused, uint32 output);

/* src/batch_346.c */
sint32 sub_800E01A0(uint32 descriptor, uint32 header);

sint32 sub_800DF600(uint32 descriptor, uint8 mode, uint32 callback);
sint32 sf_file_stream_position_native(sint32 *sector);

/* src/batch_347.c */
sint32 sub_800DF588(void);
sint32 sub_800E3D80(uint32 descriptor, uint32 offset, sint32 origin);

sint32 sub_800DF464(void);
void sf_file_stream_poll_native(uint8 *status);
sint32 sf_file_stream_begin_native(uint32 descriptor, uint32 mode_address);

sint32 sub_800DF6EC(uint8 mode);
sint32 sf_file_stream_cancel_native(uint32 descriptor, uint8 mode, uint8 position[3]);

/* src/game_native_gpu.c */
sint32 sub_800E4C84(sint32 mode);
void sub_800E4F68(sint32 enabled);
uint32 sub_800E57FC(uint32 destination);
uint32 sub_800E5D28(uint32 destination);
uint32 sub_800E5664(uint32 environment);
uint32 sub_800E5830(uint32 environment);

uint32 sub_800E4C68(void);
uint32 sub_800E89A8(uint16 width, uint16 height, uint32 flags, uint8 dither, uint16 rgb24);
uint32 sub_800E8FA4(void);
uint32 sub_800E8E94(void);

/* src/game_native_startup.c */
sint32 sub_80101554(sint32 first_packet, sint32 second_packet);
sint32 sub_800FF454(void);
sint32 sub_800FF4E0(uint32 port);
uint32 sub_800EC8E4(uint32 destination, uint32 value, uint32 size);
sint32 sub_800EA474(sint32 angle);
sint32 sub_800E7F14(sint8 depth, sint8 blend, sint16 x, sint16 y);
uint32 sub_800E7F94(uint32 packet, sint32 draw_display, sint32 dither, uint32 page);
sint32 sub_800EBBC4(uint32 source, sint32 destination);
uint32 sub_800EADF4(uint32 matrix, uint32 input, uint32 output);
sint32 sub_800E92F0(uint32 left, uint32 right);
sint32 sub_800EA0E4(uint32 coordinate, uint32 output);
uint32 sub_800E9C44(uint16 offset, uint16 point, uint32 descriptor);
void sub_800E8024(uint32 primitive, uint32 ordering_table, uint16 depth);
void sub_800E87B4(sint32 source, sint32 ordering_table, uint16 depth);
void sf_native_update_video(const DISPENV *display);
uint32 sf_native_reset_callbacks(void);
void sf_native_init_graph(uint32 width, uint32 height, uint32 flags, uint32 dither, uint32 rgb24);
void sf_native_define_display(uint32 x0, uint32 y0, uint32 x1, uint32 y1);
void sub_800E9024(void);
void sf_native_init_3d(void);
uint32 sub_800EC8F4(void);
sint32 sub_800EC884(uint32 left, uint32 right);
uint32 sub_800EC894(uint32 destination, uint32 source);
void sub_800E95B4(sint32 screen);
void sub_800EC904(uint32 seed);
void sf_native_set_vsync(uint32 callback);
void sf_native_cdcontrol(uint32 command, uint32 parameter, uint32 result);
sint32 sub_800E5000(sint32 mode);
sint32 sub_800E52AC(uint32 rectangle, sint32 pixels);
sint32 sub_800E5ED4(sint32 packet, sint32 dfe, sint32 dtd, uint16 page, sint32 window);
uint32 sub_800EC8B4(uint32 string, sint32 character);
uint32 sub_800EC8C4(uint32 string, sint32 character);
sint32 sub_800EC8A4(uint32 string);

/* src/batch_349.c */
void sub_800E3DA4(void);

/* src/game_batch60.c */
uint32 sub_800CA718(void);
sint32 sub_800201A8(uint8 enabled, uint32 object);
sint32 sub_80077B48(uint16 x, sint32 y, sint32 z);
uint32 sub_80046550(sint16 identity, sint16 kind);
sint32 sub_800CBF10(uint32 object, uint32 parent);
sint32 sub_8006E084(sint32 actor_address, uint32 output);
sint32 sub_8006D388(void);
uint32 sub_8006725C(uint32 node, sint32 predecessor);
sint32 sub_8008B3B4(uint32 object);
uint32 sub_800CA750(void);
sint32 sub_80040128(void);
sint32 sub_800D0028(uint32 object);
sint32 sub_80018430(uint32 a1, uint32 a2);
sint32 sub_800C7A58(uint32 object);
uint32 sub_800C6264(void);
sint32 sub_80020180(uint8 enabled);
sint32 sub_8002462C(sint16 identity);
uint32 sub_800E4250(uint32 callback_table, uint32 slot, uint32 callback);
sint32 sub_800C8148(uint32 packet, sint32 colour, sint32 first, sint32 second);
uint32 sub_800E9C14(uint32 ordering);
sint32 sub_800DFCD0(uint32 handle);
sint32 sub_800CCDA8(void);
uint32 sub_800BED04(uint32 header, uint32 source);
sint32 sub_8006CF48(uint8 enabled);
sint32 sub_800ED99C(uint32 destination, uint32 words);
sint32 sub_800F9D14(void);
uint32 sub_80039F60(sint32 a1);
sint32 sub_800DB9C0(uint32 object);
sint32 sub_80073DD8(sint32 a1);

void sf_native_display_timing_update(void);

uint32 sf_subway_80147144(uint32 event_address);

/* src/batch_350.c */
uint32 sf_subway_80147F5C(uint32 actor, sint16 context);

sint32 sf_park2_8014844C(uint32 target);

/* src/batch_351.c */
uint32 sf_park2_80147004(uint32 event_address);

/* src/batch_352.c */
uint32 sf_subway3_80146F10(uint32 event_address);

uint32 sf_point_inside_xz_native(const uint32 point[4], uint32 bounds, sint32 margin, uint8 *inside);

/* src/batch_353.c */
uint32 sf_subway3_801480B4(uint32 entry_actor);

sint32 sf_file_load_descriptor_native(uint32 descriptor, sint32 unused, uint32 *output, uint32 supplied, uint32 capacity);

uint32 sf_segment_hit_native(uint32 origin, const uint32 endpoint[4], uint32 actor, uint32 excluded, uint8 *status, uint32 point[4], uint32 normal);

uint32 sf_chopper_80149AC0(uint32 scalar_output, uint8 *mode_output);

sint32 sub_80093AC0(uint32 actor, uint32 centre, uint32 vertices, sint32 count);

/* src/batch_356.c */
uint32 sub_8008250C(uint32 request);

/* src/batch_357.c */
uint32 sub_800C2B18(sint32 identity);

/* src/batch_358.c */
uint32 sub_800C2A28(sint32 identity, sint16 voice);
uint32 sub_800C2A64(uint32 slot, sint16 voice);

/* src/batch_359.c */
uint32 sub_800C2B48(uint32 slot);

/* src/batch_360.c */
sint32 sub_80026808(uint32 actor);

/* src/batch_362.c */
sint32 sub_8006A170(sint16 parent, sint16 source, sint16 type);

/* src/batch_363.c */
sint32 sub_80092D3C(void);

/* src/batch_364.c */
sint32 sub_800D86E4(uint32 primitive, uint32 value, sint32 count);

/* src/batch_365.c */
sint32 sub_800DDBA4(uint32 format, ...);

/* src/batch_366.c */
uint32 sub_800F0A14(uint32 start, uint32 count);
uint32 sub_800F1450(uint32 destination, uint32 source, uint32 count);
uint32 sub_800F2494(uint32 callback);

/* src/batch_367.c */
uint32 sub_800F90B4(sint16 delay);
uint32 sub_800F9CB4(sint16 feedback);

/* src/batch_368.c */
uint32 sub_800F4684(uint8 value);
uint32 sub_800F46B4(uint8 value);
uint32 sub_800F46E4(uint8 value);
uint32 sub_800F4714(uint8 value);
uint32 sub_800F4744(uint8 value);

/* src/batch_369.c */
uint32 sub_800FAC94(sint32 voice, uint32 output);
uint32 sub_800FB600(sint16 sequence, sint16 bank, sint16 program, uint16 note);

/* src/batch_370.c */
uint32 sub_800F3634(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F3A94(sint16 sequence, sint16 separation);

/* src/batch_371.c */
uint32 sub_80102434(uint32 pattern, uint32 record);
uint32 sub_80102194(uint32 pattern, uint32 record);

/* src/batch_372.c */
void sub_800F0B34(void);

/* integration declarations from existing definitions */
struct SF_NATIVE_CONTINUATION;
uint32 sub_80148CB4(void);
uint32 sub_8014952C(void);
sint32 sub_80148A54(void);
void sub_80149830(uint32 index);
void sf_title_frame_dispatch_native(uint32 callback);
void sf_title_init_dispatch_native(uint32 callback);
uint32 sf_title_selection_dispatch_native(uint32 callback, uint32 selection);
uint32 sf_title_confirm_dispatch_native(uint32 callback);
sint32 sub_8014748C(void);
uint32 sub_80015BEC(const char *filename, uint32 callback);
void sub_80015CA0(void);
uint32 sub_8013FAC8(uint32 selection);
uint32 sub_8013F714(void);
uint32 sub_8013F71C(uint32 selection);
uint32 sub_801419FC(uint32 delta, uint32 selection);
uint32 sf_character_event_read(uint32 address, uint32 width);
void sf_character_event_write(uint32 address, uint32 value, uint32 width);
void sf_object_bounds_native(uint32 object, uint32 bounds[8]);
void sf_transform_position_matrix_native_guest(const uint32 position[3], const uint32 matrix[8], uint32 output);
void sf_transform_position_matrix_native(const uint32 position[3], const uint32 matrix[8], uint32 output[3]);
sint32 sf_model_rotation_set_native(uint32 object, uint32 reference, const sint16 rotation[3][3]);
sint32 sf_region_colour_native(uint32 head, uint32 object, uint16 output[3]);
sint32 sf_view_create_position_native(uint32 reference, const uint32 offset[3], uint16 projection, uint32 ordering, uint8 layer, uint8 exponent, uint32 unused, uint32 output);
void sf_motion_position_guest_native(uint32 input, uint32 transform, uint32 output[3]);
sint32 sf_motion_component_update_native(uint32 owner, const uint32 input[4]);
void sf_vector_fixed_pitch_guest_native(uint32 vector, sint32 *pitch);
uint32 sf_graphics_buffer_commit_native(uint32 idle_result);
void sf_vector_heading_guest_native(uint32 vector, sint32 *heading);
void sf_model_column1_native(uint32 first, uint32 second, sint32 output[3]);
sint32 sf_load_game_payload_native(void);
sint32 sf_title_save_and_leave_native(void);
uint32 sf_native_clear_sequence(uint32 initial_result);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
uint32 sf_protected_call_native(uint32 target, sint32 mode, uint32 cancellation, uint32 argument);
struct SF_NATIVE_CONTINUATION *sf_native_continuation_current(void);
void sf_native_cancel_selected(struct SF_NATIVE_CONTINUATION *frame);
void sf_native_continuation_safepoint(void);
void sf_overlay_name_native(char *output, uint32 short_name);
void sub_80015DC8(void);
uint32 sub_800CCABC(void);
uint32 sf_render_planar_distance_native_guest(const sint32 first[3], uint32 second);
uint32 sub_8014785C(void);

uint32 sf_screen_dimensions_native(uint16 *screen_x, uint16 *screen_y);

sint32 sf_print_one_guest_string(uint32 format, uint32 text);
sint32 sf_printf_guest_string_native(const char *format, uint32 text, sint32 value);
sint32 sf_debug_vprintf_guest_native(uint32 format, va_list arguments);

sint32 sf_sound_spatial_native(sint32 channel, uint32 program, uint32 actor, uint32 position, sint16 *volume, sint16 *angle);
sint32 sf_transform_point_native(const sint32 position[3], uint32 first, uint32 second, sint32 output[3]);

void sf_apply_rotation_components_guest_native(const sint16 rotation[9], uint32 input, uint32 output);

void sf_timer_callback_native(uint32 callback, uint32 subject, uint32 secondary);
void sf_motion_update_callback_native(uint32 callback, uint32 object);
uint32 sf_file_error_callback_native(uint32 callback, uint32 context);
uint32 sf_item_lookup_callback_native(uint32 callback, sint16 identity, uint32 kind);
uint32 sf_protected_target_native(uint32 target, uint32 argument, sint32 mode, uint32 cancellation, uint32 trailing);

void sf_draw_primitive_guest_native(uint32 primitive);

sint32 sf_file_request_native(const char *filename, uint32 destination, uint32 capacity, uint32 payload, uint32 callback);

void sf_task_enqueue_payload_native(uint32 slot, sint32 priority, sint32 type, const uint32 payload[4], uint32 external_transform, uint32 position);

void sf_restore_empty_event_native(sint32 actor, uint8 empty[4]);

sint32 sf_sound_spatial_position_native(sint32 channel, uint32 program, uint32 actor, const uint32 position[3], sint16 *volume, sint16 *angle);

uint32 sf_text_packet_count_native(const char *text);
sint32 sf_text_icon_native(const char *text, uint32 packet);
sint32 sf_text_layout_string_native(uint32 region, const char *text, uint32 lifetime, uint32 supplied_packets, uint16 *x, uint16 *y);

/* src/batch_373.c */
sint32 sub_80016B14(uint32 first, uint32 second);

/* src/batch_374.c */
uint32 sub_800D9008(uint32 model, uint32 unused, uint32 matrix);
uint32 sub_800D9C10(uint32 input, uint32 shift, uint32 output);
uint32 sub_80102460(void);

/* src/game_sdk_exports.c */
sint32 sub_800F8864(sint16 voice, sint16 bank, sint16 program, sint16 original_note, sint32 unused, uint16 note, uint16 fine);

/* src/batch_279.c */
sint32 sub_8014A430(void);

uint32 sf_triangle_contact_ray_native(const uint32 ray[8], uint32 descriptor, uint32 position, uint32 normal);
sint32 sf_projected_triangle_ray_native(uint32 output, uint32 geometry, uint32 first, uint32 second, uint32 third, const uint32 ray[8]);
sint32 sf_box_projection_segment_native(uint32 geometry, sint32 threshold, uint32 output, const uint32 segment[8]);

sint32 sf_collision_objects_native(const uint32 query[73], uint32 category);
sint32 sf_collision_select_native(uint32 query[73]);
sint32 sf_collision_finish_native(uint32 query[73], uint8 mode);

uint8 sf_target_segment_endpoint_native(const SF_TARGET_RAY *request, const uint32 endpoint[4]);

sint32 sf_actor_animation_mode_native(sint32 actor, const uint32 value[1]);

sint32 sf_animation_descriptor_native(uint32 destination, const uint32 request[15], sint32 reference);
void sf_actor_motion_matrix_native(uint32 actor, uint32 matrix[8]);

sint32 sf_actor_alert_distribute_native(sint32 mode, const uint32 position[3], sint32 radius, sint32 excluded);
void sf_actor_alert_position_native(sint32 mode, sint32 identity, const uint32 position[3], sint32 radius);
sint32 sf_impact_smoke_native(sint32 identity, const uint32 position[4]);
sint32 sf_impact_burst_native(uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction);
uint32 sf_impact_particle_native(const uint32 position[3], sint32 size, sint32 colour);
void sf_impact_repeat_native(const uint32 position[3], sint32 size, sint32 colour, sint32 count);
sint32 sf_impact_fire_native(const uint32 position[4], sint32 colour);
sint32 sf_impact_pairs_native(uint32 position, uint32 direction, sint32 colour, const uint32 *native_position, const uint32 *native_direction);
sint32 sf_impact_spray_native(sint32 source, sint32 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction);
sint32 sf_impact_message_native(sint32 source, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction);
uint32 sf_effect_grid_bounds_vectors_native(sint32 source, uint32 actor, const uint32 first[4], const uint32 second[4], const uint32 direction[3]);
uint32 sf_directed_impact_mixed_native(sint32 source, sint32 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction);
uint32 sf_effect_ray_mixed_native(sint32 source, uint32 position, uint32 direction, sint32 colour, const uint32 *native_position, const uint32 *native_direction);
void sf_actor_impact_direction_native(sint32 source, uint32 actor, sint32 effect, uint32 position, const uint32 direction[3]);

sint32 sf_facing_quad_inputs_native(uint32 position, uint32 axis, uint32 normal, uint32 texture, sint32 mode, const uint32 *native_position, const uint32 *native_axis);
sint32 sf_actor_relative_vectors_native(const uint32 position[3], uint32 actor, sint32 output[3]);
sint32 sf_actor_damage_quad_native(sint16 identity, uint32 position, uint32 direction, const uint32 *native_position, const uint32 *native_direction);

sint32 sf_ballistic_output_native(uint32 first, const uint32 second[3], sint32 reach, sint32 limit, uint32 output[3]);

sint32 sf_actor_missile_target_native(sint32 identity, const uint32 target[3]);
sint32 sf_actor_impact_delay_native(sint32 identity, const uint32 target[3]);
uint32 sf_actor_emission_point_native(uint32 actor, const uint32 point[3]);

sint32 sf_text_checksum_native(const char *text);

sint32 sf_trigger_point_test_native(uint32 item, uint32 *native_item, uint32 params, SF_TRIGGER_VOLUME *native_params, uint8 *accepted);
sint32 sf_trigger_horizontal_test_native(uint32 item, uint32 *native_item, uint32 params, uint8 *accepted);
sint32 sf_swept_bounds_flag_native(const uint32 motion[8], const uint32 bounds[8], sint32 margin, uint8 *flag, uint32 point[3], sint32 normal[3]);
void sf_sweep_overlap_flag_native(const uint32 first[8], const uint32 second[8], sint32 margin, uint8 *output);

uint32 sf_event_restore_read_native(const uint8 storage[4], uint32 offset, uint32 width);
uint32 sf_actor_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_character_action_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_actor_health_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_character_effect_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_item_event_local_native(const SF_LOCAL_EVENT *event, uint8 *restore);

void sf_event_8002AB34_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002AFF0_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_8002B2C0_native(const SF_LOCAL_EVENT *event, uint8 *restore);
sint32 sf_event_8005EC90_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_80090D88_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_8008DE28_native(const SF_LOCAL_EVENT *event, uint8 *restore);

uint32 sf_event_8008FD64_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_80091D08_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002D58C_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_8008EDEC_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_8008D990_native(const SF_LOCAL_EVENT *event, uint8 *restore);

void sf_event_8002337C_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002C3E8_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002B820_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002B38C_native(const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_8002EB38_native(const SF_LOCAL_EVENT *event, uint8 *restore);

uint32 sf_event_cave_8014960C_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_baseext_80149A64_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_whouse_80147E68_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_museum_8014797C_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_baseext_80149790_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_baseext_8014A098_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_museum2_801478C8_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_chopper_8014A738_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_subway_80147144_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_park2_80147004_native(const SF_LOCAL_EVENT *event, uint8 *restore);
uint32 sf_event_subway3_80146F10_native(const SF_LOCAL_EVENT *event, uint8 *restore);

uint32 sf_event_local_restore_dispatch_native(uint32 callback, const SF_LOCAL_EVENT *event, uint8 *restore);
void sf_event_guest_dispatch_native(uint32 callback, uint32 event);
void sf_callback_image_error(uint32 target, const char *image);

uint32 sub_800E4174(uint32 counter, uint32 mode);
uint32 sf_sequence_set_volume_native(sint16 sequence, sint16 left, sint16 right, sint16 mode);
uint32 sub_800E4214(uint32 callback);
uint32 sub_800ED598(uint32 callback);
uint32 sub_800EF034(uint32 destination, uint32 words);
sint32 sf_native_cd_get_sector(uint32 destination, uint32 words);
sint32 sub_8010011C(uint32 owner, sint32 value);
sint32 sub_80100F64(uint32 owner);
uint32 sub_801005E4(uint32 priority, uint32 node);
uint32 sub_801005F4(uint32 priority, uint32 node);
sint32 sub_800FF814(sint32 port, uint32 alignment);
void sub_800FF894(sint32 port, uint32 actuator, uint32 length);

sint32 sf_matrix_compose_right_native(const uint32 first[8], uint32 second[8]);
sint32 sf_coordinate_world_native(uint32 coordinate, uint32 destination[8]);

void sf_apply_matrix_lv_native(const uint32 *rotation, const sint32 *vector, uint32 result[3]);

uint32 sub_800175C8(void);
uint32 sub_800C9714(void);

/* src/batch_375.c */
uint32 sub_80016CE4(uint32 previous_result);

#endif
