#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
sint32 sub_8006E0D8(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
sint32 sub_8006E150(sint32 a1, uint32 a2);
sint32 sub_8006E28C(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_8006E438(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_8006E4FC(sint32 a1, sint32 a2);
sint32 sub_8006E54C(sint32 a1, sint32 a2, uint32 a3);
sint32 sub_8006F8A0(sint32 a1);
sint32 sub_8006F8C0(sint32 a1);
sint32 sub_8006FB70(sint32 a1, sint32 a2);
sint32 sub_8006FC48(sint32 a1);
sint32 sub_8006FED0(uint32 actor);
uint32 sub_80070F74(uint32 entity);
sint32 sub_80071384(uint32 a1);
sint32 sub_8007159C(uint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 sub_80072274(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sub_8007265C(sint32 a1, sint32 a2, uint32 a3, uint32 a4);
sint32 sub_80072F84(uint32 a1, sint32 a2, sint32 a3, uint32 a4, uint32 a9, uint32 a10);
sint32 sub_80073190(sint32 a1, uint32 a2);
sint32 sub_800731E4(uint32 a1, sint32 a2, uint32 a3);
sint32 sub_800732D8(sint32 a1, sint32 a2, sint32 a3, uint32 a4);
sint32 sub_800734E4(sint32 a1, sint32 a2, uint32 a3, sint32 a4, sint32 a9, uint32 a10);
sint32 sub_80073B28(sint32 a1, uint32 a2);
sint32 sub_80073B78(uint32 a1, uint32 a2);
sint32 sub_80073C44(sint32 object, uint32 head);
sint32 sub_80073CD8(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sub_80073D30(sint32 object, sint8 category, sint32 context, sint8 option);
sint32 sub_80073D88(sint32 a1, sint32 a2, sint32 a3, sint8 a4, sint8 a9);
sint32 sub_80073DD8(sint32 a1);
sint32 sub_80073DF8(sint32 object);
sint32 sub_80073E20(sint32 object);
sint32 sub_80073E48(void);
sint32 sub_80074D08(sint32 a1, sint32 a2, uint32 a3);
sint32 sub_80074D54(uint32 a1, uint32 a2, uint32 a3);
sint32 sub_80075B08(uint32 a1);
sint32 sub_80075F98(uint32 model);
sint32 sub_80076380(void);
sint32 sub_80076630(sint32 a1, uint32 a2, sint32 a3, sint8 a4);
sint32 sub_80076990(uint32 a1);
sint32 sub_800769CC(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_80076C58(uint32 a1, sint8 a2, uint8 a3);
sint32 sub_800770F8(uint32 output, uint32 source, uint32 index1, uint32 index2, uint32 index3);
sint32 sub_80077278(uint32 geometry, sint32 threshold, uint32 output, uint32 segment);
sint32 sub_80077A18(uint32 input, uint32 output);
sint32 sub_80077B48(uint16 x, sint32 y, sint32 z);
uint32 sub_80077B84(sint32 a1, sint32 a2);
void sub_80077BFC(uint32 matrix);
void sub_80077DB0(uint32 input, uint32 output);
sint32 sub_80077FA0(uint32 query);
sint32 sub_80077FD8(uint32 query, uint32 category);
sint32 sub_80078254(uint32 a1, uint32 a2, sint32 a3);
uint32 sub_80078724(uint32 ray, uint32 descriptor, uint32 position, uint32 normal);
sint32 sub_80078BD0(uint32 a1, uint32 a2);
sint32 sub_80078DF4(void);
sint32 sub_8007903C(uint32 query);
sint32 sub_800791E8(uint32 object, uint32 node);
uint32 sub_80079228(uint32 object, uint32 owner, sint32 slot, uint8 flag);
sint32 sub_80079A70(uint32 a1, uint32 a2);
void sub_80079AFC(uint32 entity);
sint32 sub_8007A49C(uint32 request);
sint32 sub_8007DFD4(uint32 request);
sint32 sub_8007E314(uint8 enabled);
sint32 sub_8007E6A8(void);
sint32 sub_8007E6CC(uint32 actor, uint32 mode);
sint32 sub_8007E848(sint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_8007EAA8(uint32 actor, uint8 mode);
sint32 sub_8007EB38(uint32 actor, uint32 direction, uint8 mode);
sint32 sub_8007EC08(uint32 actor, uint8 active, uint8 mode);
sint32 sub_8007EC58(uint32 object, uint32 output);
uint32 sub_8007ED18(uint32 object, uint32 input, uint32 output);
uint32 sub_8007EFD0(uint32 entity);
sint32 sub_8007F650(uint32 a1);
sint32 sub_8007FEC8(uint32 object);
sint32 sub_8007FFD0(uint32 a1, uint32 a2);
sint32 sub_8008005C(void);
sint32 sub_8008012C(uint32 identity, uint32 descriptor, uint32 output);
void sub_8008040C(uint32 column, uint32 bank);
sint32 sub_80080494(uint32 index);
uint32 sub_80080580(void);
sint32 sub_80080674(uint32 identity);
void sub_80080748(uint32 object);
sint32 sub_80080758(uint32 object);
sint32 sub_800808C4(sint16 identity, uint32 list, uint8 accept_separator);
uint32 sub_80080930(uint8 a1);
sint32 sub_80081790(sint32 a1, sint8 a2);
sint32 sub_8008187C(uint32 actor);
uint32 sub_800818A0(uint32 actor);
sint32 sub_800818D8(void);
sint32 sub_80081A30(sint32 terrain, uint8 immediate);
sint32 sub_80081CB4(sint32 a1);
sint32 sub_80081DBC(uint32 element);
sint32 sub_80081E20(uint32 a1);
sint32 sub_80082234(uint32 resource, uint32 object);
uint32 sub_80082358(void);
uint32 sub_800823B0(uint32 destination, uint32 source, sint32 length, uint8 immediate, uint32 callback, uint32 payload);
sint32 sub_800826C0(void);
uint32 sub_80082724(void);
void sub_800828A4(uint32 a1);
uint32 sub_8008294C(uint8 skip_submit);
uint32 sub_80082DE0(void);
void sub_80082E40(void);
void sub_80082EC0(void);
sint32 sub_80082ED4(sint32 a1);
uint32 sub_80082FD8(uint32 object);
sint32 sub_800830AC(uint32 a1);
uint32 sub_800834D8(void);
uint32 sub_80083584(uint16 handle);
sint32 sub_800835C8(uint32 object);
uint32 sub_80083750(uint32 object, uint32 target, uint32 depth);
uint32 sub_80083800(uint32 first, uint32 second, uint32 slope, uint32 flags);
uint32 sub_8008398C(uint32 first, uint32 second, uint32 slope, uint32 flags);
uint32 sub_80083B1C(uint32 first, uint32 second);
sint32 sub_80083DF8(uint32 record, sint32 index);
sint32 sub_80084620(sint32 first);
sint32 sub_80084698(sint32 a1);
void sub_800848D4(uint32 packet, uint32 count);
sint32 sub_80084998(sint16 x, sint16 y, sint16 width, sint16 height);
sint32 sub_80084B58(uint32 record);
uint32 sub_80084C30(uint8 a1);
uint32 sub_80084CC0(uint8 window, sint32 mode);
uint32 sub_80084D70(uint8 index, uint8 enabled);
uint32 sub_80084DD0(uint8 window, uint8 red, uint8 green, uint8 blue);
sint32 sub_80085024(uint32 a1);
sint32 sub_8008507C(uint32 region, uint32 text, uint32 lifetime, uint32 supplied_packets, uint32 x_address, uint32 y_address);
sint32 sub_80085794(uint32 window, uint32 x_address, uint32 y_address);
sint32 sub_8008582C(uint8 index, uint32 text, uint32 lifetime, uint32 supplied_packets);
sint32 sub_80085D04(uint32 text, sint32 duration);
sint32 sub_80085E04(uint32 text, uint32 packets, sint16 x, sint16 y);
sint32 sub_80085EB0(uint16 identity, uint32 text, uint32 lifetime, uint32 packets);
uint32 sub_80086018(uint16 item);
void sub_80086050(uint32 head);
sint32 sub_80086104(uint16 item);
uint32 sub_800861AC(uint16 item, uint8 enabled);
uint32 sub_80086208(uint16 item, uint32 target, uint32 depth);
uint32 sub_80086254(uint16 a1, sint32 a2);
uint32 sub_800862DC(uint16 item, sint32 include_chain);
uint32 sub_8008634C(uint32 a1, sint32 a2);
uint32 sub_80086540(uint16 item, uint32 delay);
sint32 sub_800865BC(uint32 a1);
uint32 sub_800865EC(uint32 a1);
uint32 sub_80086830(void);
uint32 sub_800869EC(sint32 a1);
uint32 sub_80086E44(uint16 a1, uint8 a2, uint8 a3, uint8 a4);
uint32 sub_80086EA0(uint16 item, uint32 text);
void sub_80087194(uint32 object);
sint32 sub_80087208(uint32 a1);
sint32 sub_80087528(uint32 object);
void sub_80087660(uint32 object);
sint32 sub_800876F0(uint8 character, uint32 packet, uint8 small);
sint32 sub_8008798C(uint32 text, uint32 packet);
void sub_80087B10(void);
void sub_80087DA0(void);
void sub_80087E64(void);
sint32 sub_80087FE4(uint32 object, uint8 restore);
sint32 sub_80088154(uint32 actor);
sint32 sub_80088244(uint32 entity);
sint32 sub_80088290(uint32 a1, uint32 a2, uint32 a3);
sint32 sub_8008836C(sint32 a1, uint32 a2, uint32 a3, uint32 a4, uint32 a9);
void sub_80088770(sint32 a1);
sint32 sub_80088ACC(uint32 entity, uint8 current_position);
uint32 sub_80088E58(uint32 unused, uint32 owner, uint32 bounds, uint8 force);
sint32 sub_80088EFC(uint32 first, uint32 second);
void sub_80088FB4(uint32 object);
uint32 sub_80089440(uint32 unused, uint32 buckets, uint32 bounds);
sint32 sub_80089624(sint32 origin, sint32 value, sint32 divisor, sint32 slope, sint32 boundary);
sint32 sub_80089684(uint32 actor, uint32 state, uint32 request);
sint32 sub_8008A0AC(uint32 actor, uint32 list, uint8 tall);
sint32 sub_8008A31C(uint32 actor, uint32 request);
void sub_8008A3B4(void);
uint32 sub_8008A3BC(uint32 actor, uint32 state);
sint32 sub_8008A3DC(uint32 actor, uint32 state);
uint32 sub_8008A3FC(uint32 actor, uint32 state);
sint32 sub_8008A41C(uint32 a1);
void sub_8008AD30(uint32 actor, uint32 mode);
sint32 sub_8008B164(uint32 actor, uint32 requested, uint8 publish);
sint32 sub_8008B378(uint32 object);
sint32 sub_8008B3B4(uint32 object);
sint32 sub_8008B3F0(uint32 actor);
sint32 sub_8008B410(uint32 actor);
void sub_8008B44C(uint32 actor);
sint32 sub_8008B4E0(uint8 update);
sint32 sub_8008B564(void);
uint32 sub_8008B5BC(sint16 item);
uint32 sub_8008B668(sint16 item, uint8 flag, uint8 flag2);
sint32 sub_8008B718(uint32 output, sint16 count, sint16 item, uint8 flag, uint8 flag2);
sint32 sub_8008B82C(uint32 output, sint32 count, sint16 item);
sint32 sub_8008BAB8(uint32 output, uint32 format, uint32 unit, uint32 detail, uint32 completed, uint32 total);
sint32 sub_8008BB2C(void);
uint32 sub_8008BBCC(void);
sint32 sub_8008BD14(void);
uint32 sub_8008BE80(uint32 value);
uint32 sub_8008BE90(uint32 value);
uint32 sub_8008BF10(sint32 index);
sint32 sub_8008BFEC(sint32 a1);
uint32 sub_8008C10C(sint32 identity, sint16 message, sint32 slot);
uint32 sub_8008C358(sint16 identity, sint16 event);
uint32 sub_8008C464(sint16 identity);
uint32 sub_8008C5E0(void);
void sub_8008C6A4(void);
uint32 sub_8008C844(uint32 record);
sint32 sub_8008C900(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_8008C928(uint32 entity, uint8 flags);
sint32 sub_8008CC68(uint32 identity, uint32 variant, uint32 kind, uint32 delay, uint8 option);
sint32 sub_8008CD00(uint32 a1, sint32 a2);
sint32 sub_8008CF34(void);
sint32 sub_8008CF8C(sint8 a1);
uint32 sub_8008D624(uint32 value);
uint32 sub_8008DE18(uint32 value);
uint32 sub_8008D990(uint32 event);
uint32 sub_8008DE28(uint32 event);
uint32 sub_8008E22C(uint32 entity);
uint32 sub_8008EDEC(uint32 event);
uint32 sub_8008FD64(uint32 event);
uint32 sub_80090614(uint32 value);
void sub_80090624(uint32 event_address);
uint32 sub_80090D88(uint32 event);
uint32 sub_80091220(uint32 value);
uint32 sub_800912A4(uint32 event_address);
uint32 sub_80091AEC(sint16 identity);
uint32 sub_80091CF8(uint32 value);
sint32 sf_callbacks_page_3(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x8006E0D8u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8006E0D8((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x8006E150u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E150((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8006E28Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006E28C((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006E438u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006E438((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x8006E4FCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006E4FC((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006E54Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8006E54C((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8006F288u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8006F288(args[0], args[1]);
        *result = 0u;
        return 1;
    case 0x80080750u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80080750(args[0]);
        *result = 0u;
        return 1;
    case 0x8006F8A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006F8A0((sint32)args[0]);
        return 1;
    case 0x8006F8C0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006F8C0((sint32)args[0]);
        return 1;
    case 0x8006FB70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8006FB70((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8006FC48u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006FC48((sint32)args[0]);
        return 1;
    case 0x8006FED0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8006FED0((uint32)args[0]);
        return 1;
    case 0x80070F74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80070F74((uint32)args[0]);
        return 1;
    case 0x80071384u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80071384((uint32)args[0]);
        return 1;
    case 0x8007159Cu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8007159C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80072274u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80072274((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8007265Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8007265C((sint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80072F84u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_80072F84((uint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80073190u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073190((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800731E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800731E4((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800732D8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800732D8((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800734E4u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800734E4((sint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3], (sint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80073B28u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073B28((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073B78u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073B78((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073C44u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80073C44((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80073CD8u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80073CD8((sint32)args[0], (sint8)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80073D30u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80073D30((sint32)args[0], (sint8)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80073D88u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80073D88((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint8)args[3], (sint8)args[4]);
        return 1;
    case 0x80073DD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80073DD8((sint32)args[0]);
        return 1;
    case 0x80073DF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80073DF8((sint32)args[0]);
        return 1;
    case 0x80073E20u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80073E20((sint32)args[0]);
        return 1;
    case 0x80073E48u:
        *result = (uint32)sub_80073E48();
        return 1;
    case 0x80074D08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80074D08((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80074D54u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80074D54((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80075B08u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80075B08((uint32)args[0]);
        return 1;
    case 0x80075F98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80075F98((sint32)args[0]);
        return 1;
    case 0x80076380u:
        *result = (uint32)sub_80076380();
        return 1;
    case 0x80076630u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80076630((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint8)args[3]);
        return 1;
    case 0x80076990u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80076990((uint32)args[0]);
        return 1;
    case 0x800769CCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800769CC((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80076C58u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80076C58((uint32)args[0], (sint8)args[1], (uint8)args[2]);
        return 1;
    case 0x800770F8u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800770F8((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80077278u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80077278((uint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80077A18u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077A18((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80077B48u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80077B48((uint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80077B84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077B84((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80077BFCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80077BFC((uint32)args[0]); *result = 0;
        return 1;
    case 0x80077DB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_80077DB0((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80077FA0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80077FA0(args[0]);
        return 1;
    case 0x80077FD8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80077FD8(args[0], args[1]);
        return 1;
    case 0x80078254u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80078254((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80078724u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80078724(args[0], args[1], args[2], args[3]);
        return 1;
    case 0x80078BD0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80078BD0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80078DF4u:
        *result = (uint32)sub_80078DF4();
        return 1;
    case 0x8007903Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007903C(args[0]);
        return 1;
    case 0x800791E8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800791E8((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80079228u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80079228((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint8)args[3]);
        return 1;
    case 0x80079A70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80079A70((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80079AFCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80079AFC(args[0]); *result = 0;
        return 1;
    case 0x8007A49Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007A49C((uint32)args[0]);
        return 1;
    case 0x8007DFD4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007DFD4(args[0]);
        return 1;
    case 0x8007E314u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007E314((uint8)args[0]);
        return 1;
    case 0x8007E6A8u:
        *result = (uint32)sub_8007E6A8();
        return 1;
    case 0x8007E6CCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007E6CC(args[0], args[1]);
        return 1;
    case 0x8007E848u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8007E848((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8007EAA8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007EAA8(args[0], (uint8)args[1]);
        return 1;
    case 0x8007EB38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007EB38(args[0], args[1], (uint8)args[2]);
        return 1;
    case 0x8007EC08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007EC08(args[0], (uint8)args[1], (uint8)args[2]);
        return 1;
    case 0x8007EC58u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007EC58((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8007ED18u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8007ED18((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8007EFD0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007EFD0((uint32)args[0]);
        return 1;
    case 0x8007F650u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007F650((uint32)args[0]);
        return 1;
    case 0x8007FEC8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8007FEC8((uint32)args[0]);
        return 1;
    case 0x8007FFD0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8007FFD0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x8008005Cu:
        *result = (uint32)sub_8008005C();
        return 1;
    case 0x8008012Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008012C((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008040Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8008040C((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80080494u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080494((uint32)args[0]);
        return 1;
    case 0x80080580u:
        *result = (uint32)sub_80080580();
        return 1;
    case 0x80080674u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080674((uint32)args[0]);
        return 1;
    case 0x80080748u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80080748((uint32)args[0]); *result = 0;
        return 1;
    case 0x80080758u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080758((uint32)args[0]);
        return 1;
    case 0x800808C4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800808C4((sint16)args[0], (uint32)args[1], (uint8)args[2]);
        return 1;
    case 0x80080930u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80080930((uint8)args[0]);
        return 1;
    case 0x80081790u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80081790((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x8008187Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008187C((uint32)args[0]);
        return 1;
    case 0x800818A0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800818A0((uint32)args[0]);
        return 1;
    case 0x800818D8u:
        *result = (uint32)sub_800818D8();
        return 1;
    case 0x80081A30u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80081A30((sint32)args[0], (uint8)args[1]);
        return 1;
    case 0x80081CB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80081CB4((sint32)args[0]);
        return 1;
    case 0x80081DBCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80081DBC((uint32)args[0]);
        return 1;
    case 0x80081E20u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80081E20((uint32)args[0]);
        return 1;
    case 0x80082234u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80082234((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80082358u:
        *result = (uint32)sub_80082358();
        return 1;
    case 0x800823B0u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800823B0((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint8)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x800826C0u:
        *result = (uint32)sub_800826C0();
        return 1;
    case 0x80082724u:
        *result = (uint32)sub_80082724();
        return 1;
    case 0x800828A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800828A4((uint32)args[0]); *result = 0;
        return 1;
    case 0x8008294Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008294C((uint8)args[0]);
        return 1;
    case 0x80082DE0u:
        *result = (uint32)sub_80082DE0();
        return 1;
    case 0x80082E40u:
        sub_80082E40(); *result = 0;
        return 1;
    case 0x80082EC0u:
        sub_80082EC0(); *result = 0;
        return 1;
    case 0x80082ED4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80082ED4((sint32)args[0]);
        return 1;
    case 0x80082FD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80082FD8((uint32)args[0]);
        return 1;
    case 0x800830ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800830AC((uint32)args[0]);
        return 1;
    case 0x800834D8u:
        *result = (uint32)sub_800834D8();
        return 1;
    case 0x80083584u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80083584((uint16)args[0]);
        return 1;
    case 0x800835C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800835C8((uint32)args[0]);
        return 1;
    case 0x80083750u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80083750((uint32)args[0], (uint16)args[1], (uint16)args[2]);
        return 1;
    case 0x80083800u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80083800((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x8008398Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8008398C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80083B1Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80083B1C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80083DF8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80083DF8((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80084620u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084620((sint32)args[0]);
        return 1;
    case 0x80084698u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084698((sint32)args[0]);
        return 1;
    case 0x800848D4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800848D4((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x80084998u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80084998((sint16)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x80084B58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084B58((uint32)args[0]);
        return 1;
    case 0x80084C30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80084C30((uint8)args[0]);
        return 1;
    case 0x80084CC0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80084CC0((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x80084D70u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80084D70((uint8)args[0], (uint8)args[1]);
        return 1;
    case 0x80084DD0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = sub_80084DD0((uint8)args[0], (uint8)args[1], (uint8)args[2], (uint8)args[3]);
        return 1;
    case 0x80085024u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80085024((uint32)args[0]);
        return 1;
    case 0x8008507Cu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8008507C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x80085794u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80085794((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008582Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_8008582C((uint8)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80085D04u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80085D04((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80085E04u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80085E04((uint32)args[0], (uint32)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x80085EB0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80085EB0((uint16)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80086018u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80086018((uint16)args[0]);
        return 1;
    case 0x80086050u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80086050((uint32)args[0]); *result = 0;
        return 1;
    case 0x80086104u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80086104((uint16)args[0]);
        return 1;
    case 0x800861ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800861AC((uint16)args[0], (uint8)args[1]);
        return 1;
    case 0x80086208u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80086208((uint16)args[0], (uint16)args[1], (uint16)args[2]);
        return 1;
    case 0x80086254u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80086254((uint16)args[0], (sint32)args[1]);
        return 1;
    case 0x800862DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800862DC((uint16)args[0], (sint32)args[1]);
        return 1;
    case 0x8008634Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008634C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x80086540u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80086540((uint16)args[0], (uint32)args[1]);
        return 1;
    case 0x800865BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800865BC((uint32)args[0]);
        return 1;
    case 0x800865ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800865EC((uint32)args[0]);
        return 1;
    case 0x80086830u:
        *result = (uint32)sub_80086830();
        return 1;
    case 0x800869ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800869EC((sint32)args[0]);
        return 1;
    case 0x80086E44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80086E44((uint16)args[0], (uint8)args[1], (uint8)args[2], (uint8)args[3]);
        return 1;
    case 0x80086EA0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80086EA0((uint16)args[0], (uint32)args[1]);
        return 1;
    case 0x80087194u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80087194((uint32)args[0]); *result = 0;
        return 1;
    case 0x80087208u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80087208((uint32)args[0]);
        return 1;
    case 0x80087528u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80087528((uint32)args[0]);
        return 1;
    case 0x80087660u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80087660((uint32)args[0]); *result = 0;
        return 1;
    case 0x800876F0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800876F0((uint8)args[0], (uint32)args[1], (uint8)args[2]);
        return 1;
    case 0x8008798Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008798C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80087B10u:
        sub_80087B10(); *result = 0;
        return 1;
    case 0x80087DA0u:
        sub_80087DA0(); *result = 0;
        return 1;
    case 0x80087E64u:
        sub_80087E64(); *result = 0;
        return 1;
    case 0x80087FE4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80087FE4((uint32)args[0], (uint8)args[1]);
        return 1;
    case 0x80088154u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80088154((uint32)args[0]);
        return 1;
    case 0x80088244u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80088244((uint32)args[0]);
        return 1;
    case 0x80088290u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80088290((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008836Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_8008836C((sint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80088770u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80088770((sint32)args[0]); *result = 0;
        return 1;
    case 0x80088ACCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80088ACC((uint32)args[0], (uint8)args[1]);
        return 1;
    case 0x80088E58u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80088E58((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint8)args[3]);
        return 1;
    case 0x80088EFCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80088EFC((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80088FB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80088FB4(args[0]); *result = 0;
        return 1;
    case 0x80089440u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80089440((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80089624u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80089624((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x80089684u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80089684(args[0], args[1], args[2]);
        return 1;
    case 0x8008A0ACu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008A0AC(args[0], args[1], (uint8)args[2]);
        return 1;
    case 0x8008A31Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008A31C(args[0], args[1]);
        return 1;
    case 0x8008A3B4u:
        sub_8008A3B4(); *result = 0;
        return 1;
    case 0x8008A3BCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008A3BC(args[0], args[1]);
        return 1;
    case 0x8008A3DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008A3DC(args[0], args[1]);
        return 1;
    case 0x8008A3FCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008A3FC(args[0], args[1]);
        return 1;
    case 0x8008A41Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008A41C((uint32)args[0]);
        return 1;
    case 0x8008AD30u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_8008AD30(args[0], args[1]); *result = 0;
        return 1;
    case 0x8008B164u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008B164(args[0], args[1], (uint8)args[2]);
        return 1;
    case 0x8008B378u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B378(args[0]);
        return 1;
    case 0x8008B3B4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B3B4(args[0]);
        return 1;
    case 0x8008B3F0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B3F0(args[0]);
        return 1;
    case 0x8008B410u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B410((uint32)args[0]);
        return 1;
    case 0x8008B44Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_8008B44C(args[0]); *result = 0;
        return 1;
    case 0x8008B4E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B4E0((uint8)args[0]);
        return 1;
    case 0x8008B564u:
        *result = (uint32)sub_8008B564();
        return 1;
    case 0x8008B5BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008B5BC((sint16)args[0]);
        return 1;
    case 0x8008B668u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008B668((sint16)args[0], (uint8)args[1], (uint8)args[2]);
        return 1;
    case 0x8008B718u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_8008B718((uint32)args[0], (sint16)args[1], (sint16)args[2], (uint8)args[3], (uint8)args[4]);
        return 1;
    case 0x8008B82Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008B82C(args[0], (sint32)args[1], (sint16)args[2]);
        return 1;
    case 0x8008BAB8u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_8008BAB8((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5]);
        return 1;
    case 0x8008BB2Cu:
        *result = (uint32)sub_8008BB2C();
        return 1;
    case 0x8008BBCCu:
        *result = (uint32)sub_8008BBCC();
        return 1;
    case 0x8008BD14u:
        *result = (uint32)sub_8008BD14();
        return 1;
    case 0x8008BE80u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008BE80(args[0]);
        return 1;
    case 0x8008BE90u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008BE90(args[0]);
        return 1;
    case 0x8008BF10u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008BF10((sint32)args[0]);
        return 1;
    case 0x8008BFECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008BFEC((sint32)args[0]);
        return 1;
    case 0x8008C10Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008C10C((sint32)args[0], (sint16)args[1], (sint32)args[2]);
        return 1;
    case 0x8008C358u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008C358((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x8008C464u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008C464((sint16)args[0]);
        return 1;
    case 0x8008C5E0u:
        *result = (uint32)sub_8008C5E0();
        return 1;
    case 0x8008C6A4u:
        sub_8008C6A4(); *result = 0;
        return 1;
    case 0x8008C844u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008C844((uint32)args[0]);
        return 1;
    case 0x8008C900u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_8008C900((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x8008C928u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008C928((uint32)args[0], (uint8)args[1]);
        return 1;
    case 0x8008CC68u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_8008CC68(args[0], args[1], args[2], args[3], (uint8)args[4]);
        return 1;
    case 0x8008CD00u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8008CD00((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8008CF34u:
        *result = (uint32)sub_8008CF34();
        return 1;
    case 0x8008CF8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008CF8C((sint8)args[0]);
        return 1;
    case 0x8008D624u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008D624(args[0]);
        return 1;
    case 0x8008DE18u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008DE18(args[0]);
        return 1;
    case 0x8008D990u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008D990(args[0]);
        return 1;
    case 0x8008DE28u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008DE28(args[0]);
        return 1;
    case 0x8008E22Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_8008E22C((uint32)args[0]);
        return 1;
    case 0x8008EDECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008EDEC(args[0]);
        return 1;
    case 0x8008FD64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_8008FD64(args[0]);
        return 1;
    case 0x80090614u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80090614(args[0]);
        return 1;
    case 0x80090624u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_80090624((uint32)args[0]); *result = 0;
        return 1;
    case 0x80090D88u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80090D88(args[0]);
        return 1;
    case 0x80091220u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80091220(args[0]);
        return 1;
    case 0x800912A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800912A4((uint32)args[0]);
        return 1;
    case 0x80091AECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80091AEC((sint16)args[0]);
        return 1;
    case 0x80091CF8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80091CF8(args[0]);
        return 1;
    default: return 0;
    }
}
