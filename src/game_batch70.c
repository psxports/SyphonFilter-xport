#include "game_draft.h"
#include "batch.h"

/* actor aim and joint pose update */
typedef union sf_7A49C_object
{
    sint32 w[8];
    sint16 h[16];
    uint8 b[32];
} sf_7A49C_object;

static sint32 sf_aim_wrap_angle(sint32 angle)
{
    if (angle >= 2049)
        return (sint32)((uint32)angle - 4096);
    if (angle < -2048)
        return (sint32)((uint32)angle + 4096);
    return angle;
}

sint32 sub_8007A49C(uint32 request)
{
    FUNCTION_MARKER(0x8007A49C, "SCUS_942.40");
    uint32 actor;
    uint8 enabled;
    uint32 properties;
    uint32 target_position;
    sint32 v6;
    sint32 result;
    uint32 pose;
    uint32 model;
    uint32 root_matrix;
    uint32 bones;
    uint32 history_first, history_second;
    sint16 v12;
    uint32 bone_14;
    uint32 bone_13;
    uint32 bone_11;
    uint32 bone_8_initial;
    sint32 v17;
    sint32 v18;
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
    sint32 v36;
    sint32 v37;
    sint32 v38;
    sint32 v39;
    sint32 v40;
    sint32 v41;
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
    sint32 v54;
    sint32 v55;
    sint32 v56;
    sint32 v57;
    sint32 v58;
    sint32 v59;
    sint32 v60;
    uint32 v61;
    sint32 v62;
    sint32 v63;
    sint32 v64;
    sint32 v65;
    sint32 v66;
    sint32 v67;
    sint32 v68;
    sint32 v69;
    sint32 v70;
    sint32 v71;
    sint32 v72;
    sint32 v73;
    sint32 v74;
    sint32 v75;
    sint32 v76;
    sint32 v77;
    sint32 v78;
    sint32 v79;
    sint32 v80;
    sint32 v81;
    sint32 v82;
    sint32 v83;
    sint32 v84;
    sint32 v85;
    uint32 v86;
    sint32 v87;
    sint32 v99;
    sint32 v100;
    sint32 v101;
    sint32 v102;
    sint32 v103;
    sint32 v104;
    sint32 v105;
    sint32 v106;
    sint32 v107;
    sint32 v108;
    sint32 v109;
    sint32 v110;
    bool v111;
    sint32 v112;
    sint32 v113;
    sint32 v114;
    sint32 v115;
    sint32 v116;
    sint32 v117;
    sint32 v118;
    sint32 v119;
    sint32 v120;
    sint32 v121;
    sint32 v122;
    sint32 v123;
    sint32 v124;
    sint32 v125;
    sint32 v126;
    sint32 v127;
    sint32 v128;
    sint32 v129;
    sint32 v142;
    sint32 v143;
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
    sint32 v162;
    sint32 v163;
    sint32 v164;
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
    sint32 v184;
    sint32 v185;
    sint32 v186;
    sint32 v187;
    sint32 v188;
    sint32 v189;
    sint32 v190;
    sint32 v191;
    sint32 v192;
    sint32 v193;
    sint32 v194;
    sint32 v195;
    sint32 v196;
    sint32 v197;
    sint32 v198;
    sint32 v199;
    sint32 v200;
    sint32 v201;
    sint32 v202;
    uint32 v203;
    sint32 v204;
    sint32 v211;
    sint32 v212;
    sint32 v213;
    sint32 v214;
    sint32 v215;
    sint32 v216;
    sint32 v217;
    sint32 v218;
    sint32 v219;
    sint32 v220;
    sint32 v221;
    sint32 v222;
    sint32 v223;
    sint32 v224;
    sint32 v225;
    sint32 v226;
    sint32 v227;
    sint32 v228;
    uint32 v229;
    sint32 v230;
    sint32 v231;
    sint32 v232;
    sint32 v233;
    sint32 v234;
    sint32 v235;
    sint32 v236;
    sint32 v237;
    sint32 mode;
    bool has_target;
    uint8 adjusted_pose;
    uint8 aim_offset;
    uint32 bone_0;
    uint32 bone_9;
    uint32 bone_8;
    bool incompatible_mode;
    bool special_actor;
    sf_7A49C_object angleScratch;
    sf_7A49C_object delta;
    sf_7A49C_object rotationVector;
    sf_7A49C_object baseMatrix;
    sf_7A49C_object otherMatrix;
    sf_7A49C_object resultMatrix;
    sf_7A49C_object rightMatrix;
    sf_7A49C_object position;
    sf_7A49C_object relative;
    sf_7A49C_object baseAngles;
    sf_7A49C_object otherAngles;
    sf_7A49C_object rightAngles;
    sf_7A49C_object cachedAngles;
    sf_7A49C_object scratchAngles;
    sf_7A49C_object intermediateMatrix;
    sf_7A49C_object outputMatrix;
    sf_7A49C_object modelMatrix;
    sf_7A49C_object initialVector;
    sf_7A49C_object axisVector;
    sf_7A49C_object transformedVector;
    sf_7A49C_object basisVector;
    sf_7A49C_object scratchMatrixA;
    sf_7A49C_object scratchVector;
    sf_7A49C_object scratchMatrixB;
    sf_7A49C_object shortAngles;
    sf_7A49C_object pair;
    sf_7A49C_object distancePair;
    sf_7A49C_object dataVectorA;
    sf_7A49C_object dataVectorB;
    sf_7A49C_object dataVectorC;
    sf_7A49C_object dataVectorD;
    sf_7A49C_object dataVectorE;
    sf_7A49C_object dataVectorF;
    sf_7A49C_object dataVectorG;
    sf_7A49C_object dataVectorH;
    sf_7A49C_object dataVectorI;
    sf_7A49C_object dataVectorJ;
    sf_7A49C_object distanceOut;
    sf_7A49C_object dataVectorK;
    sf_7A49C_object dataVectorL;
    sf_7A49C_object dataVectorM;
    sf_7A49C_object nearDistance;
    sf_7A49C_object dataVectorN;
    sf_7A49C_object dataVectorO;
    baseMatrix.h[9] = 0;
    otherMatrix.h[9] = 0;
    modelMatrix.h[9] = 0;
    intermediateMatrix.h[9] = 0;
    outputMatrix.h[9] = 0;
    scratchMatrixA.h[9] = 0;
    baseAngles.w[3] = 0;
    otherAngles.w[3] = 0;
    special_actor = 0;
    has_target = (r_u32(request + 12)) != 0;
    mode = r_u32(request + 40);
    actor = r_u32(request + 4);
    enabled = r_u8(request + 44);
    properties = r_u32(actor + 16);
    target_position = request + 24;
    adjusted_pose = r_u8(request + 64);
    v6 = r_u8(properties + 8);
    aim_offset = r_u8(request + 72);
    if (v6 == 1)
        special_actor = ((r_u32(properties)) & 8) != 0;
    initialVector.w[0] = r_u32(0x80012330);
    initialVector.w[1] = r_u32(0x80012334);
    initialVector.w[2] = r_u32(0x80012338);
    result = r_u32(0x8001233C);
    initialVector.w[3] = result;
    if (actor)
    {
        result = r_u32(actor + 12);
        if (result)
        {
            pose = r_u32((uint32)(result) + 408);
            if (pose)
            {
                sub_800C777C(r_u32(r_u32((actor + 8)) + 12));
                model = r_u32(actor + 8);
                root_matrix = r_u32(model + 12);
                bones = r_u32(model + 24);
                bone_0 = r_u32(bones);
                v12 = r_u16(root_matrix);
                bone_14 = r_u32(bones + 56);
                bone_13 = r_u32(bones + 52);
                bone_9 = r_u32(bones + 36);
                bone_11 = r_u32(bones + 44);
                bone_8_initial = r_u32(bones + 32);
                baseMatrix.h[0] = v12;
                bone_8 = bone_8_initial;
                baseMatrix.h[1] = (sint32)(0 - (uint32)(r_u16(root_matrix + 2)));
                baseMatrix.h[2] = r_u16(root_matrix + 4);
                baseMatrix.h[3] = (sint32)(0 - (uint32)(r_u16(root_matrix + 6)));
                baseMatrix.h[4] = r_u16(root_matrix + 8);
                v17 = 0 - (uint32)(r_u16(root_matrix + 10));
                baseMatrix.h[5] = v17;
                baseMatrix.h[6] = r_u16(root_matrix + 12);
                baseMatrix.h[7] = (sint32)(0 - (uint32)(r_u16(root_matrix + 14)));
                baseMatrix.h[8] = r_u16(root_matrix + 16);
                baseMatrix.w[5] = r_u32(root_matrix + 20);
                baseMatrix.w[6] = 0 - (r_u32(root_matrix + 24));
                baseMatrix.w[7] = r_u32(root_matrix + 28);
                axisVector.w[0] = baseMatrix.h[2];
                axisVector.w[1] = (sint16)v17;
                axisVector.w[2] = baseMatrix.h[8];
                baseAngles.w[1] = sub_800EC124(baseMatrix.h[2], baseMatrix.h[8]);
                sf_vector_integer_pitch_native((const uint32 *)&axisVector.w[0], &baseAngles.w[0]);
                baseAngles.w[2] = 0;
                v18 = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 104);
                rotationVector.w[0] = 0 - (uint32)(v18);
                rotationVector.w[1] = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 106);
                v19 = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 108);
                ((uint16 *)(&axisVector.w[0]))[0] = v18;
                ((uint16 *)(&axisVector.w[0]))[1] = rotationVector.w[1];
                rotationVector.w[2] = 0 - (uint32)(v19);
                ((uint16 *)(&axisVector.w[1]))[0] = v19;
                RotMatrixYXZ((SVECTOR *)&axisVector.w[0], (MATRIX *)&modelMatrix);
                modelMatrix.h[1] = (sint32)(0 - (uint32)(modelMatrix.h[1]));
                modelMatrix.h[3] = (sint32)(0 - (uint32)(modelMatrix.h[3]));
                modelMatrix.h[5] = (sint32)(0 - (uint32)(modelMatrix.h[5]));
                modelMatrix.h[7] = (sint32)(0 - (uint32)(modelMatrix.h[7]));
                uint32 history_frame, current_frame;
                history_frame = r_u32(pose + 196);
                current_frame = r_u32(0x801169A4);
                if (current_frame != history_frame + 1)
                {
                    v20 = baseAngles.w[1];
                    v21 = baseAngles.w[2];
                    v22 = baseAngles.w[3];
                    w_u32(pose + 240, baseAngles.w[0]);
                    w_u32(pose + 244, v20);
                    w_u32(pose + 248, v21);
                    w_u32(pose + 252, v22);
                }
                history_frame = r_u32(pose + 200);
                current_frame = r_u32(0x801169A4);
                if (current_frame != history_frame + 1)
                {
                    v23 = baseAngles.w[1];
                    v24 = baseAngles.w[2];
                    v25 = baseAngles.w[3];
                    w_u32(pose + 256, baseAngles.w[0]);
                    w_u32(pose + 260, v23);
                    w_u32(pose + 264, v24);
                    w_u32(pose + 268, v25);
                }
                history_frame = r_u32(pose + 204);
                current_frame = r_u32(0x801169A4);
                if (current_frame != history_frame + 1)
                {
                    v26 = baseAngles.w[1];
                    v27 = baseAngles.w[2];
                    v28 = baseAngles.w[3];
                    w_u32(pose + 272, baseAngles.w[0]);
                    w_u32(pose + 276, v26);
                    w_u32(pose + 280, v27);
                    w_u32(pose + 284, v28);
                    v29 = baseAngles.w[1];
                    v30 = baseAngles.w[2];
                    v31 = baseAngles.w[3];
                    w_u32(pose + 288, baseAngles.w[0]);
                    w_u32(pose + 292, v29);
                    w_u32(pose + 296, v30);
                    w_u32(pose + 300, v31);
                }
                incompatible_mode = 0;
                if (enabled && (mode != 2))
                    incompatible_mode = mode == 2;
                otherMatrix.h[0] = r_u16(bone_14);
                otherMatrix.h[1] = (sint32)(0 - (uint32)(r_u16(bone_14 + 2)));
                otherMatrix.h[2] = r_u16(bone_14 + 4);
                otherMatrix.h[3] = (sint32)(0 - (uint32)(r_u16(bone_14 + 6)));
                otherMatrix.h[4] = r_u16(bone_14 + 8);
                otherMatrix.h[5] = (sint32)(0 - (uint32)(r_u16(bone_14 + 10)));
                otherMatrix.h[6] = r_u16(bone_14 + 12);
                otherMatrix.h[7] = (sint32)(0 - (uint32)(r_u16(bone_14 + 14)));
                otherMatrix.h[8] = r_u16(bone_14 + 16);
                otherMatrix.w[5] = r_u32(bone_14 + 20);
                otherMatrix.w[6] = 0 - (r_u32(bone_14 + 24));
                otherMatrix.w[7] = r_u32(bone_14 + 28);
                MulMatrix0((MATRIX *)&otherMatrix, (MATRIX *)&modelMatrix, (MATRIX *)&resultMatrix);
                otherMatrix.h[0] = (sint32)(0 - (uint32)(otherMatrix.h[0]));
                otherMatrix.h[3] = (sint32)(0 - (uint32)(otherMatrix.h[3]));
                otherMatrix.h[6] = (sint32)(0 - (uint32)(otherMatrix.h[6]));
                otherMatrix.h[2] = (sint32)(0 - (uint32)(otherMatrix.h[2]));
                otherMatrix.h[5] = (sint32)(0 - (uint32)(otherMatrix.h[5]));
                otherMatrix.h[8] = (sint32)(0 - (uint32)(otherMatrix.h[8]));
                axisVector.w[0] = 0 - (uint32)(resultMatrix.h[0]);
                resultMatrix.h[0] = (sint32)(0 - (uint32)(resultMatrix.h[0]));
                transformedVector.w[0] = resultMatrix.h[1];
                transformedVector.w[1] = resultMatrix.h[4];
                transformedVector.w[2] = resultMatrix.h[7];
                axisVector.w[1] = 0 - (uint32)(resultMatrix.h[3]);
                axisVector.w[2] = 0 - (uint32)(resultMatrix.h[6]);
                basisVector.w[0] = 0 - (uint32)(resultMatrix.h[2]);
                basisVector.w[1] = 0 - (uint32)(resultMatrix.h[5]);
                basisVector.w[2] = 0 - (uint32)(resultMatrix.h[8]);
                resultMatrix.h[3] = (sint32)(0 - (uint32)(resultMatrix.h[3]));
                resultMatrix.h[6] = (sint32)(0 - (uint32)(resultMatrix.h[6]));
                resultMatrix.h[2] = (sint32)(0 - (uint32)(resultMatrix.h[2]));
                resultMatrix.h[5] = (sint32)(0 - (uint32)(resultMatrix.h[5]));
                resultMatrix.h[8] = (sint32)(0 - (uint32)(resultMatrix.h[8]));
                w_u32(pose + 196, r_u32(0x801169A4));
                scratchMatrixA.w[0] = resultMatrix.h[0];
                scratchMatrixA.w[1] = resultMatrix.h[3];
                scratchMatrixA.w[2] = resultMatrix.h[6];
                scratchVector.w[0] = resultMatrix.h[1];
                scratchVector.w[1] = resultMatrix.h[4];
                scratchVector.w[2] = resultMatrix.h[7];
                scratchMatrixA.w[4] = resultMatrix.h[2];
                scratchMatrixA.w[5] = resultMatrix.h[5];
                scratchMatrixA.w[6] = resultMatrix.h[8];
                otherAngles.w[1] = sub_800EC124(resultMatrix.h[2], resultMatrix.h[8]);
                sf_vector_integer_pitch_native((const uint32 *)&scratchMatrixA.w[4], &otherAngles.w[0]);
                otherAngles.w[2] = 0;
                sf_vector_unorient_native(scratchMatrixA.w, (const uint32 *)otherAngles.w, scratchMatrixA.w);
                otherAngles.w[2] = sub_800EC124(scratchMatrixA.w[1], scratchMatrixA.w[0]);
                position.w[0] = r_u32(bone_11 + 20);
                position.w[1] = r_u32(bone_11 + 24);
                v32 = r_u32(bone_11 + 28);
                position.w[1] = 0 - (uint32)(position.w[1]);
                position.w[2] = v32;
                relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                relative.w[2] = (r_u32(request + 32)) - (uint32)(v32);
                angleScratch.w[1] = sub_800EC124(relative.w[0], relative.w[2]);
                sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                angleScratch.w[2] = 0;
                angleScratch.w[0] = 0;
                axisVector.w[0] = (r_u32(pose + 240)) - (uint32)(baseAngles.w[0]);
                axisVector.w[0] = sf_aim_wrap_angle(axisVector.w[0]);
                axisVector.w[1] = (r_u32(pose + 244)) - (uint32)(baseAngles.w[1]);
                axisVector.w[1] = sf_aim_wrap_angle(axisVector.w[1]);
                axisVector.w[2] = (r_u32(pose + 248)) - (uint32)(baseAngles.w[2]);
                axisVector.w[2] = sf_aim_wrap_angle(axisVector.w[2]);
                v36 = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                transformedVector.w[0] = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                if (((sint32)((uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]))) < 2049)
                {
                    v37 = (uint32)(v36) + (uint32)(4096);
                    if (v36 >= ((sint32)(0 - (uint32)(2048))))
                        goto LABEL_31;
                }
                else
                {
                    v37 = (uint32)(v36) - (uint32)(4096);
                }
                transformedVector.w[0] = v37;
            LABEL_31:
                v38 = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                transformedVector.w[1] = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                if (((sint32)((uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]))) < 2049)
                {
                    v39 = (uint32)(v38) + (uint32)(4096);
                    if (v38 >= ((sint32)(0 - (uint32)(2048))))
                        goto LABEL_35;
                }
                else
                {
                    v39 = (uint32)(v38) - (uint32)(4096);
                }
                transformedVector.w[1] = v39;
            LABEL_35:
                v40 = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                transformedVector.w[2] = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                if (((sint32)((uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]))) < 2049)
                {
                    v41 = (uint32)(v40) + (uint32)(4096);
                    if (v40 >= ((sint32)(0 - (uint32)(2048))))
                    {
                    LABEL_39:
                        if (enabled && has_target)
                        {
                            if (special_actor)
                            {
                                if (transformedVector.w[1] < 0)
                                {
                                    v42 = (uint32)(transformedVector.w[1]) + (uint32)(739);
                                    if (((sint32)((uint32)(transformedVector.w[1]) + (uint32)(739))) > 0)
                                        v42 = 0;
                                }
                                else
                                {
                                    v42 = (uint32)(transformedVector.w[1]) - (uint32)(739);
                                    if (((sint32)((uint32)(transformedVector.w[1]) - (uint32)(739))) < 0)
                                        v42 = 0;
                                }
                                goto LABEL_50;
                            }
                            if (mode != 1)
                                goto LABEL_53;
                            if (transformedVector.w[1] > 0)
                            {
                                v42 = transformedVector.w[1] / 3;
                            LABEL_50:
                                transformedVector.w[1] = v42;
                                goto LABEL_53;
                            }
                            if (transformedVector.w[1] < 0)
                                transformedVector.w[1] = ((sint32)((uint32)(120) * (uint32)(transformedVector.w[1]))) / 180;
                        }
                    LABEL_53:
                        initialVector.w[0] = transformedVector.w[0];
                        initialVector.w[1] = transformedVector.w[1];
                        initialVector.w[2] = transformedVector.w[2];
                        v43 = (uint32)(otherAngles.w[0]) - (uint32)(baseAngles.w[0]);
                        cachedAngles.w[0] = (uint32)(otherAngles.w[0]) - (uint32)(baseAngles.w[0]);
                        if (((sint32)((uint32)(otherAngles.w[0]) - (uint32)(baseAngles.w[0]))) < 2049)
                        {
                            v44 = (uint32)(v43) + (uint32)(4096);
                            if (v43 >= ((sint32)(0 - (uint32)(2048))))
                                goto LABEL_57;
                        }
                        else
                        {
                            v44 = (uint32)(v43) - (uint32)(4096);
                        }
                        cachedAngles.w[0] = v44;
                    LABEL_57:
                        v45 = (uint32)(otherAngles.w[1]) - (uint32)(baseAngles.w[1]);
                        cachedAngles.w[1] = (uint32)(otherAngles.w[1]) - (uint32)(baseAngles.w[1]);
                        if (((sint32)((uint32)(otherAngles.w[1]) - (uint32)(baseAngles.w[1]))) < 2049)
                        {
                            v46 = (uint32)(v45) + (uint32)(4096);
                            if (v45 >= ((sint32)(0 - (uint32)(2048))))
                                goto LABEL_61;
                        }
                        else
                        {
                            v46 = (uint32)(v45) - (uint32)(4096);
                        }
                        cachedAngles.w[1] = v46;
                    LABEL_61:
                        v47 = (uint32)(otherAngles.w[2]) - (uint32)(baseAngles.w[2]);
                        cachedAngles.w[2] = (uint32)(otherAngles.w[2]) - (uint32)(baseAngles.w[2]);
                        if (((sint32)((uint32)(otherAngles.w[2]) - (uint32)(baseAngles.w[2]))) < 2049)
                        {
                            v48 = (uint32)(v47) + (uint32)(4096);
                            if (v47 >= ((sint32)(0 - (uint32)(2048))))
                                goto LABEL_65;
                        }
                        else
                        {
                            v48 = (uint32)(v47) - (uint32)(4096);
                        }
                        cachedAngles.w[2] = v48;
                    LABEL_65:
                        v49 = (uint32)(axisVector.w[0]) + (uint32)(cachedAngles.w[0]);
                        v50 = (uint32)(axisVector.w[1]) + (uint32)(cachedAngles.w[1]);
                        axisVector.w[0] = (uint32)(axisVector.w[0]) + (uint32)(cachedAngles.w[0]);
                        axisVector.w[1] = (uint32)(axisVector.w[1]) + (uint32)(cachedAngles.w[1]);
                        axisVector.w[2] = (uint32)(axisVector.w[2]) + (uint32)(cachedAngles.w[2]);
                        transformedVector.w[0] = (uint32)(transformedVector.w[0]) + (uint32)(cachedAngles.w[0]);
                        transformedVector.w[1] = (uint32)(transformedVector.w[1]) + (uint32)(cachedAngles.w[1]);
                        transformedVector.w[2] = (uint32)(transformedVector.w[2]) + (uint32)(cachedAngles.w[2]);
                        if (adjusted_pose)
                        {
                            v51 = (uint32)(v49) - (uint32)(56);
                            if (mode == 2)
                                v51 = (uint32)(v49) - (uint32)(64);
                            axisVector.w[0] = v51;
                            axisVector.w[1] = (uint32)(v50) + (uint32)(99);
                        }
                        if ((!enabled) || (!has_target))
                        {
                            transformedVector.w[0] = cachedAngles.w[0];
                            transformedVector.w[1] = cachedAngles.w[1];
                            transformedVector.w[2] = cachedAngles.w[2];
                            transformedVector.w[3] = 0;
                        }
                        if (!aim_offset)
                        {
                        LABEL_88:
                            v63 = 0 - (uint32)(682);
                            if ((axisVector.w[0] < ((sint32)(0 - (uint32)(682)))) || ((v63 = 682, axisVector.w[0] >= 683)))
                                axisVector.w[0] = v63;
                            v64 = 0 - (uint32)(625);
                            if ((axisVector.w[1] < ((sint32)(0 - (uint32)(625)))) || ((v64 = 625, axisVector.w[1] >= 626)))
                                axisVector.w[1] = v64;
                            v65 = 0 - (uint32)(682);
                            if ((transformedVector.w[0] < ((sint32)(0 - (uint32)(682)))) || ((v65 = 682, transformedVector.w[0] >= 683)))
                                transformedVector.w[0] = v65;
                            v66 = 0 - (uint32)(625);
                            if ((transformedVector.w[1] < ((sint32)(0 - (uint32)(625)))) || ((v66 = 625, transformedVector.w[1] >= 626)))
                                transformedVector.w[1] = v66;
                            delta.w[0] = (uint32)(transformedVector.w[0]) - (uint32)(axisVector.w[0]);
                            delta.w[1] = (uint32)(transformedVector.w[1]) - (uint32)(axisVector.w[1]);
                            delta.w[2] = (uint32)(transformedVector.w[2]) - (uint32)(axisVector.w[2]);
                            if (((sint32)((uint32)(transformedVector.w[0]) - (uint32)(axisVector.w[0]))) < 0)
                                v67 = 0 - (uint32)(((sint32)((uint32)(axisVector.w[0]) - (uint32)(transformedVector.w[0]))) >> 2);
                            else
                                v67 = ((sint32)((uint32)(transformedVector.w[0]) - (uint32)(axisVector.w[0]))) >> 2;
                            delta.w[0] = v67;
                            if (delta.w[1] < 0)
                                v68 = 0 - (uint32)(((sint32)(0 - (uint32)(delta.w[1]))) >> 2);
                            else
                                v68 = delta.w[1] >> 2;
                            delta.w[1] = v68;
                            axisVector.w[1] = (uint32)(axisVector.w[1]) + (uint32)(v68);
                            axisVector.w[0] = (uint32)(axisVector.w[0]) + (uint32)(delta.w[0]);
                            axisVector.w[2] = (uint32)(axisVector.w[2]) + (uint32)(delta.w[2]);
                            w_u32(pose + 240, (sint32)((uint32)(axisVector.w[0]) - (uint32)(cachedAngles.w[0])));
                            w_u32(pose + 244, (sint32)((uint32)(axisVector.w[1]) - (uint32)(cachedAngles.w[1])));
                            v69 = r_u32(pose + 240);
                            w_u32(pose + 248, (sint32)((uint32)(axisVector.w[2]) - (uint32)(cachedAngles.w[2])));
                            v70 = (uint32)(v69) + (uint32)(baseAngles.w[0]);
                            w_u32(pose + 240, v70);
                            if (v70 < 2049)
                            {
                                v71 = (uint32)(v70) + (uint32)(4096);
                                if (v70 >= ((sint32)(0 - (uint32)(2048))))
                                    goto LABEL_110;
                            }
                            else
                            {
                                v71 = (uint32)(v70) - (uint32)(4096);
                            }
                            w_u32(pose + 240, v71);
                        LABEL_110:
                            v72 = (r_u32(pose + 244)) + (uint32)(baseAngles.w[1]);
                            w_u32(pose + 244, v72);
                            if (v72 < 2049)
                            {
                                v73 = (uint32)(v72) + (uint32)(4096);
                                if (v72 >= ((sint32)(0 - (uint32)(2048))))
                                    goto LABEL_114;
                            }
                            else
                            {
                                v73 = (uint32)(v72) - (uint32)(4096);
                            }
                            w_u32(pose + 244, v73);
                        LABEL_114:
                            v74 = (r_u32(pose + 248)) + (uint32)(baseAngles.w[2]);
                            w_u32(pose + 248, v74);
                            if (v74 < 2049)
                            {
                                v75 = (uint32)(v74) + (uint32)(4096);
                                if (v74 >= ((sint32)(0 - (uint32)(2048))))
                                    goto LABEL_118;
                            }
                            else
                            {
                                v75 = (uint32)(v74) - (uint32)(4096);
                            }
                            w_u32(pose + 248, v75);
                        LABEL_118:
                            w_u32(pose + 248, 0);
                            scratchAngles.w[2] = 0;
                            v76 = (uint32)(axisVector.w[1]) - (uint32)(cachedAngles.w[1]);
                            scratchAngles.w[0] = (uint32)(axisVector.w[0]) - (uint32)(cachedAngles.w[0]);
                            scratchAngles.w[1] = (uint32)(axisVector.w[1]) - (uint32)(cachedAngles.w[1]);
                            ((uint16 *)(&scratchVector.w[0]))[0] = (sint32)((uint32)(cachedAngles.w[0]) - (uint32)(axisVector.w[0]));
                            if (incompatible_mode)
                            {
                                ((uint16 *)(&scratchVector.w[1]))[0] = 0;
                                scratchAngles.w[1] = (uint32)(v76) + (uint32)(baseAngles.w[1]);
                                ((uint16 *)(&scratchVector.w[0]))[1] = (sint32)((uint32)(v76) + (uint32)(baseAngles.w[1]));
                                RotMatrixYXZ((SVECTOR *)&scratchVector.w[0], (MATRIX *)&outputMatrix);
                                outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[1]));
                                outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[3]));
                                outputMatrix.h[5] = (sint32)(0 - (uint32)(outputMatrix.h[5]));
                                outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[7]));
                            }
                            else
                            {
                                ((uint16 *)(&scratchVector.w[0]))[1] = (sint32)((uint32)(axisVector.w[1]) - (uint32)(cachedAngles.w[1]));
                                ((uint16 *)(&scratchVector.w[1]))[0] = 0;
                                RotMatrixYXZ((SVECTOR *)&scratchVector.w[0], (MATRIX *)&intermediateMatrix);
                                intermediateMatrix.h[1] = (sint32)(0 - (uint32)(intermediateMatrix.h[1]));
                                intermediateMatrix.h[3] = (sint32)(0 - (uint32)(intermediateMatrix.h[3]));
                                intermediateMatrix.h[5] = (sint32)(0 - (uint32)(intermediateMatrix.h[5]));
                                intermediateMatrix.h[7] = (sint32)(0 - (uint32)(intermediateMatrix.h[7]));
                                MulMatrix0((MATRIX *)&baseMatrix, (MATRIX *)&intermediateMatrix, (MATRIX *)&outputMatrix);
                            }
                            v77 = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 112);
                            rotationVector.w[0] = 0 - (uint32)(v77);
                            rotationVector.w[1] = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 114);
                            v78 = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 116);
                            ((uint16 *)(&scratchVector.w[0]))[0] = v77;
                            ((uint16 *)(&scratchVector.w[0]))[1] = rotationVector.w[1];
                            rotationVector.w[2] = 0 - (uint32)(v78);
                            ((uint16 *)(&scratchVector.w[1]))[0] = v78;
                            RotMatrixYXZ((SVECTOR *)&scratchVector.w[0], (MATRIX *)&scratchMatrixA);
                            ((uint16 *)(&scratchMatrixA.w[0]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixA.w[0]))[1]));
                            ((uint16 *)(&scratchMatrixA.w[1]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixA.w[1]))[1]));
                            ((uint16 *)(&scratchMatrixA.w[2]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixA.w[2]))[1]));
                            scratchMatrixA.h[7] = (sint32)(0 - (uint32)(scratchMatrixA.h[7]));
                            MulMatrix0((MATRIX *)&outputMatrix, (MATRIX *)&scratchMatrixA, (MATRIX *)&outputMatrix);
                            MulMatrix0((MATRIX *)&outputMatrix, (MATRIX *)&modelMatrix, (MATRIX *)&outputMatrix);
                            scratchMatrixB.w[0] = outputMatrix.h[1];
                            scratchMatrixB.w[1] = outputMatrix.h[4];
                            scratchMatrixB.w[2] = outputMatrix.h[7];
                            scratchVector.w[0] = outputMatrix.h[0];
                            scratchVector.w[1] = outputMatrix.h[3];
                            scratchVector.w[2] = outputMatrix.h[6];
                            scratchMatrixB.w[4] = outputMatrix.h[2];
                            scratchMatrixB.w[5] = outputMatrix.h[5];
                            scratchMatrixB.w[6] = outputMatrix.h[8];

                            sf_model_rotation_native(bone_13, 0, (const uint16 *)outputMatrix.h);
                            scratchMatrixB.w[0] = outputMatrix.h[1];
                            scratchMatrixB.w[1] = outputMatrix.h[4];
                            scratchMatrixB.w[2] = outputMatrix.h[7];
                            scratchVector.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                            scratchVector.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                            scratchVector.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                            scratchMatrixB.w[4] = 0 - (uint32)(outputMatrix.h[2]);
                            scratchMatrixB.w[5] = 0 - (uint32)(outputMatrix.h[5]);
                            scratchMatrixB.w[6] = 0 - (uint32)(outputMatrix.h[8]);
                            outputMatrix.h[0] = (sint32)(0 - (uint32)(outputMatrix.h[0]));
                            outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[3]));
                            outputMatrix.h[6] = (sint32)(0 - (uint32)(outputMatrix.h[6]));
                            outputMatrix.h[2] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                            outputMatrix.h[5] = (sint32)(0 - (uint32)(outputMatrix.h[5]));
                            outputMatrix.h[8] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                            sub_800DB9C0(bone_13);
                            resultMatrix.h[0] = r_u16(bone_13);
                            v79 = 0 - (uint32)(r_u16(bone_13 + 2));
                            resultMatrix.h[1] = v79;
                            resultMatrix.h[2] = r_u16(bone_13 + 4);
                            v80 = (sint16)(0 - (uint16)resultMatrix.h[2]);
                            v81 = 0 - (uint32)(r_u16(bone_13 + 6));
                            resultMatrix.h[3] = v81;
                            resultMatrix.h[4] = r_u16(bone_13 + 8);
                            v82 = 0 - (uint32)(r_u16(bone_13 + 10));
                            resultMatrix.h[5] = v82;
                            resultMatrix.h[6] = r_u16(bone_13 + 12);
                            v83 = 0 - (uint32)(r_u16(bone_13 + 14));
                            resultMatrix.h[7] = v83;
                            resultMatrix.h[8] = r_u16(bone_13 + 16);
                            resultMatrix.w[5] = r_u32(bone_13 + 20);
                            resultMatrix.w[6] = 0 - (r_u32(bone_13 + 24));
                            v84 = r_u32(bone_13 + 28);
                            v85 = (sint16)(0 - (uint16)resultMatrix.h[8]);
                            scratchMatrixA.w[0] = (sint16)v79;
                            scratchMatrixA.w[1] = resultMatrix.h[4];
                            scratchMatrixA.w[2] = (sint16)v83;
                            resultMatrix.w[7] = v84;
                            scratchMatrixA.w[5] = (sint16)(0 - (uint16)v82);
                            resultMatrix.h[5] = (sint32)(0 - (uint32)((sint16)v82));
                            scratchMatrixA.w[4] = v80;
                            scratchMatrixA.w[6] = v85;
                            resultMatrix.h[0] = (sint32)(0 - (uint32)(resultMatrix.h[0]));
                            resultMatrix.h[3] = (sint32)(0 - (uint32)((sint16)v81));
                            resultMatrix.h[6] = (sint32)(0 - (uint32)(resultMatrix.h[6]));
                            resultMatrix.h[1] = v79;
                            resultMatrix.h[7] = v83;
                            resultMatrix.h[2] = (sint32)(0 - (uint32)(resultMatrix.h[2]));
                            resultMatrix.h[8] = (sint32)(0 - (uint32)(resultMatrix.h[8]));
                            basisVector.w[0] = v80;
                            basisVector.w[1] = scratchMatrixA.w[5];
                            basisVector.w[2] = v85;
                            otherAngles.w[1] = sub_800EC124(v80, v85);
                            sf_vector_integer_pitch_native((const uint32 *)&basisVector.w[0], &otherAngles.w[0]);
                            otherAngles.w[2] = 0;
                            if (!has_target)
                                goto LABEL_483;
                            v86 = bone_0;
                            w_u32(pose + 200, r_u32(0x801169A4));
                            sub_800DB9C0(v86);
                            position.w[0] = r_u32(bone_0 + 20);
                            position.w[1] = r_u32(bone_0 + 24);
                            v87 = r_u32(bone_0 + 28);
                            position.w[1] = 0 - (uint32)(position.w[1]);
                            position.w[2] = v87;
                            relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                            relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                            relative.w[2] = (r_u32(request + 32)) - (uint32)(v87);
                            angleScratch.w[1] = sub_800EC124(relative.w[0], relative.w[2]);
                            sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                            angleScratch.w[2] = 0;
                            scratchMatrixA.w[4] = (uint32)(otherAngles.w[0]) - (r_u32(pose + 224));
                            scratchMatrixA.w[4] = sf_aim_wrap_angle(scratchMatrixA.w[4]);
                            scratchMatrixA.w[5] = (uint32)(otherAngles.w[1]) - (r_u32(pose + 228));
                            scratchMatrixA.w[5] = sf_aim_wrap_angle(scratchMatrixA.w[5]);
                            scratchMatrixA.w[6] = (uint32)(otherAngles.w[2]) - (r_u32(pose + 232));
                            scratchMatrixA.w[6] = sf_aim_wrap_angle(scratchMatrixA.w[6]);
                            history_first = r_u32(pose + 256);
                            history_second = r_u32(pose + 224);
                            basisVector.w[0] = history_first - history_second;
                            basisVector.w[0] = sf_aim_wrap_angle(basisVector.w[0]);
                            history_first = r_u32(pose + 260);
                            history_second = r_u32(pose + 228);
                            basisVector.w[1] = history_first - history_second;
                            basisVector.w[1] = sf_aim_wrap_angle(basisVector.w[1]);
                            history_first = r_u32(pose + 264);
                            history_second = r_u32(pose + 232);
                            basisVector.w[2] = history_first - history_second;
                            basisVector.w[2] = sf_aim_wrap_angle(basisVector.w[2]);
                            basisVector.w[0] = (uint32)(basisVector.w[0]) - (uint32)(scratchMatrixA.w[4]);
                            basisVector.w[2] = (uint32)(basisVector.w[2]) - (uint32)(scratchMatrixA.w[6]);
                            basisVector.w[1] = (uint32)(basisVector.w[1]) - (uint32)(scratchMatrixA.w[5]);
                            scratchVector.w[0] = (uint32)(otherAngles.w[0]) - (r_u32(pose + 240));
                            scratchVector.w[0] = sf_aim_wrap_angle(scratchVector.w[0]);
                            scratchVector.w[1] = (uint32)(otherAngles.w[1]) - (r_u32(pose + 244));
                            scratchVector.w[1] = sf_aim_wrap_angle(scratchVector.w[1]);
                            scratchVector.w[2] = (uint32)(otherAngles.w[2]) - (r_u32(pose + 248));
                            scratchVector.w[2] = sf_aim_wrap_angle(scratchVector.w[2]);
                            scratchMatrixA.w[0] = (uint32)(angleScratch.w[0]) - (r_u32(pose + 240));
                            scratchMatrixA.w[0] = sf_aim_wrap_angle(scratchMatrixA.w[0]);
                            scratchMatrixA.w[1] = (uint32)(angleScratch.w[1]) - (r_u32(pose + 244));
                            scratchMatrixA.w[1] = sf_aim_wrap_angle(scratchMatrixA.w[1]);
                            scratchMatrixA.w[2] = (uint32)(angleScratch.w[2]) - (r_u32(pose + 248));
                            if (scratchMatrixA.w[2] < 2049)
                            {
                                v99 = (uint32)(scratchMatrixA.w[2]) + (uint32)(4096);
                                if (scratchMatrixA.w[2] >= ((sint32)(0 - (uint32)(2048))))
                                {
                                LABEL_170:
                                    scratchMatrixA.w[0] = (uint32)(scratchMatrixA.w[0]) - (uint32)(scratchVector.w[0]);
                                    scratchMatrixA.w[1] = (uint32)(scratchMatrixA.w[1]) - (uint32)(scratchVector.w[1]);
                                    scratchMatrixA.w[2] = (uint32)(scratchMatrixA.w[2]) - (uint32)(scratchVector.w[2]);
                                    if (incompatible_mode && (otherAngles.w[0] > 0))
                                    {
                                        scratchMatrixB.w[0] = r_u32(root_matrix + 20);
                                        scratchMatrixB.w[1] = r_u32(root_matrix + 24);
                                        v100 = r_u32(root_matrix + 28);
                                        scratchMatrixB.w[1] = 0 - (uint32)(scratchMatrixB.w[1]);
                                        scratchMatrixB.w[2] = v100;
                                        sf_vector_planar_length_native_guest((const uint32 *)scratchMatrixB.w, (uint32)request + 24, &distancePair.w[0]);
                                        sf_vector_planar_length_native((const uint32 *)scratchMatrixB.w, (const uint32 *)position.w, &distancePair.w[1]);
                                        if (distancePair.w[0] < ((sint32)((uint32)(distancePair.w[1]) + (uint32)(32))))
                                        {
                                            scratchMatrixA.w[0] = 0;
                                            scratchMatrixA.w[2] = 0;
                                            v101 = (uint32)(baseAngles.w[1]) - (uint32)(otherAngles.w[1]);
                                            scratchMatrixA.w[1] = (uint32)(baseAngles.w[1]) - (uint32)(otherAngles.w[1]);
                                            if (((sint32)((uint32)(baseAngles.w[1]) - (uint32)(otherAngles.w[1]))) >= 2049)
                                            {
                                                v102 = (uint32)(v101) - (uint32)(4096);
                                            LABEL_176:
                                                scratchMatrixA.w[1] = v102;
                                                goto LABEL_177;
                                            }
                                            v102 = (uint32)(v101) + (uint32)(4096);
                                            if (v101 < ((sint32)(0 - (uint32)(2048))))
                                                goto LABEL_176;
                                        }
                                    }
                                LABEL_177:
                                    if ((!(r_u8(request + 16))) && (r_u32(request + 40)))
                                        basisVector.w[0] = (uint32)(basisVector.w[0]) + (uint32)(56);
                                    if (adjusted_pose)
                                    {
                                        if (mode == 2)
                                            v103 = (uint32)(basisVector.w[0]) + (uint32)(64);
                                        else
                                            v103 = (uint32)(basisVector.w[0]) + (uint32)(28);
                                        basisVector.w[0] = v103;
                                        basisVector.w[1] = (uint32)(basisVector.w[1]) + (uint32)(49);
                                    }
                                    v104 = 0 - (uint32)(682);
                                    if ((basisVector.w[0] < ((sint32)(0 - (uint32)(682)))) || ((v104 = 682, basisVector.w[0] >= 683)))
                                        basisVector.w[0] = v104;
                                    v105 = 0 - (uint32)(796);
                                    if ((basisVector.w[1] < ((sint32)(0 - (uint32)(796)))) || ((v105 = 796, basisVector.w[1] >= 797)))
                                        basisVector.w[1] = v105;
                                    v106 = 0 - (uint32)(682);
                                    if ((scratchMatrixA.w[0] < ((sint32)(0 - (uint32)(682)))) || ((v106 = 682, scratchMatrixA.w[0] >= 683)))
                                        scratchMatrixA.w[0] = v106;
                                    v107 = 0 - (uint32)(796);
                                    if ((scratchMatrixA.w[1] < ((sint32)(0 - (uint32)(796)))) || ((v107 = 796, scratchMatrixA.w[1] >= 797)))
                                        scratchMatrixA.w[1] = v107;
                                    delta.w[0] = (uint32)(scratchMatrixA.w[0]) - (uint32)(basisVector.w[0]);
                                    delta.w[1] = (uint32)(scratchMatrixA.w[1]) - (uint32)(basisVector.w[1]);
                                    delta.w[2] = (uint32)(scratchMatrixA.w[2]) - (uint32)(basisVector.w[2]);
                                    if (((sint32)((uint32)(scratchMatrixA.w[0]) - (uint32)(basisVector.w[0]))) < 0)
                                        v108 = 0 - (uint32)(((sint32)((uint32)(basisVector.w[0]) - (uint32)(scratchMatrixA.w[0]))) >> 2);
                                    else
                                        v108 = ((sint32)((uint32)(scratchMatrixA.w[0]) - (uint32)(basisVector.w[0]))) >> 2;
                                    delta.w[0] = v108;
                                    if (delta.w[1] < 0)
                                        v109 = 0 - (uint32)(((sint32)(0 - (uint32)(delta.w[1]))) >> 2);
                                    else
                                        v109 = delta.w[1] >> 2;
                                    delta.w[1] = v109;
                                    basisVector.w[1] = (uint32)(basisVector.w[1]) + (uint32)(v109);
                                    basisVector.w[0] = (uint32)(basisVector.w[0]) + (uint32)(delta.w[0]);
                                    v110 = (uint32)(basisVector.w[0]) + (uint32)(otherAngles.w[0]);
                                    basisVector.w[2] = (uint32)(basisVector.w[2]) + (uint32)(delta.w[2]);
                                    v111 = ((sint32)((uint32)(basisVector.w[0]) + (uint32)(otherAngles.w[0]))) < 2049;
                                    w_u32(pose + 256, (sint32)((uint32)(basisVector.w[0]) + (uint32)(otherAngles.w[0])));
                                    if (v111)
                                    {
                                        v112 = (uint32)(v110) + (uint32)(4096);
                                        if (v110 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_207;
                                    }
                                    else
                                    {
                                        v112 = (uint32)(v110) - (uint32)(4096);
                                    }
                                    w_u32(pose + 256, v112);
                                LABEL_207:
                                    v113 = (uint32)(basisVector.w[1]) + (uint32)(otherAngles.w[1]);
                                    v111 = ((sint32)((uint32)(basisVector.w[1]) + (uint32)(otherAngles.w[1]))) < 2049;
                                    w_u32(pose + 260, (sint32)((uint32)(basisVector.w[1]) + (uint32)(otherAngles.w[1])));
                                    if (v111)
                                    {
                                        v114 = (uint32)(v113) + (uint32)(4096);
                                        if (v113 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_211;
                                    }
                                    else
                                    {
                                        v114 = (uint32)(v113) - (uint32)(4096);
                                    }
                                    w_u32(pose + 260, v114);
                                LABEL_211:
                                    v115 = (uint32)(basisVector.w[2]) + (uint32)(otherAngles.w[2]);
                                    v111 = ((sint32)((uint32)(basisVector.w[2]) + (uint32)(otherAngles.w[2]))) < 2049;
                                    w_u32(pose + 264, (sint32)((uint32)(basisVector.w[2]) + (uint32)(otherAngles.w[2])));
                                    if (v111)
                                    {
                                        v116 = (uint32)(v115) + (uint32)(4096);
                                        if (v115 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_215;
                                    }
                                    else
                                    {
                                        v116 = (uint32)(v115) - (uint32)(4096);
                                    }
                                    w_u32(pose + 264, v116);
                                LABEL_215:
                                    v117 = r_u32(pose + 256);
                                    w_u32(pose + 264, 0);
                                    ((uint16 *)(&scratchMatrixB.w[4]))[0] = (sint32)(0 - (uint32)((sint16)v117));
                                    ((uint16 *)(&scratchMatrixB.w[4]))[1] = r_u32(pose + 260);
                                    ((uint16 *)(&scratchMatrixB.w[5]))[0] = 0 - r_u32(pose + 264);
                                    RotMatrixYXZ((SVECTOR *)&scratchMatrixB.w[4], (MATRIX *)&outputMatrix);
                                    dataVectorA.w[0] = 0 - (uint32)(outputMatrix.h[1]);
                                    dataVectorA.w[1] = outputMatrix.h[4];
                                    dataVectorA.w[2] = 0 - (uint32)(outputMatrix.h[7]);
                                    scratchMatrixB.w[4] = 0 - (uint32)(outputMatrix.h[0]);
                                    scratchMatrixB.w[5] = outputMatrix.h[3];
                                    scratchMatrixB.w[6] = 0 - (uint32)(outputMatrix.h[6]);
                                    dataVectorB.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                    dataVectorB.w[1] = outputMatrix.h[5];
                                    dataVectorB.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                    outputMatrix.h[0] = (sint32)(0 - (uint32)(outputMatrix.h[0]));
                                    outputMatrix.h[6] = (sint32)(0 - (uint32)(outputMatrix.h[6]));
                                    outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[1]));
                                    outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[7]));
                                    outputMatrix.h[2] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                    outputMatrix.h[8] = (sint32)(0 - (uint32)(outputMatrix.h[8]));

                                    sf_model_rotation_native(bone_0, 0, (const uint16 *)outputMatrix.h);
                                    scratchMatrixB.w[4] = 0 - (uint32)(outputMatrix.h[0]);
                                    outputMatrix.h[0] = (sint32)(0 - (uint32)(outputMatrix.h[0]));
                                    dataVectorA.w[0] = outputMatrix.h[1];
                                    dataVectorA.w[1] = outputMatrix.h[4];
                                    dataVectorA.w[2] = outputMatrix.h[7];
                                    scratchMatrixB.w[5] = 0 - (uint32)(outputMatrix.h[3]);
                                    scratchMatrixB.w[6] = 0 - (uint32)(outputMatrix.h[6]);
                                    dataVectorB.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                    dataVectorB.w[1] = 0 - (uint32)(outputMatrix.h[5]);
                                    dataVectorB.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                    outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[3]));
                                    outputMatrix.h[6] = (sint32)(0 - (uint32)(outputMatrix.h[6]));
                                    outputMatrix.h[2] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                    outputMatrix.h[5] = (sint32)(0 - (uint32)(outputMatrix.h[5]));
                                    outputMatrix.h[8] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                    if (!has_target)
                                    {
                                    LABEL_483:
                                        sub_800C777C(r_u32(r_u32((actor + 8)) + 12));
                                        v232 = baseAngles.w[1];
                                        v233 = baseAngles.w[2];
                                        v234 = baseAngles.w[3];
                                        w_u32(pose + 208, baseAngles.w[0]);
                                        w_u32(pose + 212, v232);
                                        w_u32(pose + 216, v233);
                                        w_u32(pose + 220, v234);
                                        result = otherAngles.w[0];
                                        v235 = otherAngles.w[1];
                                        v236 = otherAngles.w[2];
                                        v237 = otherAngles.w[3];
                                        w_u32(pose + 224, otherAngles.w[0]);
                                        w_u32(pose + 228, v235);
                                        w_u32(pose + 232, v236);
                                        w_u32(pose + 236, v237);
                                        return result;
                                    }
                                    if (mode == 1)
                                    {
                                        dataVectorA.w[0] = r_u32(pose + 272);
                                        v118 = r_u32(pose + 276);
                                        v119 = r_u32(pose + 280);
                                        v120 = r_u32(pose + 284);
                                        dataVectorA.w[1] = v118;
                                        dataVectorA.w[2] = v119;
                                        dataVectorA.w[3] = v120;
                                        position.w[0] = r_u32(root_matrix + 20);
                                        position.w[1] = r_u32(root_matrix + 24);
                                        v121 = r_u32(root_matrix + 28);
                                        position.w[1] = 0 - (uint32)(position.w[1]);
                                        position.w[2] = v121;
                                        relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                                        relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                                        v122 = r_u32(request + 32);
                                        relative.w[1] = (uint32)(relative.w[1]) - (uint32)(192);
                                        relative.w[2] = (uint32)(v122) - (uint32)(v121);
                                        angleScratch.w[1] = sub_800EC124(relative.w[0], (sint32)((uint32)(v122) - (uint32)(v121)));
                                        sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                                        angleScratch.w[2] = 0;
                                        v123 = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                                        scratchMatrixB.w[4] = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                                        if (((sint32)((uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]))) < 2049)
                                        {
                                            v124 = (uint32)(v123) + (uint32)(4096);
                                            if (v123 >= ((sint32)(0 - (uint32)(2048))))
                                                goto LABEL_221;
                                        }
                                        else
                                        {
                                            v124 = (uint32)(v123) - (uint32)(4096);
                                        }
                                        scratchMatrixB.w[4] = v124;
                                    LABEL_221:
                                        v125 = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                                        scratchMatrixB.w[5] = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                                        if (((sint32)((uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]))) < 2049)
                                        {
                                            v126 = (uint32)(v125) + (uint32)(4096);
                                            if (v125 >= ((sint32)(0 - (uint32)(2048))))
                                                goto LABEL_225;
                                        }
                                        else
                                        {
                                            v126 = (uint32)(v125) - (uint32)(4096);
                                        }
                                        scratchMatrixB.w[5] = v126;
                                    LABEL_225:
                                        v127 = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                                        scratchMatrixB.w[6] = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                                        if (((sint32)((uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]))) < 2049)
                                        {
                                            v128 = (uint32)(v127) + (uint32)(4096);
                                            if (v127 >= ((sint32)(0 - (uint32)(2048))))
                                                goto LABEL_229;
                                        }
                                        else
                                        {
                                            v128 = (uint32)(v127) - (uint32)(4096);
                                        }
                                        scratchMatrixB.w[6] = v128;
                                    LABEL_229:
                                        w_u32(pose + 204, r_u32(0x801169A4));
                                        sub_800DB9C0(bone_11);
                                        position.w[0] = r_u32(bone_11 + 20);
                                        position.w[1] = r_u32(bone_11 + 24);
                                        v129 = r_u32(bone_11 + 28);
                                        position.w[1] = 0 - (uint32)(position.w[1]);
                                        position.w[2] = v129;
                                        relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                                        relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                                        relative.w[2] = (r_u32(request + 32)) - (uint32)(v129);
                                        angleScratch.w[1] = sub_800EC124(relative.w[0], relative.w[2]);
                                        sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                                        angleScratch.w[2] = 0;
                                        dataVectorD.w[0] = (uint32)(otherAngles.w[0]) - (r_u32(pose + 224));
                                        dataVectorD.w[0] = sf_aim_wrap_angle(dataVectorD.w[0]);
                                        dataVectorD.w[1] = (uint32)(otherAngles.w[1]) - (r_u32(pose + 228));
                                        dataVectorD.w[1] = sf_aim_wrap_angle(dataVectorD.w[1]);
                                        dataVectorD.w[2] = (uint32)(otherAngles.w[2]) - (r_u32(pose + 232));
                                        dataVectorD.w[2] = sf_aim_wrap_angle(dataVectorD.w[2]);
                                        history_first = r_u32(pose + 272);
                                        history_second = r_u32(pose + 224);
                                        dataVectorB.w[0] = history_first - history_second;
                                        dataVectorB.w[0] = sf_aim_wrap_angle(dataVectorB.w[0]);
                                        history_first = r_u32(pose + 276);
                                        history_second = r_u32(pose + 228);
                                        dataVectorB.w[1] = history_first - history_second;
                                        dataVectorB.w[1] = sf_aim_wrap_angle(dataVectorB.w[1]);
                                        history_first = r_u32(pose + 280);
                                        history_second = r_u32(pose + 232);
                                        dataVectorB.w[2] = history_first - history_second;
                                        dataVectorB.w[2] = sf_aim_wrap_angle(dataVectorB.w[2]);
                                        dataVectorB.w[0] = (uint32)(dataVectorB.w[0]) - (uint32)(dataVectorD.w[0]);
                                        dataVectorB.w[2] = (uint32)(dataVectorB.w[2]) - (uint32)(dataVectorD.w[2]);
                                        dataVectorB.w[1] = (uint32)(dataVectorB.w[1]) - (uint32)(dataVectorD.w[1]);
                                        dataVectorE.w[0] = (uint32)(otherAngles.w[0]) - (r_u32(pose + 240));
                                        dataVectorE.w[0] = sf_aim_wrap_angle(dataVectorE.w[0]);
                                        dataVectorE.w[1] = (uint32)(otherAngles.w[1]) - (r_u32(pose + 244));
                                        dataVectorE.w[1] = sf_aim_wrap_angle(dataVectorE.w[1]);
                                        dataVectorE.w[2] = (uint32)(otherAngles.w[2]) - (r_u32(pose + 248));
                                        dataVectorE.w[2] = sf_aim_wrap_angle(dataVectorE.w[2]);
                                        dataVectorC.w[0] = (uint32)(angleScratch.w[0]) - (r_u32(pose + 240));
                                        dataVectorC.w[0] = sf_aim_wrap_angle(dataVectorC.w[0]);
                                        dataVectorC.w[1] = (uint32)(angleScratch.w[1]) - (r_u32(pose + 244));
                                        dataVectorC.w[1] = sf_aim_wrap_angle(dataVectorC.w[1]);
                                        dataVectorC.w[2] = (uint32)(angleScratch.w[2]) - (r_u32(pose + 248));
                                        dataVectorC.w[2] = sf_aim_wrap_angle(dataVectorC.w[2]);
                                        dataVectorC.w[0] = (uint32)(dataVectorC.w[0]) - (uint32)(dataVectorE.w[0]);
                                        dataVectorC.w[1] = (uint32)(dataVectorC.w[1]) - (uint32)(dataVectorE.w[1]);
                                        dataVectorC.w[2] = (uint32)(dataVectorC.w[2]) - (uint32)(dataVectorE.w[2]);
                                        position.w[0] = r_u32(bone_11 + 20);
                                        position.w[1] = r_u32(bone_11 + 24);
                                        v142 = r_u32(bone_11 + 28);
                                        position.w[1] = 0 - (uint32)(position.w[1]);
                                        position.w[2] = v142;
                                        dataVectorG.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                                        dataVectorG.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                                        v143 = r_u32(request + 32);
                                        dataVectorG.w[1] = (uint32)(dataVectorG.w[1]) - (uint32)(64);
                                        dataVectorG.w[2] = (uint32)(v143) - (uint32)(v142);
                                        dataVectorH.w[1] = sub_800EC124(dataVectorG.w[0], (sint32)((uint32)(v143) - (uint32)(v142)));
                                        sf_vector_integer_pitch_native((const uint32 *)&dataVectorG.w[0], &dataVectorH.w[0]);
                                        dataVectorH.w[2] = 0;
                                        dataVectorF.w[0] = (uint32)(dataVectorH.w[0]) - (r_u32(pose + 240));
                                        dataVectorF.w[0] = sf_aim_wrap_angle(dataVectorF.w[0]);
                                        dataVectorF.w[1] = (uint32)(dataVectorH.w[1]) - (r_u32(pose + 244));
                                        dataVectorF.w[1] = sf_aim_wrap_angle(dataVectorF.w[1]);
                                        dataVectorF.w[2] = (uint32)(dataVectorH.w[2]) - (r_u32(pose + 248));
                                        dataVectorF.w[2] = sf_aim_wrap_angle(dataVectorF.w[2]);
                                        v147 = (uint32)(360) * (uint32)(dataVectorF.w[1] / 5);
                                        if (v147 < 0)
                                        {
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(360))) * (uint32)(dataVectorF.w[1] / 5))) >> 12) + (uint32)(30))) < 21)
                                                goto LABEL_297;
                                        }
                                        else if (((sint32)((uint32)(30) - (uint32)(v147 >> 12))) < 21)
                                        {
                                            goto LABEL_297;
                                        }
                                        v148 = (uint32)(360) * (uint32)(dataVectorF.w[1] / 5);
                                        if (v148 < 0)
                                        {
                                            v149 = 455;
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(360))) * (uint32)(dataVectorF.w[1] / 5))) >> 12) + (uint32)(30))) >= 41)
                                                goto LABEL_305;
                                        }
                                        else if (((sint32)((uint32)(30) - (uint32)(v148 >> 12))) >= 41)
                                        {
                                            v149 = 455;
                                            goto LABEL_305;
                                        }
                                    LABEL_297:
                                        v150 = (uint32)(360) * (uint32)(dataVectorF.w[1] / 5);
                                        if (v150 < 0)
                                        {
                                            v149 = 227;
                                            if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(360))) * (uint32)(dataVectorF.w[1] / 5))) >> 12) + (uint32)(30))) < 21)
                                                goto LABEL_305;
                                        }
                                        else if (((sint32)((uint32)(30) - (uint32)(v150 >> 12))) < 21)
                                        {
                                            v149 = 227;
                                            goto LABEL_305;
                                        }
                                        v151 = (uint32)(360) * (uint32)(dataVectorF.w[1] / 5);
                                        if (v151 < 0)
                                            v152 = (uint32)((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(360))) * (uint32)(dataVectorF.w[1] / 5))) >> 12) + (uint32)(30))) << (uint32)(12);
                                        else
                                            v152 = (uint32)((sint32)((uint32)(30) - (uint32)(v151 >> 12))) << (uint32)(12);
                                        v149 = v152 / 360;
                                    LABEL_305:
                                        if (r_u8(request + 16))
                                        {
                                            v153 = v149;
                                        }
                                        else
                                        {
                                            v154 = dataVectorF.w[0];
                                            v153 = 113;
                                            if (dataVectorF.w[0] >= 0)
                                            {
                                            LABEL_311:
                                                if ((v154 < 0) && (dataVectorF.w[1] < 0))
                                                {
                                                    v155 = 113;
                                                    if (((sint32)((uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(80))) * (uint32)(dataVectorF.w[1]))) / 90) - (uint32)(796))) < 114)
                                                        v155 = (uint32)(((sint32)((uint32)((sint32)(0 - (uint32)(80))) * (uint32)(dataVectorF.w[1]))) / 90) - (uint32)(796);
                                                    if (((sint32)((uint32)(dataVectorC.w[0]) + (uint32)(v153))) < v155)
                                                        v153 = (uint32)(v155) - (uint32)(dataVectorC.w[0]);
                                                }
                                                dataVectorC.w[0] = (uint32)(dataVectorC.w[0]) + (uint32)(v153);
                                                dataVectorC.w[1] = (uint32)(dataVectorC.w[1]) + (uint32)(170);
                                                if (adjusted_pose)
                                                {
                                                    dataVectorB.w[0] = (uint32)(dataVectorB.w[0]) + (uint32)(14);
                                                    dataVectorB.w[1] = (uint32)(dataVectorB.w[1]) + (uint32)(26);
                                                }
                                                v156 = 0 - (uint32)(796);
                                                if ((dataVectorB.w[0] < ((sint32)(0 - (uint32)(796)))) || ((v156 = 796, dataVectorB.w[0] >= 797)))
                                                    dataVectorB.w[0] = v156;
                                                v157 = 0 - (uint32)(568);
                                                if ((dataVectorB.w[1] < ((sint32)(0 - (uint32)(568)))) || ((v157 = 1592, dataVectorB.w[1] >= 1593)))
                                                    dataVectorB.w[1] = v157;
                                                v158 = 0 - (uint32)(796);
                                                if ((dataVectorC.w[0] < ((sint32)(0 - (uint32)(796)))) || ((v158 = 796, dataVectorC.w[0] >= 797)))
                                                    dataVectorC.w[0] = v158;
                                                v159 = 0 - (uint32)(568);
                                                if ((dataVectorC.w[1] < ((sint32)(0 - (uint32)(568)))) || ((v159 = 1592, dataVectorC.w[1] >= 1593)))
                                                    dataVectorC.w[1] = v159;
                                                delta.w[2] = (uint32)(dataVectorC.w[2]) - (uint32)(dataVectorB.w[2]);
                                                delta.w[0] = 7 * (dataVectorC.w[0] - dataVectorB.w[0]) / 16;
                                                delta.w[1] = 7 * (dataVectorC.w[1] - dataVectorB.w[1]) / 16;
                                                dataVectorB.w[1] = (uint32)(dataVectorB.w[1]) + (uint32)(delta.w[1]);
                                                dataVectorB.w[0] = (uint32)(dataVectorB.w[0]) + (uint32)(delta.w[0]);
                                                dataVectorB.w[2] = dataVectorC.w[2];
                                                v160 = (uint32)(dataVectorB.w[0]) + (uint32)(otherAngles.w[0]);
                                                w_u32(pose + 272, (sint32)((uint32)(dataVectorB.w[0]) + (uint32)(otherAngles.w[0])));
                                                if (v160 < 2049)
                                                {
                                                    v161 = (uint32)(v160) + (uint32)(4096);
                                                    if (v160 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_335;
                                                }
                                                else
                                                {
                                                    v161 = (uint32)(v160) - (uint32)(4096);
                                                }
                                                w_u32(pose + 272, v161);
                                            LABEL_335:
                                                v162 = (uint32)(dataVectorB.w[1]) + (uint32)(otherAngles.w[1]);
                                                v111 = ((sint32)((uint32)(dataVectorB.w[1]) + (uint32)(otherAngles.w[1]))) < 2049;
                                                w_u32(pose + 276, (sint32)((uint32)(dataVectorB.w[1]) + (uint32)(otherAngles.w[1])));
                                                if (v111)
                                                {
                                                    v163 = (uint32)(v162) + (uint32)(4096);
                                                    if (v162 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_339;
                                                }
                                                else
                                                {
                                                    v163 = (uint32)(v162) - (uint32)(4096);
                                                }
                                                w_u32(pose + 276, v163);
                                            LABEL_339:
                                                v164 = (uint32)(dataVectorB.w[2]) + (uint32)(otherAngles.w[2]);
                                                v111 = ((sint32)((uint32)(dataVectorB.w[2]) + (uint32)(otherAngles.w[2]))) < 2049;
                                                w_u32(pose + 280, (sint32)((uint32)(dataVectorB.w[2]) + (uint32)(otherAngles.w[2])));
                                                if (v111)
                                                {
                                                    v165 = (uint32)(v164) + (uint32)(4096);
                                                    if (v164 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_343;
                                                }
                                                else
                                                {
                                                    v165 = (uint32)(v164) - (uint32)(4096);
                                                }
                                                w_u32(pose + 280, v165);
                                            LABEL_343:
                                                v166 = r_u32(pose + 272);
                                                w_u32(pose + 280, (sint32)(0 - (uint32)(341)));
                                                shortAngles.h[0] = (sint32)(0 - (uint32)((sint16)v166));
                                                shortAngles.h[1] = r_u32(pose + 276);
                                                shortAngles.h[2] = 0 - r_u32(pose + 280);
                                                RotMatrixYXZ((SVECTOR *)&shortAngles.h[0], (MATRIX *)&outputMatrix);
                                                dataVectorH.w[0] = outputMatrix.h[0];
                                                dataVectorH.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                dataVectorH.w[2] = outputMatrix.h[6];
                                                dataVectorI.w[0] = outputMatrix.h[1];
                                                dataVectorI.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                                dataVectorI.w[2] = outputMatrix.h[7];
                                                dataVectorJ.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                                dataVectorJ.w[1] = outputMatrix.h[5];
                                                dataVectorJ.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                                outputMatrix.h[0] = outputMatrix.h[1];
                                                outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[4]));
                                                outputMatrix.h[6] = outputMatrix.h[7];
                                                outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                                outputMatrix.h[4] = outputMatrix.h[5];
                                                outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                                outputMatrix.h[2] = dataVectorH.w[0];
                                                outputMatrix.h[5] = dataVectorH.w[1];
                                                outputMatrix.h[8] = dataVectorH.w[2];

                                                sf_model_rotation_native(bone_11, 0, (const uint16 *)outputMatrix.h);
                                                dataVectorJ.w[0] = outputMatrix.h[2];
                                                dataVectorJ.w[1] = outputMatrix.h[5];
                                                dataVectorJ.w[2] = outputMatrix.h[8];
                                                dataVectorH.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                                                dataVectorH.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                dataVectorH.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                                                dataVectorI.w[0] = 0 - (uint32)(outputMatrix.h[1]);
                                                dataVectorI.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                                dataVectorI.w[2] = 0 - (uint32)(outputMatrix.h[7]);
                                                outputMatrix.h[0] = outputMatrix.h[2];
                                                outputMatrix.h[3] = outputMatrix.h[5];
                                                outputMatrix.h[6] = outputMatrix.h[8];
                                                outputMatrix.h[1] = dataVectorH.w[0];
                                                outputMatrix.h[4] = dataVectorH.w[1];
                                                outputMatrix.h[7] = dataVectorH.w[2];
                                                outputMatrix.h[2] = dataVectorI.w[0];
                                                outputMatrix.h[5] = dataVectorI.w[1];
                                                outputMatrix.h[8] = dataVectorI.w[2];
                                                sub_800DB9C0(bone_11);
                                                rightMatrix.h[0] = r_u16(bone_11);
                                                v167 = 0 - (uint32)(r_u16(bone_11 + 2));
                                                rightMatrix.h[1] = v167;
                                                rightMatrix.h[2] = r_u16(bone_11 + 4);
                                                v168 = 0 - (uint32)(r_u16(bone_11 + 6));
                                                rightMatrix.h[3] = v168;
                                                rightMatrix.h[4] = r_u16(bone_11 + 8);
                                                v169 = 0 - (uint32)(r_u16(bone_11 + 10));
                                                rightMatrix.h[5] = v169;
                                                rightMatrix.h[6] = r_u16(bone_11 + 12);
                                                v170 = 0 - (uint32)(r_u16(bone_11 + 14));
                                                rightMatrix.h[7] = v170;
                                                rightMatrix.h[8] = r_u16(bone_11 + 16);
                                                rightMatrix.w[5] = r_u32(bone_11 + 20);
                                                rightMatrix.w[6] = 0 - (r_u32(bone_11 + 24));
                                                v171 = r_u32(bone_11 + 28);
                                                v172 = 0 - (uint32)(rightMatrix.h[0]);
                                                v173 = 0 - (uint32)(rightMatrix.h[6]);
                                                dataVectorI.w[0] = rightMatrix.h[2];
                                                dataVectorI.w[1] = (sint16)v169;
                                                dataVectorI.w[2] = rightMatrix.h[8];
                                                rightMatrix.w[7] = v171;
                                                dataVectorH.w[1] = (sint16)(0 - (uint16)rightMatrix.h[4]);
                                                rightMatrix.h[5] = (sint32)(0 - (uint32)(rightMatrix.h[4]));
                                                dataVectorH.w[0] = (sint16)(0 - (uint16)v167);
                                                dataVectorH.w[2] = (sint16)(0 - (uint16)v170);
                                                rightMatrix.h[0] = rightMatrix.h[2];
                                                rightMatrix.h[3] = v169;
                                                rightMatrix.h[6] = rightMatrix.h[8];
                                                rightMatrix.h[1] = v172;
                                                rightMatrix.h[4] = (sint32)(0 - (uint32)((sint16)v168));
                                                rightMatrix.h[7] = v173;
                                                rightMatrix.h[2] = (sint32)(0 - (uint32)((sint16)v167));
                                                rightMatrix.h[8] = (sint32)(0 - (uint32)((sint16)v170));
                                                dataVectorG.w[0] = dataVectorH.w[0];
                                                dataVectorG.w[1] = dataVectorH.w[1];
                                                dataVectorG.w[2] = dataVectorH.w[2];
                                                rightAngles.w[1] = sub_800EC124(dataVectorH.w[0], dataVectorH.w[2]);
                                                sf_vector_integer_pitch_native((const uint32 *)&dataVectorG.w[0], &rightAngles.w[0]);
                                                rightAngles.w[2] = 0;
                                                sub_800DB9C0(bone_9);
                                                position.w[0] = r_u32(bone_9 + 20);
                                                position.w[1] = r_u32(bone_9 + 24);
                                                v174 = r_u32(bone_9 + 28);
                                                position.w[1] = 0 - (uint32)(position.w[1]);
                                                position.w[2] = v174;
                                                relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                                                relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                                                relative.w[2] = (r_u32(request + 32)) - (uint32)(v174);
                                                angleScratch.w[1] = sub_800EC124(relative.w[0], relative.w[2]);
                                                sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                                                angleScratch.w[2] = 0;
                                                v175 = (uint32)(rightAngles.w[0]) - (uint32)(dataVectorA.w[0]);
                                                dataVectorI.w[0] = (uint32)(rightAngles.w[0]) - (uint32)(dataVectorA.w[0]);
                                                if (((sint32)((uint32)(rightAngles.w[0]) - (uint32)(dataVectorA.w[0]))) < 2049)
                                                {
                                                    v176 = (uint32)(v175) + (uint32)(4096);
                                                    if (v175 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_347;
                                                }
                                                else
                                                {
                                                    v176 = (uint32)(v175) - (uint32)(4096);
                                                }
                                                dataVectorI.w[0] = v176;
                                            LABEL_347:
                                                v177 = (uint32)(rightAngles.w[1]) - (uint32)(dataVectorA.w[1]);
                                                dataVectorI.w[1] = (uint32)(rightAngles.w[1]) - (uint32)(dataVectorA.w[1]);
                                                if (((sint32)((uint32)(rightAngles.w[1]) - (uint32)(dataVectorA.w[1]))) < 2049)
                                                {
                                                    v178 = (uint32)(v177) + (uint32)(4096);
                                                    if (v177 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_351;
                                                }
                                                else
                                                {
                                                    v178 = (uint32)(v177) - (uint32)(4096);
                                                }
                                                dataVectorI.w[1] = v178;
                                            LABEL_351:
                                                v179 = (uint32)(rightAngles.w[2]) - (uint32)(dataVectorA.w[2]);
                                                dataVectorI.w[2] = (uint32)(rightAngles.w[2]) - (uint32)(dataVectorA.w[2]);
                                                if (((sint32)((uint32)(rightAngles.w[2]) - (uint32)(dataVectorA.w[2]))) < 2049)
                                                {
                                                    v180 = (uint32)(v179) + (uint32)(4096);
                                                    if (v179 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_355;
                                                }
                                                else
                                                {
                                                    v180 = (uint32)(v179) - (uint32)(4096);
                                                }
                                                dataVectorI.w[2] = v180;
                                            LABEL_355:
                                                dataVectorG.w[0] = (r_u32(pose + 288)) - (uint32)(dataVectorA.w[0]);
                                                dataVectorG.w[0] = sf_aim_wrap_angle(dataVectorG.w[0]);
                                                dataVectorG.w[1] = (r_u32(pose + 292)) - (uint32)(dataVectorA.w[1]);
                                                dataVectorG.w[1] = sf_aim_wrap_angle(dataVectorG.w[1]);
                                                dataVectorG.w[2] = (r_u32(pose + 296)) - (uint32)(dataVectorA.w[2]);
                                                dataVectorG.w[2] = sf_aim_wrap_angle(dataVectorG.w[2]);
                                                dataVectorG.w[0] = (uint32)(dataVectorG.w[0]) - (uint32)(dataVectorI.w[0]);
                                                dataVectorG.w[1] = (uint32)(dataVectorG.w[1]) - (uint32)(dataVectorI.w[1]);
                                                v184 = (uint32)(angleScratch.w[0]) - (uint32)(rightAngles.w[0]);
                                                dataVectorG.w[2] = (uint32)(dataVectorG.w[2]) - (uint32)(dataVectorI.w[2]);
                                                dataVectorH.w[0] = (uint32)(angleScratch.w[0]) - (uint32)(rightAngles.w[0]);
                                                if (((sint32)((uint32)(angleScratch.w[0]) - (uint32)(rightAngles.w[0]))) < 2049)
                                                {
                                                    v185 = (uint32)(v184) + (uint32)(4096);
                                                    if (v184 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_371;
                                                }
                                                else
                                                {
                                                    v185 = (uint32)(v184) - (uint32)(4096);
                                                }
                                                dataVectorH.w[0] = v185;
                                            LABEL_371:
                                                v186 = (uint32)(angleScratch.w[1]) - (uint32)(rightAngles.w[1]);
                                                dataVectorH.w[1] = (uint32)(angleScratch.w[1]) - (uint32)(rightAngles.w[1]);
                                                if (((sint32)((uint32)(angleScratch.w[1]) - (uint32)(rightAngles.w[1]))) < 2049)
                                                {
                                                    v187 = (uint32)(v186) + (uint32)(4096);
                                                    if (v186 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_375;
                                                }
                                                else
                                                {
                                                    v187 = (uint32)(v186) - (uint32)(4096);
                                                }
                                                dataVectorH.w[1] = v187;
                                            LABEL_375:
                                                v188 = (uint32)(angleScratch.w[2]) - (uint32)(rightAngles.w[2]);
                                                dataVectorH.w[2] = (uint32)(angleScratch.w[2]) - (uint32)(rightAngles.w[2]);
                                                if (((sint32)((uint32)(angleScratch.w[2]) - (uint32)(rightAngles.w[2]))) < 2049)
                                                {
                                                    v189 = (uint32)(v188) + (uint32)(4096);
                                                    if (v188 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_379;
                                                }
                                                else
                                                {
                                                    v189 = (uint32)(v188) - (uint32)(4096);
                                                }
                                                dataVectorH.w[2] = v189;
                                            LABEL_379:
                                                dataVectorJ.w[0] = r_u32(bone_11 + 20);
                                                dataVectorJ.w[1] = r_u32(bone_11 + 24);
                                                v190 = r_u32(bone_11 + 28);
                                                dataVectorJ.w[1] = 0 - (uint32)(dataVectorJ.w[1]);
                                                dataVectorJ.w[2] = v190;
                                                sf_spatial_distance_guest_vector_native((uint32)request + 24, (const uint32 *)dataVectorJ.w, (uint32 *)&distanceOut.w[0]);
                                                if (distanceOut.w[0] < 97)
                                                {
                                                    dataVectorH.w[0] = 0 - (uint32)(v153);
                                                    dataVectorH.w[1] = 0 - (uint32)(170);
                                                }
                                                if (adjusted_pose)
                                                {
                                                    dataVectorG.w[0] = (uint32)(dataVectorG.w[0]) - (uint32)(85);
                                                    dataVectorG.w[1] = (uint32)(dataVectorG.w[1]) + (uint32)(26);
                                                }
                                                if (dataVectorG.w[0] >= ((sint32)(0 - (uint32)(1706))))
                                                {
                                                    if (dataVectorG.w[0] > 0)
                                                        dataVectorG.w[0] = 0;
                                                }
                                                else
                                                {
                                                    dataVectorG.w[0] = 0 - (uint32)(1706);
                                                }
                                                if (dataVectorG.w[1] >= ((sint32)(0 - (uint32)(1024))))
                                                {
                                                    if (dataVectorG.w[1] > 0)
                                                        dataVectorG.w[1] = 0;
                                                }
                                                else
                                                {
                                                    dataVectorG.w[1] = 0 - (uint32)(1024);
                                                }
                                                if (dataVectorH.w[0] >= ((sint32)(0 - (uint32)(1706))))
                                                {
                                                    if (dataVectorH.w[0] > 0)
                                                        dataVectorH.w[0] = 0;
                                                }
                                                else
                                                {
                                                    dataVectorH.w[0] = 0 - (uint32)(1706);
                                                }
                                                if (dataVectorH.w[1] >= ((sint32)(0 - (uint32)(1024))))
                                                {
                                                    if (dataVectorH.w[1] > 0)
                                                        dataVectorH.w[1] = 0;
                                                }
                                                else
                                                {
                                                    dataVectorH.w[1] = 0 - (uint32)(1024);
                                                }
                                                delta.w[2] = (uint32)(dataVectorH.w[2]) - (uint32)(dataVectorG.w[2]);
                                                delta.w[0] = 7 * (dataVectorH.w[0] - dataVectorG.w[0]) / 16;
                                                delta.w[1] = 7 * (dataVectorH.w[1] - dataVectorG.w[1]) / 16;
                                                dataVectorG.w[1] = (uint32)(dataVectorG.w[1]) + (uint32)(delta.w[1]);
                                                dataVectorG.w[0] = (uint32)(dataVectorG.w[0]) + (uint32)(delta.w[0]);
                                                dataVectorG.w[2] = dataVectorH.w[2];
                                                v191 = (uint32)(dataVectorG.w[0]) + (uint32)(rightAngles.w[0]);
                                                w_u32(pose + 288, (sint32)((uint32)(dataVectorG.w[0]) + (uint32)(rightAngles.w[0])));
                                                if (v191 < 2049)
                                                {
                                                    v192 = (uint32)(v191) + (uint32)(4096);
                                                    if (v191 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_403;
                                                }
                                                else
                                                {
                                                    v192 = (uint32)(v191) - (uint32)(4096);
                                                }
                                                w_u32(pose + 288, v192);
                                            LABEL_403:
                                                v193 = (uint32)(dataVectorG.w[1]) + (uint32)(rightAngles.w[1]);
                                                v111 = ((sint32)((uint32)(dataVectorG.w[1]) + (uint32)(rightAngles.w[1]))) < 2049;
                                                w_u32(pose + 292, (sint32)((uint32)(dataVectorG.w[1]) + (uint32)(rightAngles.w[1])));
                                                if (v111)
                                                {
                                                    v194 = (uint32)(v193) + (uint32)(4096);
                                                    if (v193 >= ((sint32)(0 - (uint32)(2048))))
                                                        goto LABEL_407;
                                                }
                                                else
                                                {
                                                    v194 = (uint32)(v193) - (uint32)(4096);
                                                }
                                                w_u32(pose + 292, v194);
                                            LABEL_407:
                                                v195 = (uint32)(dataVectorG.w[2]) + (uint32)(rightAngles.w[2]);
                                                v111 = ((sint32)((uint32)(dataVectorG.w[2]) + (uint32)(rightAngles.w[2]))) < 2049;
                                                w_u32(pose + 296, (sint32)((uint32)(dataVectorG.w[2]) + (uint32)(rightAngles.w[2])));
                                                if (v111)
                                                {
                                                    v196 = (uint32)(v195) + (uint32)(4096);
                                                    if (v195 >= ((sint32)(0 - (uint32)(2048))))
                                                    {
                                                    LABEL_411:
                                                        v197 = r_u32(pose + 288);
                                                        w_u32(pose + 296, (sint32)(0 - (uint32)(682)));
                                                        shortAngles.h[0] = (sint32)(0 - (uint32)((sint16)v197));
                                                        shortAngles.h[1] = r_u32(pose + 292);
                                                        shortAngles.h[2] = 0 - r_u32(pose + 296);
                                                        RotMatrixYXZ((SVECTOR *)&shortAngles.h[0], (MATRIX *)&outputMatrix);
                                                        dataVectorK.w[0] = outputMatrix.h[0];
                                                        dataVectorK.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                        dataVectorK.w[2] = outputMatrix.h[6];
                                                        dataVectorL.w[0] = outputMatrix.h[1];
                                                        dataVectorL.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                                        dataVectorL.w[2] = outputMatrix.h[7];
                                                        dataVectorM.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                                        dataVectorM.w[1] = outputMatrix.h[5];
                                                        dataVectorM.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                                        outputMatrix.h[0] = outputMatrix.h[1];
                                                        outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[4]));
                                                        outputMatrix.h[6] = outputMatrix.h[7];
                                                        outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                                        outputMatrix.h[4] = outputMatrix.h[5];
                                                        outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                                        outputMatrix.h[2] = dataVectorK.w[0];
                                                        outputMatrix.h[5] = dataVectorK.w[1];
                                                        outputMatrix.h[8] = dataVectorK.w[2];

                                                        sf_model_rotation_native(bone_9, 0, (const uint16 *)outputMatrix.h);
                                                        dataVectorM.w[0] = outputMatrix.h[2];
                                                        dataVectorM.w[1] = outputMatrix.h[5];
                                                        dataVectorM.w[2] = outputMatrix.h[8];
                                                        dataVectorK.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                                                        dataVectorK.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                        dataVectorK.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                                                        dataVectorL.w[0] = 0 - (uint32)(outputMatrix.h[1]);
                                                        dataVectorL.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                                        dataVectorL.w[2] = 0 - (uint32)(outputMatrix.h[7]);
                                                        outputMatrix.h[0] = outputMatrix.h[2];
                                                        outputMatrix.h[3] = outputMatrix.h[5];
                                                        outputMatrix.h[6] = outputMatrix.h[8];
                                                        outputMatrix.h[1] = dataVectorK.w[0];
                                                        outputMatrix.h[4] = dataVectorK.w[1];
                                                        outputMatrix.h[7] = dataVectorK.w[2];
                                                        outputMatrix.h[2] = dataVectorL.w[0];
                                                        outputMatrix.h[5] = dataVectorL.w[1];
                                                        outputMatrix.h[8] = dataVectorL.w[2];
                                                        sub_800DB9C0(bone_8);
                                                        dataVectorJ.w[0] = r_u32(pose + 288);
                                                        v198 = r_u32(pose + 292);
                                                        (void)r_u32(pose + 296);
                                                        v199 = r_u32(pose + 300);
                                                        dataVectorJ.w[1] = v198;
                                                        dataVectorJ.w[3] = v199;
                                                        dataVectorJ.w[2] = 0 - (uint32)(1024);
                                                        shortAngles.h[2] = 1024;
                                                        shortAngles.h[0] = (sint32)(0 - (uint32)((sint16)dataVectorJ.w[0]));
                                                        shortAngles.h[1] = v198;
                                                        RotMatrixYXZ((SVECTOR *)&shortAngles.h[0], (MATRIX *)&outputMatrix);
                                                        dataVectorK.w[0] = outputMatrix.h[0];
                                                        dataVectorK.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                        dataVectorK.w[2] = outputMatrix.h[6];
                                                        dataVectorL.w[0] = outputMatrix.h[1];
                                                        dataVectorL.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                                        dataVectorL.w[2] = outputMatrix.h[7];
                                                        dataVectorM.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                                        dataVectorM.w[1] = outputMatrix.h[5];
                                                        dataVectorM.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                                        outputMatrix.h[0] = outputMatrix.h[1];
                                                        outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[4]));
                                                        outputMatrix.h[6] = outputMatrix.h[7];
                                                        outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                                        outputMatrix.h[4] = outputMatrix.h[5];
                                                        outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                                        outputMatrix.h[2] = dataVectorK.w[0];
                                                        outputMatrix.h[5] = dataVectorK.w[1];
                                                        outputMatrix.h[8] = dataVectorK.w[2];

                                                        sf_model_rotation_native(bone_8, 0, (const uint16 *)outputMatrix.h);
                                                        v200 = 0 - (uint32)(outputMatrix.h[1]);
                                                        v201 = 0 - (uint32)(outputMatrix.h[4]);
                                                        v202 = 0 - (uint32)(outputMatrix.h[7]);
                                                        dataVectorM.w[0] = outputMatrix.h[2];
                                                        dataVectorM.w[1] = outputMatrix.h[5];
                                                        dataVectorM.w[2] = outputMatrix.h[8];
                                                        dataVectorK.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                                                        dataVectorK.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                                        dataVectorK.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                                                        dataVectorL.w[0] = v200;
                                                        dataVectorL.w[1] = v201;
                                                        dataVectorL.w[2] = v202;
                                                        outputMatrix.h[0] = outputMatrix.h[2];
                                                        outputMatrix.h[3] = outputMatrix.h[5];
                                                        outputMatrix.h[6] = outputMatrix.h[8];
                                                        outputMatrix.h[1] = dataVectorK.w[0];
                                                        outputMatrix.h[4] = dataVectorK.w[1];
                                                        outputMatrix.h[7] = dataVectorK.w[2];
                                                    LABEL_481:
                                                        outputMatrix.h[2] = v200;
                                                        outputMatrix.h[5] = v201;
                                                        outputMatrix.h[8] = v202;
                                                        goto LABEL_483;
                                                    }
                                                }
                                                else
                                                {
                                                    v196 = (uint32)(v195) - (uint32)(4096);
                                                }
                                                w_u32(pose + 296, v196);
                                                goto LABEL_411;
                                            }
                                            if (special_actor)
                                                v153 = 227;
                                        }
                                        v154 = dataVectorF.w[0];
                                        goto LABEL_311;
                                    }
                                    if (mode != 2)
                                    {
                                        rotationVector.w[0] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 88));
                                        rotationVector.w[1] = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 90);
                                        rotationVector.w[2] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 92));
                                        {
                                            uint32 model = (uint32)bone_11;
                                            uint32 local = r_u32((model) + 32);
                                            uint32 reference = local ? r_u32((uint32)(local) + 32) : 0;
                                            sf_model_set_angles_native(model, reference, (const uint32 *)rotationVector.w);
                                        }
                                        rotationVector.w[0] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 72));
                                        rotationVector.w[1] = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 74);
                                        rotationVector.w[2] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 76));
                                        {
                                            uint32 model = (uint32)bone_9;
                                            uint32 local = r_u32((model) + 32);
                                            uint32 reference = local ? r_u32((uint32)(local) + 32) : 0;
                                            sf_model_set_angles_native(model, reference, (const uint32 *)rotationVector.w);
                                        }
                                        rotationVector.w[0] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 64));
                                        rotationVector.w[1] = r_s16(r_u32((r_u32((actor + 8)) + 36)) + 66);
                                        rotationVector.w[2] = 0 - (uint32)(r_s16(r_u32((r_u32((actor + 8)) + 36)) + 68));
                                        {
                                            uint32 model = (uint32)bone_8;
                                            uint32 local = r_u32((model) + 32);
                                            uint32 reference = local ? r_u32((uint32)(local) + 32) : 0;
                                            sf_model_set_angles_native(model, reference, (const uint32 *)rotationVector.w);
                                        }
                                        goto LABEL_483;
                                    }
                                    v203 = bone_8;
                                    w_u32(pose + 204, r_u32(0x801169A4));
                                    sub_800DB9C0(v203);
                                    position.w[0] = r_u32(bone_8 + 20);
                                    position.w[1] = r_u32(bone_8 + 24);
                                    v204 = r_u32(bone_8 + 28);
                                    position.w[1] = 0 - (uint32)(position.w[1]);
                                    position.w[2] = v204;
                                    relative.w[0] = (r_u32(target_position)) - (uint32)(position.w[0]);
                                    relative.w[1] = (r_u32(request + 28)) - (uint32)(position.w[1]);
                                    relative.w[2] = (r_u32(request + 32)) - (uint32)(v204);
                                    angleScratch.w[1] = sub_800EC124(relative.w[0], relative.w[2]);
                                    sf_vector_integer_pitch_native((const uint32 *)&relative.w[0], &angleScratch.w[0]);
                                    angleScratch.w[2] = 0;
                                    dataVectorL.w[0] = (uint32)(baseAngles.w[0]) - (r_u32(pose + 208));
                                    dataVectorL.w[0] = sf_aim_wrap_angle(dataVectorL.w[0]);
                                    dataVectorL.w[1] = (uint32)(baseAngles.w[1]) - (r_u32(pose + 212));
                                    dataVectorL.w[1] = sf_aim_wrap_angle(dataVectorL.w[1]);
                                    dataVectorL.w[2] = (uint32)(baseAngles.w[2]) - (r_u32(pose + 216));
                                    dataVectorL.w[2] = sf_aim_wrap_angle(dataVectorL.w[2]);
                                    history_first = r_u32(pose + 272);
                                    history_second = r_u32(pose + 208);
                                    dataVectorA.w[0] = history_first - history_second;
                                    dataVectorA.w[0] = sf_aim_wrap_angle(dataVectorA.w[0]);
                                    history_first = r_u32(pose + 276);
                                    history_second = r_u32(pose + 212);
                                    dataVectorA.w[1] = history_first - history_second;
                                    dataVectorA.w[1] = sf_aim_wrap_angle(dataVectorA.w[1]);
                                    history_first = r_u32(pose + 280);
                                    history_second = r_u32(pose + 216);
                                    dataVectorA.w[2] = history_first - history_second;
                                    dataVectorA.w[2] = sf_aim_wrap_angle(dataVectorA.w[2]);
                                    dataVectorA.w[0] = (uint32)(dataVectorA.w[0]) - (uint32)(dataVectorL.w[0]);
                                    dataVectorA.w[1] = (uint32)(dataVectorA.w[1]) - (uint32)(dataVectorL.w[1]);
                                    v211 = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                                    dataVectorA.w[2] = (uint32)(dataVectorA.w[2]) - (uint32)(dataVectorL.w[2]);
                                    dataVectorK.w[0] = (uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]);
                                    if (((sint32)((uint32)(angleScratch.w[0]) - (uint32)(baseAngles.w[0]))) < 2049)
                                    {
                                        v212 = (uint32)(v211) + (uint32)(4096);
                                        if (v211 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_441;
                                    }
                                    else
                                    {
                                        v212 = (uint32)(v211) - (uint32)(4096);
                                    }
                                    dataVectorK.w[0] = v212;
                                LABEL_441:
                                    v213 = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                                    dataVectorK.w[1] = (uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]);
                                    if (((sint32)((uint32)(angleScratch.w[1]) - (uint32)(baseAngles.w[1]))) < 2049)
                                    {
                                        v214 = (uint32)(v213) + (uint32)(4096);
                                        if (v213 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_445;
                                    }
                                    else
                                    {
                                        v214 = (uint32)(v213) - (uint32)(4096);
                                    }
                                    dataVectorK.w[1] = v214;
                                LABEL_445:
                                    v215 = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                                    dataVectorK.w[2] = (uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]);
                                    if (((sint32)((uint32)(angleScratch.w[2]) - (uint32)(baseAngles.w[2]))) < 2049)
                                    {
                                        v216 = (uint32)(v215) + (uint32)(4096);
                                        if (v215 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_449;
                                    }
                                    else
                                    {
                                        v216 = (uint32)(v215) - (uint32)(4096);
                                    }
                                    dataVectorK.w[2] = v216;
                                LABEL_449:
                                    if (((dataVectorK.w[1] < 0) && ((v217 = (sint32)((uint32)(dataVectorK.w[1]) + (uint32)(4096)), initialVector.w[1] >= 114))) || ((dataVectorK.w[1] > 0) && ((v217 = (sint32)((uint32)(dataVectorK.w[1]) - (uint32)(4096)), initialVector.w[1] < ((sint32)(0 - (uint32)(113)))))))
                                        dataVectorK.w[1] = v217;
                                    v218 = 0 - (uint32)(796);
                                    if ((dataVectorA.w[0] < ((sint32)(0 - (uint32)(796)))) || ((v218 = 796, dataVectorA.w[0] >= 797)))
                                        dataVectorA.w[0] = v218;
                                    v219 = 0 - (uint32)(1024);
                                    if ((dataVectorA.w[1] < ((sint32)(0 - (uint32)(1024)))) || ((v219 = 1024, dataVectorA.w[1] >= 1025)))
                                        dataVectorA.w[1] = v219;
                                    v220 = 0 - (uint32)(796);
                                    if ((dataVectorK.w[0] < ((sint32)(0 - (uint32)(796)))) || ((v220 = 796, dataVectorK.w[0] >= 797)))
                                        dataVectorK.w[0] = v220;
                                    v221 = 0 - (uint32)(1024);
                                    if ((dataVectorK.w[1] < ((sint32)(0 - (uint32)(1024)))) || ((v221 = 1024, dataVectorK.w[1] >= 1025)))
                                        dataVectorK.w[1] = v221;
                                    delta.w[2] = (uint32)(dataVectorK.w[2]) - (uint32)(dataVectorA.w[2]);
                                    delta.w[0] = 7 * (dataVectorK.w[0] - dataVectorA.w[0]) / 16;
                                    delta.w[1] = 7 * (dataVectorK.w[1] - dataVectorA.w[1]) / 16;
                                    dataVectorA.w[1] = (uint32)(dataVectorA.w[1]) + (uint32)(delta.w[1]);
                                    dataVectorA.w[0] = (uint32)(dataVectorA.w[0]) + (uint32)(delta.w[0]);
                                    dataVectorA.w[2] = dataVectorK.w[2];
                                    v222 = (uint32)(dataVectorA.w[0]) + (uint32)(baseAngles.w[0]);
                                    w_u32(pose + 272, (sint32)((uint32)(dataVectorA.w[0]) + (uint32)(baseAngles.w[0])));
                                    if (v222 < 2049)
                                    {
                                        v223 = (uint32)(v222) + (uint32)(4096);
                                        if (v222 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_470;
                                    }
                                    else
                                    {
                                        v223 = (uint32)(v222) - (uint32)(4096);
                                    }
                                    w_u32(pose + 272, v223);
                                LABEL_470:
                                    v224 = (uint32)(dataVectorA.w[1]) + (uint32)(baseAngles.w[1]);
                                    v111 = ((sint32)((uint32)(dataVectorA.w[1]) + (uint32)(baseAngles.w[1]))) < 2049;
                                    w_u32(pose + 276, (sint32)((uint32)(dataVectorA.w[1]) + (uint32)(baseAngles.w[1])));
                                    if (v111)
                                    {
                                        v225 = (uint32)(v224) + (uint32)(4096);
                                        if (v224 >= ((sint32)(0 - (uint32)(2048))))
                                            goto LABEL_474;
                                    }
                                    else
                                    {
                                        v225 = (uint32)(v224) - (uint32)(4096);
                                    }
                                    w_u32(pose + 276, v225);
                                LABEL_474:
                                    v226 = (uint32)(dataVectorA.w[2]) + (uint32)(baseAngles.w[2]);
                                    v111 = ((sint32)((uint32)(dataVectorA.w[2]) + (uint32)(baseAngles.w[2]))) < 2049;
                                    w_u32(pose + 280, (sint32)((uint32)(dataVectorA.w[2]) + (uint32)(baseAngles.w[2])));
                                    if (v111)
                                    {
                                        v227 = (uint32)(v226) + (uint32)(4096);
                                        if (v226 >= ((sint32)(0 - (uint32)(2048))))
                                        {
                                        LABEL_478:
                                            v228 = r_u32(pose + 272);
                                            w_u32(pose + 280, (sint32)(0 - (uint32)(1024)));
                                            shortAngles.h[0] = (sint32)(0 - (uint32)((sint16)v228));
                                            shortAngles.h[1] = r_u32(pose + 276);
                                            shortAngles.h[2] = 0 - r_u32(pose + 280);
                                            RotMatrixYXZ((SVECTOR *)&shortAngles.h[0], (MATRIX *)&outputMatrix);
                                            dataVectorM.w[0] = outputMatrix.h[0];
                                            dataVectorM.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                            dataVectorM.w[2] = outputMatrix.h[6];
                                            dataVectorG.w[0] = outputMatrix.h[1];
                                            dataVectorG.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                            dataVectorG.w[2] = outputMatrix.h[7];
                                            dataVectorH.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                            dataVectorH.w[1] = outputMatrix.h[5];
                                            dataVectorH.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                            outputMatrix.h[0] = outputMatrix.h[1];
                                            outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[4]));
                                            outputMatrix.h[6] = outputMatrix.h[7];
                                            outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                            outputMatrix.h[4] = outputMatrix.h[5];
                                            outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                            outputMatrix.h[2] = dataVectorM.w[0];
                                            outputMatrix.h[5] = dataVectorM.w[1];
                                            outputMatrix.h[8] = dataVectorM.w[2];

                                            sf_model_rotation_native(bone_8, 0, (const uint16 *)outputMatrix.h);
                                            dataVectorH.w[0] = outputMatrix.h[2];
                                            dataVectorH.w[1] = outputMatrix.h[5];
                                            dataVectorH.w[2] = outputMatrix.h[8];
                                            dataVectorM.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                                            dataVectorM.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                            dataVectorM.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                                            dataVectorG.w[0] = 0 - (uint32)(outputMatrix.h[1]);
                                            dataVectorG.w[1] = 0 - (uint32)(outputMatrix.h[4]);
                                            dataVectorG.w[2] = 0 - (uint32)(outputMatrix.h[7]);
                                            outputMatrix.h[0] = outputMatrix.h[2];
                                            outputMatrix.h[3] = outputMatrix.h[5];
                                            outputMatrix.h[6] = outputMatrix.h[8];
                                            outputMatrix.h[1] = dataVectorM.w[0];
                                            outputMatrix.h[4] = dataVectorM.w[1];
                                            outputMatrix.h[7] = dataVectorM.w[2];
                                            outputMatrix.h[2] = dataVectorG.w[0];
                                            outputMatrix.h[5] = dataVectorG.w[1];
                                            outputMatrix.h[8] = dataVectorG.w[2];
                                            v229 = r_u32(r_u32((r_u32((actor + 8)) + 24)) + 12);
                                            sub_800DB9C0(v229);
                                            dataVectorG.w[0] = r_u32(v229 + 20);
                                            dataVectorG.w[1] = r_u32(v229 + 24);
                                            v230 = r_u32(v229 + 28);
                                            dataVectorG.w[1] = 0 - (uint32)(dataVectorG.w[1]);
                                            dataVectorG.w[2] = v230;
                                            dataVectorM.w[0] = r_u32(bone_8 + 20);
                                            dataVectorM.w[1] = r_u32(bone_8 + 24);
                                            v231 = r_u32(bone_8 + 28);
                                            dataVectorM.w[1] = 0 - (uint32)(dataVectorM.w[1]);
                                            dataVectorI.w[0] = outputMatrix.h[2];
                                            dataVectorI.w[1] = outputMatrix.h[5];
                                            dataVectorI.w[2] = outputMatrix.h[8];
                                            dataVectorM.w[2] = v231;
                                            dataVectorI.w[0] = sub_800C6D4C(outputMatrix.h[2], 38);
                                            dataVectorI.w[1] = sub_800C6D4C(dataVectorI.w[1], 38);
                                            dataVectorI.w[2] = sub_800C6D4C(dataVectorI.w[2], 38);
                                            dataVectorM.w[0] = (uint32)(dataVectorM.w[0]) + (uint32)(dataVectorI.w[0]);
                                            dataVectorM.w[1] = (uint32)(dataVectorM.w[1]) + (uint32)(dataVectorI.w[1]);
                                            dataVectorM.w[2] = (uint32)(dataVectorM.w[2]) + (uint32)(dataVectorI.w[2]);
                                            sf_spatial_distance_native((const uint32 *)dataVectorG.w, (const uint32 *)dataVectorM.w, (uint32 *)&nearDistance.w[0]);
                                            if (nearDistance.w[0] < 3)
                                            {
                                                dataVectorM.w[0] = (uint32)(dataVectorM.w[0]) - (uint32)(dataVectorI.w[0]);
                                                dataVectorM.w[1] = (uint32)(dataVectorM.w[1]) - (uint32)(dataVectorI.w[1]);
                                                dataVectorM.w[2] = (uint32)(dataVectorM.w[2]) - (uint32)(dataVectorI.w[2]);
                                            }
                                            dataVectorH.w[0] = (uint32)(dataVectorM.w[0]) - (uint32)(dataVectorG.w[0]);
                                            dataVectorH.w[1] = (uint32)(dataVectorM.w[1]) - (uint32)(dataVectorG.w[1]);
                                            dataVectorH.w[2] = (uint32)(dataVectorM.w[2]) - (uint32)(dataVectorG.w[2]);
                                            {
                                                sint32 forward[3] = {dataVectorH.w[0], dataVectorH.w[1], dataVectorH.w[2]};
                                                sf_vector_normalize_native(forward);
                                                sf_direction_basis_native(forward, (sint16 (*)[3])outputMatrix.h);
                                            }
                                            dataVectorN.w[0] = outputMatrix.h[1];
                                            dataVectorN.w[1] = outputMatrix.h[4];
                                            dataVectorN.w[2] = outputMatrix.h[7];
                                            dataVectorJ.w[0] = 0 - (uint32)(outputMatrix.h[0]);
                                            dataVectorJ.w[1] = 0 - (uint32)(outputMatrix.h[3]);
                                            dataVectorJ.w[2] = 0 - (uint32)(outputMatrix.h[6]);
                                            dataVectorO.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                            dataVectorO.w[1] = 0 - (uint32)(outputMatrix.h[5]);
                                            dataVectorO.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                            outputMatrix.h[0] = outputMatrix.h[1];
                                            outputMatrix.h[3] = outputMatrix.h[4];
                                            outputMatrix.h[6] = outputMatrix.h[7];
                                            outputMatrix.h[1] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                            outputMatrix.h[4] = (sint32)(0 - (uint32)(outputMatrix.h[5]));
                                            outputMatrix.h[7] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                            outputMatrix.h[2] = dataVectorJ.w[0];
                                            outputMatrix.h[5] = dataVectorJ.w[1];
                                            outputMatrix.h[8] = dataVectorJ.w[2];

                                            sf_model_rotation_native((uint32)v229, 0, (const uint16 *)outputMatrix.h);
                                            v200 = 0 - (uint32)(outputMatrix.h[1]);
                                            v201 = 0 - (uint32)(outputMatrix.h[4]);
                                            v202 = 0 - (uint32)(outputMatrix.h[7]);
                                            dataVectorJ.w[0] = outputMatrix.h[0];
                                            dataVectorJ.w[1] = outputMatrix.h[3];
                                            dataVectorJ.w[2] = outputMatrix.h[6];
                                            dataVectorN.w[0] = v200;
                                            dataVectorN.w[1] = v201;
                                            dataVectorN.w[2] = v202;
                                            dataVectorO.w[0] = 0 - (uint32)(outputMatrix.h[2]);
                                            dataVectorO.w[1] = 0 - (uint32)(outputMatrix.h[5]);
                                            dataVectorO.w[2] = 0 - (uint32)(outputMatrix.h[8]);
                                            outputMatrix.h[0] = (sint32)(0 - (uint32)(outputMatrix.h[2]));
                                            outputMatrix.h[3] = (sint32)(0 - (uint32)(outputMatrix.h[5]));
                                            outputMatrix.h[6] = (sint32)(0 - (uint32)(outputMatrix.h[8]));
                                            outputMatrix.h[1] = dataVectorJ.w[0];
                                            outputMatrix.h[4] = dataVectorJ.w[1];
                                            outputMatrix.h[7] = dataVectorJ.w[2];
                                            goto LABEL_481;
                                        }
                                    }
                                    else
                                    {
                                        v227 = (uint32)(v226) - (uint32)(4096);
                                    }
                                    w_u32(pose + 280, v227);
                                    goto LABEL_478;
                                }
                            }
                            else
                            {
                                v99 = (uint32)(scratchMatrixA.w[2]) - (uint32)(4096);
                            }
                            scratchMatrixA.w[2] = v99;
                            goto LABEL_170;
                        }
                        basisVector.w[0] = (r_u32(pose + 240)) + (uint32)(cachedAngles.w[0]);
                        basisVector.w[1] = (r_u32(pose + 244)) + (uint32)(cachedAngles.w[1]);
                        v52 = r_u32(pose + 248);
                        shortAngles.h[0] = (sint32)(0 - (uint32)((sint16)basisVector.w[0]));
                        shortAngles.h[1] = basisVector.w[1];
                        basisVector.w[2] = (uint32)(v52) + (uint32)(cachedAngles.w[2]);
                        shortAngles.h[2] = (sint32)(0 - (uint32)((sint16)((sint32)((uint32)(v52) + (uint32)(cachedAngles.w[2])))));
                        RotMatrixYXZ((SVECTOR *)&shortAngles.h[0], (MATRIX *)&scratchMatrixB);
                        scratchMatrixA.w[5] = 0;
                        ((uint16 *)(&scratchMatrixB.w[0]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixB.w[0]))[1]));
                        v53 = 0 - (uint32)(((uint16 *)(&scratchMatrixB.w[2]))[1]);
                        ((uint16 *)(&scratchMatrixB.w[2]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixB.w[2]))[1]));
                        ((uint16 *)(&scratchMatrixB.w[1]))[1] = (sint32)(0 - (uint32)(((uint16 *)(&scratchMatrixB.w[1]))[1]));
                        scratchMatrixA.w[0] = (sint16)scratchMatrixB.w[1];
                        scratchMatrixB.h[7] = (sint32)(0 - (uint32)(scratchMatrixB.h[7]));
                        scratchMatrixA.w[1] = (sint16)v53;
                        scratchMatrixA.w[6] = 0 - (uint32)((sint16)scratchMatrixB.w[1]);
                        scratchMatrixA.w[2] = (sint16)scratchMatrixB.w[4];
                        scratchMatrixA.w[4] = (sint16)scratchMatrixB.w[4];
                        scratchVector.w[0] = r_u32(request + 80);
                        v54 = r_u32(request + 84);
                        v55 = r_u32(request + 88);
                        v56 = r_u32(request + 92);
                        scratchVector.w[1] = v54;
                        scratchVector.w[2] = v55;
                        scratchVector.w[3] = v56;
                        v57 = (uint32)scratchVector.w[0] * (uint32)(sint16)scratchMatrixB.w[1] + (uint32)v54 * (uint32)scratchMatrixA.w[1] + (uint32)v55 * (uint32)(sint16)scratchMatrixB.w[4];
                        pair.w[0] = v57;
                        if (v57 < 0)
                            v58 = 0 - (uint32)(((sint32)(0 - (uint32)(v57))) >> 12);
                        else
                            v58 = v57 >> 12;
                        pair.w[0] = v58;
                        v59 = (uint32)scratchVector.w[0] * (uint32)scratchMatrixA.w[4] + (uint32)scratchVector.w[1] * (uint32)scratchMatrixA.w[5] + (uint32)scratchVector.w[2] * (uint32)scratchMatrixA.w[6];
                        pair.w[1] = v59;
                        if (v59 < 0)
                            v60 = 0 - (uint32)(((sint32)(0 - (uint32)(v59))) >> 12);
                        else
                            v60 = v59 >> 12;
                        v61 = r_u32(actor + 16);
                        pair.w[1] = v60;
                        if ((r_u8(v61 + 8)) == 8)
                        {
                            pair.w[1] = 0 - (uint32)(v60);
                            pair.w[0] = 0 - (uint32)(pair.w[0]);
                        }
                        if (pair.w[0] > 0)
                        {
                            axisVector.w[0] = (uint32)(axisVector.w[0]) + (uint32)(113);
                            if (pair.w[1] <= 0)
                            {
                                v62 = (uint32)(axisVector.w[1]) - (uint32)(113);
                                goto LABEL_87;
                            }
                        }
                        else
                        {
                            axisVector.w[0] = (uint32)(axisVector.w[0]) - (uint32)(56);
                            if (pair.w[1] > 0)
                            {
                                v62 = (uint32)(axisVector.w[1]) - (uint32)(113);
                            LABEL_87:
                                axisVector.w[1] = v62;
                                goto LABEL_88;
                            }
                        }
                        v62 = (uint32)(axisVector.w[1]) + (uint32)(113);
                        goto LABEL_87;
                    }
                }
                else
                {
                    v41 = (uint32)(v40) - (uint32)(4096);
                }
                transformedVector.w[2] = v41;
                goto LABEL_39;
            }
        }
    }
    return result;
}
