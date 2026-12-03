#include "game_draft.h"
#include "batch.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sub_8014D7AC(sint32 a1);
sint32 sub_8014E0CC(sint32 phase);
sint32 sub_8014E1B8(uint8 a1, sint32 a2);
uint32 sub_8014E748(uint32 record, sint32 x, sint32 y, sint32 z);
uint32 sub_8014E804(uint32 record, sint32 x, sint32 y, sint32 z);
void sub_8014E8C0(uint32 record, sint32 span);
sint32 sub_8014EB54(uint32 record);
sint32 sub_8014EE38(uint32 record, sint32 kind);
uint32 sub_8014EED8(uint32 entity);
uint32 sub_8014F04C(uint32 entity, sint32 type);
uint32 sub_8014F344(uint32 entity, sint32 type);
uint32 sub_8014F400(uint32 entity);
uint32 sub_8014F444(uint32 entity, sint32 type);
uint32 sub_8014F5CC(uint32 entity, sint32 type);
uint32 sub_8014F6D0(uint32 entity);
uint32 sub_8014F818(uint32 entity, sint32 type);
uint32 sub_8014FA84(uint32 entity, sint32 type);
sint32 sub_8014FD78(uint32 record, sint32 kind);
sint32 sub_80150148(uint32 record);
uint32 sub_8015037C(uint32 entity, sint32 type);
uint32 sub_8015050C(sint16 entity_index);
uint32 sub_80150C64(uint32 entity, sint32 type);
uint32 sub_80150E9C(uint32 record, sint32 kind);
uint32 sub_80150FBC(void);
uint32 sub_80152D6C(void);
void sub_80152EEC(uint32 sectors_per_block, uint8 preload);
uint32 sub_80153578(void);
sint32 sub_801537AC(void);
uint32 sub_8015389C(uint32 record, uint8 mode);
sint32 sub_801539A0(uint8 common);
sint32 sub_80153A50(uint32 record);
sint32 sub_80153D88(uint32 record, uint32 output);
uint32 sub_8015421C(void);

