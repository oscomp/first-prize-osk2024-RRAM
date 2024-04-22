#ifndef __SYSCALL_H__
#define __SYSCALL_H__
#include <fs.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
enum {
  SYS_exit,
  SYS_yield,
  SYS_open,
  SYS_read,
  SYS_write,
  SYS_kill,
  SYS_getpid,
  SYS_close,
  SYS_lseek,
  SYS_brk,
  SYS_fstat,
  SYS_time,
  SYS_signal,
  SYS_execve,
  SYS_fork,
  SYS_link,
  SYS_unlink,
  SYS_wait,
  SYS_times,
  SYS_gettimeofday
};
void do_syscall(Context *c);
int sys_open(char *filename,int flags,int mode);
size_t sys_read(int fs,void *buffer,size_t length);
size_t sys_write(int fs,void *buffer,size_t length);
int sys_close(int fs);
size_t sys_lseek(int fs,size_t offset, int whence);
int sys_gettimeofday(struct timeval *tv, struct timezone *tz);
#endif
