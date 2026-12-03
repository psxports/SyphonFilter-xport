#include "game_draft.h"
#include "batch.h"

static sint32 sf_36a1c_scale_units(sint32 scale)
{
    sint32 product = (sint32)((uint32)scale << 2);
    if (product < 0)
        return (sint32)(0u - (uint32)((sint32)(0u - (uint32)product) >> 12));
    return product >> 12;
}

static sint32 sf_36a1c_request_units(sint32 value)
{
    sint32 magnitude = value < 0 ? (sint32)(0u - (uint32)value) : value;
    if (magnitude < 4097)
        return value > 0 ? 1 : value >> 31;
    if (value < 0)
        return (sint32)(0u - (uint32)(magnitude >> 12));
    return value >> 12;
}

static uint32 sf_36a1c_scaled_component(uint32 value, uint32 multiplier)
{
    sint32 product;
    if ((sint32)value <= 0)
        return value;
    product = (sint32)(value * multiplier);
    if (product < 0)
        return 0u - (uint32)((sint32)(0u - (uint32)product) >> 12);
    return (uint32)(product >> 12);
}

static void sf_36a1c_store_vector(uint32 camera, uint32 offset, const uint32 values[4])
{
    w_u32(camera + offset, values[0]);
    w_u32(camera + offset + 4u, values[1]);
    w_u32(camera + offset + 8u, values[2]);
    w_u32(camera + offset + 12u, values[3]);
}

static sint32 sf_36a1c_direction(uint32 object, bool reverse)
{
    sint32 x, z;
    if (reverse)
    {
        z = r_s32(object + 244u);
        x = r_s32(object + 236u);
        z = (sint32)(0u - (uint32)z);
    }
    else
    {
        x = r_s32(object + 236u);
        z = r_s32(object + 244u);
    }
    return sub_800EC124(x, z);
}

static sint32 sf_36a1c_motion_scale(uint32 object, sint32 scale, bool retain_scale)
{
    sint32 units, direction, product, first, second;
    bool reverse, constrained = true;
    if (r_u32(object + 356u))
    {
        units = sf_36a1c_scale_units(scale);
        direction = sf_36a1c_direction(object, false);
        if (direction < 0)
            direction = (sint32)(0u - (uint32)sf_36a1c_direction(object, false));
        else
            direction = sf_36a1c_direction(object, false);
        if (direction >= 1025)
            return (sint32)((uint32)(units / 4) << 12);
        direction = sf_36a1c_direction(object, false);
        if (direction < 0)
            direction = (sint32)(0u - (uint32)sf_36a1c_direction(object, false));
        else
            direction = sf_36a1c_direction(object, false);
        product = (sint32)((uint32)units * (uint32)direction);
        return (sint32)((uint32)(product / 4096) << 12);
    }
    if (retain_scale)
        return scale;
    first = r_s32(object + 256u);
    if (first != 1)
    {
        second = r_s32(object + 260u);
        constrained = second == 1 || first == 0 || second == 0;
    }
    reverse = r_u32(object + 348u) >= 2u;
    if (constrained)
    {
        direction = sf_36a1c_direction(object, reverse);
        if (reverse ? (sint32)(0u - (uint32)direction) >= 0 : direction < 0)
            direction = (sint32)(0u - (uint32)sf_36a1c_direction(object, reverse));
        else
            direction = sf_36a1c_direction(object, reverse);
        if ((sint32)((uint32)direction - 284u) <= 0)
            return 0;
        units = sf_36a1c_scale_units(scale);
        direction = sf_36a1c_direction(object, reverse);
        if (reverse ? (sint32)(0u - (uint32)direction) >= 0 : direction < 0)
            direction = (sint32)(0u - (uint32)sf_36a1c_direction(object, reverse));
        else
            direction = sf_36a1c_direction(object, reverse);
        direction = (sint32)((uint32)direction - 284u);
        product = (sint32)((uint32)units * (uint32)direction);
        return (sint32)((uint32)(product / 2960) << 12);
    }
    units = sf_36a1c_scale_units(scale);
    direction = sf_36a1c_direction(object, reverse);
    if (reverse ? (sint32)(0u - (uint32)direction) < 0 : direction >= 0)
        direction = sf_36a1c_direction(object, reverse);
    else
        direction = (sint32)(0u - (uint32)sf_36a1c_direction(object, reverse));
    product = (sint32)((uint32)units * (uint32)direction);
    return (sint32)((uint32)(product / 4096) << 12);
}

