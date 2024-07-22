#include <common.h>
#include <proc.h>

#if defined(MULTIPROGRAM) && !defined(TIME_SHARING)
# define MULTIPROGRAM_YIELD() yield()
#else
# define MULTIPROGRAM_YIELD()
#endif

#define NAME(key) \
  [AM_KEY_##key] = #key,

static const char *keyname[256] __attribute__((used)) = {
  [AM_KEY_NONE] = "NONE",
  AM_KEYS(NAME)
};

size_t serial_write(const void *buf, size_t offset, size_t len) {
  //yield();
  char *outbuf = (char *)buf;
  for(size_t i = 0;i<len;i++){
    putch(outbuf[i]);
  }
  return len;
}

size_t events_read(void *buf, size_t offset, size_t len) {
  //yield();
  char *buf1 = "kd",*buf2 ="ku";
  AM_INPUT_KEYBRD_T key_event = io_read(AM_INPUT_KEYBRD);
  bool down = key_event.keydown;
  int code = key_event.keycode; 
  int ret = 0;
  if(code == AM_KEY_NONE){
    ((char *)buf)[0] = '\0';
    return 0;
  }
  else{
    if(down == 0){
      if(code == 2){
        switch_pcb(1);
      }
      if(code == 3){
        switch_pcb(2);
      }
      if(code == 4){
        switch_pcb(3);
      }
      ret = snprintf((char *)buf,len,"%s %s\n",buf1,keyname[code]);
    }
    else ret = snprintf((char *)buf,len,"%s %s\n",buf2,keyname[code]);
  }
  return ret;
}

size_t dispinfo_read(void *buf, size_t offset, size_t len) {
  memset(buf,0,len);
  char *buf1 = "WIDTH",*buf2 = "HEIGHT";
  AM_GPU_CONFIG_T cfg = io_read(AM_GPU_CONFIG);
  int ret = snprintf((char *)buf,len,"%s : %d\n%s : %d\n",buf1,cfg.width,buf2,cfg.height);
  return ret;
}

size_t fb_write(const void *buf, size_t offset, size_t len) {
  //yield();
  AM_GPU_CONFIG_T cfg = io_read(AM_GPU_CONFIG);
  offset/=4;
  len/=4;
  int w = cfg.width;
  int x = offset%w,y = offset/w;
  io_write(AM_GPU_FBDRAW,x,y,(void *)buf,len,1,1);
  return 0;
}


void init_device() {
  Log("Initializing devices...");
  ioe_init();
}