sint32 sf_callbacks_page_7(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target)
    {
        case 0x80146BF8u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = (uint32)sf_subway2_batch_69.sub_80146BF8();
            }
            else
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            return 1;
        case 0x80146C74u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_museum2_batch_55.sub_80146C74();
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            return 1;
        case 0x80146CA8u:
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x3C048015u || r_u32(target + 8u) != 0x24848D80u)
                sf_callback_image_error(target, "FULL.PARK2.OVL");
            *result = sf_park2_batch_64.sub_80146CA8();
            return 1;
        case 0x80146CCCu:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_museum_batch_50.sub_80146CCC();
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            return 1;
        case 0x80146F54u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_whouse_batch_73.sub_80146F54();
            }
            else
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            return 1;
        case 0x80146FCCu:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_catacomb_batch_16.sub_80146FCC();
            }
            else
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            return 1;
        case 0x801471D0u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_cave_batch_19.sub_801471D0();
            }
            else if (r_u32(target) == 0x27BDFFE0u && r_u32(target + 4u) == 0xAFB00010u && r_u32(target + 8u) == 0x00A08021u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = sf_park_batch_255.sub_801471D0((sint16)args[0], (sint16)args[1]);
            }
            else
                sf_callback_image_error(target, "FULL.CAVE.OVL/FULL.PARK.OVL");
            return 1;
        case 0x80147210u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0x3C028011u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = sf_museum2_batch_56.sub_80147210((sint16)args[0], (uint16)args[1]);
            }
            else if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFB00010u && r_u32(target + 8u) == 0xAFBF0014u)
            {
                if (argc < 1u)
                    sf_callback_arity_error(target, 1u, argc);
                *result = sf_baseext_batch_3.sub_80147210((sint16)args[0]);
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL/FULL.BASEEXT.OVL");
            return 1;
        case 0x8014736Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFD0u && r_u32(target + 4u) == 0xAFB00018u && r_u32(target + 8u) == 0x2402FFFFu)
                *result = sf_subway2_batch_69.sub_8014736C(args[0]);
            else
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            return 1;
        case 0x80147398u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFD0u && r_u32(target + 4u) == 0xAFB00020u && r_u32(target + 8u) == 0x00808021u)
                *result = sf_museum_batch_52.sub_80147398(args[0]);
            else if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0xAFB00010u)
                *result = sf_catacomb_batch_18.sub_80147398((sint16)args[0]);
            else
                sf_callback_image_error(target, "FULL.MUSEUM.OVL/FULL.CATACOMB.OVL");
            return 1;
        case 0x80147404u:
            if (r_u32(target) == 0x00042400u && r_u32(target + 4u) == 0x3C028011u && r_u32(target + 8u) == 0x84426B00u)
            {
                if (argc < 1u)
                    sf_callback_arity_error(target, 1u, argc);
                *result = sf_museum2_batch_56.sub_80147404((sint16)args[0]);
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            return 1;
        case 0x80147450u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB00030u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = sf_museum2_batch_57.sub_80147450(args[0]);
            return 1;
        case 0x80147630u:
            if (r_u32(target) == 0x27BDFFC8u && r_u32(target + 4u) == 0xAFB00020u && r_u32(target + 8u) == 0x3C108015u)
            {
                *result = sf_park2_batch_63.sub_80147630();
            }
            else
                sf_callback_image_error(target, "FULL.PARK2.OVL");
            return 1;
        case 0x801477B8u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = (uint32)sf_baseext_batch_4.sub_801477B8();
            }
            else
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            return 1;
        case 0x80148618u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            *result = sf_subway3_batch_266.sub_80148618((sint16)args[0]);
            return 1;
        case 0x801486A8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            *result = sf_subway3_batch_266.sub_801486A8((sint16)args[1]);
            return 1;
        case 0x801486F8u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x240400E1u || r_u32(target + 8u) != 0x3C058015u)
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            *result = (uint32)sf_subway3_batch_70.sub_801486F8();
            return 1;
        case 0x80148724u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x3C048015u)
            {
                *result = sf_subway3_batch_70.sub_80148724();
            }
            else
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            return 1;
        case 0x80148750u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            *result = (uint32)sf_subway3_batch_70.sub_80148750();
            return 1;
        case 0x80148774u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.SUBWAY3.OVL");
            *result = sf_subway3_batch_267.sub_80148774(args[0]);
            return 1;
        case 0x80148964u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
            {
                *result = sf_cave_batch_25.sub_80148964();
            }
            else
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            return 1;
        case 0x80148AC0u:
            if (r_u32(target) == 0x27BDFFE0u && r_u32(target + 4u) == 0x27A40010u && r_u32(target + 8u) == 0xAFBF0018u)
            {
                *result = sf_subway_batch_261.sub_80148AC0();
            }
            else
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            return 1;
        case 0x80146FF8u:
            if (r_u32(target) == 0x27BDFFC8u && r_u32(target + 4u) == 0x3C0B7FFFu && r_u32(target + 8u) == 0x356BFFFFu)
                *result = sf_subway_batch_65.sub_80146FF8();
            else if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00002021u)
                *result = sf_catacomb_batch_17.sub_80146FF8();
            else
                sf_callback_image_error(target, "FULL.SUBWAY.OVL/FULL.CATACOMB.OVL");
            return 1;
        case 0x80147A18u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFB8u || r_u32(target + 4u) != 0xAFB40038u || r_u32(target + 8u) != 0x0080A021u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = sf_subway_batch_65.sub_80147A18(args[0], (uint8)args[1]);
            return 1;
        case 0x80147B68u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFD8u && r_u32(target + 4u) == 0xAFB20020u && r_u32(target + 8u) == 0x00809021u)
                *result = sf_subway_batch_65.sub_80147B68((uint8)args[0]);
            else if (r_u32(target) == 0x27BDFFD8u && r_u32(target + 4u) == 0xAFB00018u && r_u32(target + 8u) == 0x00808021u)
                *result = sf_cave_batch_22.sub_80147B68(args[0]);
            else
                sf_callback_image_error(target, "FULL.SUBWAY.OVL/FULL.CAVE.OVL");
            return 1;
        case 0x8014D3A8u:
            if (r_u32(target) != 0x3C028015u || r_u32(target + 4u) != 0x8C4246F8u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.INIT.OVL");
            *result = sub_8014D3A8();
            return 1;
        case 0x8014EDBCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.INIT.OVL");
            *result = sub_8014EDBC(args[0]);
            return 1;
        case 0x80146D64u:
            if (r_u32(0x80146D64u) != 0x3C028011u || r_u32(0x80146D68u) != 0x90426B24u || r_u32(0x80146D6Cu) != 0u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = sf_museum2_batch_55.sub_80146D64();
            return 1;
        case 0x80147E48u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = sf_dependency_owners_batch_77.subway_sub_80147E48((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x801480E4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C038011u || r_u32(target + 4u) != 0x8C636AB0u || r_u32(target + 8u) != 0x27BDFF30u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sub_801480E4(args[0]);
            return 1;
        case 0x80148168u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB00028u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = sf_subway_batch_262.sub_80148168((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80148588u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x80148588u) != 0x27BDFFC0u || r_u32(0x8014858Cu) != 0xAFB10034u || r_u32(0x80148590u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_25.sub_80148588(args[0]);
            return 1;
        case 0x801488C8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = sf_subway_batch_263.sub_801488C8((sint16)args[0]);
            return 1;
        case 0x80148B58u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x80148B58u) != 0x27BDFFD8u || r_u32(0x80148B5Cu) != 0xAFB00020u || r_u32(0x80148B60u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_8.sub_80148B58(args[0]);
            return 1;
        case 0x80148BD4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x80148BD4u) != 0x27BDFFD0u || r_u32(0x80148BD8u) != 0xAFB00028u || r_u32(0x80148BDCu) != 0x00808021u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_8.sub_80148BD4(args[0]);
            return 1;
        case 0x8014D7ACu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014D7ACu) != 0x27BDFF08u || r_u32(0x8014D7B0u) != 0xAFB300ECu || r_u32(0x8014D7B4u) != 0x00809821u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = (uint32)sub_8014D7AC((sint32)args[0]);
            return 1;
        case 0x8014E0CCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014E0CCu) != 0x27BDFFE8u || r_u32(0x8014E0D0u) != 0xAFB00010u || r_u32(0x8014E0D4u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            *result = (uint32)sub_8014E0CC((sint32)args[0]);
            return 1;
        case 0x8014E1B8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014E1B8u) != 0x27BDFFA8u || r_u32(0x8014E1BCu) != 0xAFBE0050u || r_u32(0x8014E1C0u) != 0x00A0F021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = (uint32)sub_8014E1B8((uint8)args[0], (sint32)args[1]);
            return 1;
        case 0x8014E748u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            if (r_u32(0x8014E748u) != 0x8C820008u || r_u32(0x8014E74Cu) != 0x00000000u || r_u32(0x8014E750u) != 0x1040002Au)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = sub_8014E748(args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x8014E804u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            if (r_u32(0x8014E804u) != 0x8C820008u || r_u32(0x8014E808u) != 0x00000000u || r_u32(0x8014E80Cu) != 0x1040002Au)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = sub_8014E804(args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x8014E8C0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014E8C0u) != 0x27BDFFB0u || r_u32(0x8014E8C4u) != 0x00805821u || r_u32(0x8014E8C8u) != 0x8D630008u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            sub_8014E8C0((uint32)args[0], (sint32)args[1]);
            *result = 0;
            return 1;
        case 0x8014EB54u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014EB54u) != 0x27BDFFE0u || r_u32(0x8014EB58u) != 0xAFB10014u || r_u32(0x8014EB5Cu) != 0x00808821u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_8014EB54((uint32)args[0]);
            return 1;
        case 0x8014EE38u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014EE38u) != 0x27BDFFE0u || r_u32(0x8014EE3Cu) != 0xAFB10014u || r_u32(0x8014EE40u) != 0x00808821u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_8014EE38((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x8014EED8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014EED8u) != 0x00804021u || r_u32(0x8014EEDCu) != 0x3C058011u || r_u32(0x8014EEE0u) != 0x8CA55CCCu)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014EED8(args[0]);
            return 1;
        case 0x8014F04Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014F04Cu) != 0x27BDFFD8u || r_u32(0x8014F050u) != 0xAFB00018u || r_u32(0x8014F054u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F04C(args[0], (sint32)args[1]);
            return 1;
        case 0x8014F344u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014F344u) != 0x27BDFFE0u || r_u32(0x8014F348u) != 0xAFB00010u || r_u32(0x8014F34Cu) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F344(args[0], (sint32)args[1]);
            return 1;
        case 0x8014F400u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014F400u) != 0x27BDFFE8u || r_u32(0x8014F404u) != 0xAFB00010u || r_u32(0x8014F408u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F400(args[0]);
            return 1;
        case 0x8014F444u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014F444u) != 0x27BDFFE0u || r_u32(0x8014F448u) != 0xAFB00010u || r_u32(0x8014F44Cu) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F444(args[0], (sint32)args[1]);
            return 1;
        case 0x8014F5CCu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014F5CCu) != 0x27BDFFE0u || r_u32(0x8014F5D0u) != 0xAFB00010u || r_u32(0x8014F5D4u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F5CC(args[0], (sint32)args[1]);
            return 1;
        case 0x8014F6D0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8014F6D0u) != 0x27BDFFE0u || r_u32(0x8014F6D4u) != 0xAFB10014u || r_u32(0x8014F6D8u) != 0x00808821u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F6D0(args[0]);
            return 1;
        case 0x8014F818u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014F818u) != 0x27BDFFE0u || r_u32(0x8014F81Cu) != 0xAFB00010u || r_u32(0x8014F820u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014F818(args[0], (sint32)args[1]);
            return 1;
        case 0x8014FA84u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014FA84u) != 0x27BDFFE0u || r_u32(0x8014FA88u) != 0xAFB00010u || r_u32(0x8014FA8Cu) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8014FA84(args[0], (sint32)args[1]);
            return 1;
        case 0x8014FD78u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8014FD78u) != 0x27BDFFD8u || r_u32(0x8014FD7Cu) != 0xAFB00018u || r_u32(0x8014FD80u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_8014FD78((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80150148u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x80150148u) != 0x27BDFFE8u || r_u32(0x8015014Cu) != 0xAFB00010u || r_u32(0x80150150u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_80150148((uint32)args[0]);
            return 1;
        case 0x8015037Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8015037Cu) != 0x27BDFFE0u || r_u32(0x80150380u) != 0xAFB00010u || r_u32(0x80150384u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_8015037C(args[0], (sint32)args[1]);
            return 1;
        case 0x8015050Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x8015050Cu) != 0x27BDFFA0u || r_u32(0x80150510u) != 0x00042400u || r_u32(0x80150514u) != 0x00042403u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = sub_8015050C((sint16)args[0]);
            return 1;
        case 0x80150C64u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x80150C64u) != 0x27BDFFD8u || r_u32(0x80150C68u) != 0xAFB1001Cu || r_u32(0x80150C6Cu) != 0x00808821u)
                sf_callback_image_error(target, "INIT.OVL");
            *result = sub_80150C64(args[0], (sint32)args[1]);
            return 1;
        case 0x80150E9Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x80150E9Cu) != 0x27BDFFE0u || r_u32(0x80150EA0u) != 0xAFB10014u || r_u32(0x80150EA4u) != 0x00808821u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_80150E9C((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80150FBCu:
            if (r_u32(0x80150FBCu) != 0x27BDFFE8u || r_u32(0x80150FC0u) != 0xAFB00010u || r_u32(0x80150FC4u) != 0x3C108013u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            *result = (uint32)sub_80150FBC();
            return 1;
        case 0x80152D6Cu:
            if (r_u32(0x80152D6Cu) != 0x27BDFF78u || r_u32(0x80152D70u) != 0xAFBF0084u || r_u32(0x80152D74u) != 0xAFBE0080u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            *result = (uint32)sub_80152D6C();
            return 1;
        case 0x80152EECu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x80152EECu) != 0x27BDFF20u || r_u32(0x80152EF0u) != 0xAFB000B8u || r_u32(0x80152EF4u) != 0x3C108013u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            sub_80152EEC((uint32)args[0], (uint8)args[1]);
            *result = 0;
            return 1;
        case 0x80153578u:
            if (r_u32(0x80153578u) != 0x27BDFFC0u || r_u32(0x8015357Cu) != 0xAFB30034u || r_u32(0x80153580u) != 0x27B30020u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = sub_80153578();
            return 1;
        case 0x801537ACu:
            if (r_u32(0x801537ACu) != 0x27BDFFD8u || r_u32(0x801537B0u) != 0xAFBF0020u || r_u32(0x801537B4u) != 0x0C00D296u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_801537AC();
            return 1;
        case 0x8015389Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x8015389Cu) != 0x27BDFFD8u || r_u32(0x801538A0u) != 0xAFB00018u || r_u32(0x801538A4u) != 0x00808021u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_8015389C((uint32)args[0], (uint8)args[1]);
            return 1;
        case 0x801539A0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x801539A0u) != 0x27BDFFE8u || r_u32(0x801539A4u) != 0x308400FFu || r_u32(0x801539A8u) != 0x10800007u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            *result = (uint32)sub_801539A0((uint8)args[0]);
            return 1;
        case 0x80153A50u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(0x80153A50u) != 0x27BDFF80u || r_u32(0x80153A54u) != 0xAFBE0078u || r_u32(0x80153A58u) != 0x0080F021u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_80153A50((uint32)args[0]);
            return 1;
        case 0x80153D88u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(0x80153D88u) != 0x27BDFF88u || r_u32(0x80153D8Cu) != 0xAFB3006Cu || r_u32(0x80153D90u) != 0x00809821u)
                sf_callback_image_error(target, "INIT.MAIN.OVL");
            *result = (uint32)sub_80153D88((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x8015421Cu:
            if (r_u32(0x8015421Cu) != 0x27BDFFB8u || r_u32(0x80154220u) != 0x3C048015u || r_u32(0x80154224u) != 0x2484C4F4u)
                sf_callback_image_error(target, "INIT.DEP.OVL");
            *result = sub_8015421C();
            return 1;
        case 0x801481F8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C038011u || r_u32(target + 4u) != 0x8C636AB0u || r_u32(target + 8u) != 0x27BDFFC0u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_7.sub_801481F8(args[0]);
            return 1;
        case 0x801493CCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_10.sub_801493CC(args[0]);
            return 1;
        case 0x8014A348u:
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x3C048015u || r_u32(target + 8u) != 0x2484B990u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_34.sub_8014A348();
            return 1;
        case 0x80148958u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_8.sub_80148958(args[0]);
            return 1;
        case 0x80147234u:
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x3C048014u || r_u32(target + 8u) != 0x24847608u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_39.sub_80147234();
            return 1;
        case 0x801475C4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB00018u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_18.sub_801475C4(args[0]);
            return 1;
        case 0x80147848u:
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x2402FFFFu || r_u32(target + 8u) != 0x3C018015u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = sf_whouse_batch_75.sub_80147848();
            return 1;
        case 0x80147C90u:
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x24020001u || r_u32(target + 8u) != 0xAFBF0024u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = sf_whouse_batch_75.sub_80147C90();
            return 1;
        case 0x80146FBCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB00018u || r_u32(target + 8u) != 0x24020001u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = sf_dependency_owners_batch_77.whouse_sub_80146FBC(args[0]);
            return 1;
        case 0x801477BCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_20.sub_801477BC(args[0]);
            return 1;
        case 0x80149034u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_28.sub_80149034(args[0]);
            return 1;
        case 0x80146B34u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_15.sub_80146B34((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146CA4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C028011u || r_u32(target + 8u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_16.sub_80146CA4((sint16)args[0]);
            return 1;
        case 0x80146D7Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB00038u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_16.sub_80146D7C(args[0]);
            return 1;
        case 0x80146E70u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_16.sub_80146E70((sint16)args[0]);
            return 1;
        case 0x80146EA4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_16.sub_80146EA4((sint16)args[0]);
            return 1;
        case 0x80146ED8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_16.sub_80146ED8((sint16)args[0]);
            return 1;
        case 0x8014701Cu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_17.sub_8014701C();
            return 1;
        case 0x801470BCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C028014u || r_u32(target + 8u) != 0x8C427CB8u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_17.sub_801470BC((sint16)args[0]);
            return 1;
        case 0x801471ACu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C028014u || r_u32(target + 8u) != 0x8C427CBCu)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_17.sub_801471AC((sint16)args[0]);
            return 1;
        case 0x80147288u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_17.sub_80147288((sint16)args[0]);
            return 1;
        case 0x80147574u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x00052AC3u)
                sf_callback_image_error(target, "FULL.CATACOMB.OVL");
            *result = sf_catacomb_batch_18.sub_80147574(args[0], (sint16)args[1]);
            return 1;
        case 0x801471FCu:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_19.sub_801471FC();
            return 1;
        case 0x80147294u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_19.sub_80147294((sint16)args[0]);
            return 1;
        case 0x801473BCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x00803021u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_801473BC((sint16)args[0]);
            return 1;
        case 0x801475F0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x00042403u || r_u32(target + 8u) != 0x00041080u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_801475F0((sint16)args[0]);
            return 1;
        case 0x80147668u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042C03u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_80147668((sint16)args[0]);
            return 1;
        case 0x801476C4u:
            if (r_u32(target) != 0x03E00008u || r_u32(target + 4u) != 0x2402FFFFu)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_801476C4();
            return 1;
        case 0x801476CCu:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00803021u && r_u32(target + 8u) == 0xAFBF0010u)
            {
                if (argc < 1u)
                    sf_callback_arity_error(target, 1u, argc);
                *result = (uint32)sf_baseext_batch_4.sub_801476CC(args[0]);
                return 1;
            }
            if (r_u32(target) != 0x3C028015u || r_u32(target + 4u) != 0x8C429CC8u || r_u32(target + 8u) != 0x03E00008u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_801476CC();
            return 1;
        case 0x801476DCu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020001u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_20.sub_801476DC((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80147A94u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_21.sub_80147A94();
            return 1;
        case 0x80147B44u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020004u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_22.sub_80147B44(args[0], (sint16)args[1]);
            return 1;
        case 0x80148730u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_25.sub_80148730(args[0], (sint16)args[1]);
            return 1;
        case 0x801487E4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x00801821u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_26.sub_801487E4((sint16)args[0]);
            return 1;
        case 0x80148990u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_25.sub_80148990();
            return 1;
        case 0x801489C0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_26.sub_801489C0((sint16)args[0]);
            return 1;
        case 0x80148A18u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x3C028011u || r_u32(target + 8u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_26.sub_80148A18((sint16)args[0]);
            return 1;
        case 0x80148B20u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x00042403u || r_u32(target + 8u) != 0x00041080u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_26.sub_80148B20((sint16)args[0]);
            return 1;
        case 0x80148B8Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x00801821u || r_u32(target + 8u) != 0x3C028015u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_27.sub_80148B8C((sint16)args[0]);
            return 1;
        case 0x80148D5Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_27.sub_80148D5C((sint16)args[0]);
            return 1;
        case 0x80148F04u:
            if (r_u32(target) != 0x03E00008u || r_u32(target + 4u) != 0x2402FFFFu)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_27.sub_80148F04();
            return 1;
        case 0x80148F0Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020004u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_27.sub_80148F0C((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80149000u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020005u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_27.sub_80149000(args[0], (sint16)args[1]);
            return 1;
        case 0x801481F4u:
            if (r_u32(target) != 0x3C028015u || r_u32(target + 4u) != 0x90429E68u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_24.sub_801481F4();
            return 1;
        case 0x80148544u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x3C048015u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_25.sub_80148544();
            return 1;
        case 0x80147E68u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C426B9Cu)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_22.sub_80147E68();
            return 1;
        case 0x80147AB8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_22.sub_80147AB8((sint16)args[0]);
            return 1;
        case 0x80147B3Cu:
            if (r_u32(target) != 0x03E00008u || r_u32(target + 4u) != 0x00000000u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            /* the reviewed visibility caller enters through jalr v0 */
            *result = sf_cave_batch_21.sub_80147B3C(target);
            return 1;
        case 0x80146A44u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x3C028011u || r_u32(target + 8u) != 0x8C426AB0u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_dependency_owners_batch_77.subway2_sub_80146A44((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146AA0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x00803821u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_78.sub_80146AA0((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146C38u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_80146C38();
            return 1;
        case 0x80146C68u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_264.sub_80146C68();
            return 1;
        case 0x80146D20u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x3C018014u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_80146D20();
            return 1;
        case 0x80146D48u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_80146D48((sint16)args[0]);
            return 1;
        case 0x80146E9Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_80146E9C((sint16)args[0]);
            return 1;
        case 0x80146FD8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_80146FD8((sint16)args[0]);
            return 1;
        case 0x801471F8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042C03u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_801471F8((sint16)args[0]);
            return 1;
        case 0x801472B0u:
            if (r_u32(target) != 0x3C028014u || r_u32(target + 4u) != 0x8C427878u || r_u32(target + 8u) != 0x03E00008u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_801472B0();
            return 1;
        case 0x801472C0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020003u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_69.sub_801472C0((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146930u:
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x3C028014u || r_u32(target + 8u) != 0x844278B8u)
                sf_callback_image_error(target, "FULL.SUBWAY2.OVL");
            *result = (uint32)sf_subway2_batch_265.sub_80146930();
            return 1;
        case 0x80146BB4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_50.sub_80146BB4(args[0], (sint16)args[1]);
            return 1;
        case 0x80146C10u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x3C028011u && r_u32(target + 8u) == 0x90426B24u)
                *result = sf_museum_batch_50.sub_80146C10(args[0]);
            else if (r_u32(target) == 0x27BDFFD0u && r_u32(target + 4u) == 0xAFB00020u && r_u32(target + 8u) == 0x00808021u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = sf_levspec_batch_38.sub_80146C10((sint16)args[0], (sint16)args[1]);
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM.OVL/FULL.LEVSPEC.OVL");
            return 1;
        case 0x80146CF8u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_50.sub_80146CF8();
            return 1;
        case 0x80146D1Cu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_253.sub_80146D1C();
            return 1;
        case 0x80146D54u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_253.sub_80146D54(args[0]);
            return 1;
        case 0x80146EA8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x00042403u || r_u32(target + 8u) != 0x00041080u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_51.sub_80146EA8((sint16)args[0]);
            return 1;
        case 0x80146F20u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_253.sub_80146F20(args[0]);
            return 1;
        case 0x80146F98u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C038011u || r_u32(target + 4u) != 0x84636B00u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_253.sub_80146F98(args[0]);
            return 1;
        case 0x80147068u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x00042403u || r_u32(target + 8u) != 0x00041080u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_51.sub_80147068((sint16)args[0]);
            return 1;
        case 0x801470ACu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C038011u || r_u32(target + 8u) != 0x84636B00u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_51.sub_801470AC((sint16)args[0]);
            return 1;
        case 0x80147134u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020004u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_51.sub_80147134((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80147200u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_53.sub_80147200((sint16)args[0]);
            return 1;
        case 0x80147344u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = (uint32)sf_museum_batch_253.sub_80147344(args[1]);
            return 1;
        case 0x80146A78u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.MUSEUM.OVL");
            *result = sf_museum_batch_50.sub_80146A78(args[0], args[1]);
            return 1;
        case 0x801468E8u:
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x3C048014u || r_u32(target + 8u) != 0x24847B24u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_801468E8();
            return 1;
        case 0x80146924u:
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x24020005u || r_u32(target + 8u) != 0x3C048014u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146924();
            return 1;
        case 0x80146964u:
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x24020001u || r_u32(target + 8u) != 0x3C048014u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146964();
            return 1;
        case 0x801469A4u:
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x24020003u || r_u32(target + 8u) != 0x3C048014u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_801469A4();
            return 1;
        case 0x801469E4u:
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x24020002u || r_u32(target + 8u) != 0x3C048014u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_801469E4();
            return 1;
        case 0x80146A70u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sub_80146A70(args[0]);
            return 1;
        case 0x80146CA0u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146CA0();
            return 1;
        case 0x80146CC4u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sub_80146CC4();
            return 1;
        case 0x80146DACu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0x00043403u)
                *result = sf_museum2_batch_61.sub_80146DAC((sint16)args[0]);
            else if (r_u32(target) == 0x27BDFFE0u && r_u32(target + 4u) == 0x00803021u && r_u32(target + 8u) == 0x00042400u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = sf_park_batch_255.sub_80146DAC(args[0], (sint16)args[1]);
            }
            else
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL/FULL.PARK.OVL");
            return 1;
        case 0x80146E68u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146E68((sint16)args[0]);
            return 1;
        case 0x80146F1Cu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C426304u || r_u32(target + 8u) != 0x03E00008u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_56.sub_80146F1C();
            return 1;
        case 0x80146F2Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x00042403u || r_u32(target + 8u) != 0x00041080u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_56.sub_80146F2C((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146FE8u:
            if (r_u32(target) != 0x3C038011u || r_u32(target + 4u) != 0x8C636B2Cu || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sub_80146FE8();
            return 1;
        case 0x80146D30u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146D30((sint16)args[0]);
            return 1;
        case 0x80147354u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_56.sub_80147354((sint16)args[0]);
            return 1;
        case 0x80146B50u:
            if (r_u32(target) != 0x3C028014u || r_u32(target + 4u) != 0x90427D2Cu || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sub_80146B50();
            return 1;
        case 0x80146C30u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00042400u || r_u32(target + 4u) != 0x3C028011u || r_u32(target + 8u) != 0x84426AAEu)
                sf_callback_image_error(target, "FULL.MUSEUM2.OVL");
            *result = (uint32)sf_museum2_batch_55.sub_80146C30((sint16)args[0]);
            return 1;
        case 0x80146A88u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.PARK2.OVL");
            *result = sf_park2_batch_78.sub_80146A88((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80146AC0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.PARK2.OVL");
            *result = sf_park2_batch_78.sub_80146AC0((sint16)args[0]);
            return 1;
        case 0x80146C58u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.PARK2.OVL");
            *result = sf_park2_batch_257.sub_80146C58((sint16)args[1]);
            return 1;
        case 0x80146B94u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_254.sub_80146B94((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x8014708Cu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_255.sub_8014708C();
            return 1;
        case 0x80147108u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_59.sub_80147108();
            return 1;
        case 0x80147170u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028015u || r_u32(target + 4u) != 0x90429E14u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_255.sub_80147170(args[0]);
            return 1;
        case 0x801473F4u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C42699Cu || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_255.sub_801473F4();
            return 1;
        case 0x801474F8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_59.sub_801474F8((sint16)args[0]);
            return 1;
        case 0x80147590u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00803021u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_59.sub_80147590((sint16)args[0]);
            return 1;
        case 0x801476B0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020001u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_59.sub_801476B0((sint16)args[1]);
            return 1;
        case 0x80147690u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x0C01594Fu)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                sf_park_batch_255.sub_80147690((uint8)args[1]);
                *result = 0;
            }
            else if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0x00043403u)
                *result = sf_whouse_batch_74.sub_80147690((sint16)args[0]);
            else
                sf_callback_image_error(target, "FULL.PARK.OVL/FULL.WHOUSE.OVL");
            return 1;
        case 0x80146A64u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C42699Cu || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.PARK.OVL");
            *result = sf_park_batch_254.sub_80146A64();
            return 1;
        case 0x80146E00u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sub_80146E00();
            return 1;
        case 0x80146E60u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00041C00u || r_u32(target + 8u) != 0x00031C03u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_38.sub_80146E60((sint16)args[0]);
            return 1;
        case 0x80146F88u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_38.sub_80146F88((sint16)args[0]);
            return 1;
        case 0x80146FD4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x2402000Au)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_38.sub_80146FD4(args[0], (sint16)args[1]);
            return 1;
        case 0x80147008u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020003u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_38.sub_80147008(args[0], (sint16)args[1]);
            return 1;
        case 0x8014703Cu:
            if (r_u32(target) != 0x3C038011u || r_u32(target + 4u) != 0x8C636B2Cu || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sub_8014703C();
            return 1;
        case 0x801470F4u:
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00052C00u && r_u32(target + 8u) == 0x3C028011u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = (uint32)sf_baseext_batch_1.sub_801470F4((sint16)args[0], (sint16)args[1]);
                return 1;
            }
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00043403u)
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL");
            *result = sf_levspec_batch_39.sub_801470F4((sint16)args[0]);
            return 1;
        case 0x8014717Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFB00010u && r_u32(target + 8u) == 0x00808021u)
                *result = sf_levspec_batch_39.sub_8014717C((sint16)args[0]);
            else if (r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00052C00u && r_u32(target + 8u) == 0x3C028011u)
            {
                if (argc < 2u)
                    sf_callback_arity_error(target, 2u, argc);
                *result = sf_whouse_batch_73.sub_8014717C(args[0], (sint16)args[1]);
            }
            else
                sf_callback_image_error(target, "FULL.LEVSPEC.OVL/FULL.WHOUSE.OVL");
            return 1;
        case 0x80146F8Cu:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_73.sub_80146F8C();
            return 1;
        case 0x80147220u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_73.sub_80147220((sint16)args[0]);
            return 1;
        case 0x801472D4u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sub_801472D4();
            return 1;
        case 0x80147334u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_74.sub_80147334((sint16)args[0]);
            return 1;
        case 0x80147538u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00809021u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_74.sub_80147538((sint16)args[0]);
            return 1;
        case 0x80147708u:
            if (r_u32(target) != 0x3C048015u || r_u32(target + 4u) != 0x84848608u || r_u32(target + 8u) != 0x3C058011u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_268.sub_80147708();
            return 1;
        case 0x801477C8u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426A3Cu || r_u32(target + 8u) != 0x00000000u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_74.sub_801477C8();
            return 1;
        case 0x801477E8u:
            if (r_u32(target) != 0x3C028014u || r_u32(target + 4u) != 0x24426634u || r_u32(target + 8u) != 0x03E00008u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_74.sub_801477E8();
            return 1;
        case 0x801477F8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x14A00005u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_74.sub_801477F8((sint16)args[1]);
            return 1;
        case 0x80147C18u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C42699Cu || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_268.sub_80147C18();
            return 1;
        case 0x80147C70u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x3C028014u || r_u32(target + 4u) != 0x24426634u || r_u32(target + 8u) != 0x00052C00u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = (uint32)sf_whouse_batch_75.sub_80147C70((sint16)args[1]);
            return 1;
        case 0x8014A154u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_33.sub_8014A154((sint16)args[0]);
            return 1;
        case 0x8014A2A4u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x0C051AE4u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_33.sub_8014A2A4();
            return 1;
        case 0x8014A2C4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00043403u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_33.sub_8014A2C4((sint16)args[0]);
            return 1;
        case 0x8014A338u:
            if (r_u32(target) != 0x3C028015u || r_u32(target + 4u) != 0x8C42AF78u || r_u32(target + 8u) != 0x03E00008u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_33.sub_8014A338();
            return 1;
        case 0x80146DF8u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C048014u || r_u32(target + 8u) != 0x24846E7Cu)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_30.sub_80146DF8();
            return 1;
        case 0x80146E7Cu:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x0C01B060u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_30.sub_80146E7C();
            return 1;
        case 0x80146CECu:
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x3C028015u || r_u32(target + 8u) != 0x8C42BA80u)
                sf_callback_image_error(target, "FULL.CHOPPER.OVL");
            *result = sf_chopper_batch_30.sub_80146CEC();
            return 1;
        case 0x801484CCu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_260.sub_801484CC();
            return 1;
        case 0x80148548u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_66.sub_80148548();
            return 1;
        case 0x801485B8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_261.sub_801485B8((sint16)args[0]);
            return 1;
        case 0x8014860Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_66.sub_8014860C((sint16)args[0]);
            return 1;
        case 0x801487C4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_67.sub_801487C4((sint16)args[0]);
            return 1;
        case 0x80148C98u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x00052C00u || r_u32(target + 4u) != 0x00052C03u || r_u32(target + 8u) != 0x24020054u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_67.sub_80148C98((sint16)args[1]);
            return 1;
        case 0x80148DB4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x00052C03u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_68.sub_80148DB4((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x801486DCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB00028u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "FULL.SUBWAY.OVL");
            *result = (uint32)sf_subway_batch_68.sub_801486DC(args[0]);
            return 1;
        case 0x80147B58u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00002021u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_5.sub_80147B58();
            return 1;
        case 0x80148E5Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x3C028011u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_9.sub_80148E5C((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80148F10u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0xAFB00028u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_9.sub_80148F10((sint16)args[0]);
            return 1;
        case 0x80148FFCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_9.sub_80148FFC((sint16)args[0]);
            return 1;
        case 0x80149100u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00802821u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_9.sub_80149100((sint16)args[0]);
            return 1;
        case 0x80149234u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00052C00u || r_u32(target + 8u) != 0x00052C03u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_10.sub_80149234(args[0], (sint16)args[1]);
            return 1;
        case 0x8014927Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00802821u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_10.sub_8014927C((sint16)args[0]);
            return 1;
        case 0x80147524u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (!(r_u32(target) == 0x27BDFFE0u && r_u32(target + 4u) == 0x00801821u && r_u32(target + 8u) == 0x00031400u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_4.sub_80147524((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80147A54u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00052C00u && r_u32(target + 8u) == 0x00052AC3u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_5.sub_80147A54((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80147AF0u:
            if (!(r_u32(target) == 0x3C028011u && r_u32(target + 4u) == 0x90426B24u && r_u32(target + 8u) == 0x27BDFFE8u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_5.sub_80147AF0();
            return 1;
        case 0x80147B7Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0x00042403u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_6.sub_80147B7C((sint16)args[0]);
            return 1;
        case 0x80147DBCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00802821u && r_u32(target + 8u) == 0x00042400u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_6.sub_80147DBC((sint16)args[0]);
            return 1;
        case 0x80147F28u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x00042400u && r_u32(target + 4u) == 0x00042403u && r_u32(target + 8u) == 0x00041080u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_6.sub_80147F28((sint16)args[0]);
            return 1;
        case 0x80147F98u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x00802821u && r_u32(target + 8u) == 0x00042400u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_6.sub_80147F98((sint16)args[0]);
            return 1;
        case 0x801480C8u:
            if (!(r_u32(target) == 0x03E00008u && r_u32(target + 4u) == 0x2402001Cu && r_u32(target + 8u) == 0x27BDFFE8u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_7.sub_801480C8();
            return 1;
        case 0x801480F0u:
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0x2404001Au && r_u32(target + 8u) == 0x00002821u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_7.sub_801480F0();
            return 1;
        case 0x80148120u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x00042400u && r_u32(target + 4u) == 0x00042403u && r_u32(target + 8u) == 0x2402029Au))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_7.sub_80148120((sint16)args[0]);
            return 1;
        case 0x801481BCu:
            if (!(r_u32(target) == 0x3C028011u && r_u32(target + 4u) == 0x90426B24u && r_u32(target + 8u) == 0x27BDFFE8u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_7.sub_801481BC();
            return 1;
        case 0x80148928u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (!(r_u32(target) == 0x27BDFFE8u && r_u32(target + 4u) == 0xAFBF0010u && r_u32(target + 8u) == 0x00042400u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_8.sub_80148928((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x80148824u:
            if (!(r_u32(target) == 0x3C028011u && r_u32(target + 4u) == 0x90426960u && r_u32(target + 8u) == 0x27BDFFE8u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_7.sub_80148824();
            return 1;
        case 0x801477E4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (!(r_u32(target) == 0x27BDFFC8u && r_u32(target + 4u) == 0xAFB20030u && r_u32(target + 8u) == 0x00809021u))
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = (uint32)sf_baseext_batch_4.sub_801477E4(args[0]);
            return 1;
        case 0x8014A5D0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFF78u || r_u32(target + 4u) != 0xAFB7007Cu || r_u32(target + 8u) != 0x0080B821u)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            *result = sf_baseext_batch_11.sub_8014A5D0(args[0]);
            return 1;
        case 0x801480D0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x0C01594Fu)
                sf_callback_image_error(target, "FULL.BASEEXT.OVL");
            sf_baseext_batch_7.sub_801480D0((uint8)args[1]);
            *result = 0;
            return 1;
        case 0x800175C8u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x0C01B060u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_800175C8();
            return 1;
        case 0x800177A8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x8C85000Cu)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_800177A8(args[0]);
            return 1;
        case 0x8001793Cu:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8001793C();
            return 1;
        case 0x80017DD4u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C048011u || r_u32(target + 8u) != 0x8C8462E8u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_80017DD4();
            return 1;
        case 0x80017E18u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426944u || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80017E18();
            return 1;
        case 0x8002AAB4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00041C03u || r_u32(target + 4u) != 0x00031080u || r_u32(target + 8u) != 0x00431021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8002AAB4(args[0]);
            return 1;
        case 0x8002DD98u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x00802821u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8002DD98((sint32)args[0]);
            return 1;
        case 0x800346D0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C038011u || r_u32(target + 8u) != 0x8C6369D4u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_800346D0(args[0]);
            return 1;
        case 0x8006ACECu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "SCUS_942.40");
            sub_8006ACEC(args[0]);
            *result = 0;
            return 1;
        case 0x8006C1A0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0xAFBF0014u)
                sf_callback_image_error(target, "SCUS_942.40");
            sub_8006C1A0(args[0]);
            *result = 0;
            return 1;
        case 0x8006C204u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "SCUS_942.40");
            sub_8006C204(args[0]);
            *result = 0;
            return 1;
        case 0x8006C2E4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0xAFBF0014u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8006C2E4(args[0]);
            return 1;
        case 0x8006D3C8u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00003021u || r_u32(target + 8u) != 0x8F840BA8u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8006D3C8();
            return 1;
        case 0x8008D8F0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x00802821u || r_u32(target + 4u) != 0x84A30002u || r_u32(target + 8u) != 0x3C048011u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8008D8F0(args[0]);
            return 1;
        case 0x80091230u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "SCUS_942.40");
            sub_80091230(args[0]);
            *result = 0;
            return 1;
        case 0x800C9714u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFBF0010u || r_u32(target + 8u) != 0x3C048013u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_800C9714();
            return 1;
        case 0x80026808u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C425D84u || r_u32(target + 8u) != 0x27BDFED8u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80026808(args[0]);
            return 1;
        case 0x80092834u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x27BDFFB0u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80092834();
            return 1;
        case 0x80147060u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB10024u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_19.sub_80147060(args[0]);
            return 1;
        case 0x80147EE4u:
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x24050018u || r_u32(target + 8u) != 0x3C048015u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_22.sub_80147EE4();
            return 1;
        case 0x80147F10u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C42699Cu || r_u32(target + 8u) != 0x27BDFFE8u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = (uint32)sf_cave_batch_23.sub_80147F10();
            return 1;
        case 0x80024C40u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80024C40((sint16)args[0], args[1]);
            return 1;
        case 0x80024CD8u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00042400u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80024CD8((sint16)args[0], args[1], args[2]);
            return 1;
        case 0x80024E84u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00048400u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80024E84((sint16)args[0]);
            return 1;
        case 0x80024F94u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFBF0020u || r_u32(target + 8u) != 0x24020030u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80024F94((sint16)args[0], args[1]);
            return 1;
        case 0x8006F854u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8006F854((sint16)args[0]);
            return 1;
        case 0x8005B4F4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB00020u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8005B4F4(args[0]);
            return 1;
        case 0x8005B640u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0xAFB00010u || r_u32(target + 8u) != 0x00808021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8005B640(args[0]);
            return 1;
        case 0x8005B718u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFBF0020u || r_u32(target + 8u) != 0x84860002u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8005B718(args[0]);
            return 1;
        case 0x8005B7B0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB10024u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8005B7B0(args[0]);
            return 1;
        case 0x8005BB74u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C4269DCu || r_u32(target + 8u) != 0x27BDFFE0u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8005BB74(args[0]);
            return 1;
        case 0x8006CD78u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x24020056u || r_u32(target + 8u) != 0x14A2002Du)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_8006CD78((sint16)args[0], (sint32)args[1]);
            return 1;
        case 0x80026608u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB20028u || r_u32(target + 8u) != 0x00009021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80026608((sint16)args[0]);
            return 1;
        case 0x8002CE64u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFBF0024u || r_u32(target + 8u) != 0xAFB00020u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8002CE64(args[0]);
            return 1;
        case 0x8004B87Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_8004B87C((sint16)args[0]);
            return 1;
        case 0x80050980u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB10024u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80050980(args[0]);
            return 1;
        case 0x80055ACCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            if (r_u32(target) != 0x27BDFFB8u || r_u32(target + 4u) != 0xAFB20038u || r_u32(target + 8u) != 0x00809021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = (uint32)sub_80055ACC(args[0]);
            return 1;
        case 0x80146EB0u:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x8C426B9Cu || r_u32(target + 8u) != 0x27BDFFE0u)
                sf_callback_image_error(target, "FULL.WHOUSE.OVL");
            *result = sf_whouse_batch_73.sub_80146EB0();
            return 1;
        case 0x800F3474u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB20020u || r_u32(target + 8u) != 0x00809021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3474((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F33A4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFD0u || r_u32(target + 4u) != 0xAFB40028u || r_u32(target + 8u) != 0x0004A400u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F33A4((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F3544u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFC8u || r_u32(target + 4u) != 0xAFB20020u || r_u32(target + 8u) != 0x00809021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3544((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F2FA4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F2FA4((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x800F39B4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F39B4((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F3A24u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x00042400u || r_u32(target + 8u) != 0x00042403u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3A24((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F36E4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0x30C600FFu || r_u32(target + 8u) != 0xAFB20018u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F36E4((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F3634u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB10014u || r_u32(target + 8u) != 0x00808821u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3634((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F3A94u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3A94((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x800F4684u:
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x93A40048u || r_u32(target + 8u) != 0xAFBF0010u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F4684((uint8)args[12]);
            return 1;
        case 0x800F46B4u:
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x93A40048u || r_u32(target + 8u) != 0xAFBF0010u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F46B4((uint8)args[12]);
            return 1;
        case 0x800F46E4u:
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x93A40048u || r_u32(target + 8u) != 0xAFBF0010u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F46E4((uint8)args[12]);
            return 1;
        case 0x800F4714u:
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x93A40048u || r_u32(target + 8u) != 0xAFBF0010u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F4714((uint8)args[12]);
            return 1;
        case 0x800F4744u:
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x93A40048u || r_u32(target + 8u) != 0xAFBF0010u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F4744((uint8)args[12]);
            return 1;
        case 0x800F3B54u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3B54((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F3BE4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB3001Cu || r_u32(target + 8u) != 0x00049C00u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3BE4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F3CA4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3CA4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F3D34u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFD8u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3D34((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F3DC4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3DC4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F3F74u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F3F74((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4034u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4034((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F40E4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F40E4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4194u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4194((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4244u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4244((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4304u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4304((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F43B4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F43B4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4464u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0x00801021u || r_u32(target + 8u) != 0x00A01821u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4464((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4544u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F4544((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F45E4u:
        {
            VagAtr attributes;
            if (argc < 13u)
                sf_callback_arity_error(target, 13u, argc);
            if (r_u32(target) != 0x27BDFFC0u || r_u32(target + 4u) != 0xAFB20030u || r_u32(target + 8u) != 0x00049400u)
                sf_callback_image_error(target, "SCUS_942.40");
            memcpy(&attributes, args + 3u, sizeof(attributes));
            *result = sub_800F45E4((sint16)args[0], (sint16)args[1], (sint16)args[2], attributes, (uint8)args[12]);
            return 1;
        }
        case 0x800F4A54u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE8u || r_u32(target + 4u) != 0x3C080393u || r_u32(target + 8u) != 0x00043400u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F4A54((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x800F3024u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            if (r_u32(target) != 0x27BDFF60u || r_u32(target + 4u) != 0x00803821u || r_u32(target + 8u) != 0x00A04021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F3024((sint16)args[0], (sint16)args[1], (uint8)args[2]);
            return 1;
        case 0x800F4774u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            if (r_u32(target) != 0x27BDFFE0u || r_u32(target + 4u) != 0xAFB20018u || r_u32(target + 8u) != 0x00809021u)
                sf_callback_image_error(target, "SCUS_942.40");
            *result = sub_800F4774((sint16)args[0], (sint16)args[1]);
            return 1;
        case 0x801484FCu:
            if (r_u32(target) != 0x3C028011u || r_u32(target + 4u) != 0x90426B24u || r_u32(target + 8u) != 0x00000000u)
                sf_callback_image_error(target, "FULL.CAVE.OVL");
            *result = sf_cave_batch_24.sub_801484FC();
            return 1;
        default:
            return 0;
    }
}
