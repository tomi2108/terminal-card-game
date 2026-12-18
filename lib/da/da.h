#pragma once

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct {
  size_t count;
  size_t capacity;
} Header;

#define ARR_INIT_CAPACITY 64

#define arr_len(arr) ((arr) ? ((Header *)(arr) - 1)->count : 0)

#define arr_push(arr, value)                                                   \
  do {                                                                         \
    if (!(arr) ||                                                              \
        ((Header *)(arr) - 1)->count >= ((Header *)(arr) - 1)->capacity) {     \
      size_t capacity =                                                        \
          (arr) ? ((Header *)(arr) - 1)->capacity * 2 : ARR_INIT_CAPACITY;     \
      Header *header = (arr) ? (Header *)(arr) - 1 : NULL;                     \
      Header *new_header =                                                     \
          realloc(header, sizeof(Header) + capacity * sizeof(*(arr)));         \
      if (!new_header)                                                         \
        abort();                                                               \
      if (!(arr))                                                              \
        new_header->count = 0;                                                 \
      new_header->capacity = capacity;                                         \
      (arr) = (void *)(new_header + 1);                                        \
    }                                                                          \
    (arr)[((Header *)(arr) - 1)->count++] = (value);                           \
  } while (0)

#define arr_remove(arr, index)                                                 \
  do {                                                                         \
    assert((arr) != NULL);                                                     \
    Header *header = (Header *)(arr) - 1;                                      \
    assert((index) >= 0 && (size_t)(index) < header->count);                   \
    for (size_t i = (size_t)(index); i + 1 < header->count; i++)               \
      (arr)[i] = (arr)[i + 1];                                                 \
    header->count--;                                                           \
  } while (0)

#define arr_free(arr)                                                          \
  do {                                                                         \
    if (arr)                                                                   \
      free((Header *)(arr) - 1);                                               \
    (arr) = NULL;                                                              \
  } while (0)
