#include <common.h>

void init_mm(void);
void init_device(void);
void init_ramdisk(void);
void init_irq(void);
void init_fs(void);
void init_proc(void);

int main() {
  extern const char logo[];
  printf("%s", logo);
  Log("'Hello World!' from Nanos-lite");
  Log("Build time: %s, %s", __TIME__, __DATE__);

  init_mm();

  init_device();

  init_ramdisk();

#ifdef HAS_CTE
  init_irq();
#endif

  init_fs();

  init_proc();

  Log("Finish initialization");

  unsigned int sp, a0;
  asm volatile(
      "addi.w %0, $sp, 0\n\t" // 将sp寄存器的值加载到sp变量
      "addi.w %1, $a0, 0\n\t" // 将a0寄存器的值加载到a0变量
      : "=r"(sp), "=r"(a0)    // 输出操作数
      :                       // 无输入操作数
  );
  printf("SP register: 0x%08x\n", sp);
  printf("A0 register: 0x%08x\n", a0);
  // printf("argv = %p call_main = %p\n",args,call_main);
  // assert(args != NULL);
#ifdef HAS_CTE
  yield();
#endif

  panic("Should not reach here");
}
