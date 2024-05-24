# RRAM-开发文档

## 队伍

RRAM 队

## 赛题

[Project 241: PA for LA](https://github.com/oscomp/proj241-la-pa)

南京大学 PA 实验的 LoongArch 支持。通过构建一个简单完整的计算机系统，来深入理解程序如何在计算机上运行。

## 相关资料

- [南京大学2023PA实验](https://nju-projectn.github.io/ics-pa-gitbook/ics2022/index.html)
- [龙芯LoongArch 基本介绍](https://soc.ustc.edu.cn/COD/lab1/asm/)
- [龙芯LoongArch LA32R 工具链](https://gitee.com/loongson-edu/la32r-toolchains)
- [龙芯LoongArch LA32R 指令集手册]()

## 系统框架设计

- nemu：底层虚拟机，实现架构支持
  - 支持 LoongArch LA32R 指令集
  - 支持 mips32 指令集
  - 支持 riscv32 指令集
- abstract-machine：裸机运行时环境（虚拟机），屏蔽底层虚拟机，向上提供基础硬件功能 API
  - TRM(Turing Machine) - 图灵机, 最简单的运行时环境, 为程序提供基本的计算能力
  - IOE(I/O Extension) - 输入输出扩展, 为程序提供输出输入的能力
  - CTE(Context Extension) - 上下文扩展, 为程序提供上下文管理的能力
  - VME(Virtual Memory Extension) - 虚存扩展, 为程序提供虚存管理的能力
- nanos-lite：简易操作系统
  - 支持内存管理、外设管理、文件管理、中断管理、程序加载、进程管理
- navy-apps：nanos 程序
  - libs：nanos 适配，将 NDL 转换为 SDL 提供给应用程序
  - apps：nanos应用，包括slides，仙剑奇侠传等

## 开发计划

### 开发目标

#### PA1

- [x] PA1.1
  - [x] 实现单步执行
  - [x] 打印程序状态
  - [x] 扫描内存
- [x] PA1.2
  - [x] 四则运算算数表达式求值
  - [x] 16进制数和寄存值支持求值
  - [x] 16进制数和寄存值支持求值
  - [x] 逻辑表达式支持求值
  - [x] 指针解引用支持求值
- [x] PA1.3
  - [x] 监视点添加，删除
  - [x] 监视点暂停
  - [x] 增加开关监视点功能提高NEMU性能

#### PA2

- [x] PA2.1 loongarch32r指令实现
  
  - [x] 算数指令、移位指令
  - [x] 立即数相关指令
  - [x] 内存操作指令
  - [x] 无条件、有条件跳转指令

- [x] PA2.2
  
  - [x] klib（模拟的glibc）实现
  - [x] 实现string.h中字符串的基本操作
  - [x] 实现stdio中的printf系列函数

- [ ] PA2.3
  
  - [ ] 基础设施：itrace
  - [ ] 基础设施：mtrace
  - [ ] 基础设施：ftrace
  - [x] 差分测试：difftest
  - [x] 串口输出：serial
  - [x] 时钟计时：RTC
  - [x] 键盘输入：KeyBoard
  - [x] 屏幕输出：VGA

#### PA3

- [x] PA3.1
  
  - [x] 添加系统寄存器
  - [x] 添加特权指令
  - [x] 异常的进入/恢复机制

- [x] PA3.2
  
  - [x] ELF 文件加载
  - [x] 添加自陷系统调用
  - [x] 添加程序退出系统调用
  - [x] 添加输出系统调用
  - [x] 添加堆管理系统调用

- [x] PA3.3
  
  - [x] 简单的文件系统
  - [x] 通过文件系统加载ELF
  - [x] 文件抽象：串口输出
  - [x] 文件抽象：时钟计时
  - [x] 文件抽象：键盘输出
  - [x] 文件抽象：屏幕输出

- [x] PA3.4
  
  - [x] 定点运算模拟浮点计算
  - [x] 将 NDL 库封装为 SDL
  - [x] 仙剑奇侠传移植

**以上为初赛提交前预计完成内容，初赛提交后继续完成PA4部分**

#### PA4

- [x] PA4.1
- [ ] PA4.2
- [ ] PA4.3

#### 实机移植

- [ ] todo ...

按周计算

4.12~4.19 队员各自进行PA1、2开发

4.19~4.26 迁移到GitLab仓库，迁移到团队云服务器，共享账号开发

4.27~5.3  继续开发

5.3~5.10  PA3基本完成，实现XXX功能目标，初赛计划基本满足，团队成员进入备考

5.10~5.17 备考

5.17~5.24 阶段性考试结束，进行PA4开发，准备提交初赛

## 比赛进展

- 4.28  完成PA3
- 4.22  完成 PA2
- 4.14  完成 PA2.2
- 4.9    完成 PA2.1
- 3.24  完成 PA1
- 3.10  完成开发环境配置

## 系统测试情况

```
[           max] PASS
[     recursion] PASS
[         movsx] PASS
[         crc32] PASS
[   shuixianhua] PASS
[         prime] PASS
[           sum] PASS
[        string] PASS
[  sub-longlong] PASS
[     hello-str] PASS
[  add-longlong] PASS
[    matrix-mul] PASS
[           add] PASS
[      mersenne] PASS
[        pascal] PASS
[   bubble-sort] PASS
[   select-sort] PASS
[        wanshu] PASS
[           bit] PASS
[      goldbach] PASS
[         shift] PASS
[       unalign] PASS
[  mul-longlong] PASS
[          min3] PASS
[       if-else] PASS
[        switch] PASS
[         dummy] PASS
[         mov-c] PASS
[     leap-year] PASS
[           div] PASS
[ to-lower-case] PASS
[           fib] PASS
[          fact] PASS
[    load-store] PASS
[    quick-sort] PASS
```

- [x] NEMU：虚拟机启动
- [x] 指令集：指令集运行测试
- [x] ALU：运算器测试
- [x] AM：基础外设测试

## 遇到的主要问题和解决方法

见[开发日志]()

## 分工和协作

| 成员  | 分工            | 联系方式                   |
| --- | ------------- | ---------------------- |
| 任潇  | 环境迁移和维护、文档撰写  | u202112004@hust.edu.cn |
| 张飞扬 | PA3 开发        | u202112014@hust.edu.cn |
| 阮泽同 | PA3开发，环境迁移和维护 | u202111009@hust.edu.cn |

## 仓库目录和文件描述

```
to be down...
```

## 比赛收获

```
to be down...
```
