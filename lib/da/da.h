#pragma once

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int count;
  int capacity;
} Header;

#define ARR_INIT_CAPACITY 64

#define arr_remove(arr, index)                                                 \
  do {                                                                         \
    assert((arr) != NULL);                                                     \
    Header *header = (Header *)(arr) - 1;                                      \
    assert((index) < header->count);                                           \
    for (int i = (index); i < header->count - 1; ++i) {                        \
      (arr)[i] = (arr)[i + 1];                                                 \
    }                                                                          \
    --header->count;                                                           \
  } while (0)

#define arr_push(arr, x)                                                       \
  do {                                                                         \
    if (arr == NULL) {                                                         \
      Header *header =                                                         \
          malloc(sizeof(*arr) * ARR_INIT_CAPACITY + sizeof(Header));           \
      header->count = 0;                                                       \
      header->capacity = ARR_INIT_CAPACITY;                                    \
      arr = (void *)(header + 1);                                              \
    }                                                                          \
    Header *header = (Header *)(arr) - 1;                                      \
    if (header->count >= header->capacity) {                                   \
      header->capacity *= 2;                                                   \
      header =                                                                 \
          realloc(header, sizeof(*arr) * header->capacity + sizeof(Header));   \
      arr = (void *)(header + 1);                                              \
    }                                                                          \
    (arr)[header->count++] = (x);                                              \
  } while (0)

#define arr_len(arr) ((Header *)(arr) - 1)->count

#define arr_free(arr) free((Header *)(arr) - 1)
