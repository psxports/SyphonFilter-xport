#include "game_draft.h"
#include "batch.h"
#include "game_draft.h"

/* TODO Resolve exact missing SDK declarations and adapters */

/* TODO Integrate guest pointer and missing SDK adapters before use */

// FUNCTION_MARKER 0x8006FED0u 0x8006fed0
/* preserve original negative-coordinate truncation, including INT_MIN */
static sint32 sf_6fed0_coordinate_step(sint32 value)
{
    if (value >= 0)
        return value >> 12;
    return (sint32)(0u - (uint32)((sint32)(0u - (uint32)value) >> 12));
}

sint32 sub_8006FED0(uint32 actor)
{
    FUNCTION_MARKER(0x8006FED0, "SCUS_942.40");
    sint32 entity_position[4];
    sint32 position_adjustment[4];
    sint32 route_start[4];
    sint32 route_end[4];
    sint32 contact_position[4];
    sint32 contact_normal[4];
    sint32 route_tangent[4];
    sint32 route_delta[4];
    sint32 cross_axis[4];
    uint32 destination;
    sint32 result;
    uint32 property;
    uint32 pose;
    sint32 v5;
    sint32 v6;
    sint32 v7;
    uint32 profile;
    uint32 cached_property;
    sint32 v10;
    sint32 v11;
    sint32 v12;
    sint32 v13;
    uint32 v14;
    sint32 v15;
    sint32 v16;
    sint32 v17;
    uint32 v18;
    sint32 v19;
    sint32 v20;
    sint32 v21;
    sint32 v22;
    sint32 v23;
    sint32 v24;
    sint32 v25;
    sint32 v26;
    sint32 v27;
    sint32 v28;
    sint32 v29;
    sint32 v30;
    sint32 v31;
    sint32 v32;
    sint32 v33;
    sint32 v34;
    sint32 v35;
    sint32 v36;
    sint32 v37;
    sint32 v38;
    sint32 v39;
    sint32 v40;
    sint32 v42;
    sint32 v43;
    sint32 v44;
    sint32 v45;
    sint32 v46;
    sint32 v47;
    sint32 v48;
    sint32 v49;
    sint32 v50;
    sint32 v51;
    sint32 v52;
    sint32 v53;
    uint32 v54;
    sint32 v55;
    sint32 v56;
    sint32 v57;
    sint32 v58;
    sint32 v59;
    sint32 v60;
    sint32 v61;
    sint32 v62;
    sint32 v63;
    uint32 v65;
    sint32 v66;
    sint32 v67;
    sint32 v68;
    sint32 v69;
    sint32 v70;
    sint32 v71;
    sint32 v72;
    sint32 v73;
    uint32 v74;
    sint32 v75;
    sint32 v76;
    sint32 v77;
    uint32 v78;
    sint32 v79;
    sint32 v80;
    sint32 v81;
    sint32 v82;
    sint32 v83;
    uint32 v84;
    sint32 v85;
    sint32 v86;
    sint32 v87;
    uint32 v88;
    sint32 v89;
    sint32 v90;
    sint32 v91;
    sint32 v92;
    sint32 v93;
    uint32 v94;
    sint32 v95;
    sint32 v96;
    sint32 v97;
    sint32 v98;
    sint32 v99;
    sint32 v100;
    sint32 v101;
    sint32 v102;
    sint32 v103;
    sint32 v132;
    sint32 v133;
    sint32 v134;
    sint32 start_distance;
    sint32 end_distance;
    sint32 route_length;
    sint32 v146;
    sint32 v147;
    sint32 v148;
    sint32 v149;
    sint32 v150;
    sint32 v151;
    sint32 v152;
    sint32 v153;
    sint32 v154;
    sint32 v155;
    sint32 v156;
    sint32 v157;
    sint32 v158;
    sint32 v159;
    sint32 v160;
    sint32 v161;
    sint32 offset_projection;
    sint32 inward_projection;
    sint32 contact_projection;
    sint32 v165;
    sint32 v166;
    sint32 v167;
    sint32 v168;
    sint32 v169;
    sint32 v170;
    sint32 v171;
    sint32 v172;
    sint32 v173;
    sint32 v174;
    sint32 v175;
    sint32 v176;
    sint32 v177;
    sint32 v178;
    sint32 v179;
    sint32 v180;

    contact_position[3] = 0; /* sf-contact-plane-private-fourths repair */
    contact_normal[3] = 0;
    route_tangent[3] = 0;
    result = r_s32(0x800122B4);
    position_adjustment[0] = result;
    position_adjustment[1] = r_s32(0x800122B8);
    position_adjustment[2] = r_s32(0x800122BC);
    position_adjustment[3] = r_s32(0x800122C0);
    if (actor)
    {
        result = r_s32(actor + 12);
        if (result)
        {
            property = r_u32((uint32)result + 408);
            pose = (uint32)result;
            if (property)
            {
                entity_position[0] = r_s32(pose);
                v5 = r_s32(pose + 4);
                v6 = r_s32(pose + 8);
                v7 = r_s32(pose + 12);
                entity_position[1] = v5;
                entity_position[2] = v6;
                entity_position[3] = v7;
                cached_property = property;
                profile = (uint32)sub_80028C7C(r_s16(actor + 2));
                if (profile)
                {
                    position_adjustment[2] = (sint32)((uint32)position_adjustment[2] - ((uint32)(sint32)r_s8(profile + 2) << 12));
                    position_adjustment[0] = (sint32)((uint32)position_adjustment[0] - ((uint32)(sint32)r_s8(profile) << 12));
                    v10 = (sint32)((uint32)entity_position[1] - (uint32)(sint32)r_s8(profile + 1));
                }
                else
                {
                    route_delta[0] = r_s32(0x800122B4);
                    route_delta[1] = r_s32(0x800122B8);
                    route_delta[2] = r_s32(0x800122BC);
                    route_delta[3] = r_s32(0x800122C0);
                    cross_axis[0] = r_s32(pose + 268);
                    v11 = r_s32(pose + 272);
                    v12 = r_s32(pose + 276);
                    v13 = r_s32(pose + 280);
                    cross_axis[2] = v12;
                    cross_axis[3] = v13;
                    cross_axis[1] = (sint32)((uint32)v11 - 9);
                    v10 = (sint32)((uint32)cross_axis[1] + (uint32)route_delta[1]);
                }
                entity_position[1] = v10;
                v14 = r_u32(pose + 408);
                route_start[0] = r_s32(v14 + 72);
                v15 = r_s32(v14 + 76);
                v16 = r_s32(v14 + 80);
                v17 = r_s32(v14 + 84);
                route_start[1] = v15;
                route_start[2] = v16;
                route_start[3] = v17;
                v18 = r_u32(pose + 408);
                route_end[0] = r_s32(v18 + 88);
                v19 = r_s32(v18 + 92);
                v20 = r_s32(v18 + 96);
                v21 = r_s32(v18 + 100);
                route_end[1] = v19;
                route_end[2] = v20;
                route_end[3] = v21;
                if (r_u8((cached_property + 68)))
                {
                    route_delta[0] = (sint32)((uint32)route_end[0] - (uint32)route_start[0]);
                    route_delta[1] = (sint32)((uint32)route_end[1] - (uint32)route_start[1]);
                    route_delta[2] = (sint32)((uint32)route_end[2] - (uint32)route_start[2]);
                    if (route_end[0] == route_start[0] && (v22 = route_start[1], route_end[2] == route_start[2]))
                    {
                        contact_normal[1] = 4096;
                        contact_normal[0] = 0;
                        contact_normal[2] = 0;
                        contact_position[0] = route_start[0];
                        if (route_end[1] < route_start[1])
                            v22 = route_end[1];
                        contact_position[1] = v22;
                        contact_position[2] = route_start[2];
                    }
                    else
                    {
                        cross_axis[1] = 0;
                        cross_axis[0] = route_delta[2];
                        cross_axis[2] = (sint32)(0 - (uint32)route_delta[0]);
                        sf_outer_product0_native(route_delta, cross_axis, contact_normal);
                        sf_vector_normalize_native(contact_normal);
                        sf_spatial_distance_native((const uint32 *)route_start, (const uint32 *)entity_position, (uint32 *)&start_distance);
                        sf_spatial_distance_native((const uint32 *)route_end, (const uint32 *)entity_position, (uint32 *)&end_distance);
                        if (end_distance < start_distance)
                        {
                            contact_position[0] = route_end[0];
                            contact_position[1] = route_end[1];
                            contact_position[2] = route_end[2];
                            contact_position[3] = route_end[3];
                        }
                        else
                        {
                            contact_position[0] = route_start[0];
                            contact_position[1] = route_start[1];
                            contact_position[2] = route_start[2];
                            contact_position[3] = route_start[3];
                        }
                    }
                    route_tangent[1] = 0;
                    route_tangent[0] = route_delta[0];
                    route_tangent[2] = route_delta[2];
                    sf_vector_length_native((const uint32 *)route_tangent, &route_length);
                    if (route_length)
                    {
                        route_tangent[0] = sub_800C6D90(route_tangent[0], route_length);
                        route_tangent[2] = sub_800C6D90(route_tangent[2], route_length);
                    }
                    else
                    {
                        route_tangent[0] = 0;
                        route_tangent[1] = 0;
                        route_tangent[2] = 0;
                    }
                    route_length = (sint32)((uint32)route_length << 12);
                    v23 = contact_position[1];
                    v24 = contact_position[2];
                    v25 = contact_position[3];
                    w_u32(pose + 320, (uint32)(contact_position[0]));
                    w_u32(pose + 324, (uint32)(v23));
                    w_u32(pose + 328, (uint32)(v24));
                    w_u32(pose + 332, (uint32)(v25));
                    v26 = contact_normal[1];
                    v27 = contact_normal[2];
                    v28 = contact_normal[3];
                    w_u32(pose + 336, (uint32)(contact_normal[0]));
                    w_u32(pose + 340, (uint32)(v26));
                    w_u32(pose + 344, (uint32)(v27));
                    w_u32(pose + 348, (uint32)(v28));
                    w_u32((cached_property + 104), (uint32)(route_length));
                    v29 = route_tangent[1];
                    v30 = route_tangent[2];
                    v31 = route_tangent[3];
                    w_u32((cached_property + 108), (uint32)(route_tangent[0]));
                    w_u32((cached_property + 112), (uint32)(v29));
                    w_u32((cached_property + 116), (uint32)(v30));
                    w_u32((cached_property + 120), (uint32)(v31));
                    w_u8((cached_property + 68), (uint8)(0));
                    w_u8((cached_property + 308), (uint8)(sf_plane_aligned_matrix_native(contact_normal, cached_property + 312)));
                }
                else
                {
                    contact_position[0] = r_s32(pose + 320);
                    v32 = r_s32(pose + 324);
                    v33 = r_s32(pose + 328);
                    v34 = r_s32(pose + 332);
                    contact_position[1] = v32;
                    contact_position[2] = v33;
                    contact_position[3] = v34;
                    contact_normal[0] = r_s32(pose + 336);
                    v35 = r_s32(pose + 340);
                    v36 = r_s32(pose + 344);
                    v37 = r_s32(pose + 348);
                    contact_normal[1] = v35;
                    contact_normal[2] = v36;
                    contact_normal[3] = v37;
                    route_length = r_u32((cached_property + 104));
                    route_tangent[0] = r_u32((cached_property + 108));
                    v38 = r_u32((cached_property + 112));
                    v39 = r_u32((cached_property + 116));
                    v40 = r_u32((cached_property + 120));
                    route_tangent[1] = v38;
                    route_tangent[2] = v39;
                    route_tangent[3] = v40;
                }
                if ((r_u32((r_u32((actor + 12)) + 404)) & 4) != 0)
                {
                    v146 = r_s32(0x800122B4);
                    v147 = r_s32(0x800122B8);
                    v148 = r_s32(0x800122BC);
                    v149 = r_s32(0x800122C0);
                    if ((r_u32((r_u32((actor + 12)) + 404)) & 0x100000) != 0)
                    {
                        position_adjustment[2] = (sint32)((uint32)position_adjustment[2] - r_u32(cached_property + 172));
                        position_adjustment[1] = (sint32)((uint32)position_adjustment[1] - r_u32(cached_property + 176));
                        v150 = r_s16((r_u32((r_u32((actor + 8)) + 12)) + 4));
                        v151 = r_s16((r_u32((r_u32((actor + 8)) + 12)) + 10));
                        v42 = r_s16((r_u32((r_u32((actor + 8)) + 12)) + 16));
                        v151 = (sint32)(0 - (uint32)v151);
                        v155 = 0;
                        v156 = (sint32)(0 - (uint32)v150);
                        v152 = v42;
                        v154 = v42;
                        if (position_adjustment[0])
                        {
                            v132 = sub_800C6D4C(v42, position_adjustment[0]);
                            v133 = sub_800C6D4C(v155, position_adjustment[0]);
                            v134 = sub_800C6D4C(v156, position_adjustment[0]);
                            v146 = (sint32)((uint32)v146 + (uint32)v132);
                            v147 = (sint32)((uint32)v147 + (uint32)v133);
                            v148 = (sint32)((uint32)v148 + (uint32)v134);
                        }
                        if (position_adjustment[2])
                        {
                            v132 = sub_800C6D4C(v150, position_adjustment[2]);
                            v133 = sub_800C6D4C(v151, position_adjustment[2]);
                            v134 = sub_800C6D4C(v152, position_adjustment[2]);
                            v146 = (sint32)((uint32)v146 + (uint32)v132);
                            v147 = (sint32)((uint32)v147 + (uint32)v133);
                            v148 = (sint32)((uint32)v148 + (uint32)v134);
                        }
                        v43 = sub_800C6D4C(v146, contact_normal[0]);
                        v44 = sub_800C6D4C(v147, contact_normal[1]);
                        offset_projection = (sint32)((uint32)v43 + (uint32)v44 + (uint32)sub_800C6D4C(v148, contact_normal[2]));
                        v158 = sub_800C6D4C(contact_normal[0], offset_projection);
                        v159 = sub_800C6D4C(contact_normal[1], offset_projection);
                        v160 = sub_800C6D4C(contact_normal[2], offset_projection);
                        v146 = (sint32)((uint32)v146 - (uint32)v158);
                        v148 = (sint32)((uint32)v148 - (uint32)v160);
                        v147 = (sint32)((uint32)v147 - (uint32)v159 + (uint32)position_adjustment[1]);
                    }
                    v150 = r_s32(pose + 96);
                    v45 = r_s32(pose + 100);
                    v46 = r_s32(pose + 104);
                    v47 = r_s32(pose + 108);
                    v151 = v45;
                    v152 = v46;
                    v153 = v47;
                    v146 = (sint32)((uint32)v146 + (uint32)v150);
                    v147 = (sint32)((uint32)v147 + (uint32)v45);
                    v148 = (sint32)((uint32)v148 + (uint32)v46);
                    v154 = r_s32(pose + 112);
                    v48 = r_s32(pose + 116);
                    v49 = r_s32(pose + 120);
                    v50 = r_s32(pose + 124);
                    v155 = v48;
                    v156 = v49;
                    v157 = v50;
                    v146 = (sint32)((uint32)v146 + (uint32)v154);
                    v148 = (sint32)((uint32)v148 + (uint32)v49);
                    v147 = (sint32)((uint32)v147 + (uint32)v48);
                    v51 = sub_800C6D4C(v146, contact_normal[0]);
                    v52 = sub_800C6D4C(v147, contact_normal[1]);
                    v53 = (sint32)((uint32)v51 + (uint32)v52 + (uint32)sub_800C6D4C(v148, contact_normal[2]));
                    inward_projection = v53;
                    if (v53 < 0)
                    {
                        if (!r_u32((cached_property + 176)))
                        {
                            if ((r_u32((r_u32((actor + 12)) + 404)) & 0x100000) != 0)
                            {
                                v150 = sub_800C6D4C(contact_normal[0], 52428);
                                v151 = sub_800C6D4C(contact_normal[1], 52428);
                                v152 = sub_800C6D4C(contact_normal[2], 52428);
                                v146 = (sint32)((uint32)v146 + (uint32)v150);
                                v147 = (sint32)((uint32)v147 + (uint32)v151);
                                v148 = (sint32)((uint32)v148 + (uint32)v152);
                            }
                            else
                            {
                                v146 = sub_800C6D4C(contact_normal[0], (sint32)((uint32)v53 + 52428));
                                v147 = sub_800C6D4C(contact_normal[1], (sint32)((uint32)inward_projection + 52428));
                                v148 = sub_800C6D4C(contact_normal[2], (sint32)((uint32)inward_projection + 52428));
                            }
                        }
                        v146 = (sint32)(0 - (uint32)v146);
                        v147 = (sint32)(0 - (uint32)v147);
                        v148 = (sint32)(0 - (uint32)v148);
                        {
                            destination = (r_u32((actor + 12)) + 112);
                            w_u32(destination, r_u32(destination) + (uint32)(v146));
                        }
                        {
                            destination = (r_u32((actor + 12)) + 116);
                            w_u32(destination, r_u32(destination) + (uint32)(v147));
                        }
                        {
                            destination = (r_u32((actor + 12)) + 120);
                            w_u32(destination, r_u32(destination) + (uint32)(v148));
                        }
                    }
                }
                sub_800493F0(actor, 1, 0);
                sub_80049690(actor, 1, 0);
                {
                    destination = (r_u32((actor + 12)) + 404);
                    w_u32(destination, r_u32(destination) & (uint32)(~0x100));
                }
                {
                    destination = (r_u32((actor + 12)) + 404);
                    w_u32(destination, r_u32(destination) & (uint32)(~4));
                }
                {
                    destination = (r_u32((actor + 12)) + 404);
                    w_u32(destination, r_u32(destination) & (uint32)(~0x100000));
                }
                v154 = r_s32(0x800122B4);
                v155 = r_s32(0x800122B8);
                v156 = r_s32(0x800122BC);
                v157 = r_s32(0x800122C0);
                v54 = (r_u32((actor + 12)));
                v150 = r_s32(v54 + 80);
                v55 = r_s32(v54 + 84);
                v56 = r_s32(v54 + 88);
                v57 = r_s32(v54 + 92);
                v151 = v55;
                v152 = v56;
                v153 = v57;
                v132 = (sint32)((((uint32)entity_position[0] - (uint32)contact_position[0]) << 12) + (uint32)v150);
                v133 = (sint32)((((uint32)entity_position[1] - (uint32)contact_position[1]) << 12) + (uint32)v55);
                v134 = (sint32)((((uint32)entity_position[2] - (uint32)contact_position[2]) << 12) + (uint32)v56);
                v58 = sub_800C6D4C(v132, contact_normal[0]);
                v59 = sub_800C6D4C(v133, contact_normal[1]);
                contact_projection = (sint32)((uint32)v58 + (uint32)v59 + (uint32)sub_800C6D4C(v134, contact_normal[2]));
                if (contact_projection < 19649)
                {
                    v60 = sub_800C6D4C(v150, contact_normal[0]);
                    v62 = sub_800C6D4C(v151, contact_normal[1]);
                    v61 = sub_800C6D4C(v152, contact_normal[2]);
                    {
                        destination = (r_u32((actor + 12)) + 404);
                        w_u32(destination, r_u32(destination) | (uint32)(4));
                    }
                    v165 = (sint32)(0 - ((uint32)v60 + (uint32)v62 + (uint32)v61));
                    if (contact_normal[1] >= 2896)
                    {
                        destination = (r_u32((actor + 12)) + 404);
                        w_u32(destination, r_u32(destination) | (uint32)(0x100000));
                    }
                    v154 = sub_800C6D4C(contact_normal[0], (sint32)(0 - (uint32)contact_projection));
                    v155 = sub_800C6D4C(contact_normal[1], (sint32)(0 - (uint32)contact_projection));
                    v156 = sub_800C6D4C(contact_normal[2], (sint32)(0 - (uint32)contact_projection));
                }
                {
                    destination = (r_u32((actor + 12)) + 80);
                    w_u32(destination, r_u32(destination) + (uint32)(v154));
                }
                {
                    destination = (r_u32((actor + 12)) + 84);
                    w_u32(destination, r_u32(destination) + (uint32)(v155));
                }
                v63 = route_length;
                {
                    destination = (r_u32((actor + 12)) + 88);
                    w_u32(destination, r_u32(destination) + (uint32)(v156));
                }
                w_u32((cached_property + 172), (uint32)(0));
                w_u32((cached_property + 176), (uint32)(0));
                if (v63 || route_start[1] == route_end[1])
                {
                    v158 = r_s32(0x800122B4);
                    v159 = r_s32(0x800122B8);
                    v160 = r_s32(0x800122BC);
                    v161 = r_s32(0x800122C0);
                    v65 = (r_u32((actor + 12)));
                    v166 = r_s32(v65 + 80);
                    v66 = r_s32(v65 + 84);
                    v67 = r_s32(v65 + 88);
                    v68 = r_s32(v65 + 92);
                    v167 = v66;
                    v168 = v67;
                    v169 = v68;
                    v69 = sf_6fed0_coordinate_step(v166);
                    v166 = v69;
                    v70 = sf_6fed0_coordinate_step(v167);
                    v167 = v70;
                    v71 = sf_6fed0_coordinate_step(v168);
                    v168 = v71;
                    v170 = (sint32)((uint32)entity_position[0] + (uint32)v166);
                    v172 = (sint32)((uint32)entity_position[2] + (uint32)v71);
                    v171 = (sint32)((uint32)entity_position[1] + (uint32)v167);
                    v174 = (sint32)((uint32)entity_position[1] + (uint32)v167 - (uint32)route_start[1]);
                    v175 = (sint32)((uint32)entity_position[2] + (uint32)v71 - (uint32)route_start[2]);
                    v173 = (sint32)((uint32)entity_position[0] + (uint32)v166 - (uint32)route_start[0]);
                    if (route_start[0] == route_end[0] && route_start[1] == route_end[1] && route_start[2] == route_end[2])
                    {
                        v158 = (sint32)(0 - ((uint32)v173 << 12));
                        v159 = 0;
                        v160 = (sint32)(0 - ((uint32)v175 << 12));
                    }
                    else
                    {
                        v72 = (sint32)((uint32)v173 * (uint32)route_tangent[0] + (uint32)v175 * (uint32)route_tangent[2]);
                        v179 = v72;
                        if (v72 >= -6)
                        {
                            v82 = (sint32)((uint32)v173 * (uint32)route_tangent[2]);
                            if ((sint32)((uint32)route_length + 6) >= v72)
                            {
                                v176 = route_tangent[2];
                                v177 = 0;
                                v178 = (sint32)(0 - (uint32)route_tangent[0]);
                                v92 = (sint32)((uint32)v175 * (0 - (uint32)route_tangent[0]));
                                v93 = (sint32)((uint32)v82 + (uint32)v92);
                                if (v93 < 0)
                                    v93 = (sint32)(0 - (uint32)v93);
                                v180 = (sint32)((uint32)v82 + (uint32)v92);
                                if (v93 >= 26209)
                                {
                                    v158 = sub_800C6D4C(route_tangent[2], (sint32)(0 - ((uint32)v82 + (uint32)v92)));
                                    v159 = sub_800C6D4C(v177, (sint32)(0 - (uint32)v180));
                                    v160 = sub_800C6D4C(v178, (sint32)(0 - (uint32)v180));
                                }
                            }
                            else
                            {
                                v83 = (sint32)((uint32)route_end[1] - (uint32)v171);
                                v158 = (sint32)(((uint32)route_end[0] - (uint32)v170) << 12);
                                if (v83 < 0)
                                    v83 = 0;
                                v159 = (sint32)((uint32)v83 << 12);
                                v160 = (sint32)(((uint32)route_end[2] - (uint32)v172) << 12);
                                if (contact_normal[1] < 2896 && route_start[1] >= route_end[1])
                                {
                                    w_u8((r_u32((r_u32((actor + 12)) + 408)) + 68), (uint8)(1));
                                    v84 = (r_u32((r_u32((actor + 12)) + 408)));
                                    v85 = route_end[1];
                                    v86 = route_end[2];
                                    v87 = route_end[3];
                                    w_u32(v84 + 72, (uint32)(route_end[0]));
                                    w_u32(v84 + 76, (uint32)(v85));
                                    w_u32(v84 + 80, (uint32)(v86));
                                    w_u32(v84 + 84, (uint32)(v87));
                                    v88 = (r_u32((r_u32((actor + 12)) + 408)));
                                    v89 = route_end[1];
                                    v90 = route_end[2];
                                    v91 = route_end[3];
                                    w_u32(v88 + 88, (uint32)(route_end[0]));
                                    w_u32(v88 + 92, (uint32)(v89));
                                    w_u32(v88 + 96, (uint32)(v90));
                                    w_u32(v88 + 100, (uint32)(v91));
                                }
                            }
                        }
                        else
                        {
                            v158 = (sint32)(0 - ((uint32)v173 << 12));
                            if (v174 > 0)
                                v73 = 0;
                            else
                                v73 = (sint32)(0 - ((uint32)v174 << 12));
                            v159 = v73;
                            v160 = (sint32)(0 - ((uint32)v175 << 12));
                            if (contact_normal[1] < 2896 && route_end[1] >= route_start[1])
                            {
                                w_u8((r_u32((r_u32((actor + 12)) + 408)) + 68), (uint8)(1));
                                v74 = (r_u32((r_u32((actor + 12)) + 408)));
                                v75 = route_start[1];
                                v76 = route_start[2];
                                v77 = route_start[3];
                                w_u32(v74 + 72, (uint32)(route_start[0]));
                                w_u32(v74 + 76, (uint32)(v75));
                                w_u32(v74 + 80, (uint32)(v76));
                                w_u32(v74 + 84, (uint32)(v77));
                                v78 = (r_u32((r_u32((actor + 12)) + 408)));
                                v79 = route_start[1];
                                v80 = route_start[2];
                                v81 = route_start[3];
                                w_u32(v78 + 88, (uint32)(route_start[0]));
                                w_u32(v78 + 92, (uint32)(v79));
                                w_u32(v78 + 96, (uint32)(v80));
                                w_u32(v78 + 100, (uint32)(v81));
                            }
                        }
                    }
                    {
                        destination = (r_u32((actor + 12)) + 80);
                        w_u32(destination, r_u32(destination) + (uint32)(v158));
                    }
                    {
                        destination = (r_u32((actor + 12)) + 84);
                        w_u32(destination, r_u32(destination) + (uint32)(v159));
                    }
                    {
                        destination = (r_u32((actor + 12)) + 88);
                        w_u32(destination, r_u32(destination) + (uint32)(v160));
                    }
                }
                sub_80048F3C(actor, 1, 0);
                v94 = (r_u32((actor + 12)));
                v166 = r_s32(v94);
                v95 = r_s32(v94 + 4);
                v96 = r_s32(v94 + 8);
                v97 = r_s32(v94 + 12);
                v167 = v95;
                v168 = v96;
                v169 = v97;
                v170 = (sint32)((uint32)route_end[0] - (uint32)route_start[0]);
                v171 = (sint32)((uint32)route_end[1] - (uint32)route_start[1]);
                v172 = (sint32)((uint32)route_end[2] - (uint32)route_start[2]);
                if (route_end[0] == route_start[0] && (v98 = route_start[1], route_end[2] == route_start[2]))
                {
                    if (route_end[1] < route_start[1])
                        v98 = route_end[1];
                }
                else
                {
                    v99 = v170;
                    if (v170 < 0)
                        v99 = (sint32)(0 - (uint32)v170);
                    v100 = v172;
                    if (v172 < 0)
                        v100 = (sint32)(0 - (uint32)v172);
                    if (v100 >= v99)
                    {
                        v103 = (sint32)((uint32)v171 * ((uint32)v168 - (uint32)route_start[2]));
                        if (!v172)
                            sf_native_arithmetic_exception(0x8006FED0, 0x80070F00);
                        if (v172 == -1 && v103 == 0x80000000)
                            sf_native_arithmetic_exception(0x8006FED0, 0x80070F18);
                        v102 = v103 / v172;
                    }
                    else
                    {
                        v101 = (sint32)((uint32)v171 * ((uint32)v166 - (uint32)route_start[0]));
                        if (!v170)
                            sf_native_arithmetic_exception(0x8006FED0, 0x80070EAC);
                        if (v170 == -1 && v101 == 0x80000000)
                            sf_native_arithmetic_exception(0x8006FED0, 0x80070EC4);
                        v102 = v101 / v170;
                    }
                    v98 = (sint32)((uint32)route_start[1] + (uint32)v102);
                }
                w_u32((r_u32((actor + 12)) + 300), (uint32)(v98));
                sub_8006F8C0(actor);
                sub_8006FB70(actor, contact_projection);
                return sub_8006FC48(actor);
            }
        }
    }
    return result;
}

