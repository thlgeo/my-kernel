#include "ctx.h"
#include "scheduler.h"
#include "malloc.h"
#include "ioport.h"
#include "gdt.h"
#include "idt.h"
#include "minilib.h"
#include "yield.h"

int init_ctx(ctx_s *ctx, func_t f, void *args) {
    ctx->esp = (unsigned int) (ctx->stack + STACK_SIZE);
    ctx->ebp = ctx->esp; 
    
    ctx->f = f;
    ctx->args = args;
    ctx->state = IDLE;
    return 1;
}

int create_ctx(func_t f, void *args) {
    ctx_s *new_ctx = (ctx_s *) (int)alloc_ctx();
    if(new_ctx == 0) {
        puts("Erreur alloc\n");
    }
    init_ctx(new_ctx, f, args);
    if (ctx_curr == NULL) {
        new_ctx->next = new_ctx;
        ctx_curr = new_ctx;
    } else {
        new_ctx->next = ctx_curr->next;
        ctx_curr->next = new_ctx;
    }
    return 1;
}

void switch_to_ctx(ctx_s *ctx) {
    if(ctx->state == BLOCKED) {
        ctx_curr = ctx;
        yield();
    }
    asm(
        "movl %%ebp, %0\n"
        "movl %%esp, %1\n"
        : "=r"(ctx_curr->ebp), "=r"(ctx_curr->esp)
    );
    ctx_curr = ctx;
    asm(
        "movl %0, %%ebp\n"
        "movl %1, %%esp\n"
        :
        : "r"(ctx_curr->ebp), "r"(ctx_curr->esp)
    );
    irq_enable();
    if(ctx_curr->state == IDLE) {
        ctx_curr->state = ACTIVE;
        ctx_curr->f(ctx_curr->args);
        ctx_curr->state = TERMINATED;
        free(ctx_curr);
    }
    return;
}