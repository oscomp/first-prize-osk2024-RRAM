#include <proc.h>
#include <fs.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;

void context_kload(PCB *pcb, void (*entry)(void *), void *arg)
{
  Context *cp = kcontext((Area){pcb->stack, pcb->stack + STACK_SIZE}, entry, arg);
  pcb->cp = cp;
  pcb->cp->pdir = NULL;
}

int execve_context(const char *filename, char *const argv[], char *const envp[])
{
  if (fs_open(filename, 0, 0) == -1)
  {
    Log("not existed %s", filename);
    return -1;
  }
  if (current == &pcb[0])
    Log("current = 0\n");
  if (current == &pcb[1])
    Log("current = 1\n");
  memset(current, 0, sizeof(PCB));
  context_uload(current, filename, argv, envp);
  return 0;
}

void context_uload(PCB *pcb, const char *filename, char *const argv[], char *const envp[])
{
  protect(&pcb->as);
  int argc = 0, envc = 0;
  naive_uload(pcb, filename);
  if (argv)
    while (argv[argc] != NULL)
      argc++;
  else
    argc = 1;
  if (envp)
    while (envp[envc] != NULL)
      envc++;
  Log("stack.start: %p", pcb->stack);
  Log("heap.start: %p, head.end: %p", heap.start, heap.end);
  void *ustack_end = new_page(8);
  void *map_stack_end = (void *)(((uintptr_t)pcb->as.area.end - 1) & 0xfffff000);
  Log("map_stack_end = %p", map_stack_end);
  for (int i = 0; i < 8; i++)
  {
    map(&pcb->as, map_stack_end - i * PGSIZE, ustack_end - i * PGSIZE, 7);
    Log("ustack = %p,map_stack = %p", ustack_end - i * PGSIZE, map_stack_end - i * PGSIZE);
  }
  uintptr_t *string_space = (uintptr_t *)(ustack_end - (1 + argc + 1 + envc + 1) * 4);
  Log("ustack.end: %p,argc = %d",string_space,argc);
  string_space[0] = argc;
  // ustack_end[1] = (uintptr_t)filename;
  if (argc > 0)
  {
    for (int i = 0; i < argc + 1; i++)
    {
      string_space[i + 1] = (uintptr_t)argv[i];
    }
  }
  // printf("ustack_end = %p\n", string_space[1]);
  string_space[argc + 1] = 0;
  for (int i = 0; i < envc; i++)
  {
    string_space[argc + i + 2] = (uintptr_t)envp[i];
  }
  string_space[argc + 2 + envc] = 0;
  // Log("ustack_end = %p,map_stack_end = %p", string_space,map_stack_end);
  pcb->cp->GPRx = (uintptr_t)(map_stack_end - (1 + argc + 1 + envc + 1) * 4);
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
    if (j % 1000 == 0)
      Log("Hello World from Nanos-lite with arg '%s' for the %dth time!", (char *)arg, j);
    j++;
    yield();
  }
}

void init_proc()
{
  Log("Initializing processes...");
  // char *argv1[] = {"--skip", NULL};
  // char *envp1[] = {"PATH=/bin", NULL};
  char *argv2[] = {"/bin/dummy",NULL};
  char *envp2[] = {NULL};
  context_kload(&pcb[0], hello_fun, "x");
  context_uload(&pcb[1], "/bin/dummy", argv2, envp2);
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
