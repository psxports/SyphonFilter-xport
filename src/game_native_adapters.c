#include "game_draft.h"
#include "batch.h"

static void sf_apply_transpose_matrix_lv_outputs(uint32 guest_matrix, const void *native_matrix, uint32 vector, const sint32 *native_vector, uint32 guest_output, uint32 *native_output)
{
    MATRIX storage;
    MATRIX *matrix;
    VECTOR *input;
    VECTOR input_storage, result;
    if (native_matrix)
    {
        memcpy(storage.m, native_matrix, sizeof(storage.m));
        /* gte rotation control four discards its upper half */
        ((uint8 *)&storage)[18] = 0;
        ((uint8 *)&storage)[19] = 0;
        matrix = &storage;
    }
    else
        matrix = psx_addr(guest_matrix, 20);
    if (native_vector)
    {
        input_storage.vx = native_vector[0];
        input_storage.vy = native_vector[1];
        input_storage.vz = native_vector[2];
        input = &input_storage;
    }
    else
        input = psx_addr(vector, 12);
    if (!matrix || !input)
        abort();
    ApplyTransposeMatrixLV(matrix, input, &result);
    if (native_output)
    {
        native_output[0] = result.vx;
        native_output[1] = result.vy;
        native_output[2] = result.vz;
    }
    else
    {
        w_u32(guest_output, result.vx);
        w_u32(guest_output + 4, result.vy);
        w_u32(guest_output + 8, result.vz);
    }
}

void sf_apply_transpose_matrix_lv_guest_native(uint32 matrix, uint32 vector, uint32 output[3])
{
    sf_apply_transpose_matrix_lv_outputs(matrix, NULL, vector, NULL, 0, output);
}

void sf_apply_transpose_matrix_lv_native_guest(const uint32 matrix[8], uint32 input, uint32 output)
{
    sf_apply_transpose_matrix_lv_outputs(0, matrix, input, NULL, output, NULL);
}

void sf_apply_transpose_matrix_lv_to_native(const uint32 matrix[8], uint32 input, uint32 output[3])
{
    sf_apply_transpose_matrix_lv_outputs(0, matrix, input, NULL, 0, output);
}

void sf_apply_transpose_rotation_native(const MATRIX *matrix, const sint32 input[3], sint32 output[3])
{
    uint32 result[3];
    if (!matrix)
        abort();
    sf_apply_transpose_matrix_lv_outputs(0, matrix, 0, input, 0, result);
    output[0] = result[0];
    output[1] = result[1];
    output[2] = result[2];
}

void sf_apply_transpose_rotation_native_guest(const MATRIX *matrix, uint32 input, uint32 output)
{
    if (!matrix)
        abort();
    sf_apply_transpose_matrix_lv_outputs(0, matrix, input, NULL, output, NULL);
}

static void sf_outer_product_native_values(const void *first, const void *second, uint32 fractional, VECTOR *result)
{
    VECTOR left, right;
    memcpy(&left, first, 12);
    memcpy(&right, second, 12);
    if (fractional)
        OuterProduct12(&left, &right, result);
    else
        OuterProduct0(&left, &right, result);
}

void sf_cross_native_guest(const uint32 first[3], const uint32 second[3], uint32 output)
{
    VECTOR result;
    sf_outer_product_native_values(first, second, 0, &result);
    w_u32(output, result.vx);
    w_u32(output + 4, result.vy);
    w_u32(output + 8, result.vz);
}

void sf_outer_product12_native_guest(const uint32 first[3], const uint32 second[3], uint32 output)
{
    VECTOR result;
    sf_outer_product_native_values(first, second, 1, &result);
    w_u32(output, result.vx);
    w_u32(output + 4, result.vy);
    w_u32(output + 8, result.vz);
}

void sf_outer_product12_native(const uint32 first[3], const uint32 second[3], uint32 output[3])
{
    VECTOR result;
    sf_outer_product_native_values(first, second, 1, &result);
    output[0] = (uint32)result.vx;
    output[1] = (uint32)result.vy;
    output[2] = (uint32)result.vz;
}

void sf_outer_product0_native(const sint32 first[3], const sint32 second[3], sint32 output[3])
{
    VECTOR result;
    sf_outer_product_native_values(first, second, 0, &result);
    output[0] = result.vx;
    output[1] = result.vy;
    output[2] = result.vz;
}

