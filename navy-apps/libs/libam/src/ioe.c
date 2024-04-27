#include <am.h>
#include <sys/time.h>
#include <stdio.h>

static void fail(void *buf) { printf("access nonexist register"); }

static void __am_timer_config(AM_TIMER_CONFIG_T *cfg) { cfg->present = true; cfg->has_rtc = true; }
static void __am_input_config(AM_INPUT_CONFIG_T *cfg) { cfg->present = true;  }

static void __am_timer_uptime(AM_TIMER_UPTIME_T *uptime){
  struct timeval tv;
  gettimeofday(&tv, NULL);
  uptime->us = tv.tv_sec * 1000000 + tv.tv_usec;
}

static void __am_timer_rtc(AM_TIMER_RTC_T *rtc) {
  rtc->second = 0;
  rtc->minute = 0;
  rtc->hour = 0;
  rtc->day = 0;
  rtc->month = 0;
  rtc->year = 0;
}

#define _KEYS(_) \
  _(ESCAPE) _(F1) _(F2) _(F3) _(F4) _(F5) _(F6) _(F7) _(F8) _(F9) _(F10) _(F11) _(F12) \
  _(GRAVE) _(1) _(2) _(3) _(4) _(5) _(6) _(7) _(8) _(9) _(0) _(MINUS) _(EQUALS) _(BACKSPACE) \
  _(TAB) _(Q) _(W) _(E) _(R) _(T) _(Y) _(U) _(I) _(O) _(P) _(LEFTBRACKET) _(RIGHTBRACKET) _(BACKSLASH) \
  _(CAPSLOCK) _(A) _(S) _(D) _(F) _(G) _(H) _(J) _(K) _(L) _(SEMICOLON) _(APOSTROPHE) _(RETURN) \
  _(LSHIFT) _(Z) _(X) _(C) _(V) _(B) _(N) _(M) _(COMMA) _(PERIOD) _(SLASH) _(RSHIFT) \
  _(LCTRL) _(APPLICATION) _(LALT) _(SPACE) _(RALT) _(RCTRL) \
  _(UP) _(DOWN) _(LEFT) _(RIGHT) _(INSERT) _(DELETE) _(HOME) _(END) _(PAGEUP) _(PAGEDOWN)

#define keyname(k) #k,

static const char *keyname[] = {
    "NONE",
    _KEYS(keyname)};

static void __am_input_keybrd(AM_INPUT_KEYBRD_T *kbd){
  char buf[128];
  if (NDL_PollEvent(buf, 128) == 1)
  {
    //printf("SDL_PollEvent: %s", buf);
    if (strncmp(buf, "kd", 2) == 0)
    {
      kbd->keydown = true;
    }
    else
    {
      kbd->keydown = false;
    }
    for (unsigned i = 0; i < sizeof(keyname) / sizeof(keyname[0]); ++i)
    {
      if (strncmp(buf + 3, keyname[i], strlen(buf) - 4) == 0 && buf[3 + strlen(keyname[i])] == '\n')
      {
        //printf("keyname[%d]: %s\n", i, keyname[i]);
        kbd->keycode = i;
        break;
      }
    }
  }
}

static void __am_gpu_config(AM_GPU_CONFIG_T *cfg){
  int fd = open("/proc/dispinfo",0,0);
  char buf[64];
  read(fd, buf, 64);
  sscanf(buf, "WIDTH: %d\nHEIGHT: %d\n", &cfg->width, &cfg->height);
  close(fd);
  cfg->vmemsz = cfg->width * cfg->height * 4;
  cfg->present = true;
  cfg->has_accel = false;
}

static sync = false;

static void __am_gpu_fbdraw(AM_GPU_FBDRAW_T *ctl){
  int screen_w = 0,screen_h = 0;
  int fd = open("/proc/dispinfo",0,0);
  char buf[64];
  read(fd, buf, 64);
  sscanf(buf, "WIDTH: %d\nHEIGHT: %d\n", &screen_w, &screen_h);
  close(fd);
  fd = open("/dev/fb",0,0);
  int x = ctl->x, y = ctl->y, w = ctl->w, h = ctl->h;
  uint32_t *pixels = ctl->pixels;
  for(int i = 0;i<h && i+y < screen_h;i++){
    lseek(fd,(y + i) * screen_w * 4 + x * 4,SEEK_SET);
    write(fd,pixels + i * w,w * 4);
  }
  // if(ctl->sync) sync = true; 
  // else sync = false;
}

// void __am_gpu_status(AM_GPU_STATUS_T *status) {
//     status->ready = sync;
// }

typedef void (*handler_t)(void *buf);
static void *lut[128] = {
  [AM_TIMER_CONFIG] = __am_timer_config,
  [AM_TIMER_RTC   ] = __am_timer_rtc,
  [AM_TIMER_UPTIME] = __am_timer_uptime,
  [AM_INPUT_CONFIG] = __am_input_config,
  [AM_INPUT_KEYBRD] = __am_input_keybrd,
  [AM_GPU_CONFIG  ] = __am_gpu_config,
  [AM_GPU_FBDRAW  ] = __am_gpu_fbdraw,
  //[AM_GPU_STATUS  ] = __am_gpu_status,
};

bool ioe_init() {
  for (int i = 0; i < 128; i++)
    if (!lut[i]) lut[i] = fail;
  return true;
}

void ioe_read (int reg, void *buf) { ((handler_t)(lut[reg]))(buf);}
void ioe_write(int reg, void *buf) { ((handler_t)(lut[reg]))(buf);}
