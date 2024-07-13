#include <nterm.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
#include <SDL.h>
#include <fcntl.h>

char handle_key(SDL_Event *ev);

static void sh_printf(const char *format, ...) {
  static char buf[256] = {};
  va_list ap;
  va_start(ap, format);
  int len = vsnprintf(buf, 256, format, ap);
  va_end(ap);
  term->write(buf, len);
}

static void sh_banner() {
  sh_printf("Built-in Shell in NTerm (NJU Terminal)\n\n");
}

static void sh_prompt() {
  sh_printf("sh> ");
}

static void sh_handle_cmd(const char *cmd) {
  if(strncmp(cmd,"echo",4)==0){
    sh_printf("%s",cmd+5);
  }
  else if(strncmp(cmd,"exit",4) == 0){
    exit(0);
  }
  //printf(cmd);
  //char *argv[] = {"/bin/base64",NULL};
  //char *envp[] = {"PATH=/bin",NULL};
  // char *argv[] = {"/bin/pal",NULL};
  // char *envp[] = {"PATH=/bin",NULL};
  // execve("/bin/dummy",argv,envp);
  char nowcmd[200];
  char *argv[20] = {nowcmd,NULL};
  int count = 1;
  strcpy(nowcmd,cmd);
  char *end_place = NULL;
  end_place = strchr(nowcmd,'\n');
  char *now_place = nowcmd;
  while(now_place < end_place){
    if(*now_place == ' '){
      argv[count] = now_place + 1;
      count++;
      *now_place = '\0';
    }
    now_place++;
  }
  *end_place = '\0';
  int ret = 0;
  ret = execvp(nowcmd,argv);
  if(ret == -1){
    setenv("PATH","/usr/bin",1);
    execvp(nowcmd,argv);
    setenv("PATH","/bin",1);
  }
  //execve(cmd,argv,envp);
}

void builtin_sh_run() {
  sh_banner();
  sh_prompt();
  setenv("PATH","/bin",1);
  while (1) {
    SDL_Event ev;
    if (SDL_PollEvent(&ev)) {
      if (ev.type == SDL_KEYUP || ev.type == SDL_KEYDOWN) {
        const char *res = term->keypress(handle_key(&ev));
        if (res) {
          sh_handle_cmd(res);
          sh_prompt();
        }
      }
    }
    refresh_terminal();
  }
}
