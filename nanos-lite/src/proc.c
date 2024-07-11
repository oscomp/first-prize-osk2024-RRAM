#include <proc.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;

void context_kload(PCB *pcb,void (*entry)(void *), void *arg){
  Context *cp = kcontext((Area){pcb->stack,pcb->stack+STACK_SIZE},entry,arg);
  pcb->cp = cp;
}

void context_uload(PCB *pcb,const char *filename,char *const argv[], char *const envp[]){
  naive_uload(pcb,filename);
  int argc = 0,envc = 0;
  while(argv[argc] != NULL)argc++;
  while(envp[envc] != NULL)envc++;
  Area stack;
  stack.start = pcb->stack;
  stack.end = pcb->stack + STACK_SIZE;
  Log("stack.start: %p, stack.end: %p", stack.start, stack.end);
  Log("heap.start: %08x, head.end: %p", heap.start,heap.end);
  // uintptr_t *to_put = heap.end;
  // for(int i = argc;i > 0;i--){
  //   size_t len = strlen(argv[i - 1]) + 1;
  //   to_put -= len;
  //   strncpy((char *)to_put,argv[i - 1],len);
  // }
  // to_put = (uintptr_t *)((uintptr_t)to_put & ~(sizeof(uintptr_t) - 1));
  // for(int i = envc;i > 0;i--){
  //   size_t len = strlen(envp[i - 1]) + 1;
  //   to_put -= len;
  //   strncpy((char *)to_put,envp[i - 1],len);
  // }
  // to_put[0] = argc;   
  // to_put[1] = (uintptr_t)filename;
  // //printf("uinptr_t = %d,%d,%d\n",sizeof(int),sizeof(uintptr_t),sizeof(int *));
  // // char* to_put_place = (char *)(pcb->cp - sizeof(int)+sizeof(uintptr_t)*(argc+envc));
  // // ((int *)to_put_place)[0] = argc;
  // for(int i = 0;i<argc;i++){
  //   to_put[2+i] = (uintptr_t)(argv[i]);
  // }
  // for(int i = 0;i<envc;i++){
  //   to_put[2+argc+i] = (uintptr_t)(envp[i]);
  // }
  // pcb->cp->GPRx = (uintptr_t)to_put;
  // printf("to_put = %d\n",(uintptr_t)pcb->cp);
}

void switch_boot_pcb() {
  current = &pcb_boot;
}

void hello_fun(void *arg) {
  int j = 1;
  while (1) {
    if(j %100 == 0)Log("Hello World from Nanos-lite with arg '%s' for the %dth time!", (char *)arg, j);
    j ++;
    yield();
  }
}

void init_proc() {
  Log("Initializing processes...");
  char *argv[] = {"--skip",NULL};
  char *envp[] = {"PATH=/bin",NULL};
  context_kload(&pcb[0],hello_fun,"x");
  context_uload(&pcb[1],"/bin/pal",argv,envp);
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
