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
  if(argv)while(argv[argc] != NULL)argc++;
  if(envp)while(envp[envc] != NULL)envc++;
  Area stack;
  stack.start = pcb->stack;
  stack.end = pcb->stack + STACK_SIZE;
  Log("stack.start: %p, stack.end: %p", stack.start, stack.end);
  Log("heap.start: %p, head.end: %p", heap.start,heap.end);
  void *ustack_end = new_page(8);
  Log("ustack.end: %p", ustack_end);
  // int count = 0;
  // count = sizeof(uintptr_t) * (envc + 1 + argc + 1 + 1);
  // for(int i = 0;i < argc ;i++){

  // }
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
