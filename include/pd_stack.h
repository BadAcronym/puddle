#ifndef PUDDLE_STACK_H
#define PUDDLE_STACK_H

#include "pd_int_types.h"

#define PD_STACK_INIT_SIZE 32

typedef struct StackHeader
{
    size size;
    size cap;
}
StackHeader;

// take care to declare 0, not some garbage pointer.
#define pdStack(type) type *

#define pdStackHeader(stack) ((StackHeader*)stack - 1)
#define pdStackSize(stack) (pdStackHeader(stack)->size)
#define pdStackCap(stack)  (pdStackHeader(stack)->cap)

#define pdStackFree(stack)                                                             \
do                                                                                     \
{                                                                                      \
    if(!stack)                                                                         \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    free(pdStackHeader(stack));                                                        \
    stack = 0;                                                                         \
}                                                                                      \
while(0);                                                                              \

// make sure to pass a pointer that is either null, or a correctly constructed stack
// that has a stack header at ptr - 1.
#define pdStackReserve(stack, requested)                                               \
do                                                                                     \
{                                                                                      \
    if(stack && (requested) <= pdStackCap(stack))                                      \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    StackHeader *header = 0;                                                           \
    bool        init    = false;                                                       \
    if(stack)                                                                          \
    {                                                                                  \
        header = pdStackHeader(stack);                                                 \
    }                                                                                  \
    else                                                                               \
    {                                                                                  \
        init = true;                                                                   \
    }                                                                                  \
                                                                                       \
    size alloc = (requested);                                                          \
    if(requested <= 0)                                                                 \
    {                                                                                  \
        alloc = PD_STACK_INIT_SIZE;                                                    \
    }                                                                                  \
                                                                                       \
    header = realloc(header, alloc * sizeof(*stack) + sizeof(StackHeader));            \
    if(!header)                                                                        \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    header->cap = alloc;                                                               \
    if(init)                                                                           \
    {                                                                                  \
        header->size = 0;                                                              \
    }                                                                                  \
    stack = (void*)(header + 1);                                                       \
}                                                                                      \
while(0)

#define pdStackPush(stack, elem)                                                       \
do                                                                                     \
{                                                                                      \
    if(!stack)                                                                         \
    {                                                                                  \
        pdStackReserve(stack, PD_STACK_INIT_SIZE);                                     \
    }                                                                                  \
    else if(pdStackSize(stack) + 1 > pdStackCap(stack))                                \
    {                                                                                  \
        pdStackReserve(stack, pdStackCap(stack) * 2);                                  \
    }                                                                                  \
                                                                                       \
    stack[pdStackSize(stack)] = elem;                                                  \
    ++pdStackSize(stack);                                                              \
}                                                                                      \
while(0)

#define pdStackPop(stack, retVal)                                                      \
do                                                                                     \
{                                                                                      \
    if(!stack || !pdStackSize(stack))                                                  \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    retVal = stack[pdStackSize(stack) - 1];                                            \
    --pdStackSize(stack);                                                              \
}                                                                                      \
while(0)                                                                               \

#define pdStackSort(stack)                                                             \
do                                                                                     \
{                                                                                      \
    if(!stack || !pdStackSize(stack))                                                  \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdStackSize(stack);                                                       \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(stack[j] > stack[j + 1])                                                \
            {                                                                          \
                u08 tmp[sizeof(*stack)];                                               \
                memcpy(tmp,           &stack[j],     sizeof(*stack));                  \
                memcpy(&stack[j],     &stack[j + 1], sizeof(*stack));                  \
                memcpy(&stack[j + 1], tmp,           sizeof(*stack));                  \
                swapped = true;                                                        \
            }                                                                          \
        }                                                                              \
                                                                                       \
        if(!swapped)                                                                   \
        {                                                                              \
            break;                                                                     \
        }                                                                              \
    }                                                                                  \
}                                                                                      \
while(0)                                                                               \

#define pdStackSortStructs(stack, member)                                              \
do                                                                                     \
{                                                                                      \
    if(!stack || !pdStackSize(stack))                                                  \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdStackSize(stack);                                                       \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(stack[j].member > stack[j + 1].member)                                  \
            {                                                                          \
                u08 tmp[sizeof(*stack)];                                               \
                memcpy(tmp,         &stack[j],     sizeof(*stack));                    \
                memcpy(&stack[j],     &stack[j + 1], sizeof(*stack));                  \
                memcpy(&stack[j + 1], tmp,         sizeof(*stack));                    \
                swapped = true;                                                        \
            }                                                                          \
        }                                                                              \
                                                                                       \
        if(!swapped)                                                                   \
        {                                                                              \
            break;                                                                     \
        }                                                                              \
    }                                                                                  \
}                                                                                      \
while(0)                                                                               \

#endif
