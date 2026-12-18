#ifndef PUDDLE_QUEUE_H
#define PUDDLE_QUEUE_H

#include "pd_int_types.h"

#define PD_QUEUE_INIT_SIZE 32

typedef struct QueueHeader
{
    size size;
    size cap;
}
QueueHeader;

// take care to declare 0, not some garbage pointer.
#define pdQueue(type) type *

#define pdQueueHeader(arr) ((QueueHeader*)arr - 1)
#define pdQueueSize(arr) (pdQueueHeader(arr)->size)
#define pdQueueCap(arr)  (pdQueueHeader(arr)->cap)

#define pdQueueFree(queue)                                                             \
do                                                                                     \
{                                                                                      \
    if(!queue)                                                                         \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    free(pdQueueHeader(queue));                                                        \
}                                                                                      \
while(0);                                                                              \

// make sure to pass a pointer that is either null, or a correctly constructed queue
// that has a queue header at ptr - 1.
#define pdQueueReserve(queue, requested)                                               \
do                                                                                     \
{                                                                                      \
    if(queue && (requested) <= pdQueueCap(queue))                                            \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    QueueHeader *header = 0;                                                           \
    u08         init    = 0;                                                           \
    if(queue)                                                                          \
    {                                                                                  \
        header = pdQueueHeader(queue);                                                 \
    }                                                                                  \
    else                                                                               \
    {                                                                                  \
        init = 1;                                                                      \
    }                                                                                  \
                                                                                       \
    size alloc = (requested);                                                          \
    if(requested <= 0)                                                                 \
    {                                                                                  \
        alloc = PD_QUEUE_INIT_SIZE;                                                    \
    }                                                                                  \
                                                                                       \
    header = realloc(header, alloc * sizeof(*queue) + sizeof(QueueHeader));            \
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
    queue = (void*)(header + 1);                                                       \
}                                                                                      \
while(0)

#define pdQueuePush(queue, elem)                                                       \
do                                                                                     \
{                                                                                      \
    if(!queue)                                                                         \
    {                                                                                  \
        pdQueueReserve(queue, PD_QUEUE_INIT_SIZE);                                     \
    }                                                                                  \
    else if(pdQueueSize(queue) + 1 > pdQueueCap(queue))                                \
    {                                                                                  \
        pdQueueReserve(queue, pdQueueCap(queue) * 2);                                  \
    }                                                                                  \
                                                                                       \
    queue[pdQueueSize(queue)] = elem;                                                  \
    ++pdQueueSize(queue);                                                              \
}                                                                                      \
while(0)

#define pdQueuePop(queue, retVal)                                                      \
do                                                                                     \
{                                                                                      \
    if(!queue || !pdQueueSize(queue))                                                  \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    retVal = *queue;                                                                   \
                                                                                       \
    size moveSize = (pdQueueSize(queue) - 1) * sizeof(*queue);                         \
    memmove(queue, queue + 1, moveSize);                                               \
    --pdQueueSize(queue);                                                              \
}                                                                                      \
while(0)                                                                               \

#define pdQueueSort(queue)                                                             \
do                                                                                     \
{                                                                                      \
    if(!queue || !pdQueueSize(queue))                                                  \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdQueueSize(queue);                                                       \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(queue[j] > queue[j + 1])                                                \
            {                                                                          \
                pdQueuePush(queue, queue[j]);                                                \
                memcpy(&queue[j], &queue[j + 1], sizeof(*queue));                            \
                queue[j + 1] = queue[N];                                               \
                --pdQueueSize(queue);                                                  \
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

#define pdQueueSortStructs(queue, member)                                              \
do                                                                                     \
{                                                                                      \
    if(!queue || !pdQueueSize(queue))                                                        \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    size N = pdQueueSize(queue);                                                       \
                                                                                       \
    for(size i = 0; i < N - 1; ++i)                                                    \
    {                                                                                  \
        bool swapped = false;                                                          \
                                                                                       \
        for(size j = 0; j < N - i - 1; ++j)                                            \
        {                                                                              \
            if(queue[j].member > queue[j + 1].member)                                  \
            {                                                                          \
                pdQueuePush(queue, queue[j]);                                                \
                memcpy(&queue[j], &queue[j + 1], sizeof(*queue));                            \
                queue[j + 1] = queue[N];                                               \
                --pdQueueSize(queue);                                                  \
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
