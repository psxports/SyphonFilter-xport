#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sub_8002A404(uint32 object);
sint32 sub_8002A528(sint16 a1, sint16 a2);
uint32 sub_8002A634(sint16 object_index, sint16 expected_type);
uint32 sub_8002A784(sint16 original, sint16 kind);
void sub_8002AB34(uint32 event_address);
void sub_8002B820(uint32 event_address);
void sub_8002AD54(uint32 event_address);
uint32 sub_8002AF78(sint32 entity);
sint32 sub_8002AFB4(sint32 entity);
void sub_8002AFF0(uint32 event_address);
uint32 sub_8002B2C0(uint32 event_address);
void sub_8002B38C(uint32 event_address);
sint32 sub_8002BA08(uint32 entity, sint32 mode);
sint32 sub_8002BDC0(sint32 a1);
uint32 sub_8002BF74(uint32 actor, sint32 kind);
uint32 sub_8002C2E8(uint32 actor, uint32 source, uint8 enabled);
uint32 sub_8002C378(uint32 actor);
void sub_8002C3E8(sint32 a1);
uint32 sub_8002D224(sint32 entity);
uint32 sub_8002D2C8(uint32 callback);
uint32 sub_8002D2D8(uint32 callback);
uint32 sub_8002D2E8(uint32 callback);
uint32 sub_8002D2F8(uint32 entity_index, sint32 expected_type);
uint32 sub_8002D56C(uint32 callback);
uint32 sub_8002D57C(uint32 callback);
void sub_8002D58C(uint32 event);
uint32 sub_8002E13C(uint32 entity);
uint32 sub_8002E230(uint32 entity);
uint32 sub_8002E344(uint32 object);
uint32 sub_8002E390(uint32 entity, uint32 value);
uint32 sub_8002E55C(uint32 entity, sint16 type);
void sub_8002E6F4(uint32 entity, sint16 type, sint32 source);
sint32 sub_8002EAF8(uint32 entity);
void sub_8002EB38(uint32 event_address);
sint32 sub_8002F568(void);
sint32 sub_8002F598(void);
uint32 sub_8002F5D8(sint32 mode);
sint32 sub_8002F804(void);
sint32 sub_8002FA48(uint8 mode);
sint32 sub_8002FB1C(void);
uint32 sub_8002FC18(void);
uint32 sub_8002FC5C(sint32 *output);
uint32 sub_8002FD18(sint32 phase);
uint32 sub_8002FF6C(sint32 actor);
sint32 sub_80030574(void);
uint32 sub_80030684(void);
sint32 sub_80030CB8(void);
sint32 sub_80030CC0(void);
uint32 sub_80030CC8(uint32 object);
sint32 sub_80030DA8(uint32 actor);
sint32 sub_80030EEC(uint32 actor);
uint32 sub_80030FA4(uint32 actor);
uint32 sub_8003129C(uint32 actor);
sint32 sub_80031488(uint32 actor);
uint32 sub_80031918(uint32 control);
uint32 sub_8003194C(sint32 a1);
sint32 sub_80031D00(sint32 a1);
sint32 sub_80031E7C(void);
sint32 sub_80031F2C(uint32 actor, sint32 target_index, uint8 mode);
sint32 sub_80032340(uint32 actor);
uint32 sub_80032730(void);
sint32 sub_80032784(uint32 actor, uint32 control, sint32 kind, uint8 initial);
uint32 sub_800329A4(uint32 object);
sint32 sub_800329E8(void);
sint32 sub_80032A1C(sint16 identity, sint32 mode);
sint32 sub_80032BA8(sint16 a1, sint32 a2);
sint32 sub_80032C24(sint16 identity);
sint32 sub_80033090(sint16 identity, sint32 event);
uint32 sub_8003320C(uint32 actor, sint32 mode);
sint32 sub_8003352C(sint32 a1, uint8 a2);
sint32 sub_800340AC(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_80034450(sint32 a1, uint32 a2, uint32 a3, sint32 a4, sint32 a9, uint32 a10);
sint32 sub_80034734(sint32 a1);
sint32 sub_8003477C(void);
uint32 sub_80034810(void);
sint32 sub_80034870(void);
sint32 sub_800348D0(void);
uint32 sub_80034964(void);
sint32 sub_800349F8(void);
uint32 sub_80034A58(void);
sint32 sub_80034C28(void);
sint32 sub_80034C30(sint32 entity_index);
sint32 sub_8003545C(sint32 mode);
sint32 sub_800354D8(void);
void sub_800354FC(void);
void sub_8003550C(uint32 value, sint8 flag);
sint32 sub_80035524(void);
void sub_8003558C(sint8 value);
sint32 sub_8003559C(uint32 actor);
sint32 sub_80035638(uint32 actor);
sint32 sub_8003566C(uint32 actor);
sint32 sub_800356CC(uint32 actor);
sint32 sub_800357CC(uint32 state, uint32 pad);
sint32 sub_800358DC(uint32 a1, sint8 a2, uint32 a3);
sint32 sub_80035B24(uint32 state);
uint32 sub_80035C04(uint32 a1);
sint32 sub_80035D58(uint32 a1);
void sub_80035F44(uint32 state);
sint32 sub_80035F4C(uint32 source, uint32 direction, uint8 mode);
sint32 sub_800362C4(uint32 a1);
sint32 sub_80036A1C(sint32 a1);
sint32 sub_80038098(uint32 a1);
void sub_800382B0(uint32 a1);
void sub_80038AB4(uint32 state, uint32 pad);
uint32 sub_80038E1C(uint32 a1);
sint32 sub_80039410(uint32 state);
void sub_80039708(sint8 a1);
sint32 sub_80039718(uint32 archive, uint32 name, uint32 output);
sint32 sub_80039778(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_800398A8(uint32 state, sint16 x, sint16 y);
sint32 sub_80039920(uint32 owner, uint32 group);
sint32 sub_800399AC(uint32 owner, uint32 group);
sint32 sub_80039B44(uint32 a1, sint32 a2, sint32 a3, sint16 a4);
uint32 sub_80039CF4(sint32 a1);
sint32 sub_80039E38(uint32 archive, sint16 count, uint32 groups);
uint32 sub_80039F60(sint32 a1);
uint32 sub_80039F84(uint32 a1);
sint32 sub_80039FDC(uint32 archive);
uint32 sub_8003A050(void);
uint32 sub_8003A090(sint32 count);
uint32 sub_8003A1A8(uint32 block);
sint32 sub_8003A2A8(uint32 actor, uint32 output);
sint32 sub_8003A3C8(sint32 a1);
sint32 sub_8003A7FC(sint32 a1);
sint32 sub_8003A8BC(sint32 request);
uint32 sub_8003B020(uint32 value);
uint32 sub_8003B030(void);
sint32 sub_8003B1FC(void);
sint32 sub_8003B2A4(sint32 a1);
sint32 sub_8003B320(void);
uint32 sub_8003BD80(void);
sint32 sub_8003BE84(sint32 a1, sint32 a2);
void sub_8003C0B0(sint32 index, uint32 position);
uint32 sub_8003C718(void);
sint32 sub_8003C8F0(void);
sint32 sub_8003CA74(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_8003CCD8(sint32 a1);
sint32 sub_8003CD50(void);
uint32 sub_8003CE88(void);
sint32 sub_8003CED0(uint32 a1);
sint32 sub_8003D000(sint32 a1);
sint32 sub_8003D100(void);
sint32 sub_8003D99C(sint32 a1, uint32 a2);
sint32 sub_8003DB64(void);
sint32 sub_8003E2D4(uint32 a1);
sint32 sub_8003E6E0(sint8 a1);
uint32 sub_8003E87C(void);
sint32 sub_8003E908(sint32 a1);
sint32 sub_8003E984(uint32 a1, sint32 a2);
uint32 sub_8003EE3C(uint32 position, sint32 changed, sint32 kind);
sint32 sub_8003F2F0(uint32 a1);
sint32 sub_8003F4B0(uint32 a1);
sint32 sub_8003F634(void);
uint32 sub_8003FB0C(void);
uint32 sub_8003FB14(uint32 incoming_v0);
sint32 sub_8003FD24(sint32 a1);
sint32 sub_8003FDD0(void);
sint32 sub_8003FE58(void);
uint32 sub_80040088(void);
uint32 sub_8004008C(uint32 incoming_v0);
sint32 sub_80040128(void);
void sub_80040154(sint16 a1, sint16 a2, sint32 a3);
uint32 sub_800401A0(sint16 start, sint16 limit, uint32 callback);
sint32 sub_80040294(void);
sint32 sub_800405F4(uint8 a1, sint32 a2);
sint32 sub_80040B50(uint32 a1, uint32 a2);
uint32 sub_80040BA8(sint32 mode);
uint32 sub_80040E7C(void);
uint32 sub_80040F04(uint32 phase);
sint32 sub_80040FDC(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_800410D0(uint32 a1);
uint32 sub_80041830(uint32 a1);
sint32 sub_800426A0(uint32 a1);
sint32 sub_8004308C(uint8 a1);
sint32 sub_80044008(uint8 a1);
sint32 sub_80044780(uint8 a1);
sint32 sub_800447E4(uint8 a1);
sint32 sub_80044848(sint32 a1);
uint32 sub_80044870(void);
sint32 sub_80044968(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80045138(void);
sint32 sub_8004532C(sint32 a1, sint32 a2);
sint32 sub_800454C4(uint32 index);
sint32 sub_80045554(sint32 a1, sint32 a2);
sint32 sub_800456AC(sint32 a1);
sint32 sub_800456D0(sint32 a1, uint32 a2);
sint32 sub_80045A84(sint32 a1);
sint32 sub_80045B10(sint32 a1, uint32 a2);
sint32 sub_80045C04(sint32 a1);
sint32 sub_80045E24(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80045F84(sint32 a1, uint8 a2);
sint32 sub_800463D0(sint32 a1);
sint32 sub_80046468(sint16 a1, sint32 a2, sint32 a3);
uint32 sub_80046550(sint16 a1, sint16 a2);
uint32 sub_80046584(sint32 a1);
sint32 sub_800469B8(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_80046A3C(sint32 a1);
uint32 sub_80046A54(uint32 value);
uint32 sub_80046A64(uint32 value);
void sub_80046A74(sint32 a1, uint8 a2);
sint32 sub_80047D34(uint16 a1, sint32 a2);
sint32 sub_80048210(sint32 a1, uint32 a2);
sint32 sub_800482B8(uint32 a1, uint32 a2);
sint32 sub_80048354(uint32 a1, uint32 a2);
sint32 sub_80048420(uint32 a1);
void sub_80048628(sint32 a1, uint32 a2);
sint32 sub_80048884(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint8 a9);
void sub_800489EC(void);
uint32 sub_800489F8(sint32 a1);
sint32 sub_80048A70(uint32 target);
sint32 sub_80048B0C(sint32 a1);
sint32 sub_80048D58(sint32 a1);
sint32 sub_80048F3C(sint32 a1, sint8 a2, sint8 a3);
sint32 sub_800493F0(sint32 a1, sint8 a2, uint8 a3);
sint32 sub_80049690(sint32 a1, sint8 a2, uint8 a3);
void sub_80049774(void);
void sub_80049854(void);
void sub_800498B4(void);
void sub_80049ACC(void);
void sub_80049B24(void);
void sub_80049D20(void);
sint32 sf_callbacks_page_1(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x8002A404u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002A404((uint32)args[0]);
        return 1;
    case 0x8002A528u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002A528((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002A634u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = sub_8002A634((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002A784u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002A784((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8002AB34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002AB34((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002AD54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002AD54((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002AF78u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002AF78((sint32)args[0]);
        return 1;
    case 0x8002AFB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002AFB4((sint32)args[0]);
        return 1;
    case 0x8002AFF0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002AFF0((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002B2C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002B2C0((uint32)args[0]);
        return 1;
    case 0x8002B38Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002B38C((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002B820u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002B820(args[0]);
        *result = 0;
        return 1;
    case 0x8002BA08u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002BA08(args[0], (sint32)args[1]);
        return 1;
    case 0x8002BDC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002BDC0((sint32)args[0]);
        return 1;
    case 0x8002BF74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = sub_8002BF74(args[0], (sint32)args[1]);
        return 1;
    case 0x8002C2E8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = sub_8002C2E8(args[0], args[1], (uint8)args[2]);
        return 1;
    case 0x8002C378u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002C378(args[0]);
        return 1;
    case 0x8002C3E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002C3E8((sint32)args[0]); *result = 0;
        return 1;
    case 0x8002D224u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002D224((sint32)args[0]);
        return 1;
    case 0x8002D2C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002D2C8(args[0]);
        return 1;
    case 0x8002D2D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002D2D8(args[0]);
        return 1;
    case 0x8002D2E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002D2E8(args[0]);
        return 1;
    case 0x8002D2F8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002D2F8((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8002D56Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002D56C(args[0]);
        return 1;
    case 0x8002D57Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002D57C(args[0]);
        return 1;
    case 0x8002D58Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002D58C((sint32)args[0]); *result = 0;
        return 1;
    case 0x8002E13Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002E13C((uint32)args[0]);
        return 1;
    case 0x8002E230u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002E230(args[0]);
        return 1;
    case 0x8002E344u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002E344(args[0]);
        return 1;
    case 0x8002E390u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002E390((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8002E55Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8002E55C((uint32)args[0], (sint16)args[1]);
        return 1;
    case 0x8002E6F4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_8002E6F4((uint32)args[0], (sint16)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x8002EAF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002EAF8((uint32)args[0]);
        return 1;
    case 0x8002EB38u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8002EB38((uint32)args[0]); *result = 0;
        return 1;
    case 0x8002F568u:
        *result = (uint32)sub_8002F568();
        return 1;
    case 0x8002F598u:
        *result = (uint32)sub_8002F598();
        return 1;
    case 0x8002F5D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002F5D8((sint32)args[0]);
        return 1;
    case 0x8002F804u:
        *result = (uint32)sub_8002F804();
        return 1;
    case 0x8002FA48u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FA48((uint8)args[0]);
        return 1;
    case 0x8002FB1Cu:
        *result = (uint32)sub_8002FB1C();
        return 1;
    case 0x8002FC18u:
        *result = (uint32)sub_8002FC18();
        return 1;
    case 0x8002FC5Cu:
    {
        sint32 selected;
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8002FC5C(args[0] ? &selected : NULL);
        if (args[0]) w_u32(args[0], (uint32)selected);
        return 1;
    }
    case 0x8002FD18u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FD18((sint32)args[0]);
        return 1;
    case 0x8002FF6Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8002FF6C((sint32)args[0]);
        return 1;
    case 0x80030574u:
        *result = (uint32)sub_80030574();
        return 1;
    case 0x80030684u:
        *result = (uint32)sub_80030684();
        return 1;
    case 0x80030CB8u:
        *result = (uint32)sub_80030CB8();
        return 1;
    case 0x80030CC0u:
        *result = (uint32)sub_80030CC0();
        return 1;
    case 0x80030CC8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80030CC8((uint32)args[0]);
        return 1;
    case 0x80030DA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80030DA8((uint32)args[0]);
        return 1;
    case 0x80030EECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80030EEC((uint32)args[0]);
        return 1;
    case 0x80030FA4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80030FA4((uint32)args[0]);
        return 1;
    case 0x8003129Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003129C((uint32)args[0]);
        return 1;
    case 0x80031488u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80031488((uint32)args[0]);
        return 1;
    case 0x80031918u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80031918((uint32)args[0]);
        return 1;
    case 0x8003194Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003194C((sint32)args[0]);
        return 1;
    case 0x80031D00u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80031D00((sint32)args[0]);
        return 1;
    case 0x80031E7Cu:
        *result = (uint32)sub_80031E7C();
        return 1;
    case 0x80031F2Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80031F2C((uint32)args[0], (sint32)args[1], (uint8)args[2]);
        return 1;
    case 0x80032340u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80032340((uint32)args[0]);
        return 1;
    case 0x80032730u:
        *result = (uint32)sub_80032730();
        return 1;
    case 0x80032784u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80032784((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint8)args[3]);
        return 1;
    case 0x800329A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800329A4((uint32)args[0]);
        return 1;
    case 0x800329E8u:
        *result = (uint32)sub_800329E8();
        return 1;
    case 0x80032A1Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80032A1C((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80032BA8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80032BA8((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80032C24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80032C24((sint16)args[0]);
        return 1;
    case 0x80033090u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80033090((sint16)args[0], (sint32)args[1]);
        return 1;
    case 0x8003320Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003320C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003352Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003352C((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x800340ACu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800340AC((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80034450u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_80034450((sint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3], (sint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80034734u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80034734((sint32)args[0]);
        return 1;
    case 0x8003477Cu:
        *result = (uint32)sub_8003477C();
        return 1;
    case 0x80034810u:
        *result = (uint32)sub_80034810();
        return 1;
    case 0x80034870u:
        *result = (uint32)sub_80034870();
        return 1;
    case 0x800348D0u:
        *result = (uint32)sub_800348D0();
        return 1;
    case 0x80034964u:
        *result = (uint32)sub_80034964();
        return 1;
    case 0x800349F8u:
        *result = (uint32)sub_800349F8();
        return 1;
    case 0x80034A58u:
        *result = (uint32)sub_80034A58();
        return 1;
    case 0x80034C28u:
        *result = (uint32)sub_80034C28();
        return 1;
    case 0x80034C30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80034C30((sint32)args[0]);
        return 1;
    case 0x8003545Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003545C((sint32)args[0]);
        return 1;
    case 0x800354D8u:
        *result = (uint32)sub_800354D8();
        return 1;
    case 0x800354FCu:
        sub_800354FC(); *result = 0;
        return 1;
    case 0x8003550Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8003550C((uint32)args[0], (sint8)args[1]); *result = 0;
        return 1;
    case 0x80035524u:
        *result = (uint32)sub_80035524();
        return 1;
    case 0x8003558Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8003558C((sint8)args[0]); *result = 0;
        return 1;
    case 0x8003559Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003559C(args[0]);
        return 1;
    case 0x80035638u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80035638(args[0]);
        return 1;
    case 0x8003566Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003566C(args[0]);
        return 1;
    case 0x800356CCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800356CC(args[0]);
        return 1;
    case 0x800357CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800357CC(args[0], args[1]);
        return 1;
    case 0x800358DCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800358DC((uint32)args[0], (sint8)args[1], (uint32)args[2]);
        return 1;
    case 0x80035B24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80035B24(args[0]);
        return 1;
    case 0x80035C04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80035C04((uint32)args[0]);
        return 1;
    case 0x80035D58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80035D58((uint32)args[0]);
        return 1;
    case 0x80035F44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80035F44(args[0]); *result = 0;
        return 1;
    case 0x80035F4Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80035F4C(args[0], args[1], (uint8)args[2]);
        return 1;
    case 0x800362C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800362C4((uint32)args[0]);
        return 1;
    case 0x80036A1Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80036A1C((sint32)args[0]);
        return 1;
    case 0x80038098u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80038098((uint32)args[0]);
        return 1;
    case 0x800382B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800382B0((uint32)args[0]); *result = 0;
        return 1;
    case 0x80038AB4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_80038AB4(args[0], args[1]); *result = 0;
        return 1;
    case 0x80038E1Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80038E1C((uint32)args[0]);
        return 1;
    case 0x80039410u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039410(args[0]);
        return 1;
    case 0x80039708u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80039708((sint8)args[0]); *result = 0;
        return 1;
    case 0x80039718u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80039718(args[0], args[1], args[2]);
        return 1;
    case 0x80039778u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80039778((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800398A8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800398A8(args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x80039920u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80039920(args[0], args[1]);
        return 1;
    case 0x800399ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800399AC(args[0], args[1]);
        return 1;
    case 0x80039B44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80039B44((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint16)args[3]);
        return 1;
    case 0x80039CF4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039CF4((sint32)args[0]);
        return 1;
    case 0x80039E38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80039E38(args[0], (sint16)args[1], args[2]);
        return 1;
    case 0x80039F60u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039F60((sint32)args[0]);
        return 1;
    case 0x80039F84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039F84((uint32)args[0]);
        return 1;
    case 0x80039FDCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80039FDC(args[0]);
        return 1;
    case 0x8003A050u:
        *result = (uint32)sub_8003A050();
        return 1;
    case 0x8003A090u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A090((sint32)args[0]);
        return 1;
    case 0x8003A1A8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A1A8((uint32)args[0]);
        return 1;
    case 0x8003A2A8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003A2A8(args[0], args[1]);
        return 1;
    case 0x8003A3C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A3C8((sint32)args[0]);
        return 1;
    case 0x8003A7FCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A7FC((sint32)args[0]);
        return 1;
    case 0x8003A8BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003A8BC((sint32)args[0]);
        return 1;
    case 0x8003B020u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8003B020(args[0]);
        return 1;
    case 0x8003B030u:
        *result = (uint32)sub_8003B030();
        return 1;
    case 0x8003B1FCu:
        *result = (uint32)sub_8003B1FC();
        return 1;
    case 0x8003B2A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003B2A4((sint32)args[0]);
        return 1;
    case 0x8003B320u:
        *result = (uint32)sub_8003B320();
        return 1;
    case 0x8003BD80u:
        *result = (uint32)sub_8003BD80();
        return 1;
    case 0x8003BE84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003BE84((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003C0B0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8003C0B0((sint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x8003C718u:
        *result = (uint32)sub_8003C718();
        return 1;
    case 0x8003C8F0u:
        *result = (uint32)sub_8003C8F0();
        return 1;
    case 0x8003CA74u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8003CA74((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8003CCD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003CCD8((sint32)args[0]);
        return 1;
    case 0x8003CD50u:
        *result = (uint32)sub_8003CD50();
        return 1;
    case 0x8003CE88u:
        *result = (uint32)sub_8003CE88();
        return 1;
    case 0x8003CED0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003CED0((uint32)args[0]);
        return 1;
    case 0x8003D000u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003D000((sint32)args[0]);
        return 1;
    case 0x8003D100u:
        *result = (uint32)sub_8003D100();
        return 1;
    case 0x8003D99Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003D99C((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8003DB64u:
        *result = (uint32)sub_8003DB64();
        return 1;
    case 0x8003E2D4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003E2D4((uint32)args[0]);
        return 1;
    case 0x8003E6E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003E6E0((sint8)args[0]);
        return 1;
    case 0x8003E87Cu:
        *result = (uint32)sub_8003E87C();
        return 1;
    case 0x8003E908u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003E908((sint32)args[0]);
        return 1;
    case 0x8003E984u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8003E984((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8003EE3Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8003EE3C(args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8003F2F0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003F2F0((uint32)args[0]);
        return 1;
    case 0x8003F4B0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003F4B0((uint32)args[0]);
        return 1;
    case 0x8003F634u:
        *result = (uint32)sub_8003F634();
        return 1;
    case 0x8003FB0Cu:
        *result = (uint32)sub_8003FB0C();
        return 1;
    case 0x8003FB14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003FB14((uint32)args[0]);
        return 1;
    case 0x8003FD24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8003FD24((sint32)args[0]);
        return 1;
    case 0x8003FDD0u:
        *result = (uint32)sub_8003FDD0();
        return 1;
    case 0x8003FE58u:
        *result = (uint32)sub_8003FE58();
        return 1;
    case 0x80040088u:
        *result = (uint32)sub_80040088();
        return 1;
    case 0x8004008Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004008C((uint32)args[0]);
        return 1;
    case 0x80040128u:
        *result = (uint32)sub_80040128();
        return 1;
    case 0x80040154u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_80040154((sint16)args[0], (sint16)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800401A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800401A0((sint16)args[0], (sint16)args[1], (uint32)args[2]);
        return 1;
    case 0x80040294u:
        *result = (uint32)sub_80040294();
        return 1;
    case 0x800405F4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800405F4((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x80040B50u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80040B50((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80040BA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80040BA8((sint32)args[0]);
        return 1;
    case 0x80040E7Cu:
        *result = (uint32)sub_80040E7C();
        return 1;
    case 0x80040F04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80040F04((uint32)args[0]);
        return 1;
    case 0x80040FDCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80040FDC((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800410D0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800410D0((uint32)args[0]);
        return 1;
    case 0x80041830u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80041830((uint32)args[0]);
        return 1;
    case 0x800426A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800426A0((uint32)args[0]);
        return 1;
    case 0x8004308Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8004308C((uint8)args[0]);
        return 1;
    case 0x80044008u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80044008((uint8)args[0]);
        return 1;
    case 0x80044780u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80044780((uint8)args[0]);
        return 1;
    case 0x800447E4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800447E4((uint8)args[0]);
        return 1;
    case 0x80044848u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80044848((sint32)args[0]);
        return 1;
    case 0x80044870u:
        *result = (uint32)sub_80044870();
        return 1;
    case 0x80044968u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80044968((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80045138u:
        *result = (uint32)sub_80045138();
        return 1;
    case 0x8004532Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8004532C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800454C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800454C4((uint32)args[0]);
        return 1;
    case 0x80045554u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045554((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800456ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800456AC((sint32)args[0]);
        return 1;
    case 0x800456D0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800456D0((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80045A84u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80045A84((sint32)args[0]);
        return 1;
    case 0x80045B10u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045B10((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80045C04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80045C04((sint32)args[0]);
        return 1;
    case 0x80045E24u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80045E24((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80045F84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80045F84((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x800463D0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800463D0((sint32)args[0]);
        return 1;
    case 0x80046468u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80046468((sint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80046550u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80046550((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x80046584u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046584((sint32)args[0]);
        return 1;
    case 0x800469B8u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800469B8((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80046A3Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A3C((sint32)args[0]);
        return 1;
    case 0x80046A54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A54((uint32)args[0]);
        return 1;
    case 0x80046A64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80046A64((uint32)args[0]);
        return 1;
    case 0x80046A74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_80046A74((sint32)args[0], (uint8)args[1]); *result = 0;
        return 1;
    case 0x80047D34u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80047D34((uint16)args[0], (sint32)args[1]);
        return 1;
    case 0x80048210u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80048210((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800482B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800482B8((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80048354u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80048354((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80048420u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048420((uint32)args[0]);
        return 1;
    case 0x80048628u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_80048628((sint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80048884u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80048884((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint8)args[4]);
        return 1;
    case 0x800489ECu:
        sub_800489EC(); *result = 0;
        return 1;
    case 0x800489F8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800489F8((sint32)args[0]);
        return 1;
    case 0x80048A70u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048A70((sint32)args[0]);
        return 1;
    case 0x80048B0Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048B0C((sint32)args[0]);
        return 1;
    case 0x80048D58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80048D58((sint32)args[0]);
        return 1;
    case 0x80048F3Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80048F3C((sint32)args[0], (sint8)args[1], (sint8)args[2]);
        return 1;
    case 0x800493F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800493F0((sint32)args[0], (sint8)args[1], (uint8)args[2]);
        return 1;
    case 0x80049690u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80049690((sint32)args[0], (sint8)args[1], (uint8)args[2]);
        return 1;
    case 0x80049774u:
        sub_80049774(); *result = 0;
        return 1;
    case 0x80049854u:
        sub_80049854(); *result = 0;
        return 1;
    case 0x800498B4u:
        sub_800498B4(); *result = 0;
        return 1;
    case 0x80049ACCu:
        sub_80049ACC(); *result = 0;
        return 1;
    case 0x80049B24u:
        sub_80049B24(); *result = 0;
        return 1;
    case 0x80049D20u:
        sub_80049D20(); *result = 0;
        return 1;
    default: return 0;
    }
}
