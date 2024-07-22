#include <memory.h>
#include <proc.h>

static void *pf = NULL;

void* new_page(size_t nr_page) {
  //Log("pf before = %p,nr_page = %d",pf,nr_page);
  pf += nr_page * PGSIZE;
  //f(pf )
  //Log("pf after = %p",pf);
  return pf;
}

#ifdef HAS_VME
static void* pg_alloc(int n) {
  int nr_page = n/PGSIZE;
  void *new = new_page(nr_page);
  assert(n%PGSIZE == 0);
  void *begin = new - n;
  memset(begin,0,n);
  return begin;
}
#endif

void free_page(void *p) {
  panic("not implement yet");
}

/* The brk() system call handler. */
int mm_brk(uintptr_t brk) {
#ifdef HAS_VME
  uintptr_t last_brk = current->max_brk;
  uintptr_t new_brk = ROUNDUP(brk,PGSIZE);
  if(last_brk < new_brk){  
    int nr_page = (new_brk - last_brk)/PGSIZE;
    void *vaddr = (void *)last_brk;
    void *paddr = new_page(nr_page) - nr_page * PGSIZE;
    for(int i = 0;i<nr_page;i++){
      map(&current->as,vaddr + i * PGSIZE,paddr + i *PGSIZE,7);
    }
    current->max_brk = new_brk;
  }
#endif
  return 0;
}

void init_mm() {
  pf = (void *)ROUNDUP(heap.start, PGSIZE);
  Log("free physical pages starting from %p", pf);

#ifdef HAS_VME
  vme_init(pg_alloc, free_page);
#endif
}
