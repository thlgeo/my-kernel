#include "malloc.h"
#include "list.h"

ctx_s heap[HEAP_SIZE];
ctx_s *first_ctx;

void init_heap() {
    first_ctx = &heap[0];

    for(int i = 0; i < HEAP_SIZE - 1; i++) {
        heap[i].ptr_ctx.next = &heap[i+1].ptr_ctx;
    }
    
    heap[HEAP_SIZE - 1].ptr_ctx.next = NULL;
}

ctx_s * alloc_ctx() {
    if(first_ctx == NULL) {
        return 0;
    }
    ctx_s *temp = first_ctx;
    first_ctx = list_next_entry(first_ctx, ptr_ctx);

    return temp;
}

void free(ctx_s *ctx) {
    if (first_ctx) {
        ctx->ptr_ctx.next = &first_ctx->ptr_ctx;
    } else {
        ctx->ptr_ctx.next = NULL;
    }

    first_ctx = ctx;
}