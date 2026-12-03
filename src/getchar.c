#include "getchar.h"
#include "ioport.h"

int tail = 0;
int head = 0;
int started = 0;
char buffer[BUFFER_SIZE]= {0};
char key_map[KEY_MAP_SIZE] = {0x1b, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', ')', '=', '\b', 0, 'a', 'z', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', 0, '$', '\n', 0, 'q', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm', '%', 0, 0, '*', 'w', 'x', 'c', 'v', 'b', 'n', 0, 0, 0, 0, 0, 0, 0, ' '};


char getChar() {
    unsigned char car = _inb(DATA_PORT_KEYBOARD);
    car = keyboard_map(car);

    return car;
}

char getc() {
    sem_down(&sem_keyboard);
    char c;
    if(tail != head) {
        c = buffer[head];
        head = (head+1)%BUFFER_SIZE;
    }
    return c;
}

char keyboard_map(unsigned char c) {
    return key_map[c-1];
}

void incr_tail() {
    tail = (tail + 1)%BUFFER_SIZE;
    if(head == tail && started != 0) {
        head = (head + 1)%BUFFER_SIZE;
    }
}