#include <common.h>
#include "syscall.h"
void do_syscall(Context *c) {
  uintptr_t a[4],ret = 0;
  a[0] = c->GPR1;
  a[1] = c->GPR2;
  a[2] = c->GPR3;
  a[3] = c->GPR4;
  switch (a[0]) {
    case SYS_exit: halt(0); break;
    case SYS_yield: yield(); break;
    case SYS_write: ret = sys_write(a[1], (void *)a[2], a[3]); break;
    case SYS_brk: ret = 0; break;
    default: panic("Unhandled syscall ID = %d", a[0]);
  }
  c->GPRx = ret;
}

int sys_write(int fd, const void *buf, size_t count){
  if(fd != 1) return 0;
  else{
    for(int i = 0;i<count;i++){
      putch(*(char *)(buf+i));
    }
  }
  return count;
}
