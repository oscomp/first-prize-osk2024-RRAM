/***************************************************************************************
* Copyright (c) 2014-2022 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>

word_t isa_raise_intr(word_t NO, vaddr_t epc) {
  /* TODO: Trigger an interrupt/exception with ``NO''.
   * Then return the address of the interrupt/exception vector.
   */
  cpu.csr.ERA = epc;
  uint32_t mask = 0x7;
  cpu.csr.PRMD = (cpu.csr.PRMD & ~mask) | (cpu.csr.CRMD & mask);
  cpu.csr.CRMD &= ~mask;
  cpu.csr.ESTAT = (NO & 0x3f) << 15;
  if(cpu.gpr[11] == (word_t)-1)cpu.csr.ESTAT = 0x1A << 15;
  printf("ESTAT = %x\n",cpu.csr.ESTAT);
  return cpu.csr.EENTRY;
}

word_t isa_quit_intr(){
  uint32_t mask = 0x7;
  cpu.csr.CRMD = (cpu.csr.CRMD & ~mask) | (cpu.csr.PRMD & mask);
  //printf("now CRMD = %x\n",cpu.csr.CRMD);
  cpu.csr.ESTAT = 0;
  printf("ESTAT = %x\n",cpu.csr.ESTAT);
  return cpu.csr.ERA;
}

word_t isa_query_intr() {
  uint32_t mask_IE = 0x4;
  if(cpu.INTR && (cpu.csr.CRMD & mask_IE)){
    cpu.INTR = false;
    return IRQ_TIMER;
  }
  return INTR_EMPTY;
}
