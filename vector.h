//
// Created by ntquang on 6/18/26.
//

#ifndef VECTOR_IMPLEMENT_H
#define VECTOR_IMPLEMENT_H

#include <stddef.h>

#define VEC(type) vec_new(sizeof(type), 8)

typedef struct vector* Vector;
typedef void (*elt_free_func)(void* elt);

extern Vector vec_new(size_t elt_size, size_t capacity);
extern void vec_destroy(Vector* vec, elt_free_func callback);
extern void* vec_get(Vector vec, size_t idx);
extern void vec_put(Vector vec, size_t idx, const void* elt);
extern void vec_push(Vector vec, const void* elt);
extern void vec_pop(Vector vec, void* out);

#endif  // VECTOR_IMPLEMENT_H
