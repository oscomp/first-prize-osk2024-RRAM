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
  int argc = 0,envc = 0;
  naive_uload(pcb,filename);
  if(argv)while(argv[argc] != NULL)argc++;
  if(envp)while(envp[envc] != NULL)envc++;
  Log("stack.start: %p", pcb->stack);
  Log("heap.start: %p, head.end: %p", heap.start,heap.end);
  uintptr_t *ustack_end = new_page(8);
  uintptr_t string_space = (uintptr_t)ustack_end;
  Log("ustack.end: %p", ustack_end);
  for (int i = argc;i>0;i--){
    size_t len = strlen(argv[i - 1]) + 1;
    ustack_end -= len;
    strncpy((char *)ustack_end,argv[i - 1],len);
  }
  ustack_end = (uintptr_t *)((uintptr_t)ustack_end & ~(sizeof(uintptr_t) - 1));
  //Log("ustack_end = %p",ustack_end);
  for (int i = envc;i>0;i--){
    size_t len = strlen(envp[i - 1]) + 1;
    ustack_end -= len;
    strncpy((char *)ustack_end,envp[i - 1],len);
  }
  ustack_end = (uintptr_t *)((uintptr_t)ustack_end & ~(sizeof(uintptr_t) - 1));
  ustack_end -= (argc + envc + 4);
  //uintptr_t * ustack_argv = ustack_end;
  ustack_end[0] = argc;
  for(int i = 0;i<argc;i++){
    ustack_end[i+1] = string_space - (argc - i - 1)*sizeof(uintptr_t);
  }
  ustack_end[argc + 1] = 0;
  for(int i = 0;i<argc;i++){
    ustack_end[argc+i+2] = string_space - (argc + 2 + envc - i - 1)*sizeof(uintptr_t);
  }
  ustack_end[argc + 2 + envc] = 0;
  Log("ustack_end = %p",ustack_end);
  pcb->cp->GPRx = (uintptr_t)ustack_end;
  for (int i = 0;i<32;i++){
    Log("gpr[%d] = %p",i,pcb->cp->gpr[i]);
  }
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
  for (int i = 0;i<32;i++){
    Log("gpr[%d] = %p",i,current->cp->gpr[i]);
  }
  return current->cp;
  //return NULL;
}