sint32 sub_80036A1C(sint32 a1)
{
    uint32 request = (uint32)a1;
    uint32 entry_index, entry_table, entry_literal[4], entry_camera, counter_word, mode_word;
    uint32 actor;
    sint32 motion_mode;
    sint32 movable;
    uint8 lateral_lock;
    uint8 special_input;
    bool active_input;
    sint32 first_button_index;
    uint32 pad_bits_address;
    uint32 pad_alignment;
    uint32 aligned_pad_bits;
    sint32 heading_counter;
    sint32 heading_step;
    sint32 second_button_index;
    sint32 positive_counter;
    sint32 positive_step;
    uint32 heading_camera;
    sint32 camera_input_y;
    sint32 camera_input_z;
    sint32 camera_input_w;
    uint32 follow_camera;
    sint32 follow_value_y;
    sint32 follow_value_z;
    sint32 follow_value_w;
    sint32 look_count_magnitude;
    const uint32 *optional_aim_position;
    sint32 camera_z;
    sint32 look_mode;
    sint32 look_positive_count;
    sint32 look_negative_count;
    uint32 camera_target;
    sint32 look_target_y;
    sint32 look_target_z;
    sint32 look_target_w;
    uint32 camera_mask;
    sint32 base_speed;
    uint32 first_controller;
    sint32 first_kind;
    uint32 first_flags;
    sint32 input_x;
    sint32 selected_input_source;
    uint32 second_controller;
    sint32 controller_kind;
    uint32 second_flags;
    sint32 input_z_magnitude;
    bool condition;
    sint32 scale_input;
    sint32 horizontal_mode;
    sint32 selected_lateral_lock;
    sint32 vertical_mode;
    sint32 selected_special_input;
    sint32 forward_request;
    sint32 direct_velocity;
    uint32 acceleration_camera;
    sint32 acceleration_y;
    sint32 acceleration_z;
    sint32 acceleration_w;
    sint32 damping_value;
    sint32 acceleration_value;
    sint32 accel_motion_mode;
    sint32 accel_movable;
    sint32 accel_grounded;
    sint32 velocity_y;
    sint32 velocity_z;
    sint32 velocity_w;
    sint32 basis_y;
    sint32 basis_z;
    sint32 basis_w;
    sint32 first_dot_x;
    sint32 first_dot_y;
    sint32 side_dot_x;
    sint32 side_dot_y;
    sint32 longitudinal_candidate;
    sint32 reverse_candidate;
    sint32 lateral_candidate;
    sint32 camera_heading_delta;
    sint32 camera_pitch_delta;

    sint32 mask_fourth;
    uint32 pad_record;
    sint32 basis_vector[4];

    sint32 follow_value;
    sint32 follow_unused_y;
    uint32 aim_position[4];
    sint32 motion_vector[4];

    sint32 desired_speed;
    sint32 camera_accel_scale;
    sint32 acceleration;
    sint32 damping;
    sint32 unused_accel_fourth;
    sint32 lateral_x;
    sint32 lateral_y;
    sint32 lateral_z;
    sint32 longitudinal_speed;
    sint32 lateral_speed;
    FUNCTION_MARKER(0x80036A1Cu, "SCUS_942.40");
    entry_index = r_u32(0x801169D4u);
    entry_table = r_u32(0x80115CCCu);
    actor = r_u32(entry_table + 76u * entry_index + 52u);
    entry_literal[0] = r_u32(0x80011450u);
    entry_literal[1] = r_u32(0x80011454u);
    entry_literal[2] = r_u32(0x80011458u);
    entry_literal[3] = r_u32(0x8001145Cu);
    mask_fourth = (sint32)entry_literal[3];
    motion_mode = r_s32(r_u32(r_u32(actor + 12u) + 408u) + 60u);
    if (motion_mode == 5 || (movable = 0, (uint32)motion_mode - 8u < 2u))
        movable = 1;
    lateral_lock = 0;
    if (!movable)
        goto LABEL_7;
    special_input = 0;
    if (((r_u32(r_u32(actor + 16u)) >> 1) & 1u) != 0u)
    {
        lateral_lock = 1;
    LABEL_7:
        special_input = 0;
    }
    if ((uint8)sub_8001C960(6) || (uint8)sub_8001C960(7) || (uint8)sub_8001C960(8) || (uint8)sub_8001C960(9))
        special_input = 1;
    active_input = (uint8)sub_8001C960(0) != 0u;
    if (r_u32(0x80115E80u) - 2u >= 2u)
    {
        w_u32(request + 372u, 0u);
        goto LABEL_34;
    }
    sf_controller_record_native(&pad_record, 0);
    first_button_index = r_s32(request + 32u);
    pad_bits_address = pad_record + 4u;
    pad_alignment = (pad_record + 4u) & 3u;
    aligned_pad_bits = pad_record + 4u;
    if (pad_alignment)
    {
        first_button_index = (sint32)((uint32)first_button_index + 8u * pad_alignment);
        aligned_pad_bits = pad_bits_address & 0xFFFFFFFC;
    }
    if ((r_u32(4u * (uint32)(first_button_index >> 5) + aligned_pad_bits) & (1u << ((uint32)first_button_index & 31u))) != 0u)
    {
        heading_counter = r_s32(request + 372u);
        heading_step = (sint32)((uint32)heading_counter - 45u);
        if (heading_counter <= 0)
        {
            if (heading_step < -45)
                heading_step = -45;
            w_u32(request + 372u, (uint32)heading_step);
            goto LABEL_29;
        }
    }
    else
    {
        second_button_index = r_s32(request + 48u);
        if (pad_alignment)
        {
            second_button_index = (sint32)((uint32)second_button_index + 8u * pad_alignment);
            pad_bits_address &= 0xFFFFFFFC;
        }
        if ((r_u32(4u * (uint32)(second_button_index >> 5) + pad_bits_address) & (1u << ((uint32)second_button_index & 31u))) != 0u)
        {
            positive_counter = r_s32(request + 372u);
            if (positive_counter >= 0)
            {
                positive_step = 45;
                if ((sint32)((uint32)positive_counter + 45u) < 46)
                    positive_step = (sint32)((uint32)positive_counter + 45u);
                w_u32(request + 372u, (uint32)positive_step);
                goto LABEL_29;
            }
        }
    }
    w_u32(request + 372u, 0u);
LABEL_29:
    entry_camera = (uint32)sub_8002FC18();
    counter_word = r_u32(request + 372u);
    w_u32(entry_camera + 3356u, counter_word);
    entry_camera = (uint32)sub_8002FC18();
    w_u8(entry_camera + 3392u, 1u);
    heading_camera = (uint32)sub_8002FC18();
    sub_80018994((sint32)heading_camera, 3, 8, 1);
    sub_800189FC(r_u32(0x80115D84u), 0, 0, 4);
    entry_camera = r_u32(0x80115D84u);
    basis_vector[0] = r_s32(entry_camera + 3356u);
    camera_input_y = r_s32(entry_camera + 3360u);
    camera_input_z = r_s32(entry_camera + 3364u);
    camera_input_w = r_s32(entry_camera + 3368u);
    basis_vector[1] = camera_input_y;
    basis_vector[2] = camera_input_z;
    basis_vector[3] = camera_input_w;
    follow_camera = (uint32)sub_8002FC18();
    if (r_u32(follow_camera + 3028u))
    {
        follow_value = r_s32(follow_camera + 3036u);
        follow_value_y = r_s32(follow_camera + 3040u);
        follow_value_z = r_s32(follow_camera + 3044u);
        follow_value_w = r_s32(follow_camera + 3048u);
        follow_unused_y = follow_value_y;
        aim_position[0] = follow_value_z;
        aim_position[1] = follow_value_w;
    }
    else
    {
        follow_value = r_s32(follow_camera + 3036u);
    }
    sub_80044968(basis_vector[0], basis_vector[1], follow_value);
LABEL_34:
    if ((uint8)sub_8001C960(6) || (uint8)sub_8001C960(7) || (uint8)sub_8001C960(8))
    {
        basis_vector[0] = r_s32(0x80011450u);
        basis_vector[1] = r_s32(0x80011454u);
        basis_vector[2] = r_s32(0x80011458u);
        basis_vector[3] = r_s32(0x8001145Cu);
        look_count_magnitude = r_s32(request + 376u);
        if (look_count_magnitude < 0)
            look_count_magnitude = (sint32)(0u - (uint32)look_count_magnitude);
        optional_aim_position = 0;
        if ((uint32)look_count_magnitude >= 0x14)
        {
            sf_actor_query_origin_native(actor, aim_position);
            entry_camera = r_u32(0x80115D84u);
            motion_vector[0] = r_s32(r_u32(r_u32(entry_camera)) + 20u);
            motion_vector[1] = r_s32(r_u32(r_u32(entry_camera)) + 24u);
            optional_aim_position = aim_position;
            camera_z = r_s32(r_u32(r_u32(entry_camera)) + 28u);
            motion_vector[1] = (sint32)(0u - (uint32)motion_vector[1]);
            aim_position[0] = motion_vector[0];
            motion_vector[2] = camera_z;
            aim_position[2] = camera_z;
        }
        sf_target_position_override_native(optional_aim_position);
        look_mode = r_s32(request + 24u);
        if (look_mode == 1)
        {
            basis_vector[0] = 128;
            look_positive_count = r_s32(request + 376u);
            if (look_positive_count > 0)
            {
                if (look_positive_count < 20)
                    w_u32(request + 376u, (uint32)look_positive_count + 1u);
            }
            else
            {
                w_u32(request + 376u, 1u);
            }
        }
        else if (look_mode == 2)
        {
            basis_vector[0] = -128;
            look_negative_count = r_s32(request + 376u);
            if (look_negative_count < 0)
            {
                if (look_negative_count >= -19)
                    w_u32(request + 376u, (uint32)look_negative_count - 1u);
            }
            else
            {
                w_u32(request + 376u, 0xFFFFFFFFu);
            }
        }
        else
        {
            basis_vector[0] = 0;
            w_u32(request + 376u, 0u);
        }
        camera_target = r_u32(0x80115D84u);
        look_target_y = basis_vector[1];
        look_target_z = basis_vector[2];
        look_target_w = basis_vector[3];
        w_u32(camera_target + 3356u, (uint32)basis_vector[0]);
        w_u32(camera_target + 3360u, (uint32)look_target_y);
        w_u32(camera_target + 3364u, (uint32)look_target_z);
        w_u32(camera_target + 3368u, (uint32)look_target_w);
        camera_mask = r_u32(0x80115D84u);
        w_u32(camera_mask + 3376u, 1u);
        w_u32(camera_mask + 3380u, 0u);
        w_u32(camera_mask + 3384u, 0u);
        w_u32(camera_mask + 3388u, (uint32)mask_fourth);
        w_u8(r_u32(0x80115D84u) + 3392u, 0u);
        sub_80018994(r_u32(0x80115D84u), 1, 1, 1);
    }
    else
    {
        w_u32(request + 376u, 0u);
        sf_target_position_override_native(NULL);
    }
    mode_word = r_u32(0x80115E80u);
    if (mode_word - 2u < 2u || mode_word == 4u)
    {
        base_speed = 184320;
        desired_speed = 184320;
    LABEL_126:
        selected_input_source = special_input;
        goto LABEL_127;
    }
    if (special_input)
    {
        sub_8001C960(9);
    LABEL_68:
        base_speed = 311296;
        goto LABEL_69;
    }
    if (!active_input)
        goto LABEL_68;
    motion_mode = r_s32(r_u32(r_u32(actor + 12u) + 408u) + 60u);
    movable = motion_mode == 5 || (uint32)motion_mode - 8u < 2u;
    if (!movable)
        movable = (r_u32(r_u32(actor + 16u)) >> 1) & 1u;
    if (movable)
        r_u8(r_u32(actor + 16u) + 8u);
    first_controller = r_u32(actor + 16u);
    first_kind = r_u8(first_controller + 8u);
    base_speed = 311296;
    if (first_kind != 10)
    {
        first_flags = r_u32(first_controller);
        if ((first_flags & 0x8000) == 0 && first_kind != 12 && first_kind != 7 && (first_flags & 0x2000) == 0 && first_kind != 4 && (first_flags & 0x1000) == 0)
            base_speed = 466944;
    }
LABEL_69:
    input_x = r_s32(request + 236u);
    desired_speed = base_speed;
    if (!input_x && !r_u32(request + 240u))
    {
        selected_input_source = special_input;
        if (!r_u32(request + 244u))
            goto LABEL_127;
    }
    second_controller = r_u32(actor + 16u);
    controller_kind = r_u8(second_controller + 8u);
    if (controller_kind != 10)
    {
        second_flags = r_u32(second_controller);
        if ((second_flags & 0x8000) == 0 && controller_kind != 12 && controller_kind != 7 && (second_flags & 0x2000) == 0)
        {
            if (controller_kind == 4 || (second_flags & 0x1000) != 0)
            {
                desired_speed = 0;
                goto LABEL_126;
            }
            desired_speed = sf_36a1c_motion_scale(request, desired_speed, lateral_lock != 0);
            goto LABEL_126;
        }
    }
    input_z_magnitude = r_s32(request + 244u);
    if (input_z_magnitude < 0)
        input_z_magnitude = (sint32)(0u - (uint32)input_z_magnitude);
    condition = input_z_magnitude < 2634;
    selected_input_source = special_input;
    if (!condition)
    {
        desired_speed = 0;
        goto LABEL_126;
    }
LABEL_127:
    if (selected_input_source)
        scale_input = r_s32(request + 192u);
    else
        scale_input = r_s32(request + 252u);
    desired_speed = sub_800C6D4C(desired_speed, scale_input);
    horizontal_mode = r_s32(request + 256u);
    selected_lateral_lock = lateral_lock;
    if (horizontal_mode != 1)
    {
        vertical_mode = r_s32(request + 260u);
        if (vertical_mode != 1)
        {
            if (horizontal_mode)
            {
                condition = vertical_mode != 0;
                selected_special_input = special_input;
                if (condition)
                {
                LABEL_144:
                    if (selected_special_input)
                    {
                        mode_word = r_u32(0x80115E80u);
                        if (mode_word - 2u < 2u || mode_word == 4u)
                        {
                            acceleration = 294;
                            damping = 4096;
                            acceleration_camera = (uint32)sub_8002FC18();
                            if (r_u32(acceleration_camera + 3028u))
                            {
                                camera_accel_scale = r_s32(acceleration_camera + 3036u);
                                acceleration_y = r_s32(acceleration_camera + 3040u);
                                acceleration_z = r_s32(acceleration_camera + 3044u);
                                acceleration_w = r_s32(acceleration_camera + 3048u);
                                acceleration = acceleration_y;
                                damping = acceleration_z;
                                unused_accel_fourth = acceleration_w;
                            }
                            else
                            {
                                camera_accel_scale = r_s32(acceleration_camera + 3036u);
                            }
                            acceleration = (sint32)((uint32)acceleration * (uint32)camera_accel_scale) / 827;
                        LABEL_168:
                            if (acceleration >= 4097)
                                acceleration = 4096;
                            if (damping >= 4097)
                                damping = 4096;
                            acceleration = sub_800C6D4C(acceleration, desired_speed);
                            damping = sub_800C6D4C(damping, base_speed);
                            if (desired_speed && acceleration < 61)
                                acceleration = 61;
                            if (base_speed && damping < 61)
                                damping = 61;
                            motion_vector[0] = r_s32(request + 204u);
                            velocity_y = r_s32(request + 208u);
                            velocity_z = r_s32(request + 212u);
                            velocity_w = r_s32(request + 216u);
                            motion_vector[1] = velocity_y;
                            motion_vector[2] = velocity_z;
                            motion_vector[3] = velocity_w;
                            basis_vector[0] = r_s32(request + 176u);
                            basis_y = r_s32(request + 180u);
                            basis_z = r_s32(request + 184u);
                            basis_w = r_s32(request + 188u);
                            basis_vector[1] = basis_y;
                            basis_vector[2] = basis_z;
                            basis_vector[3] = basis_w;
                            if (!basis_vector[0] && !basis_vector[1] && !basis_vector[2] && (motion_vector[0] || motion_vector[1] || motion_vector[2]))
                            {
                                basis_vector[0] = motion_vector[0];
                                basis_vector[1] = motion_vector[1];
                                basis_vector[2] = motion_vector[2];
                                sf_vector_normalize_native(basis_vector);
                                basis_vector[0] = (sint32)(0u - (uint32)basis_vector[0]);
                                basis_vector[2] = (sint32)(0u - (uint32)basis_vector[2]);
                                basis_vector[1] = (sint32)(0u - (uint32)basis_vector[1]);
                            }
                            lateral_y = 0;
                            lateral_x = basis_vector[2];
                            lateral_z = (sint32)(0u - (uint32)basis_vector[0]);
                            first_dot_x = sub_800C6D4C(motion_vector[0], basis_vector[0]);
                            first_dot_y = sub_800C6D4C(motion_vector[1], basis_vector[1]);
                            longitudinal_speed = (sint32)((uint32)first_dot_x + (uint32)first_dot_y + (uint32)sub_800C6D4C(motion_vector[2], basis_vector[2]));
                            side_dot_x = sub_800C6D4C(motion_vector[0], lateral_x);
                            side_dot_y = sub_800C6D4C(motion_vector[1], lateral_y);
                            lateral_speed = (sint32)((uint32)side_dot_x + (uint32)side_dot_y + (uint32)sub_800C6D4C(motion_vector[2], lateral_z));
                            if (desired_speed >= longitudinal_speed)
                            {
                                longitudinal_candidate = desired_speed;
                                if (longitudinal_speed < 0)
                                {
                                    reverse_candidate = (sint32)((uint32)longitudinal_speed + (uint32)damping);
                                    if ((sint32)((uint32)longitudinal_speed + (uint32)damping) > 0)
                                        reverse_candidate = 0;
                                    longitudinal_speed = reverse_candidate;
                                LABEL_194:
                                    if (lateral_speed <= 0)
                                    {
                                        if (lateral_speed >= 0)
                                        {
                                        LABEL_201:
                                            basis_vector[0] = sub_800C6D4C(basis_vector[0], longitudinal_speed);
                                            basis_vector[1] = sub_800C6D4C(basis_vector[1], longitudinal_speed);
                                            basis_vector[2] = sub_800C6D4C(basis_vector[2], longitudinal_speed);
                                            lateral_x = sub_800C6D4C(lateral_x, lateral_speed);
                                            lateral_y = sub_800C6D4C(lateral_y, lateral_speed);
                                            lateral_z = sub_800C6D4C(lateral_z, lateral_speed);
                                            w_u32(request + 204u, (uint32)basis_vector[0] + (uint32)lateral_x);
                                            w_u32(request + 208u, (uint32)basis_vector[1] + (uint32)lateral_y);
                                            w_u32(request + 212u, (uint32)basis_vector[2] + (uint32)lateral_z);
                                            goto LABEL_202;
                                        }
                                        lateral_candidate = (sint32)((uint32)lateral_speed + (uint32)acceleration);
                                        if ((sint32)((uint32)lateral_speed + (uint32)acceleration) > 0)
                                            lateral_candidate = 0;
                                    }
                                    else
                                    {
                                        lateral_candidate = (sint32)((uint32)lateral_speed - (uint32)acceleration);
                                        if ((sint32)((uint32)lateral_speed - (uint32)acceleration) < 0)
                                            lateral_candidate = 0;
                                    }
                                    lateral_speed = lateral_candidate;
                                    goto LABEL_201;
                                }
                                if ((sint32)((uint32)longitudinal_speed + (uint32)acceleration) < desired_speed)
                                    longitudinal_candidate = (sint32)((uint32)longitudinal_speed + (uint32)acceleration);
                            }
                            else
                            {
                                longitudinal_candidate = (sint32)((uint32)longitudinal_speed - (uint32)damping);
                                if (desired_speed >= (sint32)((uint32)longitudinal_speed - (uint32)damping))
                                    longitudinal_candidate = desired_speed;
                            }
                            longitudinal_speed = longitudinal_candidate;
                            goto LABEL_194;
                        }
                        if ((uint8)sub_8001C960(9))
                        {
                            acceleration = 256;
                            damping_value = 3072;
                        LABEL_167:
                            damping = damping_value;
                            goto LABEL_168;
                        }
                        if (r_u32(0x80115E80u) != 5u)
                        {
                            acceleration = 128;
                            damping_value = 614;
                            goto LABEL_167;
                        }
                        acceleration_value = 341;
                    }
                    else
                    {
                        accel_motion_mode = r_s32(r_u32(r_u32(actor + 12u) + 408u) + 60u);
                        if (accel_motion_mode == 5 || (accel_movable = 0, (uint32)accel_motion_mode - 8u < 2u))
                            accel_movable = 1;
                        if (accel_movable || (accel_grounded = 0, (r_u32(r_u32(actor + 16u)) & 2u) != 0))
                            accel_grounded = 1;
                        condition = accel_grounded == 0;
                        acceleration_value = 273;
                        if (!condition)
                        {
                            acceleration_value = 409;
                            controller_kind = r_u8(r_u32(actor + 16u) + 8u);
                            if ((uint32)controller_kind - 1u >= 2u)
                            {
                                acceleration_value = 273;
                                if (controller_kind == 9)
                                    acceleration_value = 409;
                            }
                        }
                    }
                    acceleration = acceleration_value;
                    damping_value = 4096;
                    goto LABEL_167;
                }
            }
        }
        selected_lateral_lock = lateral_lock;
    }
    condition = selected_lateral_lock != 0;
    selected_special_input = special_input;
    if (condition)
        goto LABEL_144;
    selected_special_input = special_input;
    if (!active_input)
        goto LABEL_144;
    selected_special_input = special_input;
    if (r_u32(request + 356u))
        goto LABEL_144;
    forward_request = r_s32(request + 160u);
    condition = forward_request > 0;
    w_u32(request + 212u, 0u);
    if (condition)
    {
        direct_velocity = desired_speed;
    }
    else if (forward_request >= 0)
    {
        direct_velocity = 0;
    }
    else
    {
        direct_velocity = (sint32)(0u - (uint32)desired_speed);
    }
    w_u32(request + 204u, (uint32)direct_velocity);
LABEL_202:
    camera_heading_delta = r_s32(request + 212u);
    camera_pitch_delta = r_s32(request + 204u);
    camera_heading_delta = sf_36a1c_request_units(camera_heading_delta);
    camera_pitch_delta = sf_36a1c_request_units(camera_pitch_delta);
    if (!r_u8(request + 384u))
        camera_heading_delta = (sint32)(0u - (uint32)camera_heading_delta);
    if (r_u32(request + 348u) == 3u)
        camera_pitch_delta = 2048;
    entry_camera = r_u32(0x80115D84u);
    w_u32(entry_camera + 3356u, (uint32)camera_heading_delta);
    w_u32(entry_camera + 3360u, (uint32)camera_pitch_delta);
    w_u32(entry_camera + 3364u, 0u);
    /* sf-controller-movement-camera-fourth-word repair */
    w_u32(entry_camera + 3368u, 0u);
    entry_camera = r_u32(0x80115D84u);
    w_u32(entry_camera + 3376u, 1u);
    w_u32(entry_camera + 3380u, 1u);
    w_u32(entry_camera + 3384u, 0u);
    w_u32(entry_camera + 3388u, (uint32)mask_fourth);
    w_u8(r_u32(0x80115D84u) + 3392u, 1u);
    sub_80018994(r_u32(0x80115D84u), 3, 6, 1);
    if ((uint8)sub_8001C960(0))
    {
        entry_camera = r_u32(0x80115D84u);
        entry_literal[0] = r_u32(0x80011460u);
        entry_literal[1] = r_u32(0x80011464u);
        entry_literal[2] = r_u32(0x80011468u);
        entry_literal[3] = r_u32(0x8001146Cu);
        w_u32(entry_camera + 3356u, entry_literal[0]);
        w_u32(entry_camera + 3360u, entry_literal[1]);
        w_u32(entry_camera + 3364u, entry_literal[2]);
        w_u32(entry_camera + 3368u, entry_literal[3]);
        entry_camera = r_u32(0x80115D84u);
        w_u32(entry_camera + 3376u, 1u);
        w_u32(entry_camera + 3380u, 0u);
        w_u32(entry_camera + 3384u, 0u);
        w_u32(entry_camera + 3388u, (uint32)mask_fourth);
        w_u8(r_u32(0x80115D84u) + 3392u, 0u);
        sub_80018994(r_u32(0x80115D84u), 1, 6, 2);
    }
    if ((uint8)sub_8001C960(0))
    {
        uint32 state = r_u32(r_u32(r_u32(actor + 12u) + 408u) + 60u);
        if (state == 5u || state - 8u < 2u)
        {
            uint32 literal[4], multiplier[4], scaled[4], mask[4];
            literal[0] = r_u32(0x80011470u);
            literal[1] = r_u32(0x80011474u);
            literal[2] = r_u32(0x80011478u);
            literal[3] = r_u32(0x8001147Cu);
            multiplier[0] = r_u32(0x80011480u);
            multiplier[1] = r_u32(0x80011484u);
            multiplier[2] = r_u32(0x80011488u);
            multiplier[3] = r_u32(0x8001148Cu);
            entry_camera = r_u32(0x80115D84u);
            sf_36a1c_store_vector(entry_camera, 3356u, literal);
            mask[0] = 1u;
            mask[1] = 0u;
            mask[2] = 1u;
            mask[3] = (uint32)mask_fourth;
            sf_36a1c_store_vector(r_u32(0x80115D84u), 3376u, mask);
            w_u8(r_u32(0x80115D84u) + 3392u, 0u);
            sub_80018994(r_u32(0x80115D84u), 1, 0, 6);
            scaled[0] = sf_36a1c_scaled_component(literal[0], multiplier[0]);
            scaled[1] = sf_36a1c_scaled_component(literal[1], multiplier[1]);
            scaled[2] = sf_36a1c_scaled_component(literal[2], multiplier[2]);
            scaled[3] = literal[3];
            sf_36a1c_store_vector(r_u32(0x80115D84u), 3356u, scaled);
            sf_36a1c_store_vector(r_u32(0x80115D84u), 3376u, mask);
            w_u8(r_u32(0x80115D84u) + 3392u, 0u);
            sub_80018994(r_u32(0x80115D84u), 1, 3, 6);
            mask[0] = r_u32(0x80011440u);
            mask[1] = r_u32(0x80011444u);
            mask[2] = r_u32(0x80011448u);
            mask[3] = r_u32(0x8001144Cu);
            entry_camera = r_u32(0x80115D84u);
            scaled[0] = literal[0];
            scaled[1] = literal[0];
            scaled[2] = literal[0];
            sf_36a1c_store_vector(entry_camera, 3356u, scaled);
            sf_36a1c_store_vector(r_u32(0x80115D84u), 3376u, mask);
            w_u8(r_u32(0x80115D84u) + 3392u, 0u);
            sub_80018994(r_u32(0x80115D84u), 1, 2, 6);
        }
    }
    return 1;
}

