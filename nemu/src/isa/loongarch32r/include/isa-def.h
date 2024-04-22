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

#ifndef __ISA_LOONGARCH32R_H__
#define __ISA_LOONGARCH32R_H__

#include <common.h>

enum{
  CSR_CRMD = 0x0,
  CSR_PRMD = 0x1,
  CSR_ESTAT = 0x5,
  CSR_ERA = 0x6,
  CSR_EENTRY = 0xc,
  CSR_SAVE0 = 0x30,
  CSR_SAVE1,CSR_SAVE2,CSR_SAVE3,
};

typedef struct{
  word_t CRMD,PRMD,ESTAT,ERA,EENTRY,SAVE0,SAVE1,SAVE2,SAVE3;                         
} CSR;

typedef struct {
  word_t gpr[32];
  CSR csr;
  vaddr_t pc;
} loongarch32r_CPU_state;

// decode
typedef struct {
  union {
    uint32_t val;
  } inst;
} loongarch32r_ISADecodeInfo;

#define isa_mmu_check(vaddr, len, type) (MMU_DIRECT)

#endif
