#ifndef SF_GAME_DRAFT_H
#define SF_GAME_DRAFT_H

#include "psx.h"
#include "xport.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* TODO Resolve guest memory adapters during integration */
uint32 sf_debug_fast_path_enabled(void);
void sf_debug_flow_update(void);
void *sf_draft_guest_ptr(uint32 address);
void *sf_draft_native_pointer(uint32 address);
uint32 sf_draft_guest_address(const void *pointer);
uint32 sf_draft_carry_add(uint64 left, uint64 right, uint32 width);
uint32 sf_draft_call(uint32 target, uint32 argc, const uint32 *args);
uint32 sf_native_assertion_result(sint8 condition, uint32 text, uint32 file, sint32 line);
void sf_native_arithmetic_exception(uint32 owner, uint32 site);
void sub_800C2234(uint32 owner, sint16 channel, sint16 desired, sint16 duration, sint16 mode);
uint32 sub_8002FF6C(sint32 actor);
uint32 sub_8007EFD0(uint32 entity);
void sub_800549DC(uint32 effect);
uint32 sub_800540DC(uint32 effect);
uint32 sub_80025204(sint32 actor, sint32 event);
uint32 sf_character_event_read(uint32 address, uint32 width);
void sf_character_event_write(uint32 address, uint32 value, uint32 width);
void sf_gte_write_data(uint32 index, uint32 value);
uint32 sf_gte_read_data(uint32 index);
uint32 sf_gte_color_02(void);
sint32 sf_gte_execute(uint32 command);
__declspec(noreturn) void _break(uint32 code, uint32 subcode);

#define SF_DRAFT_GP 0x80115C68u
#define SF_DRAFT_PTR(type, address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#define BOOL sint32
#define _BYTE uint8
#define _WORD uint16
#define _DWORD uint32
#define _QWORD uint64
#define _BOOL1 uint8
#define _BOOL2 uint16
#define _BOOL4 uint32
#define BYTEn(value, index) (((uint8 *)&(value))[index])
#define WORDn(value, index) (((uint16 *)&(value))[index])
#define DWORDn(value, index) (((uint32 *)&(value))[index])
#ifdef LOBYTE
    #undef LOBYTE
#endif
#ifdef HIBYTE
    #undef HIBYTE
#endif
#ifdef LOWORD
    #undef LOWORD
#endif
#ifdef HIWORD
    #undef HIWORD
#endif
#define LOBYTE(value) BYTEn(value, 0)
#define HIBYTE(value) BYTEn(value, sizeof(value) - 1)
#define LOWORD(value) WORDn(value, 0)
#define HIWORD(value) WORDn(value, sizeof(value) / 2 - 1)
#define LODWORD(value) DWORDn(value, 0)
#define HIDWORD(value) DWORDn(value, 1)
#define BYTE1(value) BYTEn(value, 1)
#define BYTE2(value) BYTEn(value, 2)
#define BYTE3(value) BYTEn(value, 3)
#define WORD1(value) WORDn(value, 1)
#define WORD2(value) WORDn(value, 2)
#define SLOBYTE(value) (*((sint8 *)&(value)))
#define SLOWORD(value) (*((sint16 *)&(value)))
#define SLODWORD(value) (*((sint32 *)&(value)))
#define SBYTE2(value) (((sint8 *)&(value))[2])
#define SHIBYTE(value) (((sint8 *)&(value))[sizeof(value) - 1])
#define SHIWORD(value) (((sint16 *)&(value))[sizeof(value) / 2 - 1])
#define SHIDWORD(value) (((sint32 *)&(value))[1])
#define __CFADD__(left, right) sf_draft_carry_add((uint64)(left), (uint64)(right), sizeof(left))
#define __PAIR64__(high, low) (((uint64)(uint32)(high) << 32) | (uint32)(low))
#define __PAIR32__(high, low) (((uint32)(uint16)(high) << 16) | (uint16)(low))

#include "batch.h"

#endif
