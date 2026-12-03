#include "game_draft.h"
void sf_callback_arity_error(uint32 target, uint32 expected, uint32 received);
void sf_callback_image_error(uint32 target, const char *image);
uint32 sub_800EB5A4(uint32 a1, uint32 a2);
void sub_800EB714(uint32 matrix);
void sub_800EB7A4(uint32 matrix);
void sub_800EB8BC(sint32 dqa);
void sub_800EB8C8(uint32 dqb);
sint32 sub_800EB8D4(void);
void sub_800EB8E4(uint32 red, uint32 green, uint32 blue);
void sub_800EB904(uint32 x, uint32 y);
void sub_800EB924(sint32 projection_distance);
void sub_800EBA78(uint32 left, uint32 right, uint32 output);
void sub_800EBAD0(uint32 left, uint32 right, uint32 output);
sint32 sub_800EBBC4(uint32 source, sint32 destination);
uint32 sub_800EBE94(uint32 angles, uint32 output);
sint32 sub_800EC124(sint32 y, sint32 x);
uint32 sub_800EC68C(uint32 matrix, uint32 input, uint32 output);
uint32 sub_800EC874(uint32 destination, uint32 source);
sint32 sub_800EC884(uint32 left, uint32 right);
uint32 sub_800EC894(uint32 destination, uint32 source);
sint32 sub_800EC8A4(uint32 string);
uint32 sub_800EC8B4(uint32 string, sint32 character);
uint32 sub_800EC8C4(uint32 string, sint32 character);
uint32 sub_800EC8D4(uint32 destination, uint32 source, uint32 size);
uint32 sub_800EC8E4(uint32 destination, uint32 value, uint32 size);
uint32 sub_800EC8F4(void);
void sub_800EC904(uint32 seed);
void sub_800ED284(uint32 source, uint32 sectors);
sint32 sub_800ED558(sint32 mode, uint32 result);
sint32 sub_800ED578(sint32 mode, uint32 result);
uint32 sub_800ED5AC(uint32 callback);
sint32 sub_800ED5C0(uint8 command, sint32 parameter, sint32 result);
uint32 sub_800ED6FC(uint8 command, uint32 parameter);
uint32 sub_800ED830(uint8 command, uint32 parameter, uint32 result);
sint32 sub_800ED99C(uint32 destination, uint32 words);
uint32 sub_800ED9DC(uint32 callback);
uint32 sub_800EDA20(sint32 sector, uint32 position);
sint32 sub_800EDB24(uint32 a1);
uint32 sub_800EDBA4(void);
uint32 sub_800EF304(uint32 destination, uint32 filename);
sint32 sub_800EFC84(void);
uint32 sub_800F0384(sint32 count, uint32 destination, sint32 mode);
sint32 sub_800F0520(sint32 mode, uint32 result);
sint32 sub_800F0654(uint32 mode);
void sub_800F0704(void);
void sub_800F0764(void);
void sub_800F08D4(uint32 mode, uint32 start_frame, uint32 end_frame, uint32 complete_callback, uint32 limit_callback);
uint32 sub_800F0964(uint32 payload);
uint32 sub_800F0A54(uint32 *payload, uint32 *header);
void sub_800F0B14(uint32 mask, uint32 start, uint32 end);
sint32 sub_800F1624(sint32 mode);
uint32 sub_800F1FF8(uint32 source, uint32 bytes);
uint32 sub_800F2124(sint32 selector, uint32 address);
void sub_800F2314(sint32 mode);
sint32 sub_800F2474(uint32 event_class, uint32 specification, uint32 mode, uint32 guest_callback);
sint32 sub_800F2484(uint32 handle);
uint32 sub_800F27A4(sint32 sequence, sint32 track, uint32 mask);
uint32 sub_800F2A94(void);
uint32 sub_800F2B84(void);
void sub_800F2BC4(void);
uint32 sub_800F2C64(sint32 sequence, sint32 track, uint32 callback);
uint32 sub_800F2C94(uint32 data, sint32 bank, sint32 tracks);
uint32 sub_800F3774(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F3874(sint16 sequence, sint16 separation, uint8 value);
uint32 sub_800F4824(sint16 sequence, sint16 separation, uint8 control);
uint32 sub_800F4C24(sint16 sequence, sint16 separation, uint8 note, uint8 velocity);
uint32 sub_800F4D04(sint16 sequence, sint16 separation, uint8 program);
uint32 sub_800F4D74(sint32 sequence, sint32 track);
sint32 sub_800F4E24(sint32 sequence, sint32 track, sint32 bank, uint32 data);
uint32 sub_800F594C(sint16 sequence, sint16 track, sint8 mode, sint16 repeats);
uint32 sub_800F5B44(sint32 sequence, sint32 track, sint8 mode, sint8 repeats);
sint32 sub_800F5C64(sint32 selector, sint8 channel, sint8 enabled);
void sub_800F5D24(uint32 attributes);
void sub_800F60A4(sint16 left, sint16 right);
void sub_800F60F4(sint32 a1);
void sub_800F6324(void);
sint32 sub_800F6404(uint32 counter, uint16 target, uint32 mode);
sint32 sub_800F653C(uint32 counter);
sint32 sub_800F6574(void);
sint32 sub_800F6A94(uint32 a1, uint32 a2);
uint32 sub_800F6AC4(sint16 sequence, sint16 separation);
sint32 sub_800F72B4(sint32 sequence, sint16 track);
sint32 sub_800F7314(sint32 sequence, sint16 track);
sint32 sub_800F74BC(sint16 a1, sint16 a2);
sint32 sub_800F74F4(sint32 selector, sint16 left, sint16 right);
void sub_800F7604(uint32 table, sint16 sequences, sint16 tracks);
uint32 sub_800F7824(sint32 tick_mode);
uint32 sub_800F79B4(uint32 bank_program, uint32 note_fine, uint32 left, uint32 right);
uint32 sub_800F7AFC(sint32 sequence, sint16 track, uint16 left, uint16 right);
uint32 sub_800F7BC4(sint32 sequence, sint16 track);
void sub_800F7F94(uint32 attributes);
sint32 sub_800F9AA4(sint16 left, sint16 right);
sint32 sub_800F9B34(sint16 mode);
sint32 sub_800F9BE4(sint32 enabled);
sint32 sub_800F9CF4(void);
sint32 sub_800F9D14(void);
sint32 sub_800F9F40(uint32 voice, sint32 left, sint32 right);
void sub_800FA304(void);
uint32 sub_800FA324(void);
uint32 sub_800FACB4(sint32 voice_count);
uint32 sub_800FB004(sint32 count, uint32 table);
sint32 sub_800FB064(sint32 a1);
uint32 sub_800FB08C(void);
void sub_800FC2F4(void);
uint32 sub_800FCCF4(sint16 sequence_track, sint16 left_input, sint16 right_input);
sint32 sub_800FD36C(sint16 sequence_track);
sint32 sub_800FDAB4(uint16 bank, sint16 program);
void sub_800FDB84(void);
void sub_800FDC14(uint32 address);
sint32 sub_800FDF94(uint32 header, sint16 bank, uint32 spu_base);
uint32 sub_800FDFFC(uint32 size, uint32 base);
sint32 sub_800FE004(uint32 header, sint32 requested_bank, uint32 allocator, uint32 argument);
sint32 sub_800FE3E4(uint32 source, uint16 bank);
uint32 sub_800FE4A4(uint32 a1, uint32 a2);
uint32 sub_800FE504(uint32 address);
sint32 sub_800FE564(sint32 mode);
sint32 sub_800FE594(uint32 source, uint32 bytes, sint16 bank);
uint32 sub_800FE724(uint32 source, uint32 bytes);
sint32 sub_800FE7B4(sint16 mode);
sint32 sub_800FE7E4(sint32 mode);
sint32 sub_800FE894(uint32 handle);
sint32 sub_800FED54(uint32 voice, sint32 bank_program, sint16 note);
sint32 sub_800FEDD4(uint32 low1, uint32 high1, uint32 low2, uint32 high2);
uint64 sub_800FEFE4(sint32 value);
sint32 sub_800FF284(uint32 left_low, uint32 left_high, uint32 right_low, uint32 right_high);
sint32 sub_800FF454(void);
sint32 sub_800FF4E0(uint32 port);
sint32 sub_800FF5A0(sint32 port, sint32 term, sint32 offset);
sint32 sub_800FFC10(void);
sint32 sub_80100F64(uint32 owner);
sint32 sub_80101554(sint32 first_packet, sint32 second_packet);
sint32 sub_8013D830(void);
sint32 sub_8013D8A0(void);
sint32 sub_8013D8E8(uint32 header, sint32 x, sint32 y, uint32 buffer, sint32 remaining, sint32 count, uint32 mode, uint32 rect, uint32 block_rect, uint32 buffers, uint32 block_bytes, uint32 extra_buffers, uint32 extra_bytes);
sint32 sub_8013DBD0(uint32 *first, uint32 *second);
sint32 sub_8013DDE0(uint32 payload, uint32 destination);
sint32 sub_8013DE64(uint32 payload, uint32 block_words, uint32 mode, uint32 index_address, uint32 buffers);
void sub_8013DF00(void);
sint32 sub_8013E01C(void);
sint32 sub_8013E154(void);
sint32 sub_8013E258(sint32 a1);
sint32 sub_8013E27C(sint32 a1);
sint32 sub_8013E28C(uint32 path, sint32 first, sint32 second, sint32 count, sint32 mode, uint32 buffer, sint32 bytes);
sint32 sub_8013E4E0(void);
sint32 sub_8013E578(void);
sint32 sub_8013E7BC(void);
sint32 sub_8013E83C(void);
sint32 sub_8013E8F4(void);
void sub_8013E9D0(sint32 value);
uint32 sub_8013EB28(uint32 payload);
void sub_8013EB34(uint32 payload, sint32 mode);
void sub_8013EBB0(uint32 output, sint32 words);
uint32 sub_8013EC6C(uint32 source);
void sub_8013EC90(uint32 mode);
sint32 sub_8013F060(uint32 destination);
sint32 sub_8013F180(uint32 payload, uint32 output, uint32 table);
uint32 sub_8013F4E0(uint32 mode);
void sub_8013F52C(void);
void sub_8013F57C(void);
uint32 sub_8013F5BC(uint32 value);
sint32 sub_8013F624(uint32 state);
sint32 sub_8013F7F8(uint32 argument);
sint32 sub_8013F860(uint32 state);
sint32 sub_801406FC(sint32 mode, uint32 event, uint32 value);
uint32 sub_80140D1C(sint32 status);
void sub_80140D70(void);
sint32 sub_80140E50(sint32 card);
void sub_80140ED0(void);
void sub_80140EE0(uint32 callback);
void sub_80140F5C(void);
uint32 sub_80140FC8(void);
uint32 sub_80140FF4(void);
uint32 sub_80141044(void);
void sub_801410B0(void);
void sub_801412AC(void);
void sub_80141360(void);
sint32 sub_80141468(void);
uint32 sub_80141618(void);
sint32 sub_801469E8(void);
uint32 sub_80146C18(void);
uint32 sf_subway_80147144(uint32 event_address);
sint32 sub_801473A4(sint32 x, sint32 y, sint32 z, sint32 w);
uint32 sub_801476D4(void);
sint32 sub_8014775C(uint32 value);
sint32 sub_80147924(void);
sint32 sub_80147A70(void);
sint32 sub_80147D88(uint32 entity_index);
uint32 sub_80147F8C(void);
sint32 sub_80148474(void);
uint32 sub_801486A8(void);
void sub_80148740(uint32 enabled);
uint32 sub_80148770(void);
uint32 sub_80148B1C(void);
uint32 sub_80148BAC(sint16 entity_index);
uint32 sub_80148CD4(sint32 selection);
uint32 sub_80148ED0(void);
sint32 sub_80148F78(void);
uint32 sub_80149154(void);
uint32 sub_80149328(void);
uint32 sub_80149558(void);
sint32 sub_80149880(void);
sint32 sub_80149CF4(void);
sint32 sub_8014C500(uint8 embedded);
uint32 sub_8014C834(void);
uint32 sub_8014C94C(sint16 index, uint32 animation);
sint32 sub_8014CC70(void);
sint32 sub_8014D118(void);
sint32 sub_8014D270(uint32 path);
sint32 sub_8014D4F4(sint16 offset);
uint32 sub_8014D5A0(void);
uint32 sub_8014D744(uint32 end);
sint32 sf_callbacks_page_7(uint32 target, uint32 argc, const uint32 *args, uint32 *result);

sint32 sf_callbacks_page_6(uint32 target, uint32 argc, const uint32 *args, uint32 *result)
{
    switch (target) {
    case 0x800EB5A4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EB5A4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EB714u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EB714((uint32)args[0]); *result = 0;
        return 1;
    case 0x800EB7A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EB7A4((uint32)args[0]); *result = 0;
        return 1;
    case 0x800EB8BCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EB8BC((sint32)args[0]); *result = 0;
        return 1;
    case 0x800EB8C8u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EB8C8((uint32)args[0]); *result = 0;
        return 1;
    case 0x800EB8D4u:
        *result = (uint32)sub_800EB8D4();
        return 1;
    case 0x800EB8E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800EB8E4((uint32)args[0], (uint32)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800EB904u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800EB904((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x800EB924u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EB924((sint32)args[0]); *result = 0;
        return 1;
    case 0x800EBA78u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800EBA78((uint32)args[0], (uint32)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800EBAD0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800EBAD0((uint32)args[0], (uint32)args[1], (uint32)args[2]); *result = 0;
        return 1;
    case 0x800EBBC4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EBBC4((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800EBE94u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EBE94((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EC124u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC124((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800EC68Cu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800EC68C((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800EC874u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC874((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EC884u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC884((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EC894u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC894((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EC8A4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800EC8A4((uint32)args[0]);
        return 1;
    case 0x800EC8B4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC8B4((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800EC8C4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EC8C4((uint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800EC8D4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800EC8D4((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800EC8E4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800EC8E4((uint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800EC8F4u:
        *result = (uint32)sub_800EC8F4();
        return 1;
    case 0x800EC904u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800EC904((uint32)args[0]); *result = 0;
        return 1;
    case 0x800ED284u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800ED284((uint32)args[0], (uint32)args[1]); *result = 0;
        return 1;
    case 0x800ED558u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800ED558((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800ED578u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800ED578((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800ED5ACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800ED5AC((uint32)args[0]);
        return 1;
    case 0x800ED5C0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800ED5C0((uint8)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800ED6FCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800ED6FC((uint8)args[0], (uint32)args[1]);
        return 1;
    case 0x800ED830u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800ED830((uint8)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800ED99Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800ED99C((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800ED9DCu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800ED9DC((uint32)args[0]);
        return 1;
    case 0x800EDA20u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EDA20((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EDB24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800EDB24((uint32)args[0]);
        return 1;
    case 0x800EDBA4u:
        *result = (uint32)sub_800EDBA4();
        return 1;
    case 0x800EF304u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800EF304((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800EFC84u:
        *result = (uint32)sub_800EFC84();
        return 1;
    case 0x800F0384u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F0384((sint32)args[0], (uint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800F0520u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F0520((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800F0654u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F0654((uint32)args[0]);
        return 1;
    case 0x800F0704u:
        sub_800F0704(); *result = 0;
        return 1;
    case 0x800F0764u:
        sub_800F0764(); *result = 0;
        return 1;
    case 0x800F08D4u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        sub_800F08D4((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3], (uint32)args[4]); *result = 0;
        return 1;
    case 0x800F0964u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F0964((uint32)args[0]);
        return 1;
    case 0x800F0A54u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F0A54(SF_DRAFT_PTR(uint32, args[0]), SF_DRAFT_PTR(uint32, args[1]));
        return 1;
    case 0x800F0B14u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800F0B14(args[0], args[1], args[2]); *result = 0;
        return 1;
    case 0x800F1624u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F1624((sint32)args[0]);
        return 1;
    case 0x800F1FF8u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F1FF8((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800F2124u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F2124((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800F1C14u:
        sub_800F1C14(); *result = 0;
        return 1;
    case 0x800F2314u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800F2314((sint32)args[0]); *result = 0;
        return 1;
    case 0x800F2474u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F2474((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800F2484u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F2484((uint32)args[0]);
        return 1;
    case 0x800F27A4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F27A4((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800F2A94u:
        *result = (uint32)sub_800F2A94();
        return 1;
    case 0x800F2B84u:
        *result = (uint32)sub_800F2B84();
        return 1;
    case 0x800F2BC4u:
        sub_800F2BC4(); *result = 0;
        return 1;
    case 0x800F2C64u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F2C64((sint32)args[0], (sint32)args[1], (uint32)args[2]);
        return 1;
    case 0x800F2C94u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F2C94((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800F3774u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F3774((sint16)args[0], (sint16)args[1], (uint8)args[2]);
        return 1;
    case 0x800F3874u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F3874((sint16)args[0], (sint16)args[1], (uint8)args[2]);
        return 1;
    case 0x800F4824u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F4824((sint16)args[0], (sint16)args[1], (uint8)args[2]);
        return 1;
    case 0x800F4C24u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F4C24((sint16)args[0], (sint16)args[1], (uint8)args[2], (uint8)args[3]);
        return 1;
    case 0x800F4D04u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F4D04((sint16)args[0], (sint16)args[1], (uint8)args[2]);
        return 1;
    case 0x800F4D74u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F4D74((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x800F4E24u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F4E24((sint32)args[0], (sint32)args[1], (sint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800F594Cu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F594C((sint16)args[0], (sint16)args[1], (sint8)args[2], (sint16)args[3]);
        return 1;
    case 0x800F5B44u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F5B44((sint32)args[0], (sint32)args[1], (sint8)args[2], (sint8)args[3]);
        return 1;
    case 0x800F5C64u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F5C64((sint32)args[0], (sint8)args[1], (sint8)args[2]);
        return 1;
    case 0x800F5D24u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800F5D24((uint32)args[0]); *result = 0;
        return 1;
    case 0x800F60A4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        sub_800F60A4((sint16)args[0], (sint16)args[1]); *result = 0;
        return 1;
    case 0x800F60F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800F60F4((sint32)args[0]); *result = 0;
        return 1;
    case 0x800F6324u:
        sub_800F6324(); *result = 0;
        return 1;
    case 0x800F6404u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F6404((uint32)args[0], (uint16)args[1], (uint32)args[2]);
        return 1;
    case 0x800F653Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F653C((uint32)args[0]);
        return 1;
    case 0x800F6574u:
        *result = (uint32)sub_800F6574();
        return 1;
    case 0x800F6A94u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F6A94((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800F6AC4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F6AC4((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800F72B4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F72B4((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800F7314u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F7314((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800F74BCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F74BC((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800F74F4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F74F4((sint32)args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800F7604u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        sub_800F7604((uint32)args[0], (sint16)args[1], (sint16)args[2]); *result = 0;
        return 1;
    case 0x800F7824u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800F7824((sint32)args[0]);
        return 1;
    case 0x800F79B4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F79B4((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800F7AFCu:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800F7AFC((sint32)args[0], (sint16)args[1], (uint16)args[2], (uint16)args[3]);
        return 1;
    case 0x800F7BC4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F7BC4((sint32)args[0], (sint16)args[1]);
        return 1;
    case 0x800F7F94u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800F7F94((uint32)args[0]); *result = 0;
        return 1;
    case 0x800F9AA4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800F9AA4((sint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800F9B34u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F9B34((sint16)args[0]);
        return 1;
    case 0x800F9BE4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800F9BE4((sint32)args[0]);
        return 1;
    case 0x800F9CF4u:
        *result = (uint32)sub_800F9CF4();
        return 1;
    case 0x800F9D14u:
        *result = (uint32)sub_800F9D14();
        return 1;
    case 0x800F9F40u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800F9F40((uint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800FA304u:
        sub_800FA304(); *result = 0;
        return 1;
    case 0x800FA324u:
        *result = (uint32)sub_800FA324();
        return 1;
    case 0x800FACB4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = sub_800FACB4((sint32)args[0]);
        return 1;
    case 0x800FB004u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FB004((sint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800FB064u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FB064((sint32)args[0]);
        return 1;
    case 0x800FB08Cu:
        *result = (uint32)sub_800FB08C();
        return 1;
    case 0x800FC2F4u:
        sub_800FC2F4(); *result = 0;
        return 1;
    case 0x800FCCF4u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800FCCF4((sint16)args[0], (sint16)args[1], (sint16)args[2]);
        return 1;
    case 0x800FD36Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FD36C((sint16)args[0]);
        return 1;
    case 0x800FDAB4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FDAB4((uint16)args[0], (sint16)args[1]);
        return 1;
    case 0x800FDB84u:
        sub_800FDB84(); *result = 0;
        return 1;
    case 0x800FDC14u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        sub_800FDC14((uint32)args[0]); *result = 0;
        return 1;
    case 0x800FDF94u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800FDF94((uint32)args[0], (sint16)args[1], (uint32)args[2]);
        return 1;
    case 0x800FDFFCu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FDFFC((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800FE004u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800FE004((uint32)args[0], (sint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800FE3E4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FE3E4((uint32)args[0], (uint16)args[1]);
        return 1;
    case 0x800FE4A4u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FE4A4((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800FE504u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FE504((uint32)args[0]);
        return 1;
    case 0x800FE564u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FE564((sint32)args[0]);
        return 1;
    case 0x800FE594u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800FE594((uint32)args[0], (uint32)args[1], (sint16)args[2]);
        return 1;
    case 0x800FE724u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_800FE724((uint32)args[0], (uint32)args[1]);
        return 1;
    case 0x800FE7B4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FE7B4((sint16)args[0]);
        return 1;
    case 0x800FE7E4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FE7E4((sint32)args[0]);
        return 1;
    case 0x800FE894u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FE894((uint32)args[0]);
        return 1;
    case 0x800FED54u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800FED54((uint32)args[0], (sint32)args[1], (sint16)args[2]);
        return 1;
    case 0x800FEDD4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800FEDD4((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800FEFE4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FEFE4((sint32)args[0]);
        return 1;
    case 0x800FF284u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        *result = (uint32)sub_800FF284((uint32)args[0], (uint32)args[1], (uint32)args[2], (uint32)args[3]);
        return 1;
    case 0x800FF454u:
        *result = (uint32)sub_800FF454();
        return 1;
    case 0x800FF4E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_800FF4E0((uint32)args[0]);
        return 1;
    case 0x800FF5A0u:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        *result = (uint32)sub_800FF5A0((sint32)args[0], (sint32)args[1], (sint32)args[2]);
        return 1;
    case 0x800FFC10u:
        *result = (uint32)sub_800FFC10();
        return 1;
    case 0x80100F64u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        *result = (uint32)sub_80100F64(args[0]);
        return 1;
    case 0x80101554u:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        *result = (uint32)sub_80101554((sint32)args[0], (sint32)args[1]);
        return 1;
    case 0x8013F4E0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8013F4E0u) != 0x27BDFFE8u || r_u32(0x8013F4E4u) != 0xAFBF0010u || r_u32(0x8013F4E8u) != 0x3C018014u) sf_callback_image_error(target, "MOVIE.OVL");
        *result = (uint32)sub_8013F4E0((uint32)args[0]);
        return 1;
    case 0x801406FCu:
        if (argc < 3u) sf_callback_arity_error(target, 3u, argc);
        if (r_u32(0x801406FCu) != 0x3C038014u || r_u32(0x80140700u) != 0x24632A3Cu || r_u32(0x80140704u) != 0x8C620000u) sf_callback_image_error(target, "MOVIE.EXTRA.OVL");
        *result = (uint32)sub_801406FC((sint32)args[0], (uint32)args[1], (uint32)args[2]);
        return 1;
    case 0x801469E8u:
        if (r_u32(0x801469E8u) != 0x3C028015u || r_u32(0x801469ECu) != 0x90429E04u || r_u32(0x801469F0u) != 0x3C058015u) sf_callback_image_error(target, "PARK.OVL");
        *result = (uint32)sub_801469E8();
        return 1;
    case 0x80146C18u:
        if (r_u32(0x80146C18u) != 0x3C028015u || r_u32(0x80146C1Cu) != 0x904298F4u || r_u32(0x80146C20u) != 0x27BDFFE8u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = sub_80146C18();
        return 1;
    case 0x80146CF0u:
        if (argc < 5u) sf_callback_arity_error(target, 5u, argc);
        if (r_u32(0x80146CF0u) != 0x27BDFFD0u || r_u32(0x80146CF4u) != 0xAFB40020u || r_u32(0x80146CF8u) != 0x0080A021u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sf_subway_saved.sub_80146CF0((uint32)args[0], (uint32)args[1], (sint32)args[2], (sint32)args[3], (sint32)args[4]);
        return 1;
    case 0x80146DA0u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(target) == 0x27BDFFF8u && r_u32(target + 4u) == 0x00804021u && r_u32(target + 8u) == 0x00005021u)
            *result = (uint32)sf_subway_saved.sub_80146DA0(args[0]);
        else if (r_u32(target) == 0x27BDFFD8u && r_u32(target + 4u) == 0x00042400u && r_u32(target + 8u) == 0x00043403u)
            *result = (uint32)sf_museum_batch_50.sub_80146DA0((sint16)args[0]);
        else
            sf_callback_image_error(target, "SUBWAY.OVL/FULL.MUSEUM.OVL");
        return 1;
    case 0x80147138u:
        if (r_u32(0x80147138u) != 0x27BDFFE8u || r_u32(0x8014713Cu) != 0xAFBF0010u || r_u32(0x80147140u) != 0x00002021u) sf_callback_image_error(target, "PARK.OVL");
        *result = sf_park_batch_59.sub_80147138();
        return 1;
    case 0x80147144u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80147144u) != 0x27BDFF90u || r_u32(0x80147148u) != 0x00802821u || r_u32(0x8014714Cu) != 0xAFBF006Cu) sf_callback_image_error(target, "SUBWAY.OVL");
        sf_subway_80147144((uint32)args[0]); *result = 0;
        return 1;
    case 0x801473A4u:
        if (argc < 4u) sf_callback_arity_error(target, 4u, argc);
        if (r_u32(0x801473A4u) != 0x3C028015u || r_u32(0x801473A8u) != 0x2442B248u || r_u32(0x801473ACu) != 0x00042180u || r_u32(0x801473B0u) != 0x3084FFFFu || r_u32(0x801473B4u) != 0x00052D80u || r_u32(0x801473B8u) != 0x00852025u || r_u32(0x801473BCu) != 0x00063180u || r_u32(0x801473C0u) != 0x30C6FFFFu || r_u32(0x801473C4u) != 0x00073D80u || r_u32(0x801473C8u) != 0xAC440000u || r_u32(0x801473CCu) != 0x84430000u || r_u32(0x801473D0u) != 0x3C028015u || r_u32(0x801473D4u) != 0x8442B240u || r_u32(0x801473D8u) != 0x00C73025u || r_u32(0x801473DCu) != 0x3C018015u || r_u32(0x801473E0u) != 0xAC26B24Cu || r_u32(0x801473E4u) != 0x00621023u || r_u32(0x801473E8u) != 0x04410002u || r_u32(0x801473ECu) != 0x00000000u || r_u32(0x801473F0u) != 0x24420007u || r_u32(0x801473F4u) != 0x3C048015u || r_u32(0x801473F8u) != 0x8484B24Au || r_u32(0x801473FCu) != 0x3C038015u || r_u32(0x80147400u) != 0x8463B242u || r_u32(0x80147404u) != 0x000210C3u || r_u32(0x80147408u) != 0x3C018015u || r_u32(0x8014740Cu) != 0xA422B250u || r_u32(0x80147410u) != 0x00831023u || r_u32(0x80147414u) != 0x04410002u || r_u32(0x80147418u) != 0x00000000u || r_u32(0x8014741Cu) != 0x24420007u || r_u32(0x80147420u) != 0x3C048015u || r_u32(0x80147424u) != 0x8484B24Cu || r_u32(0x80147428u) != 0x3C038015u || r_u32(0x8014742Cu) != 0x8463B244u || r_u32(0x80147430u) != 0x000210C3u || r_u32(0x80147434u) != 0x3C018015u || r_u32(0x80147438u) != 0xA422B252u || r_u32(0x8014743Cu) != 0x00831023u || r_u32(0x80147440u) != 0x04410002u || r_u32(0x80147444u) != 0x00000000u || r_u32(0x80147448u) != 0x24420007u || r_u32(0x8014744Cu) != 0x3C048015u || r_u32(0x80147450u) != 0x8484B24Eu || r_u32(0x80147454u) != 0x3C038015u || r_u32(0x80147458u) != 0x8463B246u || r_u32(0x8014745Cu) != 0x000210C3u || r_u32(0x80147460u) != 0x3C018015u || r_u32(0x80147464u) != 0xA422B254u || r_u32(0x80147468u) != 0x00831023u || r_u32(0x8014746Cu) != 0x04410002u || r_u32(0x80147470u) != 0x00000000u || r_u32(0x80147474u) != 0x24420007u || r_u32(0x80147478u) != 0x000210C3u || r_u32(0x8014747Cu) != 0x3C018015u || r_u32(0x80147480u) != 0xA422B256u || r_u32(0x80147484u) != 0x03E00008u || r_u32(0x80147488u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = (uint32)sub_801473A4((sint32)args[0], (sint32)args[1], (sint32)args[2], (sint32)args[3]);
        return 1;
    case 0x801476D4u:
        if (r_u32(0x801476D4u) != 0x27BDFFC8u || r_u32(0x801476D8u) != 0x3C048015u || r_u32(0x801476DCu) != 0x24849D48u) sf_callback_image_error(target, "PARK.OVL");
        *result = sub_801476D4();
        return 1;
    case 0x8014775Cu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014775Cu) != 0x3C028015u || r_u32(0x80147760u) != 0x8C42A8ECu || r_u32(0x80147764u) != 0x27BDFFE8u) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_8014775C((uint32)args[0]);
        return 1;
    case 0x80147924u:
        if (r_u32(0x80147924u) != 0x27BDFFE0u || r_u32(0x80147928u) != 0xAFBF001Cu || r_u32(0x8014792Cu) != 0x0C00EC0Cu) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_80147924();
        return 1;
    case 0x80147A70u:
        if (r_u32(0x80147A70u) != 0x27BDFFE8u || r_u32(0x80147A74u) != 0xAFBF0010u || r_u32(0x80147A78u) != 0x0C04FD5Fu || r_u32(0x80147A7Cu) != 0x00000000u || r_u32(0x80147A80u) != 0x3C058015u || r_u32(0x80147A84u) != 0x24A5B064u || r_u32(0x80147A88u) != 0x3C048011u || r_u32(0x80147A8Cu) != 0x8C846964u || r_u32(0x80147A90u) != 0x24020008u || r_u32(0x80147A94u) != 0x3C018015u || r_u32(0x80147A98u) != 0xAC22A818u || r_u32(0x80147A9Cu) != 0x0C031EFEu || r_u32(0x80147AA0u) != 0x00000000u || r_u32(0x80147AA4u) != 0x0C011212u || r_u32(0x80147AA8u) != 0x00002021u || r_u32(0x80147AACu) != 0x3C048015u || r_u32(0x80147AB0u) != 0x9084A810u || r_u32(0x80147AB4u) != 0x0C02130Cu || r_u32(0x80147AB8u) != 0x00000000u || r_u32(0x80147ABCu) != 0x3C048015u || r_u32(0x80147AC0u) != 0x9084A811u || r_u32(0x80147AC4u) != 0x0C02130Cu || r_u32(0x80147AC8u) != 0x00000000u || r_u32(0x80147ACCu) != 0x0C032C7Fu || r_u32(0x80147AD0u) != 0x00000000u || r_u32(0x80147AD4u) != 0x3C058015u || r_u32(0x80147AD8u) != 0x24A5B5A8u || r_u32(0x80147ADCu) != 0x8CA20000u || r_u32(0x80147AE0u) != 0x00000000u || r_u32(0x80147AE4u) != 0x10400005u || r_u32(0x80147AE8u) != 0x00000000u || r_u32(0x80147AECu) != 0x3C048011u || r_u32(0x80147AF0u) != 0x8C846998u || r_u32(0x80147AF4u) != 0x0C031EFEu || r_u32(0x80147AF8u) != 0x00000000u || r_u32(0x80147AFCu) != 0x8FBF0010u || r_u32(0x80147B00u) != 0x27BD0018u || r_u32(0x80147B04u) != 0x03E00008u || r_u32(0x80147B08u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = (uint32)sub_80147A70();
        return 1;
    case 0x80147C68u:
        if (r_u32(0x80147C68u) != 0x27BDFFD8u || r_u32(0x80147C6Cu) != 0xAFB00020u || r_u32(0x80147C70u) != 0x3C108015u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sf_subway_saved.sub_80147C68();
        return 1;
    case 0x80147D88u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80147D88u) != 0x2402FFFFu || r_u32(0x80147D8Cu) != 0x14820003u || r_u32(0x80147D90u) != 0x27BDFFF0u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sub_80147D88((uint32)args[0]);
        return 1;
    case 0x80147F8Cu:
        if (r_u32(0x80147F8Cu) != 0x27BDFFB8u || r_u32(0x80147F90u) != 0xAFBF0044u || r_u32(0x80147F94u) != 0xAFB00040u) sf_callback_image_error(target, "PARK.OVL");
        *result = (uint32)sub_80147F8C();
        return 1;
    case 0x80148474u:
        if (r_u32(0x80148474u) != 0x27BDFF80u || r_u32(0x80148478u) != 0xAFBF007Cu || r_u32(0x8014847Cu) != 0xAFB40078u) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_80148474();
        return 1;
    case 0x80148590u:
        if (r_u32(0x80148590u) != 0x27BDFFE8u || r_u32(0x80148594u) != 0xAFBF0010u || r_u32(0x80148598u) != 0x0C005D1Fu) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sf_subway_saved_2.sub_80148590();
        return 1;
    case 0x801486A8u:
        if (r_u32(target) == 0x3C028011u && r_u32(target + 4u) == 0x90426B24u && r_u32(target + 8u) == 0x27BDFFE8u)
            return sf_callbacks_page_7(target, argc, args, result);
        if (r_u32(0x801486A8u) != 0x27BDFFE0u || r_u32(0x801486ACu) != 0xAFBF0018u || r_u32(0x801486B0u) != 0xAFB10014u || r_u32(0x801486B4u) != 0x0C0058A7u || r_u32(0x801486B8u) != 0xAFB00010u || r_u32(0x801486BCu) != 0x00008821u || r_u32(0x801486C0u) != 0x3C108015u || r_u32(0x801486C4u) != 0x2610B4F0u || r_u32(0x801486C8u) != 0x8E020028u || r_u32(0x801486CCu) != 0x00000000u || r_u32(0x801486D0u) != 0x10400005u || r_u32(0x801486D4u) != 0xAE000014u || r_u32(0x801486D8u) != 0x3C048011u || r_u32(0x801486DCu) != 0x8C846964u || r_u32(0x801486E0u) != 0x0C031EDAu || r_u32(0x801486E4u) != 0x02002821u || r_u32(0x801486E8u) != 0x26310001u || r_u32(0x801486ECu) != 0x2A220004u || r_u32(0x801486F0u) != 0x1440FFF5u || r_u32(0x801486F4u) != 0x2610002Cu || r_u32(0x801486F8u) != 0x8FBF0018u || r_u32(0x801486FCu) != 0x8FB10014u || r_u32(0x80148700u) != 0x8FB00010u || r_u32(0x80148704u) != 0x27BD0020u || r_u32(0x80148708u) != 0x03E00008u || r_u32(0x8014870Cu) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = sub_801486A8();
        return 1;
    case 0x80148740u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80148740u) != 0x27BDFFE8u || r_u32(0x80148744u) != 0x10800006u || r_u32(0x80148748u) != 0xAFBF0010u) sf_callback_image_error(target, "TITLE.OVL");
        sub_80148740((uint32)args[0]); *result = 0;
        return 1;
    case 0x80148770u:
        if (r_u32(0x80148770u) != 0x27BDFD78u || r_u32(0x80148774u) != 0x24040005u || r_u32(0x80148778u) != 0x24050001u) sf_callback_image_error(target, "TITLE.OVL");
        *result = (uint32)sub_80148770();
        return 1;
    case 0x80148B1Cu:
        if (r_u32(0x80148B1Cu) != 0x3C028011u || r_u32(0x80148B20u) != 0x8C4269A4u || r_u32(0x80148B24u) != 0x3C038015u) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_80148B1C();
        return 1;
    case 0x80148BACu:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80148BACu) != 0x27BDFFE8u || r_u32(0x80148BB0u) != 0x00042400u || r_u32(0x80148BB4u) != 0x00042403u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sub_80148BAC((sint16)args[0]);
        return 1;
    case 0x80148CD4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x80148CD4u) != 0x27BDFFE8u || r_u32(0x80148CD8u) != 0xAFB00010u || r_u32(0x80148CDCu) != 0x00808021u || r_u32(0x80148CE0u) != 0x24020001u || r_u32(0x80148CE4u) != 0x1602000Bu || r_u32(0x80148CE8u) != 0xAFBF0014u || r_u32(0x80148CECu) != 0x3C028015u || r_u32(0x80148CF0u) != 0x8C42A818u || r_u32(0x80148CF4u) != 0x00000000u || r_u32(0x80148CF8u) != 0x10400006u || r_u32(0x80148CFCu) != 0x00000000u || r_u32(0x80148D00u) != 0x3C028015u || r_u32(0x80148D04u) != 0x8C42A8F0u || r_u32(0x80148D08u) != 0x00000000u || r_u32(0x80148D0Cu) != 0x02021023u || r_u32(0x80148D10u) != 0x24500001u || r_u32(0x80148D14u) != 0x3C028015u || r_u32(0x80148D18u) != 0x8C42A8B0u || r_u32(0x80148D1Cu) != 0x00000000u || r_u32(0x80148D20u) != 0x00021080u || r_u32(0x80148D24u) != 0x3C018015u || r_u32(0x80148D28u) != 0x00220821u || r_u32(0x80148D2Cu) != 0x8C22A8B4u || r_u32(0x80148D30u) != 0x00000000u || r_u32(0x80148D34u) != 0x0202102Au || r_u32(0x80148D38u) != 0x1040000Eu || r_u32(0x80148D3Cu) != 0x00000000u || r_u32(0x80148D40u) != 0x0600000Cu || r_u32(0x80148D44u) != 0x00000000u || r_u32(0x80148D48u) != 0x3C028015u || r_u32(0x80148D4Cu) != 0x8C42B468u || r_u32(0x80148D50u) != 0x00000000u || r_u32(0x80148D54u) != 0x14400005u || r_u32(0x80148D58u) != 0x24040005u || r_u32(0x80148D5Cu) != 0x24050002u || r_u32(0x80148D60u) != 0x00003021u || r_u32(0x80148D64u) != 0x0C01AF26u || r_u32(0x80148D68u) != 0x00003821u || r_u32(0x80148D6Cu) != 0x3C018015u || r_u32(0x80148D70u) != 0xAC30A8F0u || r_u32(0x80148D74u) != 0x8FBF0014u || r_u32(0x80148D78u) != 0x8FB00010u || r_u32(0x80148D7Cu) != 0x27BD0018u || r_u32(0x80148D80u) != 0x03E00008u || r_u32(0x80148D84u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = sub_80148CD4((sint32)args[0]);
        return 1;
    case 0x80148ED0u:
        if (r_u32(0x80148ED0u) != 0x27BDFFB8u || r_u32(0x80148ED4u) != 0xAFB7003Cu || r_u32(0x80148ED8u) != 0x0000B821u) sf_callback_image_error(target, "SUBWAY.OVL");
        *result = (uint32)sub_80148ED0();
        return 1;
    case 0x80148F78u:
        if (r_u32(0x80148F78u) != 0x27BDFFE0u || r_u32(0x80148F7Cu) != 0x00002021u || r_u32(0x80148F80u) != 0xAFBF0018u || r_u32(0x80148F84u) != 0xAFB10014u || r_u32(0x80148F88u) != 0x0C011212u || r_u32(0x80148F8Cu) != 0xAFB00010u || r_u32(0x80148F90u) != 0x0C00EC0Cu || r_u32(0x80148F94u) != 0x00000000u || r_u32(0x80148F98u) != 0x0C00EC7Fu || r_u32(0x80148F9Cu) != 0x00000000u || r_u32(0x80148FA0u) != 0x3C028015u || r_u32(0x80148FA4u) != 0x2442B240u || r_u32(0x80148FA8u) != 0x3C018015u || r_u32(0x80148FACu) != 0xAC20B244u || r_u32(0x80148FB0u) != 0xAC400000u || r_u32(0x80148FB4u) != 0x3C048015u || r_u32(0x80148FB8u) != 0x8C84B518u || r_u32(0x80148FBCu) != 0x24030001u || r_u32(0x80148FC0u) != 0x1480000Du || r_u32(0x80148FC4u) != 0xA4430000u || r_u32(0x80148FC8u) != 0x00008821u || r_u32(0x80148FCCu) != 0x3C108015u || r_u32(0x80148FD0u) != 0x2610B4F0u || r_u32(0x80148FD4u) != 0x3C048011u || r_u32(0x80148FD8u) != 0x8C846964u || r_u32(0x80148FDCu) != 0x02002821u || r_u32(0x80148FE0u) != 0x2610002Cu || r_u32(0x80148FE4u) != 0x0C031EC8u || r_u32(0x80148FE8u) != 0x26310001u || r_u32(0x80148FECu) != 0x2A220004u || r_u32(0x80148FF0u) != 0x1440FFF8u || r_u32(0x80148FF4u) != 0x00000000u || r_u32(0x80148FF8u) != 0x3C048015u || r_u32(0x80148FFCu) != 0x2484A6CCu || r_u32(0x80149000u) != 0x0C00595Au || r_u32(0x80149004u) != 0x00000000u || r_u32(0x80149008u) != 0x0C03369Du || r_u32(0x8014900Cu) != 0x24040001u || r_u32(0x80149010u) != 0x24040003u || r_u32(0x80149014u) != 0x00002821u || r_u32(0x80149018u) != 0x3C018011u || r_u32(0x8014901Cu) != 0xA02068D0u || r_u32(0x80149020u) != 0x3C018011u || r_u32(0x80149024u) != 0xA02068D1u || r_u32(0x80149028u) != 0x0C03616Fu || r_u32(0x8014902Cu) != 0x00003021u || r_u32(0x80149030u) != 0x8FBF0018u || r_u32(0x80149034u) != 0x8FB10014u || r_u32(0x80149038u) != 0x8FB00010u || r_u32(0x8014903Cu) != 0x27BD0020u || r_u32(0x80149040u) != 0x03E00008u || r_u32(0x80149044u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = (uint32)sub_80148F78();
        return 1;
    case 0x80149154u:
        if (r_u32(0x80149154u) != 0x3C028015u || r_u32(0x80149158u) != 0x8C42A8F0u || r_u32(0x8014915Cu) != 0x27BDFFE8u || r_u32(0x80149160u) != 0x1440000Fu || r_u32(0x80149164u) != 0xAFBF0010u || r_u32(0x80149168u) != 0x0C020BB0u || r_u32(0x8014916Cu) != 0x00000000u || r_u32(0x80149170u) != 0x3C048015u || r_u32(0x80149174u) != 0x2484A4F8u || r_u32(0x80149178u) != 0x0C00595Au || r_u32(0x8014917Cu) != 0x00000000u || r_u32(0x80149180u) != 0x3C028011u || r_u32(0x80149184u) != 0x8C4269A4u || r_u32(0x80149188u) != 0x00000000u || r_u32(0x8014918Cu) != 0x24420028u || r_u32(0x80149190u) != 0x3C018015u || r_u32(0x80149194u) != 0xAC22A80Cu || r_u32(0x80149198u) != 0x0805246Au || r_u32(0x8014919Cu) != 0x00000000u || r_u32(0x801491A0u) != 0x0C0522C7u || r_u32(0x801491A4u) != 0x00000000u || r_u32(0x801491A8u) != 0x8FBF0010u || r_u32(0x801491ACu) != 0x27BD0018u || r_u32(0x801491B0u) != 0x03E00008u || r_u32(0x801491B4u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        *result = sub_80149154();
        return 1;
    case 0x80149328u:
        if (r_u32(0x80149328u) != 0x27BDFFE0u || r_u32(0x8014932Cu) != 0x3C038015u || r_u32(0x80149330u) != 0x8C63A8F0u || r_u32(0x80149334u) != 0x24020001u || r_u32(0x80149338u) != 0x14620008u || r_u32(0x8014933Cu) != 0xAFBF0018u || r_u32(0x80149340u) != 0x3C028015u || r_u32(0x80149344u) != 0x8C42A818u || r_u32(0x80149348u) != 0x00000000u || r_u32(0x8014934Cu) != 0x10400003u || r_u32(0x80149350u) != 0x00000000u || r_u32(0x80149354u) != 0x3C018015u || r_u32(0x80149358u) != 0xAC20A8F0u || r_u32(0x8014935Cu) != 0x3C028014u || r_u32(0x80149360u) != 0x90421A20u || r_u32(0x80149364u) != 0x00000000u || r_u32(0x80149368u) != 0x10400057u || r_u32(0x8014936Cu) != 0x00003021u || r_u32(0x80149370u) != 0x240800C8u || r_u32(0x80149374u) != 0x24070046u || r_u32(0x80149378u) != 0x3C048015u || r_u32(0x8014937Cu) != 0x2484B4F0u || r_u32(0x80149380u) != 0x90850014u || r_u32(0x80149384u) != 0x00000000u || r_u32(0x80149388u) != 0xA3A50010u || r_u32(0x8014938Cu) != 0x90820015u || r_u32(0x80149390u) != 0x00000000u || r_u32(0x80149394u) != 0xA3A20011u || r_u32(0x80149398u) != 0x90820016u || r_u32(0x8014939Cu) != 0x00000000u || r_u32(0x801493A0u) != 0xA3A20012u || r_u32(0x801493A4u) != 0x24020001u || r_u32(0x801493A8u) != 0x14C20006u || r_u32(0x801493ACu) != 0x24020003u || r_u32(0x801493B0u) != 0x3C028015u || r_u32(0x801493B4u) != 0x8C42A818u || r_u32(0x801493B8u) != 0x00000000u || r_u32(0x801493BCu) != 0x1440000Eu || r_u32(0x801493C0u) != 0x24020003u || r_u32(0x801493C4u) != 0x14C20006u || r_u32(0x801493C8u) != 0x24020007u || r_u32(0x801493CCu) != 0x3C038015u || r_u32(0x801493D0u) != 0x8C63A818u || r_u32(0x801493D4u) != 0x00000000u || r_u32(0x801493D8u) != 0x14620007u || r_u32(0x801493DCu) != 0x00000000u || r_u32(0x801493E0u) != 0x3C028014u || r_u32(0x801493E4u) != 0x8C421A24u || r_u32(0x801493E8u) != 0x00000000u || r_u32(0x801493ECu) != 0x2C420275u || r_u32(0x801493F0u) != 0x1440000Cu || r_u32(0x801493F4u) != 0x00000000u || r_u32(0x801493F8u) != 0x93A30010u || r_u32(0x801493FCu) != 0x00000000u || r_u32(0x80149400u) != 0x306200FFu || r_u32(0x80149404u) != 0x1040002Au || r_u32(0x80149408u) != 0x2C42000Bu || r_u32(0x8014940Cu) != 0x14400003u || r_u32(0x80149410u) != 0x2462FFF6u || r_u32(0x80149414u) != 0x08052521u || r_u32(0x80149418u) != 0xA3A20010u || r_u32(0x8014941Cu) != 0x08052521u || r_u32(0x80149420u) != 0xA3A00010u || r_u32(0x80149424u) != 0x3C028015u || r_u32(0x80149428u) != 0x8C42A8F0u || r_u32(0x8014942Cu) != 0x00000000u || r_u32(0x80149430u) != 0x14C20008u || r_u32(0x80149434u) != 0x30A300FFu || r_u32(0x80149438u) != 0x30A200FFu || r_u32(0x8014943Cu) != 0x1048001Cu || r_u32(0x80149440u) != 0x2C4200BEu || r_u32(0x80149444u) != 0x1440000Cu || r_u32(0x80149448u) != 0x24A2000Au || r_u32(0x8014944Cu) != 0x08052521u || r_u32(0x80149450u) != 0xA3A80010u || r_u32(0x80149454u) != 0x10670016u || r_u32(0x80149458u) != 0x2C620051u || r_u32(0x8014945Cu) != 0x14400004u || r_u32(0x80149460u) != 0x2C62003Cu || r_u32(0x80149464u) != 0x24A2FFF6u || r_u32(0x80149468u) != 0x08052521u || r_u32(0x8014946Cu) != 0xA3A20010u || r_u32(0x80149470u) != 0x10400003u || r_u32(0x80149474u) != 0x24A2000Au || r_u32(0x80149478u) != 0x08052521u || r_u32(0x8014947Cu) != 0xA3A20010u || r_u32(0x80149480u) != 0xA3A70010u || r_u32(0x80149484u) != 0x93A20010u || r_u32(0x80149488u) != 0x00000000u || r_u32(0x8014948Cu) != 0xA3A20012u || r_u32(0x80149490u) != 0xA3A20011u || r_u32(0x80149494u) != 0xA0820014u || r_u32(0x80149498u) != 0x93A20011u || r_u32(0x8014949Cu) != 0x00000000u || r_u32(0x801494A0u) != 0xA0820015u || r_u32(0x801494A4u) != 0x93A20012u || r_u32(0x801494A8u) != 0x00000000u || r_u32(0x801494ACu) != 0xA0820016u || r_u32(0x801494B0u) != 0x24C60001u || r_u32(0x801494B4u) != 0x28C20004u || r_u32(0x801494B8u) != 0x1440FFB1u || r_u32(0x801494BCu) != 0x2484002Cu || r_u32(0x801494C0u) != 0x08052547u || r_u32(0x801494C4u) != 0x00000000u || r_u32(0x801494C8u) != 0x0C0521AAu || r_u32(0x801494CCu) != 0x00000000u || r_u32(0x801494D0u) != 0x0C051E9Cu || r_u32(0x801494D4u) != 0x00000000u || r_u32(0x801494D8u) != 0x2402000Bu || r_u32(0x801494DCu) != 0x3C018015u || r_u32(0x801494E0u) != 0xAC22A8B0u || r_u32(0x801494E4u) != 0x00003021u || r_u32(0x801494E8u) != 0x3C048011u || r_u32(0x801494ECu) != 0x2484BAF4u || r_u32(0x801494F0u) != 0x3C038015u || r_u32(0x801494F4u) != 0x2463A900u || r_u32(0x801494F8u) != 0x8C620000u || r_u32(0x801494FCu) != 0x24630004u || r_u32(0x80149500u) != 0x24C60001u || r_u32(0x80149504u) != 0xAC820000u || r_u32(0x80149508u) != 0x28C20009u || r_u32(0x8014950Cu) != 0x1440FFFAu || r_u32(0x80149510u) != 0x24840004u || r_u32(0x80149514u) != 0x0C00E5C2u || r_u32(0x80149518u) != 0x24040001u || r_u32(0x8014951Cu) != 0x8FBF0018u || r_u32(0x80149520u) != 0x27BD0020u || r_u32(0x80149524u) != 0x03E00008u || r_u32(0x80149528u) != 0x00000000u) sf_callback_image_error(target, "TITLE.OVL");
        sub_80149328(); *result = 0;
        return 1;
    case 0x80149558u:
        if (r_u32(0x80149558u) != 0x27BDFFC8u || r_u32(0x8014955Cu) != 0xAFB20028u || r_u32(0x80149560u) != 0x00009021u) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_80149558();
        return 1;
    case 0x80149880u:
        if (r_u32(0x80149880u) != 0x27BDFFD8u || r_u32(0x80149884u) != 0x27A40010u || r_u32(0x80149888u) != 0x00002821u) sf_callback_image_error(target, "TITLE.DEP.OVL");
        *result = (uint32)sub_80149880();
        return 1;
    case 0x80149CF4u:
        if (r_u32(0x80149CF4u) != 0x27BDFFD0u || r_u32(0x80149CF8u) != 0xAFBF002Cu || r_u32(0x80149CFCu) != 0xAFB20028u) sf_callback_image_error(target, "TITLE.OVL");
        *result = (uint32)sub_80149CF4();
        return 1;
    case 0x8014C500u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014C500u) != 0x27BDFF90u || r_u32(0x8014C504u) != 0x308400FFu || r_u32(0x8014C508u) != 0xAFBF006Cu) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014C500((uint8)args[0]);
        return 1;
    case 0x8014C834u:
        if (r_u32(0x8014C834u) != 0x27BDFFA8u || r_u32(0x8014C838u) != 0xAFB1004Cu || r_u32(0x8014C83Cu) != 0x3C118013u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = sub_8014C834();
        return 1;
    case 0x8014C94Cu:
        if (argc < 2u) sf_callback_arity_error(target, 2u, argc);
        if (r_u32(0x8014C94Cu) != 0x27BDFF88u || r_u32(0x8014C950u) != 0xAFB60068u || r_u32(0x8014C954u) != 0x00A0B021u) sf_callback_image_error(target, "INIT.MAIN.OVL");
        *result = (uint32)sub_8014C94C((sint16)args[0], (uint32)args[1]);
        return 1;
    case 0x8014CC70u:
        if (r_u32(0x8014CC70u) != 0x27BDFFC0u || r_u32(0x8014CC74u) != 0x3C048013u || r_u32(0x8014CC78u) != 0x84840C88u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014CC70();
        return 1;
    case 0x8014D118u:
        if (r_u32(0x8014D118u) != 0x3C028011u || r_u32(0x8014D11Cu) != 0x8C426A5Cu || r_u32(0x8014D120u) != 0x27BDFFD0u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014D118();
        return 1;
    case 0x8014D270u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014D270u) != 0x27BDFF78u || r_u32(0x8014D274u) != 0xAFB40080u || r_u32(0x8014D278u) != 0x0080A021u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014D270((uint32)args[0]);
        return 1;
    case 0x8014D4F4u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014D4F4u) != 0x27BDFFD8u || r_u32(0x8014D4F8u) != 0x3C038011u || r_u32(0x8014D4FCu) != 0x8C636984u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014D4F4((sint16)args[0]);
        return 1;
    case 0x8014D5A0u:
        if (r_u32(0x8014D5A0u) != 0x27BDFF78u || r_u32(0x8014D5A4u) != 0x24040006u || r_u32(0x8014D5A8u) != 0xAFBF0080u || r_u32(0x8014D5ACu) != 0xAFB3007Cu || r_u32(0x8014D5B0u) != 0xAFB20078u || r_u32(0x8014D5B4u) != 0xAFB10074u || r_u32(0x8014D5B8u) != 0x0C011212u || r_u32(0x8014D5BCu) != 0xAFB00070u || r_u32(0x8014D5C0u) != 0x2404FF65u || r_u32(0x8014D5C4u) != 0x2405FFA6u || r_u32(0x8014D5C8u) != 0x24060136u || r_u32(0x8014D5CCu) != 0x0C021266u || r_u32(0x8014D5D0u) != 0x240700AAu || r_u32(0x8014D5D4u) != 0x304400FFu || r_u32(0x8014D5D8u) != 0x2405006Eu || r_u32(0x8014D5DCu) != 0x24060082u || r_u32(0x8014D5E0u) != 0x3C018011u || r_u32(0x8014D5E4u) != 0xA0225F16u || r_u32(0x8014D5E8u) != 0x0C021374u || r_u32(0x8014D5ECu) != 0x240700C8u || r_u32(0x8014D5F0u) != 0x3C028011u || r_u32(0x8014D5F4u) != 0x8C4268D4u || r_u32(0x8014D5F8u) != 0x00000000u || r_u32(0x8014D5FCu) != 0x8C460000u || r_u32(0x8014D600u) != 0x8C470004u || r_u32(0x8014D604u) != 0x3C058015u || r_u32(0x8014D608u) != 0x24A5C2B4u || r_u32(0x8014D60Cu) != 0x0C03B249u || r_u32(0x8014D610u) != 0x27A40010u || r_u32(0x8014D614u) != 0x27A50010u || r_u32(0x8014D618u) != 0x2406FFFFu || r_u32(0x8014D61Cu) != 0x3C048011u || r_u32(0x8014D620u) != 0x90845F16u || r_u32(0x8014D624u) != 0x0C02160Bu || r_u32(0x8014D628u) != 0x00003821u || r_u32(0x8014D62Cu) != 0x3C028011u || r_u32(0x8014D630u) != 0x8C4264B0u || r_u32(0x8014D634u) != 0x00000000u || r_u32(0x8014D638u) != 0x1040003Au || r_u32(0x8014D63Cu) != 0x00000000u || r_u32(0x8014D640u) != 0x3C028011u || r_u32(0x8014D644u) != 0x8C4268D4u || r_u32(0x8014D648u) != 0x00000000u || r_u32(0x8014D64Cu) != 0x8C53000Cu || r_u32(0x8014D650u) != 0x00000000u || r_u32(0x8014D654u) != 0x2A620003u || r_u32(0x8014D658u) != 0x14400002u || r_u32(0x8014D65Cu) != 0x00009021u || r_u32(0x8014D660u) != 0x24130002u || r_u32(0x8014D664u) != 0x1A60000Eu || r_u32(0x8014D668u) != 0x00008021u || r_u32(0x8014D66Cu) != 0x3C028011u || r_u32(0x8014D670u) != 0x8C4268D4u || r_u32(0x8014D674u) != 0x00000000u || r_u32(0x8014D678u) != 0x8C430010u || r_u32(0x8014D67Cu) != 0x00101080u || r_u32(0x8014D680u) != 0x00431021u || r_u32(0x8014D684u) != 0x8C440000u || r_u32(0x8014D688u) != 0x0C03B229u || r_u32(0x8014D68Cu) != 0x26100001u || r_u32(0x8014D690u) != 0x02429021u || r_u32(0x8014D694u) != 0x0213102Au || r_u32(0x8014D698u) != 0x1440FFF4u || r_u32(0x8014D69Cu) != 0x00000000u || r_u32(0x8014D6A0u) != 0x3C118011u || r_u32(0x8014D6A4u) != 0x8E3164B0u || r_u32(0x8014D6A8u) != 0x02402821u || r_u32(0x8014D6ACu) != 0x00008021u || r_u32(0x8014D6B0u) != 0x0C021235u || r_u32(0x8014D6B4u) != 0x02202021u || r_u32(0x8014D6B8u) != 0x1A600018u || r_u32(0x8014D6BCu) != 0x00000000u || r_u32(0x8014D6C0u) != 0x2406FFFFu || r_u32(0x8014D6C4u) != 0x02203821u || r_u32(0x8014D6C8u) != 0x3C028011u || r_u32(0x8014D6CCu) != 0x8C4268D4u || r_u32(0x8014D6D0u) != 0x3C048011u || r_u32(0x8014D6D4u) != 0x90845F16u || r_u32(0x8014D6D8u) != 0x8C430010u || r_u32(0x8014D6DCu) != 0x00101080u || r_u32(0x8014D6E0u) != 0x00431021u || r_u32(0x8014D6E4u) != 0x8C450000u || r_u32(0x8014D6E8u) != 0x0C02160Bu || r_u32(0x8014D6ECu) != 0x26100001u || r_u32(0x8014D6F0u) != 0x3044FFFFu || r_u32(0x8014D6F4u) != 0x0C0218B7u || r_u32(0x8014D6F8u) != 0x00002821u || r_u32(0x8014D6FCu) != 0x00021840u || r_u32(0x8014D700u) != 0x00621821u || r_u32(0x8014D704u) != 0x00031880u || r_u32(0x8014D708u) != 0x00621823u || r_u32(0x8014D70Cu) != 0x00031880u || r_u32(0x8014D710u) != 0x0213102Au || r_u32(0x8014D714u) != 0x1440FFEAu || r_u32(0x8014D718u) != 0x02238821u || r_u32(0x8014D71Cu) != 0x3C018011u || r_u32(0x8014D720u) != 0xAC3164B0u || r_u32(0x8014D724u) != 0x8FBF0080u || r_u32(0x8014D728u) != 0x8FB3007Cu || r_u32(0x8014D72Cu) != 0x8FB20078u || r_u32(0x8014D730u) != 0x8FB10074u || r_u32(0x8014D734u) != 0x8FB00070u || r_u32(0x8014D738u) != 0x27BD0088u || r_u32(0x8014D73Cu) != 0x03E00008u || r_u32(0x8014D740u) != 0x00000000u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014D5A0();
        return 1;
    case 0x8014D744u:
        if (argc < 1u) sf_callback_arity_error(target, 1u, argc);
        if (r_u32(0x8014D744u) != 0x27BDFFE0u || r_u32(0x8014D748u) != 0xAFB00018u || r_u32(0x8014D74Cu) != 0xAFBF001Cu || r_u32(0x8014D750u) != 0x0C0378FFu || r_u32(0x8014D754u) != 0x2490FFFCu || r_u32(0x8014D758u) != 0x00021083u || r_u32(0x8014D75Cu) != 0x2444FFFEu || r_u32(0x8014D760u) != 0x3C020001u || r_u32(0x8014D764u) != 0x24429038u || r_u32(0x8014D768u) != 0x00021082u || r_u32(0x8014D76Cu) != 0x00822023u || r_u32(0x8014D770u) != 0x3C02FFFEu || r_u32(0x8014D774u) != 0x34422B40u || r_u32(0x8014D778u) != 0x00822021u || r_u32(0x8014D77Cu) != 0x18800006u || r_u32(0x8014D780u) != 0x00001821u || r_u32(0x8014D784u) != 0xAE000000u || r_u32(0x8014D788u) != 0x24630001u || r_u32(0x8014D78Cu) != 0x0064102Au || r_u32(0x8014D790u) != 0x1440FFFCu || r_u32(0x8014D794u) != 0x2610FFFCu || r_u32(0x8014D798u) != 0x8FBF001Cu || r_u32(0x8014D79Cu) != 0x8FB00018u || r_u32(0x8014D7A0u) != 0x27BD0020u || r_u32(0x8014D7A4u) != 0x03E00008u || r_u32(0x8014D7A8u) != 0x00000000u) sf_callback_image_error(target, "INIT.DEP.OVL");
        *result = (uint32)sub_8014D744((uint32)args[0]);
        return 1;
    default: return 0;
    }
}