static uint32 sf_frame_animation_point(uint32 x, uint32 y)
{
    return (x & 0xFFFF) | (y << 16);
}

static void sf_frame_animation_labels(sint32 count, uint8 opening)
{
    uint32 index, packet;
    sint32 coordinate;
    if ((uint32)(count - 6) >= 25)
    {
        if (!opening)
            for (index = 0; index < 3; ++index)
            {
                packet = 0x8011C180 + 24 * index;
                if (r_u32(packet))
                    sub_800C7BF8(r_s32(0x80116998), packet);
            }
        return;
    }
    if (count >= 26)
    {
        if (opening && !r_u32(0x8011C150))
            sub_800C7BB0(r_s32(0x80116998), 0x8011C150);
        w_u32(0x8011C160, 0x00040073);
        coordinate = -56 * (count - 26) / 4 + 115;
        w_u32(0x8011C164, sf_frame_animation_point((uint32)coordinate, 4));
    }
    else if (count >= 10 && !opening && r_u32(0x8011C150))
        sub_800C7BF8(r_s32(0x80116998), 0x8011C150);
    if (count >= 10)
    {
        if (opening && !r_u32(0x8011C180))
            sub_800C7BB0(r_s32(0x80116998), 0x8011C180);
        w_u32(0x8011C190, 0x0062FFCA);
        coordinate = -115 * (count - 10) / 20 - 54;
        w_u32(0x8011C194, sf_frame_animation_point((uint32)coordinate, 98));
    }
    if (count >= 8)
    {
        if (opening && !r_u32(0x8011C198))
            sub_800C7BB0(r_s32(0x80116998), 0x8011C198);
        w_u32(0x8011C1A8, 0x005AFF57);
        coordinate = 8 * (count - 8) / 22 + 90;
        w_u32(0x8011C1AC, sf_frame_animation_point(0xFF57, (uint32)coordinate));
    }
    if (opening && !r_u32(0x8011C1B0))
        sub_800C7BB0(r_s32(0x80116998), 0x8011C1B0);
    w_u32(0x8011C1C0, 0x0033FF57);
    coordinate = -81 * (count - 6) / 24 + 51;
    w_u32(0x8011C1C4, sf_frame_animation_point(0xFF57, (uint32)coordinate));
}

