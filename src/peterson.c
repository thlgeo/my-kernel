#include "peterson.h"
#include "yield.h"

void init_peterson(peterson_s *p) {
    for(int i=0;i<NB_CTX;i++) {
        p->flag[i] = 0;
    }
    p->turn = 0;
}

void require_peterson(peterson_s *p, unsigned int task_id) {
    p->flag[task_id] = 1;
    p->turn = (task_id + 1)%NB_CTX;
}

void release_peterson(peterson_s *p, unsigned int task_id) {
    p->flag[task_id] = 0;
}

void test_peterson(peterson_s *p, unsigned int task_id) {
    while(p->turn != task_id && p->flag[p->turn] == 1) {
        yield();
    }
}