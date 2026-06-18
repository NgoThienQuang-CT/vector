//
// Created by ntquang on 6/18/26.
//

#ifndef VECTOR_MEM_H
#define VECTOR_MEM_H

#include <stddef.h>

extern void* mem_alloc(size_t size, const char* file, int line);
extern void* mem_calloc(size_t count, size_t size, const char* file, int line);
extern void* mem_resize(void* ptr, size_t size, const char* file, int line);
extern void mem_free(void* ptr, const char* file, int line);

#define ALLOC(size)         mem_alloc((size), __FILE__, __LINE__)
#define CALLOC(count, size) mem_calloc((count), (size), __FILE__, __LINE__)
#define NEW(ptr)            ((ptr) = ALLOC(sizeof(*(ptr))))
#define NEW0(ptr)           ((ptr) = CALLOC(1, sizeof(*(ptr))))
#define RESIZE(ptr, size)   ((ptr) = mem_resize((ptr), (size), __FILE__, __LINE__))
#define FREE(ptr)           ((void)(mem_free((ptr), __FILE__, __LINE__), (ptr) = NULL))

#endif  // VECTOR_MEM_H
