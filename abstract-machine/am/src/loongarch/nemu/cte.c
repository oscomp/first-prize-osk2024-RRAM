#include <am.h>
#include <loongarch/loongarch32r.h>
#include <klib.h>
void __am_get_cur_as(Context *c);
void __am_switch(Context *c);

static Context* (*user_handler)(Event, Context*) = NULL;

Context* __am_irq_handle(Context *c) {
  __am_get_cur_as(c);
  if (user_handler) {
    Event ev = {0};
    uintptr_t ecode = ((c->estat >> 15) & 0x3f);
    //printf("ecode = %d\n",ecode);
    switch (ecode) {  
      case 0:ev.event = EVENT_IRQ_TIMER;break;
      case 0xB:ev.event = EVENT_SYSCALL;break;
      case 0x1A:ev.event = EVENT_YIELD;break;
      // case 0: case 1: case 2: case 3: case 4:ev.event = EVENT_SYSCALL; break;
      // case 5: ev.event = EVENT_IRQ_TIMER; break;
      // case 6: case 7: case 8: case 9: case 10:case 11:
      // case 12: case 13: case 14: case 15:case 16:case 17:
      // case 18:case 19:case 20:
      // ev.event = EVENT_SYSCALL; break;
      // case ~0: ev.event = EVENT_YIELD; break;
      default: ev.event = EVENT_ERROR; break;
    }
    c = user_handler(ev, c);
    assert(c != NULL);
  }
  __am_switch(c);  
  return c;
}

extern void __am_asm_trap(void);

bool cte_init(Context*(*handler)(Event, Context*)) {
  // initialize exception entry
  asm volatile("csrwr %0, 0xc" : : "r"(__am_asm_trap));  // 0xc = eentry

  // register event handler
  user_handler = handler;

  return true;
}

Context *kcontext(Area kstack, void (*entry)(void *), void *arg) {
  Context *c = (Context *)(kstack.end - sizeof(Context));
  //c->prmd |= 0x4; 
  memset(c, 0, sizeof(Context));
  c->era = (uintptr_t)entry;
  c->GPRx = (uintptr_t)arg;
  c->pdir = NULL;
  return c;
}

void yield() {
  asm volatile("li.w $a7, -1; syscall 0;li.w $a7 ,0;");
}

bool ienabled() {
  return false;
}

void iset(bool enable) {
    uintptr_t mode = 0;
    asm volatile("csrrd %0, 0x0" : "=r"(mode) : : "memory");
    printf("mode = %p\n", (void *)mode);
    if(enable){
      mode = mode | 0x4;
    }
    else{
      mode = mode & ~0x4;
    }
    printf("mode = %p\n", (void *)mode);
    asm volatile("csrwr %0, 0x0" : : "r"(mode) : "memory");
}
