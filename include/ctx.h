#ifndef CTX_H
#define CTX_H

#include "mmu.h"

#define MAX_CTX 30
#define NULL 0

typedef struct ctx_s {
    int pid;
    Directory_Entry_s *cr3;
    int ebp;
    int esp;
    struct ctx_s *next;
    struct ctx_s *pred;
    int stack_size;
} ctx_s;

extern ctx_s *current_ctx;

void init_ctx();
ctx_s *alloc_ctx();
void free_ctx(ctx_s*);
void switch_to(ctx_s *ctx);

#endif