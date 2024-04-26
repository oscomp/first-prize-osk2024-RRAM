#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>

static int evtdev = -1;
static int fbdev = -1;
static int screen_w = 0, screen_h = 0;
static int back_w = 0,back_h = 0,back_x = 0,back_y = 0; 

uint32_t NDL_GetTicks() {
  struct timeval tv;
  gettimeofday(&tv,NULL);
  return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

int NDL_PollEvent(char *buf, int len) {
  memset(buf,0,len);
  //int fd = open("/dev/events",0,0);
  len = read(evtdev,buf,len);
  //close(fd);
  return len == 0 ? 0 : 1;
}

void NDL_OpenCanvas(int *w, int *h) {
  //printf("NDL_OpenCanvas(%d %d)\n",*w,*h);
  if (getenv("NWM_APP")) {
    int fbctl = 4;
    fbdev = 5;
    screen_w = *w; screen_h = *h;
    char buf[32];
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
  if(*w == 0 && *h == 0){
    *w = screen_w;
    *h = screen_h;
  }
  else{
    printf("screen_w = %d, screen_h = %d\n",screen_w,screen_h);
    back_w = *w;
    back_h = *h;
    assert(screen_w >= *w && screen_h >= *h);
    back_x = screen_w/2 - *w/2;
    back_y = screen_h/2 - *h/2;
  }
}

void NDL_DrawRect(uint32_t *pixels, int x, int y, int w, int h) {
  //int fd = open("/dev/fb",0,0);
  //printf("fbdev = %d\n",fd);
  //printf("x = %d, y = %d, w = %d, h = %d\n",x,y,w,h);
  //assert(back_x != 0 || back_y != 0 || back_w != 0 || back_h != 0);
  //printf("back_x = %d, back_y = %d, back_w = %d, back_h = %d\n",back_x,back_y,back_w,back_h);
  int true_x = x + back_x;
  int true_y = y + back_y;
  for(int i = 0;i<h;i++)
  {
    lseek(fbdev,((true_y+i)*screen_w+true_x)*4,SEEK_SET);
    write(fbdev,pixels+i*w,w*4);
  }
  //close(fd);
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
  int info_fd = open("/proc/dispinfo",0,0);
  char buf[64];
  memset(buf,0,sizeof(buf));
  printf("info_fd = %d\n",info_fd);
  read(info_fd,buf,sizeof(buf));
  char *w_char = strstr(buf,"WIDTH");
  char *h_char = strstr(buf,"HEIGHT");
  w_char = strchr(w_char,':');
  h_char = strchr(h_char,':');
  sscanf(w_char+1,"%d",&screen_w);
  sscanf(h_char+1,"%d",&screen_h);
  close(info_fd);
  fbdev = open("/dev/fb",0,0);
  evtdev = open("/dev/events",0,0);
  return 0;
}

void NDL_Quit() {
}
