#include "scheduler.h"
#include "malloc.h"
#include "yield.h"
#include "getchar.h"
#include "sem.h"

ctx_s *ctx_curr = NULL;

void timer_handler(int_regs_t *regs) {
    irq_disable();
    end_of_interrupt();
    yield();
}

void keyboard_handler(int_regs_t *regs) {
    irq_disable();
    char c = getChar();
    if(c != 0) {
        buffer[tail] = c;
        incr_tail();
        sem_up(&sem_keyboard);
        if(c == '\b') {
            buffer[tail] = 0;
            incr_tail();
            buffer[tail] = '\b';
            incr_tail();
            sem_up(&sem_keyboard);
            sem_up(&sem_keyboard);
        }
    }
    irq_enable();
}

void start_sched() {
    idt_setup_irq_handler(KEYBOARD_IRQ, keyboard_handler);
    idt_setup_irq_handler(TIMER_IRQ, timer_handler);
}