sint32 sf_strcmp_cstr_guest_native(const char *first, uint32 second)
{
    uint32 offset = 0;
    for (;;)
    {
        uint8 left = (uint8)first[offset];
        uint8 right = r_u8(second + offset);
        if (left != right)
            return (sint32)left - (sint32)right;
        if (!left)
            return 0;
        ++offset;
    }
}

void sf_strcpy_cstr_guest_native(uint32 destination, const char *source)
{
    uint8 value;
    do
    {
        value = (uint8)*source++;
        w_u8(destination++, value);
    } while (value);
}

void sf_strcpy_guest_native(char *output, uint32 source)
{
    uint8 value;
    do
    {
        value = r_u8(source++);
        *output++ = (char)value;
    } while (value);
}

void sf_rotate_matrix_native(const MATRIX *matrix, uint32 point[3])
{
    VECTOR input, output;
    if (!matrix)
        abort();
    input.vx = point[0];
    input.vy = point[1];
    input.vz = point[2];
    /* the SDK source parameter is mutable in its public ABI but only read */
    ApplyMatrixLV((MATRIX *)matrix, &input, &output);
    point[0] = output.vx;
    point[1] = output.vy;
    point[2] = output.vz;
}

void sf_rotate_guest_matrix_native(uint32 matrix, uint32 vector[3])
{
    sf_rotate_matrix_native(psx_addr(matrix, 20), vector);
}

uint32 sf_screen_dimensions_native(uint16 *screen_x, uint16 *screen_y)
{
    *screen_x = r_u16(0x80116890u);
    *screen_y = r_u16(0x80116894u);
    return 0;
}

sint32 sf_transform_point_native(const sint32 position[3], uint32 first, uint32 second, sint32 output[3])
{
    return sf_transform_position_native(first, second, (const uint32 *)position, (uint32 *)output);
}

void sf_apply_rotation_components_guest_native(const sint16 rotation[9], uint32 input, uint32 output)
{
    MATRIX matrix = {0};
    VECTOR vector = {0}, transformed;
    memcpy(matrix.m, rotation, sizeof(matrix.m));
    vector.vx = r_s32(input);
    vector.vy = r_s32(input + 4u);
    vector.vz = r_s32(input + 8u);
    ApplyMatrixLV(&matrix, &vector, &transformed);
    w_u32(output, (uint32)transformed.vx);
    w_u32(output + 4u, (uint32)transformed.vy);
    w_u32(output + 8u, (uint32)transformed.vz);
}

void sf_timer_callback_native(uint32 callback, uint32 subject, uint32 secondary)
{
    const uint32 arguments[2] = {subject, secondary};
    sf_draft_call(callback, 2, arguments);
}

void sf_motion_update_callback_native(uint32 callback, uint32 object)
{
    sf_draft_call(callback, 1, &object);
}

uint32 sf_file_error_callback_native(uint32 callback, uint32 context)
{
    return sf_draft_call(callback, 1, &context);
}

uint32 sf_item_lookup_callback_native(uint32 callback, sint16 identity, uint32 kind)
{
    const uint32 arguments[2] = {(uint32)(sint32)identity, kind};
    return sf_draft_call(callback, 2, arguments);
}

uint32 sf_protected_target_native(uint32 target, uint32 argument, sint32 mode, uint32 cancellation, uint32 trailing)
{
    const uint32 arguments[4] = {argument, (uint32)mode, cancellation, trailing};
    return sf_draft_call(target, 4, arguments);
}

void sf_draw_primitive_guest_native(uint32 primitive)
{
    uint32 bytes = 4u * (1u + r_u8(primitive + 3u));
    void *packet = psx_addr(primitive, bytes);
    if (!packet || (primitive & 3u))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid guest primitive at %08X/%u\n", primitive, bytes));
        abort();
    }
    DrawPrimNative(packet, bytes);
}

void sf_vector_planar_distance_native(const uint32 first[4], const uint32 second[4], uint32 *distance)
{
    sf_vector_flat_length_native(first, second, distance);
}

void sf_planar_distance_native_guest(const uint32 first[4], uint32 second, uint32 *distance)
{
    *distance = (uint32)sf_vector_flat_distance_native_guest(first, second);
}

