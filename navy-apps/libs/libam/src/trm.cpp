#include <am.h>

Area heap;

void putch(char ch) {
    putchar(ch);
}

void halt(int code) {
   asm volatile("li.w $a7, 0; syscall 0");
}
