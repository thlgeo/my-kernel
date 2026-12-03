#include "user.h"
const int exam_test_const = 1;


void exam_main() {
    if(mprotect((void *)&exam_test_const, 1, 0x1000) == 0) {
        puts("exam_test_const : ");
        puthex(exam_test_const);
        puts("\nAdd two\n");
        *(int*)&exam_test_const = 3;
        puts("exam_test_const : ");
        puthex(*(int*)&exam_test_const);
        putc('\n');
    }
}

void user_main() {
    int pid = fork();
    if (pid == 0) {
        puts("fils pid : ");
        puthex(getpid());
        puts(" et fibo : ");
        puthex(fib(4));
        putc('\n');
    }
     else {
        puts("pere pid : ");
        puthex(getpid());
        puts("et le fils a le pid : ");
        puthex(pid);
        puts(" et fibo : ");
        puthex(fib(5));
        putc('\n');        
    }
}

void q51() {
    int a = 4;
    int pid = fork();
    if (pid == 0) {
        puts("Fils, var a : ");
        puthex(a);
        putc('\n');
    }
    else {
        a = 5;
        puts("Pere, var a : ");
        puthex(a);
        putc('\n');
    }
}

void _entry_point() {
    exam_main();
    exit();
}

int fib(int n) {
    if(n == 0 || n == 1) return 1;
    return fib(n-1) + fib(n-2);
}

void fibo() {
    puthex(getpid());
    puts(" et fibo : ");
    puthex(fib(10));
    for(;;);
}

void puts(char *str) {
    asm volatile(
        "movl %0, %%edx\n"
        "movl $0, %%eax\n"
        "int $87\n"
        :
        : "r"(str)
        : "eax", "edx", "memory"
    );
}

void putc(char c) {
    asm volatile(
        "movl %0, %%edx\n"
        "movl $1, %%eax\n"
        "int $87\n"
        :
        : "r"(&c)
        : "eax", "edx", "memory"
    );
}

void clear_screen() {
    asm volatile(
        "movl $2, %%eax\n"
        "int $87\n"
        :
        :
        : "eax", "memory"
    );
}

void puthex(unsigned aNumber) {
    asm volatile(
        "movl %0, %%edx\n"
        "movl $3, %%eax\n"
        "int $87\n"
        :
        : "r"(&aNumber)
        : "eax", "edx", "memory"
    );
}

int getpid() {
    int pid = 0;
    asm volatile(
        "movl %0, %%edx\n"
        "movl $4, %%eax\n"
        "int $87\n"
        :
        : "r"(&pid)
        : "eax", "edx", "memory"
    );
    return pid;
}


void yield() {
    asm volatile(
        "movl $5, %%eax\n"
        "int $87\n"
        :
        :
        : "eax", "memory"
    );
}

int fork() {
    int ret = 0;
    asm volatile(
        "movl %0, %%edx\n"
        "movl $6, %%eax\n"
        "int $87\n"
        :
        : "r"(&ret)
        : "eax", "edx", "memory"
    );
    return ret;
}

void exit() {
    asm volatile(
        "movl $7, %%eax\n"
        "int $87\n"
        :
        :
        : "eax", "memory"
    );
}

int mprotect(void *addr, int writable, int size) {
    int ret = 0;
    asm volatile(
        "movl %0, %%eax\n"
        "push %%eax\n"
        :
        : "r"(addr)
        : "eax"
    );
    asm volatile(
        "movl %0, %%ecx\n"
        "movl %1, %%edx\n"
        "movl %2, %%ebx\n"
        "movl $8, %%eax\n"
        "int $87\n"
        :
        : "r"(&ret), "r"(&writable), "r"(&size)
        : "eax", "ecx", "edx", "memory"
    );
    putc('\n');
    return ret;
}