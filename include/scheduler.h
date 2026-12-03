#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "ctx.h"
#include "list.h"
#include "idt.h"

#define TIMER_IRQ 0 // IRQ de l'horloge
#define KEYBOARD_IRQ 1

extern ctx_s *ctx_curr;

void start_sched();

void timer_handler(int_regs_t *regs);

void keyboard_handler(int_regs_t *regs);

#endif
