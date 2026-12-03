#include "sem.h"
#include "idt.h"
#include "yield.h"

void sem_init(sem_s *sem, unsigned int val) {
    sem->count = val;
    sem->head = 0;
    sem->tail = 0;
}

void sem_down(sem_s *sem) {
    irq_disable();
    sem->count--;
    if(sem->count < 0) {
        ctx_curr->state = BLOCKED;
        sem->queue[sem->tail] = ctx_curr;
        sem->tail = (sem->tail + 1)%QUEUE_SIZE;
        yield();
    }
    irq_enable();
}

void sem_up(sem_s *sem) {
    irq_disable();
    sem->count++;
    if(sem->count <= 0) {
        sem->queue[sem->head]->state = ACTIVE;
        sem->head = (sem->head + 1)%QUEUE_SIZE;
    }
    irq_enable();
}