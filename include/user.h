#ifndef USER_H
#define USER_H

#include "mmu.h"

#define STACK_SIZE 64*1024

void user_main();
void puts(char *str);
void putc(char c);
void clear_screen();
void puthex(unsigned aNumber);
int getpid();
int fib(int n);
void fibo();
void yield();
int fork();
void exit();
int mprotect(void *addr, int writable, int size);
void _entry_point();
void exam_main();

#endif