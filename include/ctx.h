#ifndef CTX_H
#define CTX_H

#include "list.h"

#define STACK_SIZE 4096
typedef enum {
  IDLE,
  ACTIVE,
  BLOCKED,
  TERMINATED
} State;

typedef void (func_t)(void *);

typedef struct ctx_s {
    unsigned int esp, ebp;
    unsigned int stack[STACK_SIZE];
    func_t *f;
    void *args;
    State state;
    struct list_head ptr_ctx;
    struct ctx_s *next;
} ctx_s;

int init_ctx(ctx_s *ctx, func_t f, void *args);

int create_ctx(func_t f, void *args);

void switch_to_ctx(ctx_s *ctx);

#endif