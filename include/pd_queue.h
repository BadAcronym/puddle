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

#define pdQueueHeader(q) ((QueueHeader*)q - 1)
#define pdQueueSize(q) (pdQueueHeader(q)->size)
#define pdQueueCap(q)  (pdQueueHeader(q)->cap)

#define pdQueueFree(queue)                                                             \
do                                                                                     \
{                                                                                      \
    if(!queue)                                                                         \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    free(pdQueueHeader(queue));                                                        \
    queue = 0;                                                                         \
}                                                                                      \
while(0);                                                                              \

// make sure to pass a pointer that is either null, or a correctly constructed queue
// that has a queue header at ptr - 1.
#define pdQueueReserve(queue, requested)                                               \
do                                                                                     \
{                                                                                      \
    if(queue && (requested) <= pdQueueCap(queue))                                      \
    {                                                                                  \
        break;                                                                         \
    }                                                                                  \
                                                                                       \
    QueueHeader *header = 0;                                                           \
    bool        init    = false;                                                       \
    if(queue)                                                                          \
    {                                                                                  \
        header = pdQueueHeader(queue);                                                 \
    }                                                                                  \
    else                                                                               \
    {                                                                                  \
        init = true;                                                                   \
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
                u08 tmp[sizeof(*queue)];                                               \
                memcpy(tmp,           &queue[j],     sizeof(*queue));                  \
                memcpy(&queue[j],     &queue[j + 1], sizeof(*queue));                  \
                memcpy(&queue[j + 1], tmp,           sizeof(*queue));                  \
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
            if(queue[j].member > queue[j + 1].member)                                  \
            {                                                                          \
                u08 tmp[sizeof(*queue)];                                               \
                memcpy(tmp,           &queue[j],     sizeof(*queue));                  \
                memcpy(&queue[j],     &queue[j + 1], sizeof(*queue));                  \
                memcpy(&queue[j + 1], tmp,           sizeof(*queue));                  \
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