sint32 sub_8004308C(uint8 active)
{
    uint32 previous, phase, rect_base, line_base, rectangle, line, table, packet, base;
    uint32 index, point, first_endpoint, second_endpoint;
    sint32 old_count, count, old_band, band, old_cursor, cursor, item;
    sint32 first_point, second_point, third_point, fourth_point;
    sint32 owner, y, low, high, coordinate;
    uint8 flags;
    FUNCTION_MARKER(0x8004308C, "SCUS_942.40");
    if (r_s32(0x8010C374) < 0)
        for (index = 0; index < 6; ++index)
            if (r_u32(0x8011C138 + 24 * index))
                return r_u32(0x80115F3C) == 4;
    if (!r_u32(0x80115F34))
    {
        if (r_u32(0x8010C374) != 0xFFFFFFFF)
        {
            w_u32(0x8010C374, 0xFFFFFFFF);
            for (index = 0; index < 36; ++index)
            {
                packet = 0x8011C138 + 24 * index;
                if (r_u32(packet))
                    sub_800C7BF8(r_s32(0x80116998), packet);
            }
        }
        return active;
    }
    previous = r_u32(0x8010C374);
    if (!(uint8)sub_80040B50(active, 0x8010C374))
        return 0;
    phase = r_u32(0x8010C374);
    old_count = (sint32)(30 * previous) / 12;
    count = (sint32)(30 * phase) / 12;
    old_band = (sint32)(26 * previous) / 12;
    band = (sint32)(26 * phase) / 12;
    old_cursor = (sint32)(2 * previous);
    cursor = (sint32)(2 * phase);
    if ((sint32)phase <= 0)
    {
        if (active)
        {
            sub_800C8148(0x8011C138, 0xF060F0, 0x04000400, 0x04000400);
            for (index = 1; index < 36; ++index)
                sub_800C8148(0x8011C138 + 24 * index, 0xB4645A, 0x04000400, 0x04000400);
            if (!r_u32(0x8011C138))
                sub_800C7BB0(r_s32(0x80116998), 0x8011C138);
            return active;
        }
        if ((sint32)phase < 0)
            return 0;
    }
    else if ((sint32)phase >= 12 && (!active || (sint32)phase >= 13))
        return active == 0;
    if (r_u32(0x8011BB44))
        sub_8003D100();
    rect_base = r_u32(0x80115F34);
    line_base = r_u32(0x80115F38);
    if (active)
    {
        table = 0x80011BB0 + 8 * (uint32)old_count;
        rectangle = rect_base + 36 * (uint32)old_count;
        line = line_base + 48 * (uint32)old_count;
        if (!r_u32(rect_base + 1080))
        {
            sub_800C7BB0(r_s32(0x80116998), rect_base + 1080);
            base = r_u32(0x80115F34);
            w_u32(base + 1092, 0x28B46450);
            flags = r_u8(base + 1095);
            w_u8(base + 1095, flags | 2);
        }
        for (item = old_count; item < count; ++item)
        {
            first_point = r_s32(table);
            second_point = r_s32(table + 4);
            third_point = r_s32(table + 8);
            fourth_point = r_s32(table + 12);
            sub_800C7CEC(rectangle, 0xA0463C, first_point, second_point, third_point, fourth_point);
            flags = r_u8(rectangle + 15);
            w_u32(rectangle + 4, 6);
            w_u8(rectangle + 15, flags | 2);
            if (!r_u32(rectangle))
                sub_800C7BB0(r_s32(0x80116998), rectangle);
            rectangle += 36;
            if (item != 14)
            {
                first_point = r_s32(table);
                sub_800C8148(line, 0xB4645A, first_point, third_point);
                point = r_u32(line);
                w_u32(line + 4, 5);
                if (!point)
                    sub_800C7BB0(r_s32(0x80116998), line);
            }
            line += 24;
            if (item != 16)
            {
                second_point = r_s32(table + 4);
                fourth_point = r_s32(table + 12);
                sub_800C8148(line, 0xB4645A, second_point, fourth_point);
                point = r_u32(line);
                w_u32(line + 4, 5);
                if (!point)
                    sub_800C7BB0(r_s32(0x80116998), line);
            }
            line += 24;
            table += 8;
        }
        if (count < 30)
        {
            first_point = r_s32(table);
            second_point = r_s32(table + 4);
            third_point = r_s32(table + 8);
            fourth_point = r_s32(table + 12);
            sub_800C7CEC(rectangle, 0xFFB478, first_point, second_point, third_point, fourth_point);
            owner = r_s32(0x80116998);
            w_u32(rectangle + 4, 6);
            sub_800C7BB0(owner, rectangle);
            second_point = r_s32(table + 4);
            sub_800C8148(line, 0xFFB478, second_point, fourth_point);
            owner = r_s32(0x80116998);
            w_u32(line + 4, 5);
            sub_800C7BB0(owner, line);
            line += 24;
            second_point = r_s32(table + 4);
            sub_800C8148(line, 0xFFB478, second_point, fourth_point);
            owner = r_s32(0x80116998);
            w_u32(line + 4, 5);
            sub_800C7BB0(owner, line);
        }
        sf_frame_animation_labels(count, 1);
        if (!r_u32(0x8011C168))
            sub_800C7BB0(r_s32(0x80116998), 0x8011C168);
        line_base = r_u32(0x80115F38);
        w_u32(0x8011C178, 0xFFA20023);
        packet = line_base + 24 * (uint32)old_band + 1440;
        coordinate = 78 * count / 30;
        w_u32(0x8011C17C, (uint16)(coordinate + 35) | 0xFFA20000);
        for (item = old_band; item <= band; ++item)
        {
            y = item < 18 ? 10 * item - 89 : 170 - 10 * item;
            high = !item ? 31 : item < 18 ? 34 : item == 18 ? 154 : 156;
            low = item < 7 ? -156 : item == 7 ? -151 : item < 18 ? -147 : item == 18 ? 43 : item < 25 ? 42 : 43;
            first_endpoint = sf_frame_animation_point((uint32)low, (uint32)y);
            second_endpoint = sf_frame_animation_point((uint32)high, (uint32)y);
            if (item == band)
            {
                if (band < 26)
                {
                    sub_800C8148(packet, 0xF0B478, (sint32)first_endpoint, (sint32)second_endpoint);
                    owner = r_s32(0x80116998);
                    w_u32(packet + 4, 5);
                    sub_800C7BB0(owner, packet);
                }
            }
            else
            {
                sub_800C8148(packet, 0x8C3C46, (sint32)first_endpoint, (sint32)second_endpoint);
                flags = r_u8(packet + 15);
                w_u32(packet + 4, 5);
                w_u8(packet + 15, flags | 2);
                if (!r_u32(packet))
                    sub_800C7BB0(r_s32(0x80116998), packet);
            }
            packet += 24;
        }
        line_base = r_u32(0x80115F38);
        packet = line_base + 24 * (uint32)old_band + 2064;
        for (item = old_band; item <= band; ++item)
        {
            point = item < 16 ? 12 * (uint32)item - 151 : 12 * (uint32)item - 148;
            high = !item ? -20 : item < 15 ? 88 : item == 15 ? 86 : item == 16 ? -10 : item < 25 ? -5 : -9;
            low = !item ? -94 : item < 15 ? -95 : item == 15 ? -91 : item == 16 ? -82 : item < 25 ? -85 : -84;
            first_endpoint = sf_frame_animation_point(point, (uint32)high);
            second_endpoint = sf_frame_animation_point(point, (uint32)low);
            if (item == band)
            {
                if (band < 26)
                {
                    sub_800C8148(packet, 0xF0B478, (sint32)first_endpoint, (sint32)second_endpoint);
                    owner = r_s32(0x80116998);
                    w_u32(packet + 4, 5);
                    sub_800C7BB0(owner, packet);
                }
            }
            else
            {
                sub_800C8148(packet, 0x8C3C46, (sint32)first_endpoint, (sint32)second_endpoint);
                flags = r_u8(packet + 15);
                w_u32(packet + 4, 5);
                w_u8(packet + 15, flags | 2);
                if (!r_u32(packet))
                    sub_800C7BB0(r_s32(0x80116998), packet);
            }
            packet += 24;
        }
        base = r_u32(0x80115F38) + 2688;
        packet = base + 24 * (uint32)old_cursor;
        for (item = old_cursor; item < cursor; ++item)
        {
            sub_800C7BB0(r_s32(0x80116998), packet);
            packet += 24;
        }
        if (item < 12)
        {
            packet = base + 24 * (uint32)item;
            point = r_u32(packet + 16);
            w_u32(0x8011C148, point);
            point = r_u32(packet + 20);
            w_u32(0x8011C14C, point);
            return 1;
        }
        sub_800C7BF8(r_s32(0x80116998), 0x8011C138);
        return 1;
    }
    rectangle = rect_base + 36 * (uint32)count;
    line = line_base + 48 * (uint32)count;
    if (r_u32(rect_base + 1080))
        sub_800C7BF8(r_s32(0x80116998), rect_base + 1080);
    for (item = count; item < old_count; ++item)
    {
        if (r_u32(rectangle))
            sub_800C7BF8(r_s32(0x80116998), rectangle);
        if (r_u32(line))
            sub_800C7BF8(r_s32(0x80116998), line);
        line += 24;
        if (r_u32(line))
            sub_800C7BF8(r_s32(0x80116998), line);
        line += 24;
        rectangle += 36;
    }
    sf_frame_animation_labels(count, 0);
    coordinate = 78 * count / 30;
    if (coordinate > 0)
    {
        w_u32(0x8011C178, 0xFFA20023);
        w_u32(0x8011C17C, (uint16)(coordinate + 35) | 0xFFA20000);
    }
    else if (r_u32(0x8011C168))
        sub_800C7BF8(r_s32(0x80116998), 0x8011C168);
    line_base = r_u32(0x80115F38);
    packet = line_base + 24 * (uint32)band + 1440;
    for (item = band; item < old_band; ++item)
    {
        sub_800C7BF8(r_s32(0x80116998), packet);
        packet += 24;
    }
    line_base = r_u32(0x80115F38);
    packet = line_base + 24 * (uint32)band + 2064;
    for (item = band; item < old_band; ++item)
    {
        sub_800C7BF8(r_s32(0x80116998), packet);
        packet += 24;
    }
    line_base = r_u32(0x80115F38);
    packet = line_base + 2688 + 24 * (uint32)cursor;
    for (item = cursor; item < old_cursor; ++item)
    {
        sub_800C7BF8(r_s32(0x80116998), packet);
        packet += 24;
    }
    if (r_u32(0x8011C138))
        sub_800C7BF8(r_s32(0x80116998), 0x8011C138);
    return 1;
}