void sf_vector_planar_length_native(const uint32 first[3], const uint32 second[3], sint32 *length)
{
    uint32 direction[3];
    uint32 left = first[0];
    uint32 right = second[0];
    direction[0] = left - right;
    left = first[2];
    right = second[2];
    direction[2] = left - right;
    direction[1] = 0;
    sf_vector_length_native(direction, length);
}

void sf_vector_planar_length_native_guest(const uint32 first[3], uint32 second, sint32 *length)
{
    uint32 direction[3];
    uint32 left = first[0];
    uint32 right = r_u32(second);
    direction[0] = left - right;
    (void)r_u32(second + 4u);
    left = first[2];
    right = r_u32(second + 8u);
    direction[2] = left - right;
    direction[1] = 0;
    sf_vector_length_native(direction, length);
}

sint32 sf_model_rotation_native(uint32 object, uint32 relative, const uint16 rotation[9])
{
    sint16 coefficients[3][3];
    if (!object)
        return 24;
    for (uint32 index = 0; index < 9; ++index)
        coefficients[index / 3][index % 3] = (sint16)rotation[index];
    return sf_model_rotation_set_native(object, relative, coefficients);
}

uint32 sf_model_translation_native(uint32 model, uint32 relative, const sint32 position[3])
{
    uint32 coordinates[3];
    coordinates[0] = (uint32)position[0];
    coordinates[1] = (uint32)position[1];
    coordinates[2] = (uint32)position[2];
    return (uint32)sf_model_set_position_native(model, relative, coordinates);
}

uint32 sf_scene_callback_native(uint32 callback)
{
    return sf_draft_call(callback, 0, NULL);
}

void sf_actor_pair_callback_native(uint32 callback, sint16 identity, uint32 mode)
{
    const uint32 arguments[2] = {(uint32)(sint32)identity, mode};
    sf_draft_call(callback, 2, arguments);
}

uint32 sf_actor_identity_callback_native(uint32 callback, sint16 identity)
{
    const uint32 argument = (uint32)(sint32)identity;
    return sf_draft_call(callback, 1, &argument);
}

uint32 sf_named_resource_native(uint32 name, uint32 *result)
{
    uint32 status;
    if (!result)
        abort();
    status = sf_archive_find_native(r_u32(0x801169C8u), name, result);
    if (status)
        *result = 0;
    return status;
}

uint32 sf_menu_selection_native(uint32 callback, uint32 selection, uint32 previous_result)
{
    switch (callback)
    {
        case 0x80140058u:
            return sub_80140058(selection);
        case 0x801413BCu:
            return sf_menu_batch_43.sub_801413BC((sint32)selection);
        case 0x8013FE80u:
            return sf_menu_batch_42.sub_8013FE80((sint32)selection);
        case 0x8014167Cu:
            return sf_menu_batch_43.sub_8014167C((sint32)selection);
        case 0x80141B9Cu:
            return sf_menu_batch_45.sub_80141B9C(selection);
        case 0x801406CCu:
            return sub_801406CC((sint32)selection);
        case 0x80140E34u:
            return sub_80140E34((sint32)selection);
        case 0x801407D8u:
            return sub_801407D8(selection);
        case 0x80140DB4u:
            return sf_menu_batch_43.sub_80140DB4(selection);
        case 0x801402CCu:
            return sub_801402CC(selection);
        case 0x8014057Cu:
            return sub_8014057C(selection);
        case 0x80140E2Cu:
            return sf_menu_batch_43.sub_80140E2C(previous_result);
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid MENU selection callback %08X\n", callback));
            abort();
    }
}

void sf_menu_cleanup_native(uint32 callback)
{
    switch (callback)
    {
        case 0x80140FC4u:
            sf_menu_batch_43.sub_80140FC4();
            return;
        case 0x80141014u:
            sub_80141014();
            return;
        case 0x8014118Cu:
            sf_menu_batch_43.sub_8014118C();
            return;
        case 0x801411F8u:
            sf_menu_batch_43.sub_801411F8();
            return;
        case 0x801412E4u:
            sf_menu_batch_43.sub_801412E4();
            return;
        default:
            SF_DEBUG_OUTPUT(fprintf(stderr, "Invalid MENU cleanup callback %08X\n", callback));
            abort();
    }
}

void sf_delayed_callback_native(uint32 callback)
{
    sf_draft_call(callback, 0, NULL);
}

