#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sub_8014D7AC(sint32 a1);
sint32 sub_8014E0CC(sint32 phase);
sint32 sub_8014E1B8(uint8 a1, sint32 a2);
void sub_8014E748(uint32 record, sint32 x, sint32 y, sint32 z);
void sub_8014E804(uint32 record, sint32 x, sint32 y, sint32 z);
void sub_8014E8C0(uint32 record, sint32 span);
sint32 sub_8014EB54(uint32 record);
sint32 sub_8014EE38(uint32 record, sint32 kind);
void sub_8014EED8(uint32 entity);
void sub_8014F04C(uint32 entity, sint32 type);
void sub_8014F344(uint32 entity, sint32 type);
void sub_8014F400(uint32 entity);
void sub_8014F444(uint32 entity, sint32 type);
void sub_8014F5CC(uint32 entity, sint32 type);
void sub_8014F6D0(uint32 entity);
void sub_8014F818(uint32 entity, sint32 type);
void sub_8014FA84(uint32 entity, sint32 type);
sint32 sub_8014FD78(uint32 record, sint32 kind);
sint32 sub_80150148(uint32 record);
void sub_8015037C(uint32 entity, sint32 type);
void sub_8015050C(sint16 entity_index);
void sub_80150C64(uint32 entity, sint32 type);
uint32 sub_80150E9C(uint32 record, sint32 kind);
uint32 sub_80150FBC(void);
uint32 sub_80152D6C(void);
void sub_80152EEC(uint32 sectors_per_block, uint8 preload);
void sub_80153578(void);
sint32 sub_801537AC(void);
uint32 sub_8015389C(uint32 record, uint8 mode);
sint32 sub_801539A0(uint8 common);
sint32 sub_80153A50(uint32 record);
sint32 sub_80153D88(uint32 record, uint32 output);
void sub_8015421C(void);
sint32 sf_callbacks_page_7(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x8014D7ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014D7ACu) != 0x27BDFF08u || r_u32(0x8014D7B0u) != 0xAFB300ECu || r_u32(0x8014D7B4u) != 0x00809821u) sf_callback_image_error(target, "INIT.OVL");
        *result = (uint32)sub_8014D7AC((sint32)args[0]);
        return 1;
    case 0x8014E0CCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014E0CCu) != 0x27BDFFE8u || r_u32(0x8014E0D0u) != 0xAFB00010u || r_u32(0x8014E0D4u) != 0x00808021u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014E0CC((sint32)args[0]);
        return 1;
    case 0x8014E1B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014E1B8u) != 0x27BDFFA8u || r_u32(0x8014E1BCu) != 0xAFBE0050u || r_u32(0x8014E1C0u) != 0x00A0F021u) sf_callback_image_error(target, "INIT.OVL");
        *result = (uint32)sub_8014E1B8((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x8014E748u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        if (r_u32(0x8014E748u) != 0x8C820008u || r_u32(0x8014E74Cu) != 0x00000000u || r_u32(0x8014E750u) != 0x1040002Au) sf_callback_image_error(target, "INIT.MAIN.OVL");
        sub_8014E748((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x8014E804u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        if (r_u32(0x8014E804u) != 0x8C820008u || r_u32(0x8014E808u) != 0x00000000u || r_u32(0x8014E80Cu) != 0x1040002Au) sf_callback_image_error(target, "INIT.MAIN.OVL");
        sub_8014E804((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x8014E8C0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014E8C0u) != 0x27BDFFB0u || r_u32(0x8014E8C4u) != 0x00805821u || r_u32(0x8014E8C8u) != 0x8D630008u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        sub_8014E8C0((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014EB54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014EB54u) != 0x27BDFFE0u || r_u32(0x8014EB58u) != 0xAFB10014u || r_u32(0x8014EB5Cu) != 0x00808821u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_8014EB54((uint32)args[0]);
        return 1;
    case 0x8014EE38u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014EE38u) != 0x27BDFFE0u || r_u32(0x8014EE3Cu) != 0xAFB10014u || r_u32(0x8014EE40u) != 0x00808821u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_8014EE38((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8014EED8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014EED8u) != 0x00804021u || r_u32(0x8014EEDCu) != 0x3C058011u || r_u32(0x8014EEE0u) != 0x8CA55CCCu) sf_callback_image_error(target, "INIT.OVL");
        sub_8014EED8((uint32)args[0]); *result = 0;
        return 1;
    case 0x8014F04Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014F04Cu) != 0x27BDFFD8u || r_u32(0x8014F050u) != 0xAFB00018u || r_u32(0x8014F054u) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F04C((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014F344u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014F344u) != 0x27BDFFE0u || r_u32(0x8014F348u) != 0xAFB00010u || r_u32(0x8014F34Cu) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F344((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014F400u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014F400u) != 0x27BDFFE8u || r_u32(0x8014F404u) != 0xAFB00010u || r_u32(0x8014F408u) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F400((uint32)args[0]); *result = 0;
        return 1;
    case 0x8014F444u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014F444u) != 0x27BDFFE0u || r_u32(0x8014F448u) != 0xAFB00010u || r_u32(0x8014F44Cu) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F444((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014F5CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014F5CCu) != 0x27BDFFE0u || r_u32(0x8014F5D0u) != 0xAFB00010u || r_u32(0x8014F5D4u) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F5CC((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014F6D0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014F6D0u) != 0x27BDFFE0u || r_u32(0x8014F6D4u) != 0xAFB10014u || r_u32(0x8014F6D8u) != 0x00808821u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F6D0((uint32)args[0]); *result = 0;
        return 1;
    case 0x8014F818u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014F818u) != 0x27BDFFE0u || r_u32(0x8014F81Cu) != 0xAFB00010u || r_u32(0x8014F820u) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014F818((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014FA84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014FA84u) != 0x27BDFFE0u || r_u32(0x8014FA88u) != 0xAFB00010u || r_u32(0x8014FA8Cu) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8014FA84((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8014FD78u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014FD78u) != 0x27BDFFD8u || r_u32(0x8014FD7Cu) != 0xAFB00018u || r_u32(0x8014FD80u) != 0x00808021u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_8014FD78((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80150148u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80150148u) != 0x27BDFFE8u || r_u32(0x8015014Cu) != 0xAFB00010u || r_u32(0x80150150u) != 0x00808021u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_80150148((uint32)args[0]);
        return 1;
    case 0x8015037Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8015037Cu) != 0x27BDFFE0u || r_u32(0x80150380u) != 0xAFB00010u || r_u32(0x80150384u) != 0x00808021u) sf_callback_image_error(target, "INIT.OVL");
        sub_8015037C((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8015050Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8015050Cu) != 0x27BDFFA0u || r_u32(0x80150510u) != 0x00042400u || r_u32(0x80150514u) != 0x00042403u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        sub_8015050C((sint16)args[0]); *result = 0;
        return 1;
    case 0x80150C64u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x80150C64u) != 0x27BDFFD8u || r_u32(0x80150C68u) != 0xAFB1001Cu || r_u32(0x80150C6Cu) != 0x00808821u) sf_callback_image_error(target, "INIT.OVL");
        sub_80150C64((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x80150E9Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x80150E9Cu) != 0x27BDFFE0u || r_u32(0x80150EA0u) != 0xAFB10014u || r_u32(0x80150EA4u) != 0x00808821u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_80150E9C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80150FBCu:
        if (r_u32(0x80150FBCu) != 0x27BDFFE8u || r_u32(0x80150FC0u) != 0xAFB00010u || r_u32(0x80150FC4u) != 0x3C108013u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_80150FBC();
        return 1;
    case 0x80152D6Cu:
        if (r_u32(0x80152D6Cu) != 0x27BDFF78u || r_u32(0x80152D70u) != 0xAFBF0084u || r_u32(0x80152D74u) != 0xAFBE0080u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_80152D6C();
        return 1;
    case 0x80152EECu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x80152EECu) != 0x27BDFF20u || r_u32(0x80152EF0u) != 0xAFB000B8u || r_u32(0x80152EF4u) != 0x3C108013u) sf_callback_image_error(target, "INIT.DEP.OVL");
        sub_80152EEC((uint32)args[0], (uint8)args[1]); *result = 0;
        return 1;
    case 0x80153578u:
        if (r_u32(0x80153578u) != 0x27BDFFC0u || r_u32(0x8015357Cu) != 0xAFB30034u || r_u32(0x80153580u) != 0x27B30020u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        sub_80153578(); *result = 0;
        return 1;
    case 0x801537ACu:
        if (r_u32(0x801537ACu) != 0x27BDFFD8u || r_u32(0x801537B0u) != 0xAFBF0020u || r_u32(0x801537B4u) != 0x0C00D296u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_801537AC();
        return 1;
    case 0x8015389Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8015389Cu) != 0x27BDFFD8u || r_u32(0x801538A0u) != 0xAFB00018u || r_u32(0x801538A4u) != 0x00808021u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_8015389C((uint32)args[0], (uint8)args[1]);
        return 1;
    case 0x801539A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x801539A0u) != 0x27BDFFE8u || r_u32(0x801539A4u) != 0x308400FFu || r_u32(0x801539A8u) != 0x10800007u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_801539A0((uint8)args[0]);
        return 1;
    case 0x80153A50u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80153A50u) != 0x27BDFF80u || r_u32(0x80153A54u) != 0xAFBE0078u || r_u32(0x80153A58u) != 0x0080F021u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_80153A50((uint32)args[0]);
        return 1;
    case 0x80153D88u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x80153D88u) != 0x27BDFF88u || r_u32(0x80153D8Cu) != 0xAFB3006Cu || r_u32(0x80153D90u) != 0x00809821u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_80153D88((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8015421Cu:
        if (r_u32(0x8015421Cu) != 0x27BDFFB8u || r_u32(0x80154220u) != 0x3C048015u || r_u32(0x80154224u) != 0x2484C4F4u) sf_callback_image_error(target, "INIT.DEP.OVL");
        sub_8015421C(); *result = 0;
        return 1;
    default: return 0;
    }
}
