#include <common.h>
#include "syscall.h"
#include <fs.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
int sys_open(char *filename,int flags,int mode);
size_t sys_read(int fs,void *buffer,size_t length);
size_t sys_write(int fs,void *buffer,size_t length);
int sys_close(int fs);
size_t sys_lseek(int fs,size_t offset, int whence);
int sys_gettimeofday(struct timeval *tv, struct timezone *tz);

void do_syscall(Context *c) {
  uintptr_t a[4],ret = 0;
  a[0] = c->GPR1;
  a[1] = c->GPR2;
  a[2] = c->GPR3;
  a[3] = c->GPR4;
  switch (a[0]) {
    case SYS_exit: halt(a[1]); break;
    case SYS_yield: yield(); break;
    case SYS_open:ret = sys_open((char *)a[1],(int)a[2],(int)a[3]);break;
    case SYS_read:ret = sys_read((int)a[1],(void *)a[2],(size_t)a[3]);break;
    case SYS_write:ret = sys_write((int)a[1],(void *)a[2],(size_t)a[3]);break;
    case SYS_close:ret = sys_close((int)a[1]);break;
    case SYS_lseek:ret = sys_lseek((int)a[1],(size_t)a[2],(int)a[3]);break;
    case SYS_brk:ret = 0;break;
    case SYS_gettimeofday:ret = sys_gettimeofday((struct timeval *)a[1],(struct timezone *)a[2]);break;
    default: panic("Unhandled syscall ID = %d", a[0]);
  }
  //if(a[0] == 3)Log("call = %d ret = %d",a[0],ret);
  c->GPRx = ret;
}

int sys_open(char *filename,int flags,int mode){
  return fs_open(filename,flags,mode);
}

size_t sys_read(int fs,void *buffer,size_t length){
  return fs_read(fs,buffer,length);
}

size_t sys_write(int fs,void *buffer,size_t length){
  return fs_write(fs,buffer,length);
}

int sys_close(int fs){
  return fs_close(fs);
}

size_t sys_lseek(int fs,size_t offset, int whence){
  return fs_lseek(fs,offset,whence);
}

int sys_gettimeofday(struct timeval *tv, struct timezone *tz){
  uint64_t us = io_read(AM_TIMER_UPTIME).us;
  tv->tv_sec = us/1000000ULL;
  tv->tv_usec = us%1000000ULL;
  return 0;
}
