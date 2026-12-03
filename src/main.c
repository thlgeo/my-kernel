#include "ioport.h"
#include "gdt.h"
#include "idt.h"
#include "mmu.h"
#include "io.h"
#include "user.h"
#include "call_user.h"
#include "ctx.h"

ctx_s *current_ctx;

void empty_irq(int_regs_t *r) {
}

int kgetpid() {
  return current_ctx->pid;
}

void kyield() {
  if(current_ctx->next != current_ctx && current_ctx->next != NULL) {
      switch_to(current_ctx->next);
  }
}

int kfork() {
    int parent_pid = current_ctx->pid;
    switch_to(NULL);    
    if (current_ctx->pid == parent_pid) {
        if (current_ctx->next != current_ctx) {
            return current_ctx->next->pid;
        }
        else {
            return -1;
        }
    }
    else {
        return 0;
    }
}

void kexit() {
    ctx_s *pred = current_ctx->pred ;
    ctx_s *ctx_to_free = current_ctx;
    Directory_Entry_s *pd_to_free = current_ctx->cr3;
    ctx_s *next_ctx = current_ctx->next;

    kputs("Process with pid : ");
    kputhex(ctx_to_free->pid);
    kputs(" has exited.\n");
    if (next_ctx == current_ctx) {
        kputs("System Halt: No more processes to run.\n");
        for(;;);
    } else {
        pred->next = next_ctx;
        next_ctx->pred = pred;
    }
    free_ctx(ctx_to_free);
    free_page_directory(pd_to_free);

    kputs("Switching to pid : ");
    kputhex(next_ctx->pid);
    kputs("\n");
    switch_to(next_ctx);
}

int kmprotect(int *writable, void *addr, int *size) {
    int ret = change_read_write_policy_page(*writable, addr, *size);
    if (ret != 0) {
      asm volatile(
        "movl %0, %%eax\n"
        "movl %1, %%ebx\n"
        "movl %2, %%ecx\n"
        "int $14\n"
        :
        : "r"(ret), "r"((int)addr), "r"((int)*size)
      );
    }
    return ret;
}

void syscall_handler(int_regs_t *r) {
  switch(r->eax) {
    case 0:
      kputs((char *)r->edx);
      break;
    case 1:
      kputc(*(char*)r->edx);
      break;
    case 2:
      kclear_screen();
      break;
    case 3:
      kputhex(*(unsigned*) r->edx);
      break;
    case 4:
      unsigned int *pid = (unsigned int*)r->edx;
      *pid = kgetpid();
      break;
    case 5:
      kyield();
      break;
    case 6:
      int *ret_ptr = (int*)r->edx;
      *ret_ptr = kfork();
      break;
    case 7:
      kexit();
      break;
    case 8:
      int *writable = (int*)r->edx;
      void *addr;
      int *size = (int*)r->ebx;
      int *ret = (void*)r->ecx;
      asm volatile(
        "pop %%edx\n"
        "mov %%edx, %0\n"
        : "=r"(addr)
        :
      );
      *ret = kmprotect(writable, addr, size);
      break;
    default:
      kputs("Unknown syscall : ");
      for(;;);
      break;
  }
}

/* multiboot entry-point with datastructure as arg. */
void main(unsigned int * mboot_info)
{
    /* clear the screen */
    kclear_screen();
    kputs("Early boot.\n"); 
    kputs("\t-> Setting up the GDT... ");
    gdt_init_default();
    kputs("OK\n");

    kputs("\t-> Setting up the IDT... ");
    setup_idt();
    kputs("OK\n");
    kputs("\t-> Setting up the MMU... ");
    setup_mmu();
    kputs("OK\n");
    kputs("\t-> Initializing current context... ");
    init_ctx();
    current_ctx = alloc_ctx();
    current_ctx->next = current_ctx;
    current_ctx->pred = current_ctx;
    unsigned int current_cr3;
    asm volatile ("mov %%cr3, %0" : "=r" (current_cr3));
    current_ctx -> cr3 = (Directory_Entry_s*) current_cr3;
    kputs("OK\n\n");

    idt_setup_irq_handler(0, empty_irq);
    idt_setup_irq_handler(1, empty_irq);
    idt_setup_int_handler(14, page_fault_handler);
    idt_setup_int_handler(87, syscall_handler);

    __asm volatile("sti");

    /* minimal setup done ! */
    call_user(_entry_point, (void*)0x800000);

    kputs("Going idle\n");
    for(;;) ; /* nothing more to do... really nothing ! */
}

