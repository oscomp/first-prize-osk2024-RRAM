#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

int main(int argc, char *argv[], char *envp[]);
extern char **environ;
void call_main(uintptr_t *args)
{
  // unsigned int sp, a0;
  // asm volatile(
  //     "addi.w %0, $sp, 0\n\t" // 将sp寄存器的值加载到sp变量
  //     "addi.w %1, $a0, 0\n\t" // 将a0寄存器的值加载到a0变量
  //     : "=r"(sp), "=r"(a0)    // 输出操作数
  //     :                       // 无输入操作数
  // );
  // printf("SP register: 0x%08x\n", sp);
  // printf("A0 register: 0x%08x\n", a0);
  // printf("argv = %p call_main = %p\n",args,call_main);
  //assert(args != NULL);
  int argc = args[0];
  // printf("args = %d\n",argc);
  //printf("Here\n");
  char **argv = NULL, **envp = NULL;
  argv = (char **)(args + 1);
  envp = (char **)(args + 1 + argc);
  //environ = envp;
  // for (int i = 0; i < argc; i++)
  // {
  //   printf("argv[%d]{ ",i);
  //   if (argv[i] != NULL)
  //   {
  //     printf("%s %p",argv[i],argv[i]);
  //   }
  //   printf("}\n");
  // }
  exit(main(argc, argv, envp));
  //exit(main(0,argv,envp));
  assert(0);
}
