#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
uint32 sub_80091D08(uint32 event);
uint32 sub_800922B8(void);
uint32 sub_80092308(uint32 a1, uint32 a2);
sint32 sub_80092590(void);
sint32 sub_800932AC(uint32 address, uint32 count, uint32 flags);
uint32 sub_80093530(void);
uint32 sub_80093540(void);
sint32 sub_800937DC(uint32 object, uint32 output);
uint32 sub_800938CC(uint32 primitive, uint32 metric, uint32 vertices, sint32 count, uint32 colour);
sint32 sub_80093AC0(uint32 actor, uint32 centre, uint32 vertices, sint32 count);
sint32 sub_80094668(uint32 actor, uint32 packets, sint32 count);
uint32 sub_80094820(uint32 a1);
sint32 sub_80094888(void);
sint32 sub_8009498C(uint32 direction, uint32 output);
sint32 sub_80094DC0(sint32 a1);
sint32 sub_80094DEC(uint32 a1, sint32 a2, sint32 a3, sint32 a4, uint32 a9, sint32 a10, sint32 a11, uint32 a12);
sint32 sub_800950C4(uint32 a1);
sint32 sub_800952A4(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_80095464(uint32 a1, uint32 a2, sint32 a3);
sint32 sub_800959EC(uint32 a1, uint32 a2, uint32 a3, uint32 a4);
sint32 sub_80096708(uint32 a1);
sint32 sub_80096A30(uint32 a1);
sint32 sub_80096A90(uint32 actor, uint32 state, sint32 maximum, uint32 contacts, uint32 output_count);
sint32 sub_80097ED8(uint32 a1, uint32 a2);
uint32 sub_80097F98(uint32 actor);
sint32 sub_800BEB64(sint32 enabled);
uint32 sub_800BED04(uint32 a1, uint32 a2);
uint32 sub_800BED9C(uint32 a1, uint32 a2, uint32 a3);
sint32 sub_800BF02C(void);
uint32 sub_800BF09C(uint32 a1);
sint32 sub_800BF158(uint32 a1);
sint32 sub_800BF2A0(sint16 a1, sint16 a2);
sint32 sub_800BFC68(uint32 a1, sint16 a2, sint16 a3, sint16 a4);
sint32 sub_800C04A4(uint32 a1, sint16 a2, sint16 a3, sint16 a4, sint16 a9, sint32 a10, sint32 a11);
sint32 sub_800C087C(uint32 resource, sint16 index, sint16 volume, sint16 pan);
void sub_800C0A78(sint32 a1);
void sub_800C0C74(void);
void sub_800C0D4C(void);
sint32 sub_800C1234(sint32 a1, sint32 a2, sint16 a3, sint16 a4);
void sub_800C12E4(uint32 resource, sint16 index, sint16 target, sint16 duration, sint16 mode);
sint32 sub_800C19D0(uint32 resource, sint16 index, sint16 field);
sint32 sub_800C1B54(sint32 a1);
void sub_800C1CE0(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 steps);
void sub_800C2234(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 mode);
sint32 sub_800C277C(uint32 resource, sint16 index, sint16 field);
sint32 sub_800C2900(uint32 resource, sint16 voice);
void sub_800C2AA8(uint32 resource);
sint32 sub_800C2B84(uint32 resource, sint16 index);
sint32 sub_800C2C38(void);
sint32 sub_800C2C68(void);
sint32 sub_800C2C94(sint16 a1, sint16 a2);
sint32 sub_800C2D4C(void);
uint32 sub_800C2EE0(sint32 a1);
uint32 sub_800C2F28(sint32 identity);
uint32 sub_800C2FA8(sint32 a1);
sint32 sub_800C2FF4(void);
sint32 sub_800C302C(sint16 sequence_id);
sint32 sub_800C3074(void);
sint32 sub_800C30EC(uint32 row, sint16 left, sint16 right);
sint32 sub_800C31E8(uint32 resource, sint16 program_index, sint16 tone_index, sint16 input_left, sint16 input_right, uint32 output_left, uint32 output_right);
sint32 sub_800C3470(uint32 mask, sint16 ordinal);
sint32 sub_800C34C0(sint16 a1, sint16 a2, uint32 a3, uint32 a4, sint16 a9);
sint32 sub_800C3814(sint32 a1, sint16 a2);
sint32 sub_800C3A8C(sint16 a1);
uint32 sub_800C484C(sint16 kind, uint32 owner, sint16 index);
uint32 sub_800C4978(uint32 task);
uint32 sub_800C49DC(uint32 resource, sint16 index);
sint32 sub_800C4B1C(sint16 sequence, sint16 channel, sint16 token);
sint32 sub_800C5D04(uint8 a1);
sint32 sub_800C5D28(void);
uint32 sub_800C5D34(void);
void sub_800C5D58(sint16 volume, sint16 pan);
sint32 sub_800C5D68(void);
sint32 sub_800C5E64(void);
uint32 sub_800C5ED4(void);
uint32 sub_800C5F18(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
uint32 sub_800C6058(void);
sint32 sub_800C60B4(void);
sint32 sub_800C610C(uint32 a1);
uint32 sub_800C618C(sint32 a1, uint32 a2);
uint32 sub_800C6264(void);
uint32 sub_800C6298(sint32 a1);
sint32 sub_800C64C0(uint8 command, sint32 sector);
void sub_800C67CC(uint32 object, sint32 identity, uint32 palette_base, sint32 colour_sum);
uint32 sub_800C6A94(uint32 object);
sint32 sub_800C6D4C(sint32 left, sint32 right);
sint32 sub_800C6D90(sint32 numerator, sint32 denominator);
sint32 sub_800C6E48(uint32 a1, uint32 a2, sint32 a3);
void sub_800C6EAC(uint32 A0, uint32 a2);
sint32 sub_800C6F08(uint16 x, sint32 y, sint32 z);
void sub_800C6F44(uint32 matrix);
sint32 sub_800C720C(uint32 a1, uint32 a2);
void sub_800C733C(uint32 a1, uint32 a2, uint32 a3);
sint32 sub_800C7628(uint32 target, uint32 flags);
sint32 sub_800C777C(uint32 a1);
uint32 sub_800C77F4(uint32 target, sint32 mode, uint32 cancellation, uint32 argument);
void sub_800C7940(sint32 value);
uint32 sub_800C794C(void);
sint32 sub_800C7A58(uint32 object);
sint32 sub_800C7A8C(uint32 object);
sint32 sub_800C7B20(uint32 owner, uint32 object);
sint32 sub_800C7B68(uint32 owner, uint32 object);
sint32 sub_800C7BB0(uint32 owner, uint32 object);
sint32 sub_800C7BF8(uint32 owner, uint32 object);
sint32 sub_800C7C40(uint32 packet, uint32 colour, uint32 xy0, uint32 xy1, uint32 xy2);
uint32 sub_800C7C6C(uint32 packet, uint32 colour, uint32 xy0, uint32 uv0, uint32 xy1, uint32 uv1, uint32 xy2, uint32 uv2);
sint32 sub_800C7CB0(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 colour1, uint32 colour2);
sint32 sub_800C7CEC(uint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10);
sint32 sub_800C7D8C(uint32 packet, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour, uint32 texture, uint32 blend);
sint32 sub_800C7EE0(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 xy2, uint32 xy3, uint32 colour1, uint32 colour2, uint32 colour3);
sint32 sub_800C811C(uint32 packet, uint32 colour0, uint32 xy0, uint32 xy1, uint32 colour1);
sint32 sub_800C8148(uint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_800C818C(uint32 owner, uint32 object);
sint32 sub_800C8218(uint32 owner, uint32 object);
sint32 sub_800C82B8(void);
void sub_800C831C(sint32 a1);
sint32 sub_800C8328(uint32 object, sint32 identity);
void sub_800C83C4(void);
uint32 sub_800C84B4(uint32 head, uint32 packet);
sint32 sub_800C84F4(sint32 a1, sint8 a2);
sint32 sub_800C8A9C(uint32 callback, sint32 ticks, uint32 subject);
void sub_800C8BB0(uint8 a1);
sint32 sub_800C8C8C(uint32 view, uint32 matrix);
void sub_800C8D98(uint32 view);
uint32 sub_800C8EE8(uint32 ordering);
uint32 sub_800C9140(sint32 x, sint32 y, sint32 shape, sint32 depth, uint32 ordering, uint8 unscaled);
sint32 sub_800C956C(uint8 pass);
sint32 sub_800C964C(void);
uint32 sub_800C973C(uint32 a1, sint32 a2);
sint32 sub_800CA618(void);
uint32 sub_800CA6EC(void);
uint32 sub_800CA718(void);
uint32 sub_800CA750(void);
sint32 sub_800CA780(uint32 direction, uint32 rate, uint32 callback);
sint32 sub_800CA7FC(void);
sint32 sub_800CACF0(sint32 a1, uint32 a2);
sint32 sub_800CAD98(uint32 view, sint32 angle);
sint32 sub_800CADE4(uint32 size, uint32 extra);
sint32 sub_800CAED0(uint32 view, sint32 packet_count);
uint32 sub_800CB000(sint32 a1);
sint32 sub_800CB118(uint32 bytes);
uint32 sub_800CB1FC(void);
sint32 sub_800CB250(uint32 reference, uint32 offset, uint16 projection, uint32 ordering, uint8 layer, uint8 exponent, uint32 unused, uint32 output);
sint32 sub_800CB424(uint32 position, uint32 view, uint32 output);
void sub_800CB554(uint32 object);
sint32 sub_800CB570(uint32 view);
sint32 sub_800CB580(uint32 view, uint32 colour);
void sub_800CB5B8(sint16 depth, sint32 config);
sint32 sub_800CB5F8(void);
uint32 sub_800CB61C(void);
sint32 sub_800CB6DC(uint32 object, sint32 identity);
sint32 sub_800CB720(uint32 object, sint32 channel);
uint32 sub_800CB764(uint32 object);
uint32 sub_800CB7B0(uint32 object, sint32 identity, uint32 flags, uint32 channel, sint16 duration);
sint32 sub_800CB994(uint32 object, sint32 identity);
sint32 sub_800CBA34(uint32 a1, sint32 a2);
sint32 sub_800CBBD8(uint32 model);
sint32 sub_800CBC7C(void);
sint32 sub_800CBCB8(uint32 object, sint32 identity, uint32 point, uint32 output, uint8 world);
sint32 sub_800CBF10(uint32 object, uint32 parent);
sint32 sub_800CBF44(uint32 a1, uint32 a2, sint32 a3, sint32 a4);
sint32 sub_800CC214(uint32 value);
void sub_800CC47C(void);
void sub_800CC678(uint32 records, sint16 count);
void sub_800CC700(void);
uint32 sub_800CC7C4(uint32 first_field, uint32 second_field, uint8 mode, uint8 kind, sint32 priority);
sint32 sub_800CCA38(uint32 a1, uint32 a2, uint32 a3);
uint32 sub_800CCB40(void);
sint32 sub_800CCBE8(uint32 object);
sint32 sub_800CCC08(uint32 object, sint32 ticks);
sint32 sub_800CCC8C(uint32 object, sint32 ticks, uint32 colour);
sint32 sub_800CCCD4(uint32 position);
sint32 sub_800CCDA8(void);
sint32 sub_800CCDD0(uint32 position, uint32 axis, uint32 normal, uint32 texture, sint32 mode);
sint32 sub_800CD1EC(uint32 object);
sint32 sub_800CD230(uint32 object, sint32 identity, sint32 target);
void sub_800CD35C(uint32 matrix);
void sub_800CD608(uint32 object);
void sub_800CD61C(uint32 object, uint32 value);
void sub_800CD624(uint32 object, uint16 flags, uint32 value);
uint32 sub_800CD630(uint32 slot);
uint32 sub_800CD68C(uint32 slot);
sint32 sub_800CD6D8(uint32 object);
void sub_800CD710(uint32 object, uint32 value, uint8 enabled);
void sub_800CD724(uint32 object, uint32 first, uint32 second, uint32 third);
void sub_800CD808(sint32 first, sint32 second);
void sub_800CD818(sint16 value);
sint32 sub_800CD824(uint32 callback);
sint32 sub_800CD90C(uint32 callback);
sint32 sub_800CD9F4(uint32 callback);
sint32 sub_800CDA34(uint32 callback);
sint32 sub_800CDA74(uint8 enabled);
sint32 sub_800CDAB0(void);
uint32 sub_800CDB34(uint32 callback);
uint32 sub_800CDB60(void);
uint32 sub_800CDBC8(uint32 primitive, sint32 depth);
sint32 sub_800CDE88(uint32 view, uint32 node, sint32 index);
void sub_800CEDA4(uint32 A0);
uint32 sub_800CF06C(sint32 maximum_depth, sint32 horizontal_limit);
uint32 sub_800CF5AC(uint32 texture, uint32 output);
sint32 sub_800CFC08(void);
sint32 sub_800D0000(void);
sint32 sub_800D0058(uint32 view, uint32 node, sint32 ordering_index);
void sub_800D0D90(uint32 resource);
uint32 sub_800D0DA8(uint32 arg0);
sint32 sub_800D0F08(uint32 owner, uint32 sequence, uint8 publish);
uint32 sub_800D1608(uint32 a1, uint32 a2);
uint32 sub_800D1898(sint32 a1, sint32 a2);
void sub_800D1910(sint32 A0, sint32 A1, sint32 A2);
void sub_800D1924(uint32 matrix);
void sub_800D2168(uint32 A0);
sint32 sf_callbacks_page_4(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x80091D08u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_80091D08(args[0]);
        return 1;
    case 0x8009268Cu:
        *result = sub_8009268C();
        return 1;
    case 0x800922B8u:
        *result = sub_800922B8();
        return 1;
    case 0x80092308u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = sub_80092308(args[0], args[1]);
        return 1;
    case 0x80092590u:
        *result = (uint32)sub_80092590();
        return 1;
    case 0x800932ACu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800932AC((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x80093530u:
        *result = (uint32)sub_80093530();
        return 1;
    case 0x80093540u:
        *result = (uint32)sub_80093540();
        return 1;
    case 0x800937DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800937DC(args[0], args[1]);
        return 1;
    case 0x800938CCu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800938CC(args[0], args[1], args[2], (sint32)args[3], args[4]);
        return 1;
    case 0x80093AC0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_80093AC0((uint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]);
        return 1;
    case 0x80094668u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80094668((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80094820u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80094820((uint32)args[0]);
        return 1;
    case 0x80094888u:
        *result = (uint32)sub_80094888();
        return 1;
    case 0x8009498Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_8009498C(args[0], args[1]);
        return 1;
    case 0x80094DC0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80094DC0((sint32)args[0]);
        return 1;
    case 0x80094DECu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sub_80094DEC((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (uint32)args[4], (sint32)args[5], (sint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800950C4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800950C4((uint32)args[0]);
        return 1;
    case 0x800952A4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800952A4((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x80095464u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_80095464((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800959ECu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800959EC((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x80096708u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80096708((uint32)args[0]);
        return 1;
    case 0x80096A30u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80096A30((uint32)args[0]);
        return 1;
    case 0x80096A90u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_80096A90((uint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x80097ED8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80097ED8((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x80097F98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80097F98((uint32)args[0]);
        return 1;
    case 0x800BEB64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800BEB64((sint32)args[0]);
        return 1;
    case 0x800BED04u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800BED04((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800BED9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800BED9C((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800BF02Cu:
        *result = (uint32)sub_800BF02C();
        return 1;
    case 0x800BF09Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800BF09C((uint32)args[0]);
        return 1;
    case 0x800BF158u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800BF158((uint32)args[0]);
        return 1;
    case 0x800BF2A0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800BF2A0((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800BFC68u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800BFC68((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x800C04A4u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_800C04A4((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4], (sint32)args[5], (sint32)args[6]);
        return 1;
    case 0x800C087Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800C087C(args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x800C0A78u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C0A78((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C0C74u:
        sub_800C0C74(); *result = 0;
        return 1;
    case 0x800C0D4Cu:
        sub_800C0D4C(); *result = 0;
        return 1;
    case 0x800C1234u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800C1234((sint32)args[0], (sint32)args[1], (sint16)args[2], (sint16)args[3]);
        return 1;
    case 0x800C12E4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800C12E4(args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x800C19D0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C19D0(args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800C1B54u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C1B54((sint32)args[0]);
        return 1;
    case 0x800C1CE0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800C1CE0((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x800C2234u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800C2234((uint32)args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4]); *result = 0;
        return 1;
    case 0x800C277Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C277C(args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800C2900u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C2900((uint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800C2AA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C2AA8((uint32)args[0]); *result = 0;
        return 1;
    case 0x800C2B84u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C2B84(args[0], (sint16)args[1]);
        return 1;
    case 0x800C2C38u:
        *result = (uint32)sub_800C2C38();
        return 1;
    case 0x800C2C68u:
        *result = (uint32)sub_800C2C68();
        return 1;
    case 0x800C2C94u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C2C94((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800C2D4Cu:
        *result = (uint32)sub_800C2D4C();
        return 1;
    case 0x800C2EE0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C2EE0((sint32)args[0]);
        return 1;
    case 0x800C2F28u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C2F28((sint32)args[0]);
        return 1;
    case 0x800C2FA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C2FA8((sint32)args[0]);
        return 1;
    case 0x800C2FF4u:
        *result = (uint32)sub_800C2FF4();
        return 1;
    case 0x800C302Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C302C((sint16)args[0]);
        return 1;
    case 0x800C3074u:
        *result = (uint32)sub_800C3074();
        return 1;
    case 0x800C30ECu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C30EC(args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800C31E8u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_800C31E8(args[0], (sint16)args[1], (sint16)args[2], (sint16)args[3], (sint16)args[4], args[5], args[6]);
        return 1;
    case 0x800C3470u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C3470(args[0], (sint16)args[1]);
        return 1;
    case 0x800C34C0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800C34C0((sint16)args[0], (sint16)args[1], (uint32)args[2], (uint32)args[3], (sint16)args[4]);
        return 1;
    case 0x800C3814u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C3814((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800C3A8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C3A8C((sint16)args[0]);
        return 1;
    case 0x800C484Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = sub_800C484C((sint16)args[0], args[1], (sint16)args[2]);
        return 1;
    case 0x800C4978u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800C4978(args[0]);
        return 1;
    case 0x800C49DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = sub_800C49DC(args[0], (sint16)args[1]);
        return 1;
    case 0x800C4B1Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C4B1C((sint16)args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800C5D04u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C5D04((uint8)args[0]);
        return 1;
    case 0x800C5D28u:
        *result = (uint32)sub_800C5D28();
        return 1;
    case 0x800C5D34u:
        *result = (uint32)sub_800C5D34();
        return 1;
    case 0x800C5D58u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800C5D58((sint16)args[0], (sint16)args[1]); *result = 0;
        return 1;
    case 0x800C5D68u:
        *result = (uint32)sub_800C5D68();
        return 1;
    case 0x800C5E64u:
        *result = (uint32)sub_800C5E64();
        return 1;
    case 0x800C5ED4u:
        *result = (uint32)sub_800C5ED4();
        return 1;
    case 0x800C5F18u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800C5F18((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800C6058u:
        *result = (uint32)sub_800C6058();
        return 1;
    case 0x800C60B4u:
        *result = (uint32)sub_800C60B4();
        return 1;
    case 0x800C610Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C610C((uint32)args[0]);
        return 1;
    case 0x800C618Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C618C((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C6264u:
        *result = (uint32)sub_800C6264();
        return 1;
    case 0x800C6298u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C6298((sint32)args[0]);
        return 1;
    case 0x800C64C0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C64C0((uint8)args[0], (sint32)args[1]);
        return 1;
    case 0x800C6510u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800C6510((uint32)args[0], (uint32)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800C67CCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800C67CC((uint32)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800C6A94u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800C6A94(args[0]);
        return 1;
    case 0x800C6D4Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C6D4C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C6D90u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C6D90((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C6E48u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C6E48((uint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C6EACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800C6EAC((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x800C6F08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800C6F08((uint16)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800C6F44u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C6F44((uint32)args[0]); *result = 0;
        return 1;
    case 0x800C720Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C720C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C733Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800C733C((uint32)args[0], (uint32)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800C7628u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C7628((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C777Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C777C((uint32)args[0]);
        return 1;
    case 0x800C77F4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = sub_800C77F4(args[0], (sint32)args[1], args[2], args[3]);
        return 1;
    case 0x800C7940u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C7940((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C794Cu:
        *result = (uint32)sub_800C794C();
        return 1;
    case 0x800C7A58u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C7A58((uint32)args[0]);
        return 1;
    case 0x800C7A8Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C7A8C((uint32)args[0]);
        return 1;
    case 0x800C7B20u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C7B20((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7B68u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C7B68((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7BB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C7BB0((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7BF8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C7BF8((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C7C40u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800C7C40((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x800C7C6Cu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sub_800C7C6C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800C7CB0u:
        if (argc < 7u) sf_callback_arity_error(target, 7u, argc);
        *result = (uint32)sub_800C7CB0((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6]);
        return 1;
    case 0x800C7CECu:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800C7CEC((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5]);
        return 1;
    case 0x800C7D8Cu:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sub_800C7D8C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800C7EE0u:
        if (argc < 9u) sf_callback_arity_error(target, 9u, argc);
        *result = (uint32)sub_800C7EE0((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint32)args[6], (uint32)args[7], (uint32)args[8]);
        return 1;
    case 0x800C811Cu:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800C811C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
        return 1;
    case 0x800C8148u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800C8148((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800C818Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C818C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C8218u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C8218((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C82B8u:
        *result = (uint32)sub_800C82B8();
        return 1;
    case 0x800C831Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C831C((sint32)args[0]); *result = 0;
        return 1;
    case 0x800C8328u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C8328((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800C83C4u:
        sub_800C83C4(); *result = 0;
        return 1;
    case 0x800C84B4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C84B4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C84F4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C84F4((sint32)args[0], (sint8)args[1]);
        return 1;
    case 0x800C8A9Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = sub_800C8A9C(args[0], args[1], args[2]);
        return 1;
    case 0x800C8BB0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C8BB0((uint8)args[0]); *result = 0;
        return 1;
    case 0x800C8C8Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C8C8C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800C8D98u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800C8D98((uint32)args[0]); *result = 0;
        return 1;
    case 0x800C8EE8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C8EE8((uint32)args[0]);
        return 1;
    case 0x800C9140u:
        if (argc < 6u) sf_callback_arity_error(target, 6u, argc);
        *result = (uint32)sub_800C9140((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (uint32)args[4], (uint8)args[5]);
        return 1;
    case 0x800C956Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800C956C((uint8)args[0]);
        return 1;
    case 0x800C964Cu:
        *result = (uint32)sub_800C964C();
        return 1;
    case 0x800C973Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800C973C((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CA618u:
        *result = (uint32)sub_800CA618();
        return 1;
    case 0x800CA6ECu:
        *result = (uint32)sub_800CA6EC();
        return 1;
    case 0x800CA718u:
        *result = (uint32)sub_800CA718();
        return 1;
    case 0x800CA750u:
        *result = (uint32)sub_800CA750();
        return 1;
    case 0x800CA780u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CA780((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CA7FCu:
        *result = (uint32)sub_800CA7FC();
        return 1;
    case 0x800CACF0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CACF0((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CAD98u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CAD98((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CADE4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CADE4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CAED0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CAED0((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB000u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CB000((sint32)args[0]);
        return 1;
    case 0x800CB118u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CB118((uint32)args[0]);
        return 1;
    case 0x800CB1FCu:
        *result = sub_800CB1FC();
        return 1;
    case 0x800CB250u:
        if (argc < 8u) sf_callback_arity_error(target, 8u, argc);
        *result = (uint32)sub_800CB250((uint32)args[0], (uint32)args[1], (uint16)args[2], (uint32)args[3], (uint8)args[4], (uint8)args[5], (uint32)args[6], (uint32)args[7]);
        return 1;
    case 0x800CB424u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CB424((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CB554u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CB554((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CB570u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CB570((uint32)args[0]);
        return 1;
    case 0x800CB580u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CB580((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CB5B8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800CB5B8((sint16)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800CB5F8u:
        *result = (uint32)sub_800CB5F8();
        return 1;
    case 0x800CB61Cu:
        *result = (uint32)sub_800CB61C();
        return 1;
    case 0x800CB6DCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CB6DC((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB720u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CB720((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CB764u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CB764((uint32)args[0]);
        return 1;
    case 0x800CB7B0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800CB7B0((uint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3], (sint16)args[4]);
        return 1;
    case 0x800CB994u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CB994((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CBA34u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CBA34((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CBBD8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CBBD8((uint32)args[0]);
        return 1;
    case 0x800CBC7Cu:
        *result = (uint32)sub_800CBC7C();
        return 1;
    case 0x800CBCB8u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800CBCB8((uint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3], (uint8)args[4]);
        return 1;
    case 0x800CBF10u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CBF10((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CBF44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800CBF44((uint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x800CC214u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CC214((uint32)args[0]);
        return 1;
    case 0x800CC47Cu:
        sub_800CC47C(); *result = 0;
        return 1;
    case 0x800CC678u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800CC678((uint32)args[0], (sint16)args[1]); *result = 0;
        return 1;
    case 0x800CC700u:
        sub_800CC700(); *result = 0;
        return 1;
    case 0x800CC7C4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800CC7C4((uint32)args[0], (uint32)args[1], (uint8)args[2], (uint8)args[3], (sint32)args[4]);
        return 1;
    case 0x800CCA38u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CCA38((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CCB40u:
        *result = (uint32)sub_800CCB40();
        return 1;
    case 0x800CCBE8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CCBE8((uint32)args[0]);
        return 1;
    case 0x800CCC08u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CCC08((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CCC8Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CCC8C((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CCCD4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CCCD4((uint32)args[0]);
        return 1;
    case 0x800CCDA8u:
        *result = (uint32)sub_800CCDA8();
        return 1;
    case 0x800CCDD0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        *result = (uint32)sub_800CCDD0((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (sint32)args[4]);
        return 1;
    case 0x800CD1ECu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD1EC((uint32)args[0]);
        return 1;
    case 0x800CD230u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CD230((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800CD35Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CD35C((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CD608u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CD608((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CD61Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800CD61C((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x800CD624u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800CD624((uint32)args[0], (uint16)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800CD630u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD630((uint32)args[0]);
        return 1;
    case 0x800CD68Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD68C((uint32)args[0]);
        return 1;
    case 0x800CD6D8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD6D8((uint32)args[0]);
        return 1;
    case 0x800CD710u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800CD710((uint32)args[0], (uint32)args[1], (uint8)args[2]); *result = 0;
        return 1;
    case 0x800CD724u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800CD724((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]); *result = 0;
        return 1;
    case 0x800CD734u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800CD734(args[0]);
        return 1;
    case 0x800CD790u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800CD790(args[0]);
        return 1;
    case 0x800CD808u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800CD808((sint32)args[0], (sint32)args[1]); *result = 0;
        return 1;
    case 0x800CD818u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CD818((sint16)args[0]); *result = 0;
        return 1;
    case 0x800CD824u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD824((uint32)args[0]);
        return 1;
    case 0x800CD90Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD90C((uint32)args[0]);
        return 1;
    case 0x800CD9F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CD9F4((uint32)args[0]);
        return 1;
    case 0x800CDA34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CDA34((uint32)args[0]);
        return 1;
    case 0x800CDA74u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CDA74((uint8)args[0]);
        return 1;
    case 0x800CDAB0u:
        *result = (uint32)sub_800CDAB0();
        return 1;
    case 0x800CDB34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CDB34((uint32)args[0]);
        return 1;
    case 0x800CDB60u:
        *result = (uint32)sub_800CDB60();
        return 1;
    case 0x800CDBC8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CDBC8((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CDE88u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CDE88(args[0], args[1], (sint32)args[2]);
        return 1;
    case 0x800CEDA4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800CEDA4((uint32)args[0]); *result = 0;
        return 1;
    case 0x800CF06Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CF06C((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CF0E4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800CF0E4(args[0], args[1], args[2], (sint32)args[3]);
        return 1;
    case 0x800CF5ACu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CF5AC((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800CF77Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800CF77C((uint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800CF98Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CF98C((sint32)args[0]);
        return 1;
    case 0x800CF9E8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800CF9E8((sint32)args[0]);
        return 1;
    case 0x800CFC08u:
        *result = (uint32)sub_800CFC08();
        return 1;
    case 0x800CFDB0u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800CFDB0((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800CFE64u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800CFE64((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800D0000u:
        *result = (uint32)sub_800D0000();
        return 1;
    case 0x800D0028u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D0028((sint32)args[0]);
        return 1;
    case 0x800D0058u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D0058(args[0], args[1], (sint32)args[2]);
        return 1;
    case 0x800D0D90u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D0D90((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D0DA8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800D0DA8((uint32)args[0]);
        return 1;
    case 0x800D0F08u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800D0F08((uint32)args[0], (uint32)args[1], (uint8)args[2]);
        return 1;
    case 0x800D1608u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D1608((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800D1898u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800D1898((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800D1910u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800D1910((sint32)args[0], (sint32)args[1], (sint32)args[2]); *result = 0;
        return 1;
    case 0x800D1924u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D1924((uint32)args[0]); *result = 0;
        return 1;
    case 0x800D1BE0u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        sub_800D1BE0((uint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]); *result = 0;
        return 1;
    case 0x800D2168u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800D2168((uint32)args[0]); *result = 0;
        return 1;
    default: return 0;
    }
}
