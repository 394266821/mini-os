#include "../include/linux/tty.h"
#include "../include/linux/kernel.h"
#include "linux/gdt.h"
#include "../include/asm/io.h"
#include "../include/string.h"

#define FOUR_LEVEL_HEAD_TABLE_ADDR 0x8000
#define FIRST_PDRT_ADDR 0x9000
#define FIRST_PDT_ADDR 0xa000

#define MAP_2M_PAGES 16

extern void x64_cpu_check();

static void prepare_4level_page_table(){
    int* four_level_head_table_addr = (int*)FOUR_LEVEL_HEAD_TABLE_ADDR;
    memset(four_level_head_table_addr, 0, 4096);

    *four_level_head_table_addr = FIRST_PDRT_ADDR | 3;
    *(four_level_head_table_addr + 1) = 0;

    int* pdpt_addr = (int*)FIRST_PDRT_ADDR;

    memset(pdpt_addr, 0, 4096);

    *pdpt_addr = FIRST_PDT_ADDR | 3;
    *(pdpt_addr + 1) = 0;

    int* pdt_addr = (int*)FIRST_PDT_ADDR;
    memset(pdt_addr, 0, 4096);
    for (int i=0; i < MAP_2M_PAGES; i++){
        *pdt_addr++ = i * 0x200000 | 0x83;
        *pdt_addr++ = 0;
    }
    asm volatile("mov cr3, ebx"::"b"(four_level_head_table_addr));
}

static void enter_x64(){
    prepare_4level_page_table();                                      // 设置分页
    asm volatile("mov eax, cr4; bts eax, 5; mov cr4, eax;");          // 开启CR4.PAE
    asm volatile("mov ecx, 0x0c0000080; rdmsr; bts eax, 8; wrmsr;");  // 开启IA32_EFER.LME
    asm volatile("mov eax, cr0; or eax, 0x80000000; mov cr0, eax;");  // 开启CR0.PG
    install_x64_descriptor();
    asm volatile("push 0x18; push 0x100000; retf;");
}

void kernel_main(void){
    console_init();
    
    x64_cpu_check();
    enter_x64();

    while(true);
}