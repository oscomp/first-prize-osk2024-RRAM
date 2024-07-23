#include <proc.h>
#include <elf.h>
#include <memory.h>
#include <fs.h>

#ifdef __LP64__
# define Elf_Ehdr Elf64_Ehdr
# define Elf_Phdr Elf64_Phdr
#else
# define Elf_Ehdr Elf32_Ehdr
# define Elf_Phdr Elf32_Phdr
#endif

size_t ramdisk_read(void *buf, size_t offset, size_t len);

static uintptr_t loader(PCB *pcb, const char *filename) {
  //TODO();
  int fd = fs_open(filename,0,0);
  Elf_Ehdr elf_head;
  fs_read(fd,&elf_head,sizeof(Elf_Ehdr));
  //ramdisk_read(&elf_head,0,sizeof(Elf_Ehdr));
  assert(*(uint32_t *)elf_head.e_ident == 0x464c457f);
  Elf_Phdr elf_Phdr[elf_head.e_phnum];
  fs_lseek(fd,elf_head.e_phoff,0);
  fs_read(fd,elf_Phdr,sizeof(Elf_Phdr)*elf_head.e_phnum);
  //ramdisk_read(&elf_Phdr,elf_head.e_phoff,sizeof(Elf_Phdr)*elf_head.e_phnum);
  for(int i = 0;i<elf_head.e_phnum;i++){
    Elf_Phdr *now_P = elf_Phdr + i;
    if(now_P->p_type == PT_LOAD)
    {
      void *now_addr = (void *)(now_P->p_vaddr);
      uint32_t now_offset = now_P-> p_offset;
      uint32_t now_mem_size = now_P->p_memsz;
      uint32_t now_file_size = now_P->p_filesz;
#ifdef HAS_VME
      uint16_t Page_number = now_mem_size/PGSIZE;
      uintptr_t P = (uintptr_t)now_addr - ((uintptr_t)now_addr & 0xfffff000);
      if(now_mem_size % PGSIZE != 0){
        if(P == 0)Page_number++;
        else{
          Page_number = (now_mem_size + P)/PGSIZE;
          if((now_mem_size + P)%PGSIZE != 0 )
          Page_number++;
        }
      }
      void *ptr = new_page(Page_number) - PGSIZE * Page_number;
      memset(ptr,0,PGSIZE * Page_number);
      now_addr = (void *)((uintptr_t)now_addr & 0xfffff000);
      Log("ptr = %p now addr = %p p = %d now_mem_size = %d",ptr,now_addr,P,now_mem_size);
      for(int i = 0;i<Page_number;i++){
        map(&pcb->as,now_addr + i * PGSIZE,ptr + i * PGSIZE,7);
        if((uintptr_t)(now_addr + (i+1) * PGSIZE) > pcb->max_brk)pcb->max_brk = (uintptr_t)(now_addr + (i+1) * PGSIZE);
      }
#endif
      //printf("here\n");
      fs_lseek(fd,now_offset,0);
      //fs_read(fd,now_addr,now_mem_size);
#ifdef HAS_VME
      fs_read(fd,ptr + P,now_mem_size);
      //ramdisk_read(now_addr,now_offset,now_mem_size);
      memset(ptr + P + now_file_size,0,now_mem_size - now_file_size);
#else
      fs_read(fd,now_addr,now_mem_size);
      //ramdisk_read(now_addr,now_offset,now_mem_size);
      memset(now_addr + now_file_size,0,now_mem_size - now_file_size);
#endif
    }
  }
  return elf_head.e_entry;
}

void naive_uload(PCB *pcb, const char *filename) {
  uintptr_t entry = loader(pcb, filename);
  Context *cp = ucontext(&pcb->as,(Area){pcb->stack,pcb->stack+STACK_SIZE},(void *)entry);
  pcb->cp = cp;
  Log("Jump to entry = %p", entry);
  //((void(*)())entry) ();
}

