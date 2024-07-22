#include <common.h>
#include "syscall.h"
#include <fs.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <proc.h>
#include <memory.h>
int sys_exit(int code);
int sys_open(char *filename,int flags,int mode);
size_t sys_read(int fs,void *buffer,size_t length);
size_t sys_write(int fs,void *buffer,size_t length);
int sys_close(int fs);
size_t sys_lseek(int fs,size_t offset, int whence);
int sys_brk(uintptr_t brk);
int sys_gettimeofday(struct timeval *tv, struct timezone *tz);
int sys_execve(const char *filename, char *const argv[], char *const envp[]);

void do_syscall(Context *c) {
  uintptr_t a[4],ret = 0;
  a[0] = c->GPR1;
  a[1] = c->GPR2;
  a[2] = c->GPR3;
  a[3] = c->GPR4;
  switch (a[0]) {
    case SYS_exit: sys_exit(a[1]); break;
    case SYS_yield: yield(); break;
    case SYS_open:ret = sys_open((char *)a[1],(int)a[2],(int)a[3]);break;
    case SYS_read:ret = sys_read((int)a[1],(void *)a[2],(size_t)a[3]);break;
    case SYS_write:ret = sys_write((int)a[1],(void *)a[2],(size_t)a[3]);break;
    case SYS_close:ret = sys_close((int)a[1]);break;
    case SYS_lseek:ret = sys_lseek((int)a[1],(size_t)a[2],(int)a[3]);break;
    case SYS_brk:ret = sys_brk((uintptr_t)a[1]);break;
    case SYS_gettimeofday:ret = sys_gettimeofday((struct timeval *)a[1],(struct timezone *)a[2]);break;
    case SYS_execve:ret = sys_execve((const char *)a[1],(char *const *)a[2],(char *const *)a[3]);break;
    default: panic("Unhandled syscall ID = %d", a[0]);
  }
  c->GPRx = ret;
}

int sys_exit(int code){
  Log("exit with code %d", code);
  char *argv[] = {"/bin/nterm",NULL},*envp[] = {NULL};
  //halt(0);
  sys_execve("/bin/nterm",argv,envp);
  //naive_uload(NULL, "/bin/menu");
  return 0;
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

int sys_brk(uintptr_t brk){
  return mm_brk(brk);
}

int sys_gettimeofday(struct timeval *tv, struct timezone *tz){
  uint64_t us = io_read(AM_TIMER_UPTIME).us;
  tv->tv_sec = us/1000000ULL;
  tv->tv_usec = us%1000000ULL;
  return 0;
}

int sys_execve(const char *filename, char *const argv[], char *const envp[]){
  Log("execve %s",filename);
  switch_boot_pcb();
  int ret = execve_context(filename,argv,envp);
  if(ret == -1)return -1;
  //context_uload(pcb[1],filename,argv,envp);
  yield();
  printf("should not reach here");
  return -1;
  //void context_uload(PCB *pcb,const char *filename,char *const argv[], char *const envp[])
  //naive_uload(NULL, filename);
}