#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

int main(int argc, char *argv[], char *envp[]);
extern char **environ;
void call_main(uintptr_t *args) {
  printf("args = %p %d\n",args,args[0]);
  int argc = args[0];
  char **argv = NULL,**envp = NULL;
  argv = args+1;
  envp = args+1+argc;
  environ = envp;
  for(int i = 0;i<argc;i++){
    printf("argv{ ");
    if(argv[i] != NULL){
      printf("%s,",argv+i);
    }
    printf("}\n");
  }
  exit(main(argc,argv,envp));
  assert(0);
}
