#include <am.h>
#include <nemu.h>
#include <klib.h>

#define USER_SPACE RANGE(0x40000000, 0x80000000)

static void *(*pgalloc_usr)(int) = NULL;
static void (*pgfree_usr)(void *) = NULL;
static int vme_enable = 0;
//static PTE *cur_pdir = NULL;
static AddrSpace kas = {};
static Area Kernel_space = {(void *)0x80000000,(void *)0x88000000};
//User_space = {(void *)0x40000000, (void *)0x80000000}, MMIO_space = {(void *)0xa0000000, (void *)0xb0000000}, 
static inline void set_CRMD()
{
    uintptr_t mode = 0;
    asm volatile("csrrd %0, 0x0" : "=r"(mode) : : "memory");
    printf("mode = %p\n", (void *)mode);
    mode = ((mode & ~0x8) | 0x10);
    printf("mode = %p\n", (void *)mode);
    asm volatile("csrwr %0, 0x0" : : "r"(mode) : "memory");
}

static inline void set_PGDL(void *pdir)
{
    uintptr_t mode = (uintptr_t)pdir;
    asm volatile("csrwr %0, 0x19" : : "r"(mode & 0xfffff000):"memory");
}

static inline void* get_PGDL()
{
    uintptr_t PGDL = 0;
    asm volatile("csrrd %0, 0x19" : "=r"(PGDL));
    return (void *)PGDL;
}

static inline void set_PGDH(void *pdir)
{
    uintptr_t mode = (uintptr_t)pdir;
    asm volatile("csrwr %0, 0x1a" : : "r"(mode & 0xfffff000):"memory");
}

static inline void* get_PGDH()
{
    uintptr_t PGDH = 0;
    asm volatile("csrrd %0, 0x1s" : "=r"(PGDH));
    return (void *)PGDH;
}

bool vme_init(void *(*pgalloc_f)(int), void (*pgfree_f)(void *))
{
  pgalloc_usr = pgalloc_f;
  pgfree_usr = pgfree_f;
  kas.ptr = pgalloc_f(PGSIZE);
  //memset(kas.ptr,0,PGSIZE);
  
  void *va = Kernel_space.start;
  for (; va < Kernel_space.end; va += PGSIZE)
  {
    map(&kas, va, va, 0);
  }
  //printf("kas.ptr = %p\n",kas.ptr);
  set_PGDH(kas.ptr);
  set_PGDL(kas.ptr);
  //printf("kas.ptr = %p\n",kas.ptr);
  set_CRMD();
  vme_enable = 1;
  return true;
}

void protect(AddrSpace *as)
{
  as->ptr = (PTE *)(pgalloc_usr(PGSIZE));
  as->pgsize = PGSIZE;
  as->area = USER_SPACE;
  memcpy(as->ptr,kas.ptr,PGSIZE);
}

void unprotect(AddrSpace *as)
{
}

void __am_get_cur_as(Context *c)
{
  if(c->pdir != NULL)c->pdir = (vme_enable ? get_PGDL() : NULL);
}

void __am_switch(Context *c)
{
  if (vme_enable && c->pdir != NULL)
  {
    set_PGDL(c->pdir);
  }
}

void map(AddrSpace *as, void *va, void *pa, int prot)
{
  uintptr_t vaddr = (uintptr_t)va,paddr = (uintptr_t)pa;
  int32_t PPN0 = PDX(vaddr);
  int32_t PPN1 = PTX(vaddr);
  int32_t *PGD_addr = (int32_t *)((uintptr_t)(as->ptr) | (PPN0 << 2));
  //if(vaddr <= 0x80000000)printf("PGD_addr = %p\n",PGD_addr);
  int32_t *PTE_addr = (int32_t *)*PGD_addr;
  //if(vaddr <= 0x80000000)printf("va = %p,pa = %p\n",va,pa);
  if(PTE_addr == 0){
    //printf("here");
    *PGD_addr = (uintptr_t)pgalloc_usr(PGSIZE);
    PTE_addr = (int32_t *)*PGD_addr;
  }
  PTE_addr = (void *)((uintptr_t)PTE_addr | (PPN1 << 2));
  //if(vaddr <= 0x80000000)printf("PGD_addr = %p\n",PGD_addr);
  *(PTE_addr) = (paddr & 0xfffff000) | PTE_P | PTE_D;
  //if(vaddr <= 0x80000000)printf("vaddr = %p PTE_addr = %p,paddr = %p\n",va,PTE_addr,*PTE_addr);
}

Context *ucontext(AddrSpace *as, Area kstack, void *entry)
{
  Context *c = (Context *)(kstack.end - sizeof(Context));
  memset(c, 0, sizeof(Context));
  c->prmd |= 0x7; 
  c->pdir = as->ptr;
  c->gpr[3] = (uintptr_t)c;
  //printf("c->pdir = %p\n",c->pdir);
  c->era = (uintptr_t)entry;
  // c->GPRx = (uintptr_t)kstack.end;
  return c;
}
