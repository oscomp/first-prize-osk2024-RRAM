#include <am.h>
#include <stdlib.h>

Area heap;

void putch(char ch) {
    printf("%c", ch);
}

void halt(int code) {
    exit(0);
   //asm volatile("li.w $a7, 0; syscall 0");
}
