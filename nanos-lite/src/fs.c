#include <fs.h>

typedef size_t (*ReadFn) (void *buf, size_t offset, size_t len);
typedef size_t (*WriteFn) (const void *buf, size_t offset, size_t len);
size_t ramdisk_read(void *buf, size_t offset, size_t len);
size_t ramdisk_write(const void *buf, size_t offset, size_t len);
size_t serial_write(const void *buf, size_t offset, size_t len);
size_t events_read(void *buf, size_t offset, size_t len);
size_t dispinfo_read(void *buf, size_t offset, size_t len);
size_t fb_write(const void *buf, size_t offset, size_t len);

typedef struct {
  char *name;
  size_t size;
  size_t disk_offset;
  ReadFn read;
  WriteFn write;
  size_t now_offset;
} Finfo;

enum {FD_STDIN, FD_STDOUT, FD_STDERR,FD_EVENT,FD_FB,DISINFO};

size_t invalid_read(void *buf, size_t offset, size_t len) {
  panic("should not reach here");
  return 0;
}

size_t invalid_write(const void *buf, size_t offset, size_t len) {
  panic("should not reach here");
  return 0;
}

/* This is the information about all files in disk. */
static Finfo file_table[] __attribute__((used)) = {
  [FD_STDIN]  = {"stdin", 0, 0, invalid_read, invalid_write},
  [FD_STDOUT] = {"stdout", 0, 0, invalid_read, invalid_write},
  [FD_STDERR] = {"stderr", 0, 0, invalid_read, invalid_write},
  [FD_EVENT]  = {"/dev/events",0,0,events_read,invalid_write},
  [FD_FB]     = {"/dev/fb",0,0,invalid_read, fb_write},
  [DISINFO]   = {"/proc/dispinfo",0,0,dispinfo_read,invalid_write},
#include "files.h"
};

void init_fs() {
  AM_GPU_CONFIG_T cfg = io_read(AM_GPU_CONFIG);
  file_table[FD_FB].size = 4*cfg.height*cfg.width;
  // TODO: initialize the size of /dev/fb
}

int fs_open(const char *pathname, int flags,int mode){
  int choose = -1;
  for(int i = 0;i<sizeof(file_table);i++){
    if(strcmp(pathname,file_table[i].name) == 0){
      choose = i;
      break;
    }
  }
  if(choose == -1)panic("No available file\n");
  else {
    file_table[choose].now_offset = 0;
  }
  return choose;
}

size_t fs_read(int fd,void *buf,size_t len){
  int size = file_table[fd].size;
  int disk_off = file_table[fd].disk_offset;
  int now_off = file_table[fd].now_offset;
  if(file_table[fd].read == NULL)
  { 
    if(now_off + len > size)len = size - now_off;
    ramdisk_read(buf,disk_off+now_off,len);
  }
  else
  file_table[fd].read(buf,disk_off+now_off,len);
  file_table[fd].now_offset += len;
  return len;
}

size_t fs_write(int fd,const void *buf,size_t len){
  int size = file_table[fd].size;
  int disk_off = file_table[fd].disk_offset;
  int now_off = file_table[fd].now_offset;
  if(file_table[fd].write == NULL)
  { 
    if(now_off + len > size)len = size - now_off;
    ramdisk_write(buf,disk_off+now_off,len);
  }
  else
  file_table[fd].write(buf,disk_off+now_off,len);
  file_table[fd].now_offset += len;
  return len;
}

size_t fs_lseek(int fd,size_t offset,int whence){
  switch(whence)
  {
    case SEEK_SET:
    if(offset > file_table[fd].size)panic("seek offset too big");
    file_table[fd].now_offset = offset;
    break;
    case SEEK_CUR:
    if(offset + file_table[fd].now_offset > file_table[fd].size)panic("seek offset too big");
    file_table[fd].now_offset += offset;
    break;
    case SEEK_END:
    file_table[fd].now_offset = file_table[fd].size + offset;
    break;
  } 
  return file_table[fd].now_offset;
}

int fs_close(int fd){
  file_table[fd].now_offset = 0;
  return 0;
}
