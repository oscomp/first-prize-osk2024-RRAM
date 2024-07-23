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
#include <memory/paddr.h>
#include <memory/vaddr.h>

typedef struct ADDR_SPACE{
  vaddr_t start;
  vaddr_t end;
}ADDR_SPACE;

static ADDR_SPACE User_space = {0x4000000,0x80000000},MMIO_space = {0xa0000000,0xb0000000},Kernel_space = {0x80000000,0x88000000};

enum { LA_MMU_DIRECT, LA_MMU_TRANSLATE_HIGH,LA_MMU_TRANSLATE_LOW, LA_MMU_FAIL };
#define CSR_CRMD_PG_MASK 0x10
#define CSR_CRMD_DA_MASK 0x8

int isa_mmu_check(vaddr_t vaddr, int len, int type){
  if(vaddr >= MMIO_space.start && vaddr + len <= MMIO_space.end)return LA_MMU_DIRECT;
  if(cpu.csr.CRMD & CSR_CRMD_PG_MASK){
    if(vaddr >= User_space.start && vaddr + len <= User_space.end)return LA_MMU_TRANSLATE_LOW;
    if(vaddr >= Kernel_space.start && vaddr + len <= Kernel_space.end)return LA_MMU_TRANSLATE_HIGH;
  }
  if(cpu.csr.CRMD & CSR_CRMD_DA_MASK) {
    if(vaddr >= User_space.start && vaddr + len <= User_space.end)return LA_MMU_DIRECT;
    if(vaddr >= Kernel_space.start && vaddr + len <= Kernel_space.end)return LA_MMU_DIRECT;
  }
  return LA_MMU_FAIL;
}

paddr_t isa_mmu_translate(vaddr_t vaddr, int len, int type) {
  int ret = isa_mmu_check(vaddr,len,type);
  if(ret == LA_MMU_DIRECT)return vaddr;
  if(ret == LA_MMU_TRANSLATE_HIGH || ret == LA_MMU_TRANSLATE_LOW){
    word_t reg_value = ret == LA_MMU_TRANSLATE_LOW ? cpu.csr.PGDL:cpu.csr.PGDH;
    //if(vaddr < 0x80000000)Log("Regvalue = %x,vaddr = %x type = %d",reg_value,vaddr,type);
    //if(vaddr < 0x80000000)Log("CSR.PGDL = %x,CSR.PGDH = %x",cpu.csr.PGDL,cpu.csr.PGDH);
    word_t PGD_addr = reg_value & 0xfffff000;
    //if(vaddr < 0x80000000)Log("PGD = %x",PGD_addr);
    word_t PPN0 = (vaddr >> 22);
    word_t PPN1 = ((vaddr >> 12) & 0x3ff); 
    //if(vaddr < 0x80000000)printf("PPN0 = %x,PPN1 = %x",PPN0,PPN1);
    word_t PTE_addr = paddr_read((PGD_addr | (PPN0 << 2) ),4);
    //if(vaddr < 0x80000000)Log("PTE = %x",PTE_addr);
    word_t paddr_high = paddr_read((PTE_addr | (PPN1 << 2) ),4);
    word_t paddr = ((paddr_high >> 12) << 12) | (vaddr & PAGE_MASK);
    //if(vaddr < 0x80000000)Log("paddr = %x",paddr);
    return paddr;
  }
  if(ret == LA_MMU_FAIL){
    Log("PC = %x,vaddr = %x",cpu.pc,vaddr);
    assert(0);
  }
  return MEM_RET_FAIL;
}
