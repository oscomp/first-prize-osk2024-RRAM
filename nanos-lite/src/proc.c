#include <proc.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
//static PCB pcb_boot = {};
PCB *current = NULL;

void context_kload(PCB *pcb,void (*entry)(void *), void *arg){
  kcontext((Area){pcb->stack,pcb + 1},entry,arg);
}

void switch_boot_pcb() {
  current = &pcb[0];
}

void hello_fun(void *arg) {
  int j = 1;
  while (1) {
    Log("Hello World from Nanos-lite with arg '%p' for the %dth time!", (uintptr_t)arg, j);
    j ++;
    yield();
  }
}

void init_proc() {
  Log("Initializing processes...");
  context_kload(&pcb[0],hello_fun,(void *)0x12345678);
  context_kload(&pcb[1],hello_fun,(void *)0x87654321);
  switch_boot_pcb();
  // load program here
  //naive_uload(NULL,"/bin/dummy");
}

Context* schedule(Context *prev) {
  current->cp = prev;
  current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
  return current->cp;
  //return NULL;
}
