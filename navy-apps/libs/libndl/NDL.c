#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

static int evtdev = -1;
static int fbdev = -1;
static int screen_w = 0, screen_h = 0;
static int back_w = 0,back_h = 0,back_x = 0,back_y = 0;

uint32_t NDL_GetTicks() {
  // struct timeval tv;
  // assert(gettimeofday(&tv,NULL) == 0);
  // return tv.tv_sec * 1000 + tv.tv_usec / 1000;
  return 0;
}

int NDL_PollEvent(char *buf, int len) {
  // evtdev = open("/dev/events",0,0);
  // len = read(evtdev,buf,len);
  // close(evtdev);
  // return len;
  return 0;
}

void NDL_OpenCanvas(int *w, int *h) {
  // int info_fd = open("/proc/dispinfo",0,0);
  // char buf[64];
  // read(info_fd,buf,sizeof(buf));
  // char *w_char = strstr(buf,"WIDTH");
  // char *h_char = strstr(buf,"HEIGHT");
  // w_char = strchr(w_char,':');
  // h_char = strchr(h_char,':');
  // sscanf(w_char+1,"%d",&screen_w);
  // sscanf(h_char+1,"%d",&screen_h);
  // close(info_fd);
  if (getenv("NWM_APP")) {
    int fbctl = 4;
    fbdev = 5;
    screen_w = *w; screen_h = *h;
    char buf[64];
    int len = sprintf(buf, "%d %d", screen_w, screen_h);
    // let NWM resize the window and create the frame buffer
    write(fbctl, buf, len);
    while (1) {
      // 3 = evtdev
      int nread = read(3, buf, sizeof(buf) - 1);
      if (nread <= 0) continue;
      buf[nread] = '\0';
      if (strcmp(buf, "mmap ok") == 0) break;
    }
    close(fbctl);
  }
  // if(*w == 0 && *h == 0){
  //   *w = screen_w;
  //   *h = screen_h;
  // }
  // else{
  //   back_w = *w;
  //   back_h = *h;
  // }
}

void NDL_DrawRect(uint32_t *pixels, int x, int y, int w, int h) {
  // fbdev = open("/dev/fb",0,0);
  // printf("fbdev = %d\n",fbdev);
  // for(int i = 0;i<h;i++)
  // {
  //   lseek(fbdev,((y+i)*screen_w+x),0);
  //   write(fbdev,pixels+i*w,w);
  // }
  // close(fbdev);
}

void NDL_OpenAudio(int freq, int channels, int samples) {
}

void NDL_CloseAudio() {
}

int NDL_PlayAudio(void *buf, int len) {
  return 0;
}

int NDL_QueryAudio() {
  return 0;
}

int NDL_Init(uint32_t flags) {
  if (getenv("NWM_APP")) {
    evtdev = 3;
  }
  return 0;
}

void NDL_Quit() {
}
