#ifndef ARR_LIST_H
#define ARR_LIST_H

#include <stdio.h>

typedef struct
{
    size_t count;
    size_t capacity;
} Header;

#define ARR_INIT_CAPACITY 50

#define arrlist_push(arr, value)                                                         \
    do                                                                                   \
    {                                                                                    \
        if ((arr) == NULL)                                                               \
        {                                                                                \
            Header *header = malloc(sizeof(arr) * (ARR_INIT_CAPACITY) + sizeof(Header)); \
            header->count = 0;                                                           \
            header->capacity = ARR_INIT_CAPACITY;                                        \
            arr = (void *)(header + 1);                                                  \
        }                                                                                \
                                                                                         \
        Header *header = (Header *)(arr) - 1;                                            \
        if (header->count >= header->capacity)                                           \
        {                                                                                \
            header->capacity *= 2;                                                       \
            header = realloc(header, sizeof(arr) * header->capacity + sizeof(Header));   \
            arr = (void *)(header + 1);                                                  \
        }                                                                                \
        (arr)[header->count++] = value;                                                  \
    } while (0)

#define arrlist_remove(arr, index)                                  \
    do                                                              \
    {                                                               \
        if ((arr) != NULL)                                          \
        {                                                           \
            Header *header = (Header *)(arr) - 1;                   \
                                                                    \
            if ((index) < header->count)                           \
            {                                                       \
                for (int i = (index); i < (header->count - 1); i++) \
                {                                                   \
                    (arr)[i] = (arr)[i + 1];                        \
                }                                                   \
                                                                    \
                if(header->count > 0) header->count--;                                    \
            }                                                       \
        }                                                           \
    } while (0)

#define arrlist_len(arr) ((Header *)(arr) - 1)->count

#define arrlist_free(arr) (free((Header *)(arr) - 1))

#endif