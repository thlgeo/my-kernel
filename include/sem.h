#ifndef SEM_H
#define SEM_H

#include "ctx.h"

#define QUEUE_SIZE 16

extern ctx_s *ctx_curr;

typedef struct sem_s {
    int count;
    ctx_s *queue[QUEUE_SIZE];
    int head, tail;
} sem_s;

void sem_init(sem_s *sem, unsigned int val);

void sem_down(sem_s *sem);

void sem_up(sem_s *sem);

#endif