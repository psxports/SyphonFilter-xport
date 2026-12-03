#include "game_draft.h"
#include "batch.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
uint32 sub_8001457C(void);
void sub_800145B4(void);
sint32 sub_80014B3C(void);
sint32 sub_80014D24(uint32 a1);
uint32 sub_80014D6C(uint32 requested_phase);
uint32 sub_80014FF8(void);
uint32 sub_80015364(uint32 a1, uint32 a2, sint32 a3, sint32 a4, sint32 a9, sint32 a10, sint32 a11, sint32 a12);
void sub_800156DC(uint32 source, uint32 destination);
uint32 sub_80015850(const char *filename, uint32 destination_slot_guest, uint32 size);
uint32 sub_80015A00(const char *filename, uint32 destination, uint32 buffered);
void sub_80015B68(const char *filename, uint32 buffered);
void sub_80015E80(uint32 a1, sint32 a2);
void sub_80016020(uint32 a1);
void sub_80016094(void);
uint32 sub_80016160(void);
sint32 sub_80016184(sint8 a1);
sint32 sub_8001625C(void);
uint32 sub_8001629C(void);
sint32 sub_800164AC(void);
uint32 sub_80016568(uint32 a1);
uint32 sub_800167EC(void);
uint32 sub_80016834(uint32 callback, sint32 ticks, uint32 subject, uint32 previous_result);
void sub_80016994(void);
sint32 sub_80016A14(sint32 a1);
void sub_80016A58(void);
sint32 sub_80016A64(uint32 output_slot);
sint32 sub_80016AE0(sint32 a1, uint32 a2);
uint32 sub_80016AFC(void);
uint32 sub_80016B98(void);
uint32 sub_80016D34(uint32 entity);
void sub_80016DA0(uint32 entity);
sint32 sub_80016E68(void);
sint32 sub_80016EDC(void);
void sub_80016F88(void);
sint32 sub_80016F90(sint32 a1);
sint32 sub_8001704C(sint32 a1, uint32 a2);
uint32 sub_800170D8(sint32 index, uint32 output);
sint32 sub_80017140(sint32 a1, uint32 a2, uint32 a3);
sint32 sub_800171A8(uint32 a1, sint32 a2, sint32 a3);
sint32 sub_80017244(sint32 a1, sint32 a2);
sint32 sub_80017270(sint32 a1, uint32 a2);
uint32 sub_800172B4(sint16 index);
sint32 sub_80017390(void);
void sub_800173A0(uint32 flag_address, uint32 context_slot);
uint32 sub_800173EC(void);
uint32 sub_8001745C(uint32 value);
uint32 sub_8001746C(uint32 value);
uint32 sub_8001747C(uint32 value);
sint32 sub_80017530(uint32 text, sint32 width);
sint32 sub_80017778(void);
sint32 sub_80017844(void);
void sub_80017890(void);
void sub_80017904(void);
uint32 sub_80017D78(void);
uint32 sub_80017EA4(void);
uint32 sub_80017ED8(uint32 event, sint16 object_index, uint32 previous_result);
void sub_80017FE4(uint32 a1);
void sub_80018008(void);
sint32 sub_80018014(uint32 object, uint32 model, uint32 position, uint32 angles, sint32 projection, uint32 ordering, uint8 layer, uint32 distance, uint32 descriptor, uint32 defaults, uint8 register_object, uint8 visible);
sint32 sub_800182C0(uint32 a1, uint8 a2);
sint32 sub_80018388(uint32 context, uint8 mode);
uint32 sub_800183D4(uint32 context, uint8 mode);
sint32 sub_80018430(uint32 a1, uint32 a2);
sint32 sub_800184BC(uint32 object, uint32 descriptor, uint32 defaults);
void sub_80018804(uint32 a1, sint32 a2, uint32 a3);
void sub_8001888C(uint32 a1, sint32 a2, uint32 a3);
sint32 sub_80018964(sint32 a1, sint32 a2);
sint32 sub_80018994(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_800189FC(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
sint32 sub_80018A70(sint32 a1, uint32 a2, sint32 a3, sint32 a4);
sint32 sub_80018C0C(sint32 a1, sint32 a2, sint32 a3, sint32 a4, sint32 a9);
sint32 sub_80018C6C(sint32 a1, sint32 a2, sint32 a3);
sint32 sub_80018D68(uint32 a1, uint32 a2, uint32 a3, sint32 a4);
sint32 sub_80018E78(sint32 a1, uint32 output);
sint32 sub_80018F3C(sint32 a1, uint32 output);
sint32 sub_80018FB8(uint32 a1, sint32 a2);
sint32 sub_8001902C(uint32 a1, sint32 a2);
sint32 sub_800191F0(uint32 a1, sint32 a2);
uint32 sub_80019550(uint32 object, uint32 output);
sint32 sub_800195D8(uint32 a1, uint32 a2);
sint32 sub_80019630(sint32 angle, uint32 output);
sint32 sub_800196AC(sint32 a1, sint32 a2, uint32 a3);
sint32 sub_800196E4(uint32 a1, uint32 a2);
sint32 sub_80019768(sint32 a1, uint32 a2, sint32 a3, uint32 a4);
sint32 sub_8001987C(sint32 a1, uint32 a2, sint8 a3, uint32 a4);
sint32 sub_800198CC(sint32 a1, uint32 a2, sint8 a3, uint32 a4);
sint32 sub_80019954(sint32 a1);
sint32 sub_80019A3C(uint32 a1, uint32 a2, sint8 a3);
sint32 sub_80019B94(sint32 a1, sint32 a2, uint32 a3);
void sub_80019D60(uint32 a1);
void sub_80019DBC(sint32 a1);
sint32 sub_80019E18(uint32 a1);
sint32 sub_80019F24(sint32 a1);
sint32 sub_8001A0A4(sint32 a1);
sint32 sub_8001A7AC(uint32 a1);
sint32 sub_8001A924(uint32 a1);
sint32 sub_8001ABE4(uint32 a1);
sint32 sub_8001AF64(void);
sint32 sub_8001B040(void);
sint32 sub_8001B120(uint32 a1);
sint32 sub_8001B224(uint32 a1, uint32 a2);
sint32 sub_8001B51C(void);
sint32 sub_8001B584(sint32 a1, sint32 a2, sint8 a3);
sint32 sub_8001C780(sint32 kind, uint8 enabled, uint32 *selected);
sint32 sub_8001C838(sint32 a1, sint8 a2);
sint32 sub_8001C950(void);
sint32 sub_8001C960(sint32 a1);
sint32 sub_8001C978(void);
sint32 sub_8001C9A0(void);
void sub_8001C9C8(sint32 a1);
sint32 sub_8001C9D8(sint32 a1);
sint32 sub_8001C9F0(uint8 enabled, uint32 object, sint8 reset);
sint32 sub_8001CA84(uint8 enabled, uint32 object, sint8 reset);
sint32 sub_8001CB20(uint8 enabled, uint32 context, uint32 target, uint8 mode);
sint32 sub_8001CC64(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag);
sint32 sub_8001CDAC(uint8 enabled, uint32 entity, uint32 other, uint8 flag);
sint32 sub_8001CEF0(uint8 enabled, uint32 context, uint8 mode);
sint32 sub_8001CF84(uint8 enabled, uint32 context, uint8 mode);
uint32 sub_8001D0AC(uint8 enabled, uint32 property, uint32 position, uint32 payload, uint8 flag);
uint32 sub_8001D1F0(uint8 enabled, uint32 entity, uint32 other, uint8 flag);
uint32 sub_8001D29C(uint32 index, uint32 value, uint32 optional_a, uint32 optional_b, uint32 first, uint32 second, uint8 flag);
sint32 sub_8001D384(sint32 kind, uint32 subtype, uint32 entity, uint32 other, uint32 first, uint32 second, uint32 payload, uint8 enabled, uint8 flag);
sint32 sub_8001D494(uint8 enabled, uint32 subtype, uint32 entity, uint32 other, uint32 first, uint32 second, uint32 payload, uint8 flag);
sint32 sub_8001D5A4(void);
sint32 sub_8001D5AC(void);
sint32 sub_8001D924(uint32 a1);
sint32 sub_8001D9A4(void);
sint32 sub_8001E314(void);
sint32 sub_8001E350(void);
sint32 sub_8001E710(uint32 output_address);
sint32 sub_8001E8A4(void);
sint32 sub_8001EE00(void);
sint32 sub_8001F1B8(void);
sint32 sub_8001FB0C(uint32 a1);
sint32 sub_8001FCC4(void);
sint32 sub_80020100(uint8 enabled, uint32 object);
sint32 sub_80020180(uint8 enabled);
sint32 sub_800201A8(uint8 enabled, uint32 object);
sint32 sub_800201DC(void);
sint32 sub_800201F0(void);
sint32 sub_80020210(void);
sint32 sub_80020258(void);
uint32 sub_80020514(sint32 a1, uint32 a2);
uint32 sub_80020578(sint32 a1, uint32 a2);
uint32 sub_8002062C(uint32 output);
sint32 sub_80020714(void);
uint32 sub_80020724(uint32 slot, sint32 priority, sint32 type, uint32 payload, uint32 external_transform, uint32 position, uint32 previous_result);
uint32 sub_800208F4(uint32 kind, uint32 coordinates, uint32 payload);
uint32 sub_80020990(uint32 enabled, uint32 kind, uint32 coordinates, uint32 payload);
uint32 sub_80020A8C(uint32 kind, uint32 coordinates, uint32 payload);
sint32 sub_80020B70(uint32 first, uint32 second, uint32 third);
uint32 sub_80020BC0(uint32 entity);
uint32 sub_80020F48(uint32 source, uint32 follower);
uint32 sub_800212E4(uint32 callback);
void sub_8002134C(uint32 a1);
sint32 sub_80021B68(uint32 a1, uint32 a2, sint32 a3);
uint32 sub_80021FC4(void);
uint32 sub_80022024(uint8 enabled);
uint32 sub_800220D4(uint32 mode);
sint32 sub_80022120(void);
sint32 sub_8002234C(uint32 resource);
void sub_800223BC(uint32 mode);
void sub_800223CC(uint32 mode);
sint32 sub_800223E0(uint32 entity, sint32 scale, uint8 enabled);
sint32 sub_8002254C(uint32 entity, uint32 vector);
sint32 sub_80022940(sint32 a1);
sint32 sub_80022994(uint32 entity);
sint32 sub_800229F0(uint32 entity, sint32 index, uint32 output);
sint32 sub_80022AA8(uint32 entity, sint32 index);
uint32 sub_80022D10(uint32 entity, uint32 request, uint32 mode, uint8 pingpong, sint16 first, sint16 last, uint8 *changed);
uint32 sub_80023130(uint32 entity, uint32 request, uint32 mode, uint32 complete_output, uint32 changed_output);
sint32 sub_80023214(uint32 entity, sint32 mode);
sint32 sub_800232E0(sint16 identity, sint32 event);
void sub_8002337C(uint32 a1);
void sub_80024278(uint32 value);
uint32 sub_80024284(sint16 identity);
sint32 sub_800243FC(sint16 identity, uint8 enabled);
sint32 sub_80024604(sint16 identity);
sint32 sub_8002462C(sint16 identity);
uint32 sub_80025204(sint32 actor, sint32 event);
uint32 sub_800258B4(sint16 identity, sint32 mode);
sint32 sub_80025B90(sint16 a1, sint32 a2);
sint32 sub_80025C04(void);
sint32 sub_80025D04(sint16 identity);
void sub_80025DFC(uint32 entity, uint32 event);
sint32 sub_80027A4C(sint16 identity);
sint32 sub_80027AB8(sint16 a1, sint32 a2);
sint32 sub_80027C4C(void);
sint32 sub_80027C54(uint32 entity);
sint32 sub_80027D3C(void);
sint32 sub_80027DCC(void);
uint32 sub_80027DF8(void);
uint32 sub_80027E2C(void);
uint32 sub_80027E50(uint32 mask, uint32 event);
uint32 sub_800282C4(uint32 data, sint32 selector, sint32 parameter);
uint32 sub_8002833C(uint32 entity, uint32 data, uint32 state, sint32 parameter);
sint32 sub_800283E0(uint32 entity, uint32 property, uint32 state);
uint32 sub_800284C8(uint32 entity, uint32 data, uint32 state, sint32 parameter);
uint32 sub_80028720(uint32 actor, sint32 previous_index, sint32 next_index);
sint32 sub_800287AC(uint32 entity, uint32 data, uint32 state);
sint32 sub_800288BC(sint32 a1, sint32 a2, sint32 a3, sint32 a4);
uint32 sub_80028A98(sint32 identity);
uint32 sub_80028C7C(sint32 a1);
sint32 sub_80028F04(uint32 a1, sint32 a2);
uint32 sub_80028F3C(sint32 identity, sint32 event);
uint32 sub_80029048(uint32 actor, uint32 data, uint32 state, sint32 parameter);
uint32 sub_800297A8(uint32 actor);
sint32 sub_80029924(uint32 actor, uint32 queue);
sint32 sub_80029CC4(uint32 a1);
void sub_80029D88(void);
void sub_80029E40(void);
sint32 sub_80029E48(uint32 state);
sint32 sub_80029E70(void);
sint32 sub_80029EF4(sint32 channel, uint32 event, uint32 object);
sint32 sub_80029F34(sint32 channel, uint32 object);
uint32 sub_80029F74(uint32 queue, uint32 channel, uint32 event, uint32 entity);
sint32 sub_80029FD4(uint32 queue, sint32 channel, sint32 unused, uint32 entity);
void sub_8002A0A4(uint32 queue);
uint32 sub_8002A3F4(uint32 value);

sint32 sf_callbacks_page_0(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target)
    {
        case 0x80031858u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80031858(args[0]);
            return 1;
        case 0x8001457Cu:
            *result = (uint32)sub_8001457C();
            return 1;
        case 0x800145B4u:
            sub_800145B4();
            *result = 0;
            return 1;
        case 0x80014B3Cu:
            *result = (uint32)sub_80014B3C();
            return 1;
        case 0x80014D24u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80014D24((uint32)args[0]);
            return 1;
        case 0x80014D6Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80014D6C((uint32)args[0]);
            return 1;
        case 0x80014FF8u:
            *result = (uint32)sub_80014FF8();
            return 1;
        case 0x80015364u:
            if (argc < 8u)
                sf_callback_arity_error(target, 8u, argc);
            *result = (uint32)sub_80015364((uint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (sint32)args[7]);
            return 1;
        case 0x800156DCu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            sub_800156DC(args[0], args[1]);
            *result = 0;
            return 1;
        case 0x80015850u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80015850(SF_DRAFT_PTR(const char, args[0]), (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80015A00u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80015A00(SF_DRAFT_PTR(const char, args[0]), (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80015B68u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            sub_80015B68(SF_DRAFT_PTR(const char, args[0]), (uint32)args[1]);
            *result = 0;
            return 1;
        case 0x80015CD0u:
            *result = (uint32)sub_80015CD0();
            return 1;
        case 0x80015CE0u:
            *result = (uint32)sub_80015CE0();
            return 1;
        case 0x80015E80u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            sub_80015E80((uint32)args[0], (sint32)args[1]);
            *result = 0;
            return 1;
        case 0x80016020u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80016020((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80016094u:
            sub_80016094();
            *result = 0;
            return 1;
        case 0x80016160u:
            *result = (uint32)sub_80016160();
            return 1;
        case 0x80016184u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016184((sint8)args[0]);
            return 1;
        case 0x8001625Cu:
            *result = (uint32)sub_8001625C();
            return 1;
        case 0x8001629Cu:
            *result = (uint32)sub_8001629C();
            return 1;
        case 0x800164ACu:
            *result = (uint32)sub_800164AC();
            return 1;
        case 0x80016568u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016568((uint32)args[0]);
            return 1;
        case 0x800167ECu:
            *result = (uint32)sub_800167EC();
            return 1;
        case 0x80016834u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = sub_80016834(args[0], args[1], args[2], args[3]);
            return 1;
        case 0x80016994u:
            sub_80016994();
            *result = 0;
            return 1;
        case 0x80016A14u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016A14((sint32)args[0]);
            return 1;
        case 0x80016A58u:
            sub_80016A58();
            *result = 0;
            return 1;
        case 0x80016A64u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016A64((uint32)args[0]);
            return 1;
        case 0x80016AE0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80016AE0((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80016AFCu:
            *result = (uint32)sub_80016AFC();
            return 1;
        case 0x80016B98u:
            *result = (uint32)sub_80016B98();
            return 1;
        case 0x80016BFCu:
            *result = sub_80016BFC();
            return 1;
        case 0x80016CE4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = sub_80016CE4(args[0]);
            return 1;
        case 0x80016D34u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016D34((uint32)args[0]);
            return 1;
        case 0x80016DA0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80016DA0((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80016E68u:
            *result = (uint32)sub_80016E68();
            return 1;
        case 0x80016EDCu:
            *result = (uint32)sub_80016EDC();
            return 1;
        case 0x80016F88u:
            sub_80016F88();
            *result = 0;
            return 1;
        case 0x80016F90u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80016F90((sint32)args[0]);
            return 1;
        case 0x8001704Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_8001704C((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800170D8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800170D8((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80017140u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80017140((sint32)args[0], (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x800171A8u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800171A8((uint32)args[0], (sint32)args[1], (sint32)args[2]);
            return 1;
        case 0x80017244u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80017244((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80017270u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80017270((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800172B4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_800172B4((sint16)args[0]);
            return 1;
        case 0x80017390u:
            *result = (uint32)sub_80017390();
            return 1;
        case 0x800173A0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            sub_800173A0((uint32)args[0], (uint32)args[1]);
            *result = 0;
            return 1;
        case 0x800173ECu:
            *result = (uint32)sub_800173EC();
            return 1;
        case 0x8001745Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001745C((uint32)args[0]);
            return 1;
        case 0x8001746Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001746C((uint32)args[0]);
            return 1;
        case 0x8001747Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001747C((uint32)args[0]);
            return 1;
        case 0x80017530u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80017530((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80017778u:
            *result = (uint32)sub_80017778();
            return 1;
        case 0x80017844u:
            *result = (uint32)sub_80017844();
            return 1;
        case 0x80017890u:
            sub_80017890();
            *result = 0;
            return 1;
        case 0x80017904u:
            sub_80017904();
            *result = 0;
            return 1;
        case 0x80017D78u:
            *result = (uint32)sub_80017D78();
            return 1;
        case 0x80017EA4u:
            *result = (uint32)sub_80017EA4();
            return 1;
        case 0x80017ED8u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = sub_80017ED8(args[0], args[1], args[2]);
            return 1;
        case 0x80017FE4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80017FE4((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80018008u:
            sub_80018008();
            *result = 0;
            return 1;
        case 0x80018014u:
            if (argc < 12u)
                sf_callback_arity_error(target, 12u, argc);
            *result = (uint32)sub_80018014((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (sint32)args[7], (sint32)args[8], (uint32)args[9], (uint32)args[10], (uint32)args[11]);
            return 1;
        case 0x800182C0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800182C0((uint32)args[0], (uint8)args[1]);
            return 1;
        case 0x80018388u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018388((uint32)args[0], (uint8)args[1]);
            return 1;
        case 0x800183D4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800183D4((uint32)args[0], (uint8)args[1]);
            return 1;
        case 0x80018430u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018430((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800184BCu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800184BC((sint32)args[0], (sint32)args[1], (sint32)args[2]);
            return 1;
        case 0x80018804u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            sub_80018804((uint32)args[0], (sint32)args[1], (uint32)args[2]);
            *result = 0;
            return 1;
        case 0x8001888Cu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            sub_8001888C((uint32)args[0], (sint32)args[1], (uint32)args[2]);
            *result = 0;
            return 1;
        case 0x80018964u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018964((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80018994u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80018994((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x800189FCu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_800189FC((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x80018A70u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80018A70((sint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x80018C0Cu:
            if (argc < 5u)
                sf_callback_arity_error(target, 5u, argc);
            *result = (uint32)sub_80018C0C((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
            return 1;
        case 0x80018C6Cu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80018C6C((sint32)args[0], (sint32)args[1], (sint32)args[2]);
            return 1;
        case 0x80018D68u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80018D68((uint32)args[0], (uint32)args[1], (uint32)args[2], (sint32)args[3]);
            return 1;
        case 0x80018E78u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018E78((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80018F3Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018F3C((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80018FB8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80018FB8((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x8001902Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_8001902C((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x800191F0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800191F0((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80019550u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80019550((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800195D8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800195D8((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80019630u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80019630((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800196ACu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800196AC((sint32)args[0], (sint32)args[1], (uint32)args[2]);
            return 1;
        case 0x800196E4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800196E4((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80019768u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80019768((sint32)args[0], (uint32)args[1], (sint32)args[2], (uint32)args[3]);
            return 1;
        case 0x8001987Cu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_8001987C((sint32)args[0], (uint32)args[1], (sint8)args[2], (uint32)args[3]);
            return 1;
        case 0x800198CCu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_800198CC((sint32)args[0], (uint32)args[1], (sint8)args[2], (uint32)args[3]);
            return 1;
        case 0x80019954u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80019954((sint32)args[0]);
            return 1;
        case 0x80019A3Cu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80019A3C((uint32)args[0], (uint32)args[1], (sint8)args[2]);
            return 1;
        case 0x80019B94u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80019B94((sint32)args[0], (sint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80019D60u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80019D60((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80019DBCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80019DBC((sint32)args[0]);
            *result = 0;
            return 1;
        case 0x80019E18u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80019E18((uint32)args[0]);
            return 1;
        case 0x80019F24u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80019F24((sint32)args[0]);
            return 1;
        case 0x8001A0A4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001A0A4((sint32)args[0]);
            return 1;
        case 0x8001A7ACu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001A7AC((uint32)args[0]);
            return 1;
        case 0x8001A924u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001A924((uint32)args[0]);
            return 1;
        case 0x8001ABE4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001ABE4((uint32)args[0]);
            return 1;
        case 0x8001AF64u:
            *result = (uint32)sub_8001AF64();
            return 1;
        case 0x8001B040u:
            *result = (uint32)sub_8001B040();
            return 1;
        case 0x8001B120u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001B120((uint32)args[0]);
            return 1;
        case 0x8001B224u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_8001B224((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x8001B51Cu:
            *result = (uint32)sub_8001B51C();
            return 1;
        case 0x8001B584u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8001B584((sint32)args[0], (sint32)args[1], (sint8)args[2]);
            return 1;
        case 0x8001C780u:
        {
            uint32 selected;
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = sub_8001C780((sint32)args[0], (uint8)args[1], &selected);
            if (*result == 1)
                w_u32(args[3], selected);
            return 1;
        }
        case 0x8001C838u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_8001C838((sint32)args[0], (sint8)args[1]);
            return 1;
        case 0x8001C950u:
            *result = (uint32)sub_8001C950();
            return 1;
        case 0x8001C960u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001C960((sint32)args[0]);
            return 1;
        case 0x8001C978u:
            *result = (uint32)sub_8001C978();
            return 1;
        case 0x8001C9A0u:
            *result = (uint32)sub_8001C9A0();
            return 1;
        case 0x8001C9C8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_8001C9C8((sint32)args[0]);
            *result = 0;
            return 1;
        case 0x8001C9D8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001C9D8((sint32)args[0]);
            return 1;
        case 0x8001C9F0u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8001C9F0((uint8)args[0], (sint32)args[1], (sint8)args[2]);
            return 1;
        case 0x8001CA84u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8001CA84((unsigned __int8)args[0], (sint32)args[1], (sint8)args[2]);
            return 1;
        case 0x8001CB20u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_8001CB20((uint8)args[0], (uint32)args[1], (uint32)args[2], (uint8)args[3]);
            return 1;
        case 0x8001CC64u:
            if (argc < 5u)
                sf_callback_arity_error(target, 5u, argc);
            *result = (uint32)sub_8001CC64((uint8)args[0], (sint32)args[1], (uint32)args[2], (sint32)args[3], (sint8)args[4]);
            return 1;
        case 0x8001CDACu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_8001CDAC((uint8)args[0], (uint32)args[1], (uint32)args[2], (uint8)args[3]);
            return 1;
        case 0x8001CEF0u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8001CEF0((uint8)args[0], (uint32)args[1], (uint8)args[2]);
            return 1;
        case 0x8001CF84u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8001CF84((uint8)args[0], (uint32)args[1], (uint8)args[2]);
            return 1;
        case 0x8001D0ACu:
            if (argc < 5u)
                sf_callback_arity_error(target, 5u, argc);
            *result = (uint32)sub_8001D0AC((uint8)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint8)args[4]);
            return 1;
        case 0x8001D1F0u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_8001D1F0((uint8)args[0], (uint32)args[1], (uint32)args[2], (uint8)args[3]);
            return 1;
        case 0x8001D29Cu:
            if (argc < 7u)
                sf_callback_arity_error(target, 7u, argc);
            *result = (uint32)sub_8001D29C((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4], (uint32)args[5], (uint8)args[6]);
            return 1;
        case 0x8001D384u:
            if (argc < 9u)
                sf_callback_arity_error(target, 9u, argc);
            *result = (uint32)sub_8001D384((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (uint8)args[7], (uint8)args[8]);
            return 1;
        case 0x8001D494u:
            if (argc < 8u)
                sf_callback_arity_error(target, 8u, argc);
            *result = (uint32)sub_8001D494((uint8)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4], (sint32)args[5], (sint32)args[6], (uint8)args[7]);
            return 1;
        case 0x8001D5A4u:
            *result = (uint32)sub_8001D5A4();
            return 1;
        case 0x8001D5ACu:
            *result = (uint32)sub_8001D5AC();
            return 1;
        case 0x8001D924u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001D924((uint32)args[0]);
            return 1;
        case 0x8001D9A4u:
            *result = (uint32)sub_8001D9A4();
            return 1;
        case 0x8001E314u:
            *result = (uint32)sub_8001E314();
            return 1;
        case 0x8001E350u:
            *result = (uint32)sub_8001E350();
            return 1;
        case 0x8001E710u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001E710((uint32)args[0]);
            return 1;
        case 0x8001E8A4u:
            *result = (uint32)sub_8001E8A4();
            return 1;
        case 0x8001EE00u:
            *result = (uint32)sub_8001EE00();
            return 1;
        case 0x8001F1B8u:
            *result = (uint32)sub_8001F1B8();
            return 1;
        case 0x8001FB0Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8001FB0C((uint32)args[0]);
            return 1;
        case 0x8001FCC4u:
            *result = (uint32)sub_8001FCC4();
            return 1;
        case 0x80020100u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80020100((uint8)args[0], (sint32)args[1]);
            return 1;
        case 0x80020180u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80020180((sint8)args[0]);
            return 1;
        case 0x800201A8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800201A8((sint8)args[0], (sint32)args[1]);
            return 1;
        case 0x800201DCu:
            *result = (uint32)sub_800201DC();
            return 1;
        case 0x800201F0u:
            *result = (uint32)sub_800201F0();
            return 1;
        case 0x80020210u:
            *result = (uint32)sub_80020210();
            return 1;
        case 0x80020258u:
            *result = (uint32)sub_80020258();
            return 1;
        case 0x80020514u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80020514((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80020578u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80020578((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x8002062Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8002062C((uint32)args[0]);
            return 1;
        case 0x80020714u:
            *result = (uint32)sub_80020714();
            return 1;
        case 0x80020724u:
            if (argc < 7u)
                sf_callback_arity_error(target, 7u, argc);
            *result = sub_80020724(args[0], args[1], args[2], args[3], args[4], args[5], args[6]);
            return 1;
        case 0x800208CCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_800208CC(args[0]);
            *result = 0u;
            return 1;
        case 0x800208F4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800208F4((uint32)args[0], (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80020990u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80020990((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
            return 1;
        case 0x80020A8Cu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80020A8C((uint32)args[0], (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80020B70u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80020B70((uint32)args[0], (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80020BC0u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80020BC0((uint32)args[0]);
            return 1;
        case 0x80020F48u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80020F48((uint32)args[0], (uint32)args[1]);
            return 1;
        case 0x800212E4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = sub_800212E4((uint32)args[0]);
            return 1;
        case 0x8002134Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_8002134C((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80021B68u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80021B68((uint32)args[0], (uint32)args[1], (sint32)args[2]);
            return 1;
        case 0x80021FC4u:
            *result = (uint32)sub_80021FC4();
            return 1;
        case 0x80022024u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80022024((uint8)args[0]);
            return 1;
        case 0x800220D4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_800220D4((uint32)args[0]);
            return 1;
        case 0x80022120u:
            *result = (uint32)sub_80022120();
            return 1;
        case 0x8002234Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_8002234C((uint32)args[0]);
            return 1;
        case 0x800223BCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_800223BC((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x800223CCu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_800223CC((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x800223E0u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800223E0((sint32)args[0], (sint32)args[1], (sint8)args[2]);
            return 1;
        case 0x8002254Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_8002254C((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80022940u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80022940((sint32)args[0]);
            return 1;
        case 0x80022994u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80022994((sint32)args[0]);
            return 1;
        case 0x800229F0u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800229F0((sint32)args[0], (sint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80022AA8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80022AA8((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80022D10u:
            if (argc < 7u)
                sf_callback_arity_error(target, 7u, argc);
            *result = sub_80022D10(args[0], args[1], args[2], args[3], args[4], args[5], psx_addr(args[6], 1));
            return 1;
        case 0x80023130u:
            if (argc < 5u)
                sf_callback_arity_error(target, 5u, argc);
            *result = (uint32)sub_80023130((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]);
            return 1;
        case 0x80023214u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80023214((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x800232E0u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_800232E0((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x8002337Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_8002337C((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80024278u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_80024278((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x80024284u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80024284((sint16)args[0]);
            return 1;
        case 0x800243FCu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_800243FC((sint16)args[0], (uint8)args[3]);
            return 1;
        case 0x80024604u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80024604((sint16)args[0]);
            return 1;
        case 0x8002462Cu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_8002462C((sint16)args[0]);
            return 1;
        case 0x80025204u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = sub_80025204((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x800258B4u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = sub_800258B4((sint16)args[0], (sint32)args[1]);
            return 1;
        case 0x80025B90u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80025B90((sint16)args[0], (sint32)args[1]);
            return 1;
        case 0x80025C04u:
            *result = (uint32)sub_80025C04();
            return 1;
        case 0x80025D04u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80025D04((sint16)args[0]);
            return 1;
        case 0x80025DFCu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            sub_80025DFC(args[0], args[1]);
            *result = 0;
            return 1;
        case 0x80027A4Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80027A4C((sint16)args[0]);
            return 1;
        case 0x80027AB8u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80027AB8((sint16)args[0], (sint32)args[1]);
            return 1;
        case 0x80027C4Cu:
            *result = (uint32)sub_80027C4C();
            return 1;
        case 0x80027C54u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80027C54(args[0]);
            return 1;
        case 0x80027D3Cu:
            *result = (uint32)sub_80027D3C();
            return 1;
        case 0x80027DCCu:
            *result = (uint32)sub_80027DCC();
            return 1;
        case 0x80027DF8u:
            *result = (uint32)sub_80027DF8();
            return 1;
        case 0x80027E2Cu:
            *result = (uint32)sub_80027E2C();
            return 1;
        case 0x80027E50u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = sub_80027E50(args[1], args[2]);
            return 1;
        case 0x800282C4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800282C4(args[0], (sint32)args[1], (sint32)args[2]);
            return 1;
        case 0x8002833Cu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_8002833C(args[0], args[1], args[2], (sint32)args[3]);
            return 1;
        case 0x800283E0u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800283E0(args[0], args[1], args[2]);
            return 1;
        case 0x800284C8u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_800284C8(args[0], args[1], args[2], (sint32)args[3]);
            return 1;
        case 0x80028720u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80028720((uint32)args[0], (sint32)args[1], (sint32)args[2]);
            return 1;
        case 0x800287ACu:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_800287AC(args[0], args[1], args[2]);
            return 1;
        case 0x800288BCu:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_800288BC((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
            return 1;
        case 0x80028A98u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80028A98((sint32)args[0]);
            return 1;
        case 0x80028C7Cu:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80028C7C((sint32)args[0]);
            return 1;
        case 0x80028F04u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80028F04((uint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80028F3Cu:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80028F3C((sint32)args[0], (sint32)args[1]);
            return 1;
        case 0x80029048u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80029048(args[0], args[1], args[2], (sint32)args[3]);
            return 1;
        case 0x800297A8u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_800297A8(args[0]);
            return 1;
        case 0x80029924u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80029924(args[0], args[1]);
            return 1;
        case 0x80029CC4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80029CC4((uint32)args[0]);
            return 1;
        case 0x80029D88u:
            sub_80029D88();
            *result = 0;
            return 1;
        case 0x80029E40u:
            sub_80029E40();
            *result = 0;
            return 1;
        case 0x80029E48u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = (uint32)sub_80029E48(args[0]);
            return 1;
        case 0x80029E70u:
            *result = (uint32)sub_80029E70();
            return 1;
        case 0x80029EF4u:
            if (argc < 3u)
                sf_callback_arity_error(target, 3u, argc);
            *result = (uint32)sub_80029EF4((sint32)args[0], (uint32)args[1], (uint32)args[2]);
            return 1;
        case 0x80029F34u:
            if (argc < 2u)
                sf_callback_arity_error(target, 2u, argc);
            *result = (uint32)sub_80029F34((sint32)args[0], (uint32)args[1]);
            return 1;
        case 0x80029F74u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = sub_80029F74((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
            return 1;
        case 0x80029FD4u:
            if (argc < 4u)
                sf_callback_arity_error(target, 4u, argc);
            *result = (uint32)sub_80029FD4((uint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]);
            return 1;
        case 0x8002A0A4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            sub_8002A0A4((uint32)args[0]);
            *result = 0;
            return 1;
        case 0x8002A3F4u:
            if (argc < 1u)
                sf_callback_arity_error(target, 1u, argc);
            *result = sub_8002A3F4(args[0]);
            return 1;
        default:
            return 0;
    }
}
