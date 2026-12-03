#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
void sub_80049DCC(void);
void sub_80049E1C(void);
sint32 sub_80049FDC(void);
sint32 sub_8004A0B4(void);
sint32 sub_8004A18C(sint32 a1, uint32 a2, sint32 a3);
sint32 sub_8004A240(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
sint32 sub_8004A55C(sint32 a1, sint32 a2);
sint32 sub_8004AE84(sint32 a1);
uint32 sub_8004B20C(sint32 a1, uint32 a2);
sint32 sub_8004B57C(sint16 a1);
sint32 sub_8004B7C4(sint16 a1);
sint32 sub_8004BAA8(sint16 identity, sint32 event);
void sub_8004BBB0(void);
sint32 sub_8004BE10(sint32 a1);
uint32 sub_8004BE50(sint32 a1);
BOOL sub_8004BEDC(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_8004C0E8(sint32 a1, sint32 a2);
sint32 sub_8004C354(uint32 a1);
sint32 sub_8004C38C(uint32 a1, uint32 a2);
sint32 sub_8004C414(uint32 first, uint32 second, uint32 extent);
void sub_8004C5C8(sint32 a1, sint32 a2, sint32 a3);
void sub_8004C5DC(uint32 first, uint32 second);
sint32 sub_8004C5F0(sint32 a1, uint32 a2);
sint32 sub_8004C654(sint32 A0, sint32 a2);
sint32 sub_8004C70C(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_8004C758(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_8004C7B0(sint32 a1, sint32 a2);
sint32 sub_8004CD24(sint32 a1, sint32 a2);
sint32 sub_8004D044(void);
sint32 sub_8004D0CC(void);
void sub_8004D114(uint32 unused, sint32 value);
uint32 sub_8004D134(uint32 entity, uint32 output);
uint32 sub_8004D278(uint32 position);
sint32 sub_8004D5C4(void);
uint32 sub_8004E1F0(sint32 a1, uint32 a2);
sint32 sub_8004EC5C(sint32 a1, sint32 a2, uint32 a3, sint32 a4);
sint32 sub_8004F048(sint32 a1, sint32 a2, uint32 a3, sint32 a4);
uint32 sub_8004F378(sint32 unused, uint32 position, sint32 kind, sint32 mode, sint32 identity, sint32 magnitude, sint32 spread);
sint32 sub_8004F6DC(sint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9);
uint32 sub_8004FCB4(sint32 identity);
uint32 sub_8004FD20(sint16 identity, uint32 position, sint32 magnitude, sint32 mode);
sint32 sub_80050078(sint16 identity);
sint32 sub_800501F8(sint16 identity);
uint32 sub_80050258(sint16 identity, uint32 position, sint32 size);
uint32 sub_800504CC(sint16 identity);
uint32 sub_80050584(sint16 identity, uint32 position);
sint32 sub_80050D1C(sint32 unused, uint32 point, sint32 direction, sint32 colour);
sint32 sub_800511A0(sint32 a1);
uint32 sub_8005123C(uint32 position, sint32 size, sint32 mode);
sint32 sub_80051530(sint32 a1, uint32 a2, sint32 a3, sint32 a4);
sint32 sub_80051878(sint32 a1, sint32 a2, uint32 a3);
uint32 sub_80051E08(uint32 packet, sint32 x0, sint32 y0, sint32 x1, sint32 y1, sint32 x2, sint32 y2);
uint32 sub_800520B0(uint32 packet, uint32 start, uint32 delta, uint32 end, sint32 kind, uint32 textured);
sint32 sub_80052448(sint32 value);
sint32 sub_80052480(sint32 a1, sint32 a2, uint32 a3, uint32 a4, uint32 fallbackvector);
sint32 sub_80052EF8(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sub_800536C0(uint32 effect);
uint32 sub_800540DC(uint32 effect);
uint32 sub_800546F0(uint32 effect);
void sub_800549DC(uint32 effect);
sint32 sub_80054FBC(sint32 a1, sint32 a2);
void sub_80055298(sint32 a1);
sint32 sub_80055530(sint32 a1);
sint32 sub_8005554C(sint32 a1);
sint32 sub_800558C0(sint32 a1);
uint32 sub_80055D14(uint32 a1);
sint32 sub_80055D90(void);
sint32 sub_80055F5C(void);
sint32 sub_80055F60(uint32 entry_flag);
sint32 sub_80056548(void);
sint32 sub_80056588(void);
uint32 sub_80056698(sint32 entity);
sint32 sub_80056740(sint32 a1, sint32 a2);
sint32 sub_80056994(sint32 a1);
uint32 sub_80056F8C(sint32 identity);
sint32 sub_80057BB4(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_80057DD4(sint8 a1, sint32 a2);
void sub_80057EF0(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_80057FEC(uint32 a1);
sint32 sub_8005805C(sint32 a1);
sint32 sub_8005898C(sint32 a1);
uint32 sub_80058BC0(sint32 a1);
sint32 sub_80058E58(sint32 a1);
sint32 sub_80058FC0(sint32 a1);
sint32 sub_80059108(sint32 a1);
uint32 sub_80059488(uint32 graph, sint32 node, sint32 excluded);
sint32 sub_80059574(sint32 a1, sint32 a2);
sint32 sub_80059CF4(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80059EC0(sint32 a1, sint32 a2);
sint32 sub_80059F4C(uint32 a1);
sint32 sub_80059FCC(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_8005A17C(void);
sint32 sub_8005A2B0(sint32 a1);
uint32 sub_8005A688(void);
sint32 sub_8005A694(sint32 a1);
sint32 sub_8005ABC0(void);
sint32 sub_8005AD04(sint32 a1, sint32 a2);
sint32 sub_8005AE20(sint32 a1);
sint32 sub_8005B1FC(sint32 object);
sint32 sub_8005B3A4(uint32 table, uint32 object);
sint32 sub_8005B438(uint32 unused, uint32 context, uint32 point, uint32 output);
sint32 sub_8005B484(sint32 object);
sint32 sub_8005B4BC(sint32 object);
uint32 sub_8005BEB4(uint32 entity);
uint32 sub_8005C09C(uint32 entity);
uint32 sub_8005C2AC(uint32 entity);
uint32 sub_8005C470(uint32 entity);
uint32 sub_8005C55C(uint32 entity);
uint32 sub_8005C728(uint32 entity);
uint32 sub_8005C96C(uint32 owner, sint32 index);
sint32 sub_8005C9E4(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_8005D088(sint32 a1);
sint32 sub_8005D5B0(sint32 a1);
uint32 sub_8005DC08(uint32 entity, uint32 direction);
sint32 sub_8005DE18(uint32 entity);
sint32 sub_8005EC90(uint32 source);
sint32 sub_8005EE00(void);
sint32 sub_8005EEA4(sint32 a1);
sint32 sub_8005F090(void);
sint32 sub_8005F204(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_8005F58C(sint32 a1);
sint32 sub_8005F834(void);
uint32 sub_8005FBCC(uint32 actor);
uint32 sub_8005FC80(uint32 index);
void sub_8005FCC8(void);
sint32 sub_8005FCD0(sint32 a1);
sint32 sub_8005FD04(sint32 a1);
uint32 sub_80060334(void);
sint32 sub_80060500(sint32 a1);
sint32 sub_8006075C(sint32 a1);
sint32 sub_8006090C(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80061410(sint32 a1);
sint32 sub_80061874(uint32 record);
sint32 sub_80061F78(sint32 a1, sint32 a2);
sint32 sub_80062220(sint32 a1);
void sub_800628C8(uint32 a1);
sint32 sub_80062918(sint32 a1);
sint32 sub_80062BC0(sint32 a1);
sint32 sub_800630C0(sint32 a1, sint32 a2);
sint32 sub_800638E4(void);
sint32 sub_80063A6C(sint32 a1, sint32 a2);
sint32 sub_80063B10(sint32 a1);
sint32 sub_80063B5C(void);
sint32 sub_800654F4(uint32 object, uint32 slot);
sint32 sub_800658F4(uint32 a1);
sint32 sub_8006590C(sint32 actor);
sint32 sub_80065978(uint32 object);
sint32 sub_800659B8(sint32 a1);
uint32 sub_80065FA0(sint32 identity);
uint32 sub_80066848(sint16 identity);
sint32 sub_80066D74(sint32 a1);
uint32 sub_80066F40(uint32 value);
uint32 sub_80066F50(uint32 value);
uint32 sub_80066F60(uint32 value);
uint32 sub_80066F70(uint32 value);
uint32 sub_80066F80(uint32 value);
uint32 sub_800671AC(void);
uint32 sub_8006725C(uint32 node, sint32 predecessor);
void sub_80067294(void);
sint32 sub_80067448(uint32 a1, sint32 a2, uint32 a3);
sint32 sub_800674E4(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_800677E4(sint32 object, uint32 point, sint32 parameter);
void sub_8006784C(sint32 source, uint32 actor, sint32 effect, uint32 position, uint32 direction);
uint32 sub_800686E4(uint32 value);
uint32 sub_800686F4(uint32 value);
uint32 sub_80068704(void);
void sub_80068770(sint16 victim, sint16 source, sint16 effect, sint32 damage, sint32 impact, uint32 enabled, uint32 position, uint32 direction);
sint32 sub_80069224(sint16 victim);
sint32 sub_80069980(sint16 a1);
void sub_80069A40(sint32 a1, uint32 a2, sint32 a3, uint32 a4, sint32 a9);
sint32 sub_80069BF8(sint16 a1, sint32 a2, sint32 a3);
sint32 sub_80069CB0(sint16 source, sint16 context, sint16 victim, sint16 damage, uint16 effect);
sint32 sub_8006A4B8(sint16 owner, uint32 input, sint32 damage, sint32 inner_radius, sint32 outer_radius, sint32 reason, sint8 include_owner);
uint32 sub_8006AAF0(sint32 identity, uint32 position, uint8 enabled);
sint32 sub_8006AF74(uint32 a1);
sint32 sub_8006AFD0(void);
void sub_8006AFD8(void);
void sub_8006B2D4(sint32 a1, sint32 a2);
void sub_8006B618(void);
sint32 sub_8006B824(sint32 a1, uint32 a2);
sint32 sub_8006B854(sint32 a1);
sint32 sub_8006B868(void);
sint32 sub_8006B90C(sint32 a1, uint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 sub_8006BC98(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
sint32 sub_8006BE10(sint32 a1, sint32 a2);
sint32 sub_8006BF1C(void);
void sub_8006BFF0(sint32 mode, uint32 channel, sint32 entity, sint32 left, sint16 right);
uint32 sub_8006C0BC(sint32 mode, uint32 channel, sint32 entity, uint32 left_output, uint32 right_output);
sint32 sub_8006C0E8(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_8006C12C(uint8 enabled);
sint32 sub_8006C180(void);
sint32 sub_8006C328(sint32 a1);
sint32 sub_8006C440(void);
sint32 sub_8006C5F0(void);
sint32 sub_8006C620(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_8006C7CC(void);
sint32 sub_8006C824(void);
sint32 sub_8006C874(uint32 entity_index);
uint32 sub_8006C9A0(uint32 expected_type, uint32 entity_index);
uint32 sub_8006C9D4(sint32 mode, sint32 entity_index);
sint32 sub_8006CA74(sint32 request, sint32 entity);
sint32 sub_8006CB54(uint32 data);
sint32 sub_8006CB74(uint32 data, sint32 parameter);
sint32 sub_8006CE48(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_8006CF48(uint8 enabled);
sint32 sub_8006CF68(sint32 a1);
sint32 sub_8006CFBC(sint32 a1);
void sub_8006D37C(void);
sint32 sub_8006D388(void);
sint32 sub_8006D408(sint32 a1);
sint32 sub_8006D610(sint32 a1);
uint32 sub_8006D6E0(uint32 first, uint32 second);
sint32 sub_8006D708(sint32 a1);
void sub_8006DA20(sint32 a1, sint32 a2);
sint32 sub_8006DAE0(sint32 a1);
sint32 sub_8006DDEC(sint32 a1, uint32 a2);
sint32 sub_8006E064(void);
sint32 sub_8006E084(sint32 a1, uint32 a2);
sint32 sub_8006E0B8(sint32 a1, uint32 a2);
sint32 sf_callbacks_page_2(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x80049DCCu:
        sub_80049DCC(); *result = 0;
        return 1;
    case 0x80049E1Cu:
        sub_80049E1C(); *result = 0;
        return 1;
    case 0x80049FDCu:
        *result = (uint32)sub_80049FDC();
        return 1;
    case 0x8004A0B4u:
        *result = (uint32)sub_8004A0B4();
        return 1;
    case 0x8004A18Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8004A18C((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8004A240u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8004A240((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x8004A55Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004A55C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8004AE84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004AE84((sint32)args[0]);
        return 1;
    case 0x8004B20Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004B20C((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8004B57Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004B57C((sint16)args[0]);
        return 1;
    case 0x8004B7C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004B7C4((sint16)args[0]);
        return 1;
    case 0x8004BAA8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004BAA8((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x8004BBB0u:
        sub_8004BBB0(); *result = 0;
        return 1;
    case 0x8004BE10u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004BE10((sint32)args[0]);
        return 1;
    case 0x8004BE50u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004BE50((sint32)args[0]);
        return 1;
    case 0x8004BEDCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8004BEDC((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8004C0E8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004C0E8((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8004C354u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004C354((uint32)args[0]);
        return 1;
    case 0x8004C38Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004C38C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8004C414u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8004C414((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8004C5C8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_8004C5C8((sint32)args[0], (sint32)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x8004C5DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8004C5DC((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x8004C5F0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004C5F0((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8004C654u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004C654((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8004C70Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8004C70C((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8004C758u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8004C758((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8004C7B0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004C7B0((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8004CD24u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004CD24((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8004D044u:
        *result = (uint32)sub_8004D044();
        return 1;
    case 0x8004D0CCu:
        *result = (uint32)sub_8004D0CC();
        return 1;
    case 0x8004D114u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8004D114((uint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8004D134u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004D134((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8004D278u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004D278((uint32)args[0]);
        return 1;
    case 0x8004D5C4u:
        *result = (uint32)sub_8004D5C4();
        return 1;
    case 0x8004E1F0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004E1F0((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8004EC5Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8004EC5C((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8004F048u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8004F048((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8004F378u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_8004F378((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6]);
        return 1;
    case 0x8004F6DCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_8004F6DC((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x8004FCB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004FCB4((sint32)args[0]);
        return 1;
    case 0x8004FD20u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8004FD20((sint16)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80050078u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80050078((sint16)args[0]);
        return 1;
    case 0x800501F8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800501F8((sint16)args[0]);
        return 1;
    case 0x80050258u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80050258((sint16)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800504CCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800504CC((sint16)args[0]);
        return 1;
    case 0x80050584u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80050584((sint16)args[0], (uint32)args[1]);
        return 1;
    case 0x80050D1Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80050D1C((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800511A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800511A0((sint32)args[0]);
        return 1;
    case 0x8005123Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8005123C((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80051530u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80051530((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80051878u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80051878((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80051E08u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_80051E08((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6]);
        return 1;
    case 0x800520B0u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800520B0((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (sint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80052448u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80052448((sint32)args[0]);
        return 1;
    case 0x80052480u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80052480((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80052EF8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80052EF8((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800536C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800536C0((uint32)args[0]);
        return 1;
    case 0x800540DCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800540DC((uint32)args[0]);
        return 1;
    case 0x800546F0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800546F0((uint32)args[0]);
        return 1;
    case 0x800549DCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800549DC((uint32)args[0]); *result = 0;
        return 1;
    case 0x80054FBCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80054FBC((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80055298u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80055298((sint32)args[0]); *result = 0;
        return 1;
    case 0x80055530u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80055530((sint32)args[0]);
        return 1;
    case 0x8005554Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005554C((sint32)args[0]);
        return 1;
    case 0x800558C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800558C0((sint32)args[0]);
        return 1;
    case 0x80055D14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80055D14((uint32)args[0]);
        return 1;
    case 0x80055D90u:
        *result = (uint32)sub_80055D90();
        return 1;
    case 0x80055F5Cu:
        *result = (uint32)sub_80055F5C();
        return 1;
    case 0x80055F60u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80055F60((uint32)args[0]);
        return 1;
    case 0x80056548u:
        *result = (uint32)sub_80056548();
        return 1;
    case 0x80056588u:
        *result = (uint32)sub_80056588();
        return 1;
    case 0x80056698u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80056698((sint32)args[0]);
        return 1;
    case 0x80056740u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80056740((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80056994u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80056994((sint32)args[0]);
        return 1;
    case 0x80056F8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80056F8C((sint32)args[0]);
        return 1;
    case 0x80057BB4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80057BB4((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80057DD4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80057DD4((sint8)args[0], (sint32)args[1]);
        return 1;
    case 0x80057EF0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_80057EF0((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x80057FECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80057FEC((uint32)args[0]);
        return 1;
    case 0x8005805Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005805C((sint32)args[0]);
        return 1;
    case 0x8005898Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005898C((sint32)args[0]);
        return 1;
    case 0x80058BC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80058BC0((sint32)args[0]);
        return 1;
    case 0x80058E58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80058E58((sint32)args[0]);
        return 1;
    case 0x80058FC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80058FC0((sint32)args[0]);
        return 1;
    case 0x80059108u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80059108((sint32)args[0]);
        return 1;
    case 0x80059488u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80059488((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80059574u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80059574((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80059CF4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80059CF4((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80059EC0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80059EC0((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80059F4Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80059F4C((uint32)args[0]);
        return 1;
    case 0x80059FCCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80059FCC((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8005A17Cu:
        *result = (uint32)sub_8005A17C();
        return 1;
    case 0x8005A2B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005A2B0((sint32)args[0]);
        return 1;
    case 0x8005A688u:
        *result = (uint32)sub_8005A688();
        return 1;
    case 0x8005A694u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005A694((sint32)args[0]);
        return 1;
    case 0x8005ABC0u:
        *result = (uint32)sub_8005ABC0();
        return 1;
    case 0x8005AD04u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8005AD04((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8005AE20u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005AE20((sint32)args[0]);
        return 1;
    case 0x8005B1FCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005B1FC((sint32)args[0]);
        return 1;
    case 0x8005B3A4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8005B3A4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8005B438u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8005B438((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8005B484u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005B484((sint32)args[0]);
        return 1;
    case 0x8005B4BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005B4BC((sint32)args[0]);
        return 1;
    case 0x8005BEB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005BEB4((uint32)args[0]);
        return 1;
    case 0x8005C09Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005C09C((uint32)args[0]);
        return 1;
    case 0x8005C2ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005C2AC((uint32)args[0]);
        return 1;
    case 0x8005C470u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005C470((uint32)args[0]);
        return 1;
    case 0x8005C55Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005C55C((uint32)args[0]);
        return 1;
    case 0x8005C728u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005C728((uint32)args[0]);
        return 1;
    case 0x8005C96Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8005C96C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8005C9E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8005C9E4((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8005D088u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005D088((sint32)args[0]);
        return 1;
    case 0x8005D5B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005D5B0((sint32)args[0]);
        return 1;
    case 0x8005DC08u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8005DC08((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8005DE18u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005DE18((uint32)args[0]);
        return 1;
    case 0x8005EC90u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005EC90((uint32)args[0]);
        return 1;
    case 0x8005EE00u:
        *result = (uint32)sub_8005EE00();
        return 1;
    case 0x8005EEA4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005EEA4((sint32)args[0]);
        return 1;
    case 0x8005F090u:
        *result = (uint32)sub_8005F090();
        return 1;
    case 0x8005F204u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8005F204((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8005F58Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005F58C((sint32)args[0]);
        return 1;
    case 0x8005F834u:
        *result = (uint32)sub_8005F834();
        return 1;
    case 0x8005FBCCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005FBCC((uint32)args[0]);
        return 1;
    case 0x8005FC80u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005FC80((uint32)args[0]);
        return 1;
    case 0x8005FCC8u:
        sub_8005FCC8(); *result = 0;
        return 1;
    case 0x8005FCD0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005FCD0((sint32)args[0]);
        return 1;
    case 0x8005FD04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8005FD04((sint32)args[0]);
        return 1;
    case 0x80060334u:
        *result = (uint32)sub_80060334();
        return 1;
    case 0x80060500u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80060500((sint32)args[0]);
        return 1;
    case 0x8006075Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006075C((sint32)args[0]);
        return 1;
    case 0x8006090Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006090C((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80061410u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80061410((sint32)args[0]);
        return 1;
    case 0x80061874u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80061874((uint32)args[0]);
        return 1;
    case 0x80061F78u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80061F78((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80062220u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80062220((sint32)args[0]);
        return 1;
    case 0x800628C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800628C8((uint32)args[0]); *result = 0;
        return 1;
    case 0x80062918u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80062918((sint32)args[0]);
        return 1;
    case 0x80062BC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80062BC0((sint32)args[0]);
        return 1;
    case 0x800630C0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800630C0((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800638E4u:
        *result = (uint32)sub_800638E4();
        return 1;
    case 0x80063A6Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80063A6C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80063B10u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80063B10((sint32)args[0]);
        return 1;
    case 0x80063B5Cu:
        *result = (uint32)sub_80063B5C();
        return 1;
    case 0x800654F4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800654F4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800658F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800658F4((uint32)args[0]);
        return 1;
    case 0x8006590Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006590C((sint32)args[0]);
        return 1;
    case 0x80065978u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80065978((uint32)args[0]);
        return 1;
    case 0x800659B8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800659B8((sint32)args[0]);
        return 1;
    case 0x80065FA0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80065FA0((sint32)args[0]);
        return 1;
    case 0x80066848u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80066848((sint16)args[0]);
        return 1;
    case 0x80066B08u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = sub_80066B08((sint16)args[0], (sint16)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80066D74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80066D74((sint32)args[0]);
        return 1;
    case 0x80066F40u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80066F40(args[0]);
        return 1;
    case 0x80066F50u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80066F50(args[0]);
        return 1;
    case 0x80066F60u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80066F60(args[0]);
        return 1;
    case 0x80066F70u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80066F70(args[0]);
        return 1;
    case 0x80066F80u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80066F80(args[0]);
        return 1;
    case 0x800671ACu:
        *result = (uint32)sub_800671AC();
        return 1;
    case 0x8006725Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006725C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80067294u:
        sub_80067294(); *result = 0;
        return 1;
    case 0x80067448u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80067448((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800674E4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800674E4((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800677E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800677E4((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006784Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_8006784C((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4]); *result = 0;
        return 1;
    case 0x800686E4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800686E4((uint32)args[0]);
        return 1;
    case 0x800686F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800686F4((uint32)args[0]);
        return 1;
    case 0x80068704u:
        *result = (uint32)sub_80068704();
        return 1;
    case 0x80068770u:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        sub_80068770((sint16)args[0], (sint16)args[1], (sint16)args[2], (sint32)args[3], (sint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7]); *result = 0;
        return 1;
    case 0x80069224u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80069224((sint16)args[0]);
        return 1;
    case 0x80069980u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80069980((sint16)args[0]);
        return 1;
    case 0x80069A40u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_80069A40((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3], (sint32)args[4]); *result = 0;
        return 1;
    case 0x80069BF8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80069BF8((sint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80069CB0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80069CB0((sint16)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (uint16)args[4]);
        return 1;
    case 0x8006A330u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = sub_8006A330(args[0], args[1], args[2]);
        return 1;
    case 0x8006A4B8u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_8006A4B8((sint16)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint8)args[6]);
        return 1;
    case 0x8006AAF0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006AAF0((sint32)args[0], (uint32)args[1], (uint8)args[2]);
        return 1;
    case 0x8006AF74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006AF74((uint32)args[0]);
        return 1;
    case 0x8006AFD0u:
        *result = (uint32)sub_8006AFD0();
        return 1;
    case 0x8006AFD8u:
        sub_8006AFD8(); *result = 0;
        return 1;
    case 0x8006B2D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8006B2D4((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8006B618u:
        sub_8006B618(); *result = 0;
        return 1;
    case 0x8006B824u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006B824((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006B854u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006B854((sint32)args[0]);
        return 1;
    case 0x8006B868u:
        *result = (uint32)sub_8006B868();
        return 1;
    case 0x8006B90Cu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8006B90C((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x8006BC98u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8006BC98((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8006BE10u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006BE10((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006BF1Cu:
        *result = (uint32)sub_8006BF1C();
        return 1;
    case 0x8006BFF0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_8006BFF0((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x8006C0BCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_8006C0BC((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x8006C0E8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8006C0E8((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8006C12Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006C12C((unsigned __int8)args[0]);
        return 1;
    case 0x8006C180u:
        *result = (uint32)sub_8006C180();
        return 1;
    case 0x8006C280u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8006C280(args[0]);
        return 1;
    case 0x8006C328u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006C328((sint32)args[0]);
        return 1;
    case 0x8006C440u:
        *result = (uint32)sub_8006C440();
        return 1;
    case 0x8006C5F0u:
        *result = (uint32)sub_8006C5F0();
        return 1;
    case 0x8006C620u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006C620((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006C7CCu:
        *result = (uint32)sub_8006C7CC();
        return 1;
    case 0x8006C824u:
        *result = (uint32)sub_8006C824();
        return 1;
    case 0x8006C874u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = sub_8006C874(args[1]);
        return 1;
    case 0x8006C9A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = sub_8006C9A0(args[1], args[2]);
        return 1;
    case 0x8006C9D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006C9D4((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006CA74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006CA74((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006CB54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006CB54((uint32)args[0]);
        return 1;
    case 0x8006CB74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006CB74((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006CE48u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8006CE48((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x8006CF48u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006CF48((unsigned __int8)args[0]);
        return 1;
    case 0x8006CF68u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006CF68((sint32)args[0]);
        return 1;
    case 0x8006CFBCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006CFBC((sint32)args[0]);
        return 1;
    case 0x8006D37Cu:
        sub_8006D37C(); *result = 0;
        return 1;
    case 0x8006D388u:
        *result = (uint32)sub_8006D388();
        return 1;
    case 0x8006D408u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006D408((sint32)args[0]);
        return 1;
    case 0x8006D610u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006D610((sint32)args[0]);
        return 1;
    case 0x8006D6E0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006D6E0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006D708u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006D708((sint32)args[0]);
        return 1;
    case 0x8006DA20u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8006DA20((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x8006DAE0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006DAE0((sint32)args[0]);
        return 1;
    case 0x8006DDECu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006DDEC((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006E064u:
        *result = (uint32)sub_8006E064();
        return 1;
    case 0x8006E084u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E084((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006E0B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E0B8((sint32)args[0], (uint32)args[1]);
        return 1;
    default: return 0;
    }
}