// FUNCTION_MARKER 0x800C4B1Cu 0x800c4b1c
/* full static MIPS/pseudocode audit: audio-command-dispatch-audit.json */
sint32 sub_800C4B1C(sint16 sequence, sint16 channel, sint16 token)
{
    FUNCTION_MARKER(0x800C4B1C, "SCUS_942.40");
    uint32 channel_offset = (uint32)channel;
    uint32 skip_address = 0x8010DF8C + channel_offset;
    uint32 remaining_address = 0x8010DFAC + channel_offset;
    uint32 state_address = 0x8010DFCC + channel_offset;
    uint32 selected_address = 0x8010DFEC + channel_offset;
    uint32 row, column, group, selected, macro, ordinal, mask, track;
    sint32 remaining, state, skip, count, threshold, lower, upper;
    sint16 volume, pan, left, right;

    if (sequence == -1)
    {
        for (column = 0; column < 8; ++column)
            w_u8(0x80116867 - column, 0);
        for (row = 0; row < 32; ++row)
        {
            w_u8(0x8010DF8C + row, 0);
            w_u8(0x8010DFAC + row, 0);
            w_u8(0x8010DFCC + row, 0);
            w_u8(0x8010DFEC + row, 0);
            w_u32(0x8010DF0C + 4 * row, 0);
        }
        for (row = 0; row < 832; row += 52)
        {
            w_u8(0x80121FE8 + row, 0);
            w_u8(0x80121FE9 + row, 0);
            for (column = 0; column < 16; ++column)
            {
                w_u8(0x80121FEA + row + column, 0);
                w_u8(0x80121FFA + row + column, 0);
                w_u8(0x8012200A + row + column, 0);
            }
            w_u8(0x8012201A + row, 0);
            w_u8(0x8012201B + row, 0);
        }
        w_u8(0x80116422, 0);
        return 0;
    }

    if (r_u8(remaining_address))
    {
        state = r_u8(state_address);
        switch (state)
        {
            case 3:
                if (!r_u8(skip_address))
                {
                    selected = r_u8(selected_address);
                    w_u8(0x80121FE8 + 52 * selected, token);
                }
                else
                    w_u8(selected_address, token);
                w_u8(remaining_address, 1);
                w_u8(state_address, 11);
                return 0;
            case 11:
                if (!r_u8(skip_address))
                {
                    selected = r_u8(selected_address);
                    w_u8(0x80121FE9 + 52 * selected, token);
                    selected = r_u8(selected_address);
                    count = r_u8(0x80121FE8 + 52 * selected);
                }
                else
                    count = r_u8(selected_address);
                w_u8(remaining_address, 3 * count);
                w_u8(state_address, 4);
                return 0;
            case 4:
                if (!r_u8(skip_address))
                {
                    remaining = r_u8(remaining_address);
                    ordinal = (remaining - 1) / 3;
                    column = remaining % 3;
                    selected = r_u8(selected_address);
                    group = column == 0 ? 0x80121FEA : (column == 2 ? 0x80121FFA : 0x8012200A);
                    w_u8(group + 52 * selected + ordinal, token);
                }
                remaining = (uint8)(r_u8(remaining_address) - 1);
                w_u8(remaining_address, remaining);
                if (!remaining && r_u8(skip_address) == 1)
                    w_u8(skip_address, 0);
                return 0;
            case 1:
                skip = r_u8(skip_address);
                if (!skip)
                {
                    selected = r_u8(selected_address);
                    w_u8(0x80116868 + selected, token);
                }
                else if (skip == 1)
                    w_u8(skip_address, 0);
                break;
            case 2:
            case 8:
            case 9:
            case 10:
                skip = r_u8(skip_address);
                if (skip)
                {
                    if (skip == 1)
                        w_u8(skip_address, 0);
                }
                else
                {
                    if (state == 2)
                    {
                        selected = r_u8(selected_address);
                        threshold = r_u8(0x80116868 + selected);
                    }
                    else
                        threshold = r_s32(0x80116418);
                    if ((state == 2 || state == 9) ? threshold != token : (state == 8 ? threshold < token + 1 : token - 1 < threshold))
                        w_u8(skip_address, 1);
                }
                break;
            case 12:
            case 13:
                skip = r_u8(skip_address);
                remaining = r_u8(remaining_address);
                if (skip)
                {
                    if (remaining == 1 && skip == 1)
                        w_u8(skip_address, 0);
                }
                else if (remaining == 2)
                    w_u8(selected_address, token - 1);
                else
                {
                    selected = r_u8(selected_address);
                    threshold = r_u8(0x80116868 + selected);
                    if (state == 12 ? token - 1 < threshold : threshold < token + 1)
                        w_u8(skip_address, 1);
                }
                break;
            case 14:
                w_u8(selected_address, token - 1);
                w_u8(remaining_address, 1);
                w_u8(state_address, 15);
                return 0;
            case 15:
                selected = r_u8(selected_address);
                w_u8(remaining_address, 1);
                w_u8(state_address, 16);
                w_u32(0x80134238 + 20 * selected, token);
                return 0;
            case 16:
                selected = r_u8(selected_address);
                remaining = r_u8(remaining_address);
                w_u8(0x8013423B + 20 * selected + remaining, token);
                selected = r_u8(selected_address);
                remaining = r_u8(remaining_address);
                count = r_s32(0x80134238 + 20 * selected);
                remaining = (uint8)(remaining + 1);
                w_u8(remaining_address, remaining);
                if (count < remaining)
                    w_u8(remaining_address, 0);
                return 0;
            default:
                return 0;
        }
        remaining = r_u8(remaining_address);
        w_u8(remaining_address, remaining - 1);
        return 0;
    }

    if (token < 0 || token >= 128)
        return 0;
    if (token <= 2)
    {
        w_u8(remaining_address, 1);
        w_u8(selected_address, 0);
        w_u8(state_address, token + 8);
        return 0;
    }
    if (token == 6 || token == 7)
    {
        w_u8(remaining_address, 2);
        w_u8(state_address, token + 6);
        return 0;
    }
    if (token == 9 || token == 10)
        return 0;
    if (token == 11)
    {
        w_u8(remaining_address, 1);
        w_u8(state_address, 14);
        return 0;
    }
    if (token >= 32 && token < 48)
    {
        w_u8(remaining_address, 1);
        w_u8(selected_address, token - 32);
        w_u8(state_address, 3);
        return 0;
    }
    if (token >= 96 && token < 104)
    {
        w_u8(remaining_address, 1);
        w_u8(selected_address, token - 96);
        w_u8(state_address, 1);
        return 0;
    }
    if (token >= 120)
    {
        w_u8(remaining_address, 1);
        w_u8(selected_address, token - 120);
        w_u8(state_address, 2);
        return 0;
    }

    skip = r_u8(skip_address);
    if (token == 4)
    {
        if (skip == 1)
            w_u8(skip_address, 2);
        return 0;
    }
    if (token == 5)
    {
        if (skip == 2)
            w_u8(skip_address, 0);
        return 0;
    }
    if (skip)
    {
        if (skip == 1)
            w_u8(skip_address, 0);
        return 0;
    }
    if (token == 3)
    {
        sub_800F74BC(sequence, channel);
        return 0;
    }
    if (token == 8)
    {
        w_u8(0x80116423, 1);
        return 0;
    }
    if (token < 16)
    {
        macro = 0x80134238 + 20 * (token - 12);
        count = r_s32(macro);
        w_u16(0x80116420, 1);
        if (count > 0)
        {
            sint32 item = 0;
            do
            {
                if (!r_s16(0x80116420))
                    break;
                sint16 command = r_u8(macro + 4 + item);
                sub_800C4B1C(sequence, channel, command);
                count = r_s32(macro);
                ++item;
                if (item >= count)
                    break;
            } while (1);
        }
        w_u16(0x80116420, 0);
        return 0;
    }
    if ((token >= 16 && token < 24) || (token >= 64 && token < 80))
    {
        w_u16(0x80116420, 0);
        sub_800F74BC(sequence, channel);
        volume = r_s16(0x8011641C);
        pan = r_s16(0x8011641E);
        sf_audio_mix_native(volume, pan, &left, &right, 1);
        if (token < 24)
        {
            sint16 current_track = r_u8(0x80116858 + token) - 1;
            sub_800F7AFC(sequence, current_track, left, right);
            current_track = r_u8(0x80116858 + token) - 1;
            sub_800F594C(sequence, current_track, 1, 0);
            count = r_u8(0x80116422);
            if (!count)
                return 0;
            count = r_u8(0x80116422);
        }
        else
        {
            sint16 current_track = token + 16 * r_u8(0x80116423) - 64;
            sub_800F7AFC(sequence, current_track, left, right);
            current_track = token + 16 * r_u8(0x80116423) - 64;
            sub_800F594C(sequence, current_track, 1, 0);
            count = r_u8(0x80116422);
            w_u8(0x80116423, 0);
            if (!count)
                return 0;
        }
        if (count > 0)
        {
            sint32 item = 0;
            do
            {
                track = r_u8(0x80116860 + item);
                sub_800F7AFC(sequence, track, left, right);
                ++item;
                track = r_u8(0x8011685F + item);
                sub_800F594C(sequence, track, 1, 0);
                count = r_u8(0x80116422);
            } while (item < count);
        }
        w_u8(0x80116422, 0);
        return 0;
    }
    if (token < 32)
    {
        sint32 mapped_track = r_u8(0x80116850 + token) - 1;
        count = r_u8(0x80116422);
        w_u8(0x80116860 + count, mapped_track);
        count = r_u8(0x80116422);
        w_u8(0x80116422, count + 1);
        return 0;
    }
    if (token < 64)
    {
        w_u8(selected_address, token - 48);
        group = 52 * (token - 48);
        selected = r_u8(0x80121FE9 + group);
        threshold = selected ? r_u8(0x80116867 + selected) : r_s32(0x80116418);
        selected = r_u8(selected_address);
        count = r_u8(0x80121FE8 + 52 * selected);
        if (count > 0)
        {
            sint32 item = 0;
            do
            {
                selected = r_u8(selected_address);
                group = 52 * selected;
                lower = r_u8(0x80121FFA + group + item) - 1;
                if (lower < threshold)
                {
                    upper = r_u8(0x8012200A + group + item) + 1;
                    if (threshold < upper)
                    {
                        track = r_u8(0x80121FEA + group + item);
                        mask = r_u32(0x8010DF0C + 4 * channel_offset);
                        mask &= ~(1u << ((track - 1) & 31));
                        w_u32(0x8010DF0C + 4 * channel_offset, mask);
                        goto next_track;
                    }
                }
                selected = r_u8(selected_address);
                track = r_u8(0x80121FEA + 52 * selected + item);
                mask = r_u32(0x8010DF0C + 4 * channel_offset);
                mask |= 1u << ((track - 1) & 31);
                w_u32(0x8010DF0C + 4 * channel_offset, mask);
            next_track:
                selected = r_u8(selected_address);
                count = r_u8(0x80121FE8 + 52 * selected);
                ++item;
            } while (item < count);
        }
        mask = r_u32(0x8010DF0C + 4 * channel_offset);
        sub_800F27A4(sequence, channel, mask);
        return 0;
    }
    if (token < 96)
    {
        sint32 mapped_track = token - 80 + 16 * r_u8(0x80116423);
        count = r_u8(0x80116422);
        w_u8(0x80116860 + count, mapped_track);
        count = r_u8(0x80116422);
        w_u8(0x80116423, 0);
        w_u8(0x80116422, count + 1);
        return 0;
    }
    if (token < 112)
    {
        count = r_u8(0x80116800 + token);
        if (count < 126)
            w_u8(0x80116800 + token, count + 1);
        return 0;
    }
    count = r_u8(0x801167F8 + token);
    if (count)
        w_u8(0x801167F8 + token, count - 1);
    return 0;
}
