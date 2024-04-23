#include <stdio.h>
#include <NDL.h>

int main() {
  NDL_Init(0);
  while (1) {
    char buf[64];
    int a = NDL_PollEvent(buf, sizeof(buf));
    if (a) {
      printf("receive event:%d %s\n",a, buf);
      a = NDL_PollEvent(buf, sizeof(buf));
    }
  }
  return 0;
}
