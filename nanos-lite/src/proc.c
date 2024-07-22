#include <proc.h>
#include <fs.h>

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;
PCB *fs_pcb = NULL;

void switch_pcb(int n){
  assert(n >= 1 && n <= 3);
  fs_pcb = &pcb[n];
}

void context_kload(PCB *pcb, void (*entry)(void *), void *arg)
{
  Context *cp = kcontext((Area){pcb->stack, pcb->stack + STACK_SIZE}, entry, arg);
  pcb->cp = cp;
  //cp->pdir = NULL;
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
  //memset(current,0,sizeof(PCB));
  context_uload(current, filename, argv, envp);
  return 0;
}

void context_uload(PCB *pcb, const char *filename, char *const argv[], char *const envp[])
{
  pcb->max_brk = 0;
#ifdef HAS_VME
  protect(&pcb->as);
#endif
  naive_uload(pcb, filename);
  int argc = 0,argclen = 0,envc = 0,envclen = 0;
  if (argv)
    while (argv[argc] != NULL)
    {
      argclen += strlen(argv[argc]) + 1;
      argc++;
    }
  else
    argc = 1;
  if (envp)
    while (envp[envc] != NULL)
    {
      envclen += strlen(envp[envc]) + 1;
      envc++;
    }
  Log("stack.start: %p", pcb->stack);
  Log("heap.start: %p, head.end: %p", heap.start, heap.end);
  void *ustack_end = new_page(8);

#ifdef HAS_VME
  void *ustack_start = ustack_end - 8 * PGSIZE;
  void *ustack_vstart = pcb->as.area.end - 8 * PGSIZE;
  for(int i = 0 ; i < 8 ; i++){
    map(&pcb->as,ustack_vstart + i * PGSIZE,ustack_start + i * PGSIZE,3);
  }
#endif
  uintptr_t temp_argv[100] = {},temp_envp[100] = {};

  int str_area_len = (argclen + envclen + 64 + (1 + argc + 1 + envc + 1) * sizeof(uintptr_t));
  //Log("before round %p",ustack_end - str_area_len);
  void *ustack_real_end = (void *)ROUNDDOWN(ustack_end - str_area_len,16);
  void *ustack_virt_end = (void *)ROUNDDOWN(pcb->as.area.end - str_area_len,16);
  char *string_real_area = (char *)(ustack_real_end);
  char *string_virt_area = (char *)(ustack_virt_end);
  //Log("after round %p",string_area);
  uintptr_t *string_space = (uintptr_t *)(string_real_area);

  //Log("ustack_end = %p",string_area);
  //uintptr_t ustack_vend = ROUNDDOWN(pcb->as.area.end - str_area_len,16);
  //Log("ustack_vend = %p",ustack_vend);
  string_real_area += (1 + argc + 1 + envc + 1) * sizeof(uintptr_t);
  string_virt_area += (1 + argc + 1 + envc + 1) * sizeof(uintptr_t);

  for(int i = 0; i < argc;i++){
    int len = strlen(argv[i]);
    strncpy(string_real_area,argv[i],len+1);
    temp_argv[i] = (uintptr_t)string_real_area;
    string_real_area += len + 1;
#ifdef HAS_VME
    temp_argv[i] = (uintptr_t)string_virt_area;
    string_virt_area += len + 1;
#endif
  }
  for(int i = 0; i < envc;i++){
    int len = strlen(envp[i]);
    strncpy(string_real_area,envp[i],len+1);
    temp_envp[i] = (uintptr_t)string_real_area;
    string_real_area += len + 1;
#ifdef HAS_VME
    temp_envp[i] = (uintptr_t)string_virt_area;
    string_virt_area += len + 1;
#endif
  }
  Log("ustack.end: %p,argc = %d", string_space, argc);
  string_space[0] = argc;
  // ustack_end[1] = (uintptr_t)filename;
  if (argc > 0)
  {
    for (int i = 0; i < argc; i++)
    {
      string_space[i + 1] = temp_argv[i];
    }
  }
  // printf("ustack_end = %p\n", string_space[1]);
  string_space[argc + 1] = 0;
  for (int i = 0; i < envc; i++)
  {
    string_space[argc + i + 2] = temp_envp[i];
  }
  string_space[argc + 2 + envc] = 0;

  //pcb->cp->GPR1 = (uintptr_t)ROUNDUP(map_stack_end - str_area_len,sizeof(uintptr_t));
  // Log("ustack_end = %p,map_stack_end = %p", string_space,map_stack_end);
  //pcb->cp->GPRx = (uintptr_t)string_space;
  pcb->cp->GPRx = (uintptr_t)ustack_real_end;
#ifdef HAS_VME
  pcb->cp->GPRx = (uintptr_t)ustack_virt_end;
#endif
}

void switch_boot_pcb()
{
  current = &pcb_boot;
}

void hello_fun(void *arg)
{
  //iset(1);
  int j = 1;
  while (1)
  {
    //if (j % 1000 == 0)
      Log("Hello World from Nanos-lite with arg '%s' for the %dth time!", (char *)arg, j);
    j++;
    yield();
  }
}

void init_proc()
{
  Log("Initializing processes...");
  //context_kload(&pcb[0], hello_fun, "x");
  char *argv1[] = {"/bin/hello", NULL};
  char *envp[] = {NULL};
  context_uload(&pcb[0],"/bin/hello",argv1,envp);
  //context_kload(&pcb[1],hello_fun,"y");
  char *argv2[] = {"/bin/nterm",NULL};
  context_uload(&pcb[1], "/bin/nterm", argv2, envp);
  char *argv3[] = {"/bin/pal",NULL};
  context_uload(&pcb[2], "/bin/pal", argv3, envp);
  char *argv4[] = {"/bin/bird",NULL};
  context_uload(&pcb[3], "/bin/bird", argv4, envp);
  fs_pcb = &pcb[1];
  switch_boot_pcb();
  // load program here
  // naive_uload(NULL,"/bin/dummy");
}

Context *schedule(Context *prev)
{
  static int count = 0;
  assert(current != NULL);
  assert(prev != NULL);
  current->cp = prev;
  if(count < 100){
    current = fs_pcb;
    count++;
  }
  else{
    current = &pcb[0];
    count = 0;
  }
  //current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
  return current->cp;
  // return NULL;
}