uint32 sf_motion_setup_callback_native(uint32 callback, uint32 object)
{
    return sf_draft_call(callback, 1, &object);
}

uint32 sf_visibility_callback_native(uint32 callback, uint8 enabled)
{
    const uint32 argument = enabled;
    return sf_draft_call(callback, 1, &argument);
}

void sf_model_event_callback_native(uint32 callback, sint16 identity, uint8 frame, uint32 index)
{
    const uint32 arguments[3] = {(uint32)(sint32)identity, frame, index};
    sf_draft_call(callback, 3, arguments);
}

void sf_trigger_payload_callback_native(uint32 callback, uint32 payload, uint32 enabled)
{
    const uint32 arguments[2] = {payload, enabled};
    sf_draft_call(callback, 2, arguments);
}

void sf_sound_request_callback_native(uint32 callback, uint32 request)
{
    sf_draft_call(callback, 1, &request);
}

uint8 sf_sound_script_predicate_native(uint32 predicate, uint32 request)
{
    return (uint8)sf_draft_call(predicate, 1, &request);
}

void sf_event_packet_callback_native(uint32 callback, uint32 event)
{
    sf_event_guest_dispatch_native(callback, event);
}

uint32 sf_effect_object_callback_native(uint32 callback, uint32 effect)
{
    return sf_draft_call(callback, 1, &effect);
}

uint32 sf_actor_sequence_callback_native(uint32 callback, uint32 owner)
{
    return sf_draft_call(callback, 1, &owner);
}

void sf_animation_movement_callback_native(uint32 callback, uint32 actor, uint32 payload)
{
    const uint32 arguments[2] = {actor, payload};
    sf_draft_call(callback, 2, arguments);
}

uint32 sf_actor_damage_callback_native(uint32 callback, sint16 victim, sint16 effect)
{
    const uint32 arguments[2] = {(uint32)(sint32)victim, (uint32)(sint32)effect};
    return sf_draft_call(callback, 2, arguments);
}

uint32 sf_menu_action_native(uint32 callback, uint32 argument)
{
    return sf_draft_call(callback, 1, &argument);
}

void sf_menu_command_native(uint32 callback)
{
    if (r_u32(0x80145ACCu) != 0x3C028011u || r_u32(0x80145AD0u) != 0x8C4269A4u || r_u32(0x80145AD4u) != 0x3C038014u)
        sf_callback_image_error(callback, "FULL.MENU.OVL");
    switch (callback)
    {
        case 0x8013F714u:
            sub_8013F714();
            return;
        case 0x8013F778u:
            sf_menu_batch_42.sub_8013F778();
            return;
        case 0x8013F7A0u:
            sf_menu_batch_42.sub_8013F7A0();
            return;
        case 0x8013F8ECu:
            sub_8013F8EC();
            return;
        case 0x8013F948u:
            sf_menu_batch_42.sub_8013F948();
            return;
        case 0x8013FBB8u:
            sub_8013FBB8();
            return;
        case 0x8013FCB4u:
            sub_8013FCB4();
            return;
        case 0x8013FD44u:
            sf_menu_batch_42.sub_8013FD44();
            return;
        case 0x8013FD78u:
            sf_menu_batch_42.sub_8013FD78();
            return;
        case 0x80143628u:
            sub_80143628();
            return;
        case 0x80143C6Cu:
            sub_80143C6C();
            return;
        case 0x80144004u:
            sf_menu_batch_47.sub_80144004();
            return;
        case 0x80144340u:
            sf_menu_batch_47.sub_80144340();
            return;
        case 0x80144594u:
            sf_menu_batch_45.sub_80144594();
            return;
        case 0x80144628u:
            sf_menu_batch_45.sub_80144628();
            return;
        case 0x801447DCu:
            sf_menu_batch_45.sub_801447DC();
            return;
        case 0x801448D0u:
            sf_menu_batch_45.sub_801448D0();
            return;
        case 0x8014497Cu:
            sf_menu_batch_45.sub_8014497C();
            return;
        case 0x80144994u:
            sub_80144994();
            return;
        case 0x80144AF0u:
            sf_menu_batch_45.sub_80144AF0();
            return;
        default:
            sf_draft_call(callback, 0, NULL);
            return;
    }
}
