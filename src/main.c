#include "ioport.h"
#include "gdt.h"
#include "idt.h"
#include "minilib.h"
#include "ctx.h"
#include "list.h"
#include "yield.h"
#include "malloc.h"
#include "scheduler.h"
#include "sem.h"
#include "getchar.h"
#include "peterson.h"

sem_s sem_keyboard;
peterson_s p;

void empty_irq(int_regs_t *r) {
}

void idle() {
    
    for(;;) ;
}

int cpt = 0;

void task0() {
    while(1) {
        require_peterson(&p, 0);
        test_peterson(&p, 0);
        for(int i=0;i<20000000;i++) {
            cpt++;
        }
        puts("task0 count (hex) : ");
        puthex(cpt);
        putc('\n');
        release_peterson(&p, 0);
    }
}

void task1() {
    while(1) {
        require_peterson(&p, 1);
        test_peterson(&p, 1);
        for(int i=0;i<20000000;i++) {
            cpt--;
        }
        puts("task1 count (hex) : ");
        puthex(cpt);
        putc('\n');
        release_peterson(&p, 1);
    }
}

/* multiboot entry-point with datastructure as arg. */
void main(unsigned int * mboot_info)
{
    /* clear the screen */
    clear_screen();
    puts("Early boot.\n"); 
    puts("\t-> Setting up the GDT... ");
    gdt_init_default();
    puts("OK\n");

    puts("\t-> Setting up the IDT... ");
    setup_idt();
    puts("OK\n");

    puts("\n\n");

    idt_setup_int_handler(0, empty_irq);
    idt_setup_int_handler(1, empty_irq);

    __asm volatile("sti");

    /* minimal setup done ! */

    init_heap();
    puts("Heap init.\n");
    init_peterson(&p);

    create_ctx(task1, NULL);
    create_ctx(task0, NULL);
    
    // create_ctx(idle, NULL);

    start_sched();
    puts("scheduler and keyboard interuption started.\n");

    puts("\n");

    puts("Going idle\n");
    idle(); /* nothing more to do... really nothing ! */
}
