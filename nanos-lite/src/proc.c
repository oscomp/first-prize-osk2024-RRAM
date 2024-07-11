#include <proc.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;
uintptr_t loader(PCB *pcb, const char *filename);
void context_kload(PCB *pcb, void (*entry)(void *), void *arg)
{
  Context *cp = kcontext((Area){pcb->stack, pcb->stack + STACK_SIZE}, entry, arg);
  pcb->cp = cp;
}

void context_uload(PCB *pcb, const char *filename, char *const argv[], char *const envp[])
{
  // int argc = 0,envc = 0;
  // naive_uload(pcb,filename);
  // if(argv)while(argv[argc] != NULL)argc++;
  // if(envp)while(envp[envc] != NULL)envc++;
  // Log("stack.start: %p", pcb->stack);
  // Log("heap.start: %p, head.end: %p", heap.start,heap.end);
  // uintptr_t *ustack_end = new_page(8);
  // uintptr_t string_space = (uintptr_t)ustack_end;
  // Log("ustack.end: %p", ustack_end);
  // for (int i = argc;i>0;i--){
  //   size_t len = strlen(argv[i - 1]) + 1;
  //   ustack_end -= len;
  //   strncpy((char *)ustack_end,argv[i - 1],len);
  // }
  // ustack_end = (uintptr_t *)((uintptr_t)ustack_end & ~(sizeof(uintptr_t) - 1));
  // //Log("ustack_end = %p",ustack_end);
  // for (int i = envc;i>0;i--){
  //   size_t len = strlen(envp[i - 1]) + 1;
  //   ustack_end -= len;
  //   strncpy((char *)ustack_end,envp[i - 1],len);
  // }
  // ustack_end = (uintptr_t *)((uintptr_t)ustack_end & ~(sizeof(uintptr_t) - 1));
  // ustack_end -= (argc + envc + 4);
  // //uintptr_t * ustack_argv = ustack_end;
  // ustack_end[0] = argc;
  // for(int i = 0;i<argc;i++){
  //   ustack_end[i+1] = string_space - (argc - i - 1)*sizeof(uintptr_t);
  // }
  // ustack_end[argc + 1] = 0;
  // for(int i = 0;i<argc;i++){
  //   ustack_end[argc+i+2] = string_space - (argc + 2 + envc - i - 1)*sizeof(uintptr_t);
  // }
  // ustack_end[argc + 2 + envc] = 0;
  // Log("ustack_end = %p",ustack_end);
  // pcb->cp->gpr[4] = (uintptr_t)ustack_end;
  // for (int i = 0;i<32;i++){
  // Log("gpr[%d] = %p",i,pcb->cp->gpr[i]);
  //}
  Log("filename: %s", filename);
  uintptr_t entry = loader(pcb, filename);

  Area stack;
  stack.start = pcb->stack;
  stack.end = pcb->stack + STACK_SIZE;

  //  Area stack;
  //  uint8_t *ed = heap.end;
  //  stack.end = ed;
  //  stack.start = ed - STACK_SIZE;

  Log("stack.start: %p, stack.end: %p", stack.start, stack.end);
  Log("entry: %p", entry);

  // prepare entry point
  pcb->cp = ucontext(NULL, stack, (void (*)())entry);

  // prepare argv and envp
  void *ustack_end = new_page(8);
  int space_count = 0; // unit: the size of pointer
  // TODO: unspecified part

  int argc = 0;
  if (argv)
    while (argv[argc])
    {
      // Log("argv[%d]: %s", argc, argv[argc]);
      argc++;
    }
  space_count += sizeof(uintptr_t);              // for argc
  space_count += sizeof(uintptr_t) * (argc + 1); // for argv
  if (argv)
    for (int i = 0; i < argc; ++i)
      space_count += (strlen(argv[i]) + 1);

  int envpc = 0;
  if (envp)
    while (envp[envpc])
      envpc++;
  space_count += sizeof(uintptr_t) * (envpc + 1); // for envp
  if (envp)
    for (int i = 0; i < envpc; ++i)
      space_count += (strlen(envp[i]) + 1);

  Log("argc: %d, envpc: %d, space_count: %d", argc, envpc, space_count);

  space_count += sizeof(uintptr_t); // for ROUNDUP
  Log("base before ROUNDUP: %p", ustack_end - space_count);
  uintptr_t *base = (uintptr_t *)ROUNDUP(ustack_end - space_count, sizeof(uintptr_t));
  uintptr_t *base_mem = base;
  Log("base after ROUNDUP: %p", base);

  *base = argc;
  base += 1;

  char *argv_temp[argc];
  char *envp_temp[envpc];
  base += (argc + 1) + (envpc + 1); // jump to string area
  char *string_area_curr = (char *)base;
  uintptr_t *string_area_curr_mem = (uintptr_t *)string_area_curr;

  for (int i = 0; i < argc; ++i)
  {
    strcpy(string_area_curr, argv[i]);
    argv_temp[i] = string_area_curr;
    string_area_curr += (strlen(argv[i]) + 1);
    Log("argv[%d]: %s, addr: %p", i, argv[i], argv_temp[i]);
  }

  for (int i = 0; i < envpc; ++i)
  {
    strcpy(string_area_curr, envp[i]);
    envp_temp[i] = string_area_curr;
    string_area_curr += (strlen(envp[i]) + 1);
    Log("envp[%d]: %s, addr: %p", i, envp[i], envp_temp[i]);
  }

  base -= (argc + 1) + (envpc + 1); // jump back

  for (int i = 0; i < argc; ++i)
  {
    *base = (uintptr_t)argv_temp[i];
    base += 1;
  }

  *base = (uintptr_t)NULL;
  base += 1;

  for (int i = 0; i < envpc; ++i)
  {
    *base = (uintptr_t)envp_temp[i];
    base += 1;
  }

  *base = (uintptr_t)NULL;
  base += 1;

  assert(string_area_curr_mem == base);

  pcb->cp->GPRx = (uintptr_t)base_mem;
}

void switch_boot_pcb()
{
  current = &pcb_boot;
}

void hello_fun(void *arg)
{
  int j = 1;
  while (1)
  {
    if (j % 100 == 0)
      Log("Hello World from Nanos-lite with arg '%s' for the %dth time!", (char *)arg, j);
    j++;
    yield();
  }
}

void init_proc()
{
  Log("Initializing processes...");
  char *argv[] = {"--skip", NULL};
  char *envp[] = {"PATH=/bin", NULL};
  context_kload(&pcb[0], hello_fun, "x");
  context_uload(&pcb[1], "/bin/pal", argv, envp);
  // context_kload(&pcb[1],hello_fun,"y");
  switch_boot_pcb();
  // load program here
  // naive_uload(NULL,"/bin/dummy");
}

Context *schedule(Context *prev)
{
  assert(current != NULL);
  assert(prev != NULL);
  current->cp = prev;
  current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
  return current->cp;
  // return NULL;
}
