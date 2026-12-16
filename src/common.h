#ifndef COMMON_H
#define COMMON_H

#include "xport.h"

/* components follow the selected projection plane */
typedef union
{
    struct
    {
        sint32 x, y;
    };

    sint32 v[2];
    uint32 u[2];
} VEC2;

/* unsigned views retain wrapping word arithmetic */
typedef union
{
    struct
    {
        sint32 x, y, z;
    };

    sint32 v[3];
    uint32 u[3];
} VEC3;

/* the fourth word retains its owner-defined meaning */
typedef union
{
    struct
    {
        sint32 x, y, z;
        uint32 w;
    };

    VEC3 xyz;
    sint32 v[4];
    uint32 u[4];
} VEC4;

typedef union
{
    struct
    {
        sint16 x, y, z;
    };

    sint16 v[3];
    uint16 u[3];
} VEC3S;

typedef union
{
    struct
    {
        sint16 x, y, z, w;
    };

    sint16 v[4];
    uint16 u[4];
} VEC4S;

typedef union
{
    struct
    {
        sint16 r, g, b;
    };

    sint16 v[3];
    uint16 u[3];
} RGB16;

typedef union
{
    struct
    {
        sint32 r, g, b;
    };

    sint32 v[3];
    uint32 u[3];
} RGB32;

typedef union
{
    struct
    {
        sint16 x, y, width, height;
    };

    sint16 v[4];
} RECT16;

uint32 ParticleBreath(uint32 id);

typedef struct LIST_NODE
{
    void *value;
    struct LIST_NODE *prev;
    struct LIST_NODE *next;
} LIST_NODE;

enum
{
    LIST_NODE_COUNT = 850
};

void EGSListInit(void);
LIST_NODE *EGSListAdd(LIST_NODE **head, void *value);
LIST_NODE *EGSListAddToEnd(LIST_NODE **head, LIST_NODE *after, void *value);
sint32 EGSListFind(LIST_NODE *const *head, const LIST_NODE *target, const void *value);
uint32 list_remove(LIST_NODE **head, LIST_NODE *node, uint32 fallback);
uint32 EGSListRemove(LIST_NODE **head, LIST_NODE *node);
void EGSListFlush(LIST_NODE **head);

__declspec(noreturn) void _break(uint32 code, uint32 subcode);
void arithmetic_fault(uint32 entry, uint32 site);

#endif
