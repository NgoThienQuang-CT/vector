//
// Created by ntquang on 6/18/26.
//

#include "mem.h"

#include <stdio.h>
#include <stdlib.h>

void* mem_alloc(const size_t size, const char* file, const int line)
{
  void* ptr = malloc(size);
  if (!ptr) {
    fprintf(stderr, "[ERROR] Allocation failed at %s@%d.\n", file, line);
    abort();
  }

  return ptr;
}

void* mem_calloc(const size_t count, const size_t size, const char* file, const int line)
{
  void* ptr = calloc(count, size);
  if (!ptr) {
    fprintf(stderr, "[ERROR] Allocation failed at %s@%d.\n", file, line);
    abort();
  }

  return ptr;
}

void* mem_resize(void* ptr, const size_t size, const char* file, int line)
{
  void* tmp = realloc(ptr, size);
  if (!tmp) {
    fprintf(stderr, "[ERROR] Allocation failed at %s@%d.\n", file, line);
    abort();
  }

  ptr = tmp;
  return ptr;
}

void mem_free(void* ptr, const char* file, int line)
{
  if (ptr) {
    (void)file, (void)line, free(ptr);
  }
}
