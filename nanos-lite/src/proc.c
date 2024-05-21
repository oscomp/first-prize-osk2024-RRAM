#include <proc.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;

void context_kload(PCB *pcb,void (*entry)(void *), void *arg){
  Context *cp = kcontext((Area){pcb->stack,pcb + 1},entry,arg);
  pcb->cp = cp;
}

void context_uload(PCB *pcb,const char *filename,char *const argv[], char *const envp[]){
  naive_uload(pcb,filename);
  int argc = 0,envc = 0;
  while(argv[argc] != NULL)argc++;
  while(envp[envc] != NULL)envc++;
  printf("uinptr_t = %d,%d,%d\n",sizeof(int),sizeof(uintptr_t),sizeof(int *));
  // char* to_put_place = (char *)(pcb->cp - sizeof(int)+sizeof(uintptr_t)*(argc+envc));
  // ((int *)to_put_place)[0] = argc;
  // for(int i = 0;i<argc;i++){
  //   to_put_place[1+i] = argv[i];
  // }
  // for(int i = 0;i<envc;i++){
  //   to_put_place[1+argc+i] = envp[i];
  // }
}

void switch_boot_pcb() {
  current = &pcb_boot;
}

void hello_fun(void *arg) {
  int j = 1;
  while (1) {
    Log("Hello World from Nanos-lite with arg '%s' for the %dth time!", (uintptr_t)arg, j);
    j ++;
    yield();
  }
}

void init_proc() {
  Log("Initializing processes...");
  char *argv[] = {"--skip",NULL};
  char *envp[] = {"PATH=/bin",NULL};
  context_kload(&pcb[0],hello_fun,"x");
  context_uload(&pcb[1],"/bin/dummy",argv,envp);
  //context_kload(&pcb[1],hello_fun,"y");
  switch_boot_pcb();
  // load program here
  //naive_uload(NULL,"/bin/dummy");
}

Context* schedule(Context *prev) {
  assert(current != NULL);
  assert(prev != NULL);
  current->cp = prev;
  current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
  return current->cp;
  //return NULL;
}
