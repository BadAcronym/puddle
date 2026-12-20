#ifndef PUDDLE_DYNARR_H
#define PUDDLE_DYNARR_H

#include "pd_int_types.h"

// for malloc/free
#include <stdlib.h>
#include <memory.h>

#define PD_ARR_INIT_SIZE 32

typedef struct ArrayHeader
{
    size size;
    size cap;
}
ArrayHeader;

// take care to declare 0, not some garbage pointer.
#define pdArr(type) type *

#define pdArrHeader(arr) ((ArrayHeader*)arr - 1)
#define pdArrSize(arr) (pdArrHeader(arr)->size)
#define pdArrCap(arr)  (pdArrHeader(arr)->cap)

#define pdArrFree(arr)                                                                 \
do                                                                                     \
{                                                                                      \
    if(!arr)                                                                           \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    free(pdArrHeader(arr));                                                            \
    arr = 0;                                                                           \
}                                                                                      \
while(0);                                                                              \

// make sure to pass a pointer that is either null, or a correctly constructed array
// that has an array header at ptr - 1.
#define pdArrReserve(arr, requested)                                                   \
do                                                                                     \
{                                                                                      \
    if(arr && (requested) <= pdArrCap(arr))                                            \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    ArrayHeader *header = 0;                                                           \
    bool        init    = false;                                                       \
    if(arr)                                                                            \
    {                                                                                  \
        header = pdArrHeader(arr);                                                     \
    }                                                                                  \
    else                                                                               \
    {                                                                                  \
        init = true;                                                                   \
    }                                                                                  \
                                                                                       \
    size alloc = (requested);                                                          \
    if(requested <= 0)                                                                 \
    {                                                                                  \
        alloc = PD_ARR_INIT_SIZE;                                                      \
    }                                                                                  \
                                                                                       \
    header = realloc(header, alloc * sizeof(*arr) + sizeof(ArrayHeader));              \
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
    arr = (void*)(header + 1);                                                         \
}                                                                                      \
while(0)

#define pdArrPush(arr, elem)                                                           \
do                                                                                     \
{                                                                                      \
    if(!arr)                                                                           \
    {                                                                                  \
        pdArrReserve(arr, PD_ARR_INIT_SIZE);                                           \
    }                                                                                  \
    else if(pdArrSize(arr) + 1 > pdArrCap(arr))                                        \
    {                                                                                  \
        pdArrReserve(arr, pdArrCap(arr) * 2);                                          \
    }                                                                                  \
                                                                                       \
    arr[pdArrSize(arr)] = elem;                                                        \
    ++pdArrSize(arr);                                                                  \
}                                                                                      \
while(0)

#define pdArrRemove(arr, index, value)                                                 \
do                                                                                     \
{                                                                                      \
    if(!arr || !pdArrSize(arr) || (index) > pdArrSize(arr) - 1)                        \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    if(index == pdArrSize(arr) - 1)                                                    \
    {                                                                                  \
        arr[index] = value;                                                            \
        --pdArrSize(arr);                                                              \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size moveSize = (pdArrSize(arr) - (index) - 1) * sizeof(*arr);                     \
    memmove(&arr[(index)], &arr[(index) + 1], moveSize);                               \
    --pdArrSize(arr);                                                                  \
}                                                                                      \
while(0)                                                                               \

#define pdArrSort(arr)                                                                 \
do                                                                                     \
{                                                                                      \
    if(!arr || !pdArrSize(arr))                                                        \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdArrSize(arr);                                                           \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(arr[j] > arr[j + 1])                                                    \
            {                                                                          \
                u08 tmp[sizeof(*arr)];                                                 \
                memcpy(tmp,         &arr[j],     sizeof(*arr));                        \
                memcpy(&arr[j],     &arr[j + 1], sizeof(*arr));                        \
                memcpy(&arr[j + 1], tmp,         sizeof(*arr));                        \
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

#define pdArrSortStructs(arr, member)                                                  \
do                                                                                     \
{                                                                                      \
    if(!arr || !pdArrSize(arr))                                                        \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdArrSize(arr);                                                           \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(arr[j].member > arr[j + 1].member)                                      \
            {                                                                          \
                u08 tmp[sizeof(*arr)];                                                 \
                memcpy(tmp,         &arr[j],     sizeof(*arr));                        \
                memcpy(&arr[j],     &arr[j + 1], sizeof(*arr));                        \
                memcpy(&arr[j + 1], tmp,         sizeof(*arr));                        \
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
