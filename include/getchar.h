#ifndef GET_CHAR_H
#define GET_CHAR_H

#include "sem.h"

#define DATA_PORT_KEYBOARD 0x60
#define KEY_MAP_SIZE 256
#define BUFFER_SIZE 2048

extern int tail, head, started;

extern char buffer[BUFFER_SIZE];

extern sem_s sem_keyboard;

char getChar();

char getc();

char keyboard_map(unsigned char c);

void incr_tail();

#endif