#ifndef MALLOC_H
#define MALLOC_H

#include "ctx.h"
#include "list.h"

#define HEAP_SIZE 8

extern ctx_s heap[HEAP_SIZE];

void init_heap();

ctx_s * alloc_ctx();

void free(ctx_s *ptr);

#endif