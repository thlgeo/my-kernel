#include "yield.h"
#include "scheduler.h"
#include "idt.h"

void yield() {
    if (ctx_curr == NULL) return;

    ctx_s *next_ctx = ctx_curr->next;

    while (next_ctx->state == BLOCKED || next_ctx->state == TERMINATED) {
        next_ctx = next_ctx->next;
    }
    
    if (next_ctx != ctx_curr) {
        switch_to_ctx(next_ctx);
    }
}