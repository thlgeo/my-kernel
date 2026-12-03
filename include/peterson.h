#ifndef PETERSON_H
#define PETERSON_H

#define NB_CTX 2

typedef struct peterson_s {
    volatile int flag[NB_CTX];
    volatile int turn;

} peterson_s;

void init_peterson(peterson_s*);

void require_peterson(peterson_s*, unsigned int);

void release_peterson(peterson_s*, unsigned int);

void test_peterson(peterson_s*, unsigned int);

#endif