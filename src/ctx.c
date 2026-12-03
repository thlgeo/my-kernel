#include "ctx.h"
#include "mmu.h"
#include "io.h"

ctx_s ctxs[MAX_CTX];
ctx_s *first_free_ctx;

void init_ctx() {
    first_free_ctx = &ctxs[0];
    int i;
    for(i=0;i<MAX_CTX-1;i++) {
        ctxs[i].next = &ctxs[i+1];
        ctxs[i].pred = NULL;
    }
    ctxs[i].next = NULL;
    ctxs[i].pred = NULL;
}

ctx_s *alloc_ctx() {
    if (first_free_ctx == NULL) {
        return NULL;
    }
    ctx_s *new_ctx = first_free_ctx;
    first_free_ctx = first_free_ctx->next;
    new_ctx->pid = new_ctx - ctxs + 1;
    new_ctx->next = NULL;
    new_ctx->pred = NULL;
    new_ctx->stack_size = 0;
    return new_ctx;
}

void free_ctx(ctx_s *ctx) {
    ctx_s *next_ctx = first_free_ctx;
    first_free_ctx = ctx;
    first_free_ctx->next = next_ctx;
    first_free_ctx->pred = NULL;
}

void switch_to(ctx_s *ctx) {
    unsigned int saved_ebp, saved_esp;

    asm volatile(
        "movl %%ebp, %0\n"
        "movl %%esp, %1\n"
        : "=m"(saved_ebp), "=m"(saved_esp)
        :
        : "memory"
    );

    current_ctx->ebp = saved_ebp;
    current_ctx->esp = saved_esp;
    if (ctx == NULL) {
        ctx_s *new_ctx = alloc_ctx();
        if (new_ctx == NULL) return;

        new_ctx->cr3 = clone_page_directory(current_ctx->cr3);
        new_ctx->ebp = saved_ebp;
        new_ctx->esp = saved_esp;
        new_ctx->next = current_ctx->next;
        new_ctx->pred = current_ctx;
        current_ctx->next->pred = new_ctx;
        current_ctx->next = new_ctx;
        
        return; 
    }
    current_ctx = ctx;

    unsigned int new_cr3 = (unsigned int)current_ctx->cr3;
    unsigned int new_ebp = current_ctx->ebp;
    unsigned int new_esp = current_ctx->esp;

    asm volatile(
        "movl %0, %%cr3\n"
        "movl %1, %%ebp\n"
        "movl %2, %%esp\n"
        :
        : "a"(new_cr3), "b"(new_ebp), "c"(new_esp)
        : "memory"
    );
}