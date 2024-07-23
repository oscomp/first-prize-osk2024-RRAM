#include <common.h>
#include "syscall.h"
void do_syscall(Context *c);
void get_key_code();

Context* schedule(Context *prev);

static Context* do_event(Event e, Context* c) {
  switch (e.event) {
    case EVENT_YIELD: /*Log("EVENT_YIELD");*/ c = schedule(c);break;
    case EVENT_IRQ_TIMER:/* Log("EVENT_IRQ_TIMER");*/ c = schedule(c);break;
    //case EVENT_PAGEFAULT:Log("EVENT_PAGEFAULT");c = schedule(c);break;
    case EVENT_SYSCALL: do_syscall(c);break;
    case EVENT_IRQ_IODEV:get_key_code();break;
    default: panic("Unhandled event ID = %d", e.event);
  }

  return c;
}

void init_irq(void) {
  Log("Initializing interrupt/exception handler...");
  cte_init(do_event);
}
