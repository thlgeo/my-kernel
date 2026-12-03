#ifndef IO_H
#define IO_H

void kclear_screen();				/* clear screen */
void kputc(char aChar);				/* print a single char on screen */
void kputs(char *aString);			/* print a string on the screen */
void kputhex(unsigned aNumber);			/* print an Hex number on screen */

#endif