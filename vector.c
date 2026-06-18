//
// Created by ntquang on 6/18/26.
//

#include "vector.h"

#include <stddef.h>
#include <string.h>

#include "mem.h"

struct [[maybe_unused]] vector {
  char* data;
  size_t count;
  size_t capacity;
  size_t elt_size;
};

Vector vec_new(const size_t elt_size, const size_t capacity)
{
  Vector vec;
  NEW(vec);

  vec->count    = 0;
  vec->elt_size = elt_size;
  vec->capacity = capacity < 8 ? 8 : capacity;
  vec->data     = (capacity == 0) ? NULL : CALLOC(capacity, elt_size);

  return vec;
}

void vec_destroy(Vector* vec, elt_free_func callback)
{
  if (!vec || !*vec) {
    return;
  }

  if (callback && (*vec)->data) {
    for (size_t i = 0; i < (*vec)->count; i++) {
      void* elt_ptr = (*vec)->data + i * (*vec)->elt_size;
      callback(elt_ptr);
    }
  }

  FREE((*vec)->data);
  FREE(*vec);
}

void* vec_get(Vector vec, const size_t idx)
{
  if (!vec || idx >= vec->count) {
    return NULL;
  }

  return vec->data + idx * vec->elt_size;
}

void vec_put(Vector vec, const size_t idx, const void* elt)
{
  if (!vec || idx >= vec->capacity || !elt) {
    return;
  }

  memcpy(vec->data + idx * vec->elt_size, elt, vec->elt_size);
}

static void vec_resize(Vector vec, size_t new_capacity)
{
  if (new_capacity == 0) {
    FREE(vec->data);
  } else if (vec->capacity == 0) {
    vec->data = ALLOC(new_capacity * vec->elt_size);
  } else {
    RESIZE(vec->data, new_capacity * vec->elt_size);
  }

  vec->capacity = new_capacity;
}

void vec_push(Vector vec, const void* elt)
{
  if (!vec || !elt) {
    return;
  }

  if (vec->capacity < vec->count + 1) {
    vec_resize(vec, vec->capacity == 0 ? 8 : vec->capacity * 2);
  }

  memcpy(vec->data + vec->count * vec->elt_size, elt, vec->elt_size);
  vec->count++;
}

void vec_pop(Vector vec, void* out)
{
  if (!vec || vec->count == 0) {
    return;
  }

  if (out) {
    const void* tmp = vec_get(vec, vec->count - 1);
    memcpy(out, tmp, vec->elt_size);
  }

  vec->count--;

  if (vec->capacity == 8) {
    return;
  }

  if (vec->capacity / 2 > vec->count) {
    vec_resize(vec, vec->capacity / 2);
  }
}
