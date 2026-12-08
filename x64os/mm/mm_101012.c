#include "../include/mm.h"
#include "../include/string.h"
#include "../include/linux/kernel.h"

#define PAGE_SIZE (1024 * 4)

void virtual_memory_init(){
    int*pdt = (int*)get_free_page();
    memset(pdt, 0, PAGE_SIZE);
    for(int i=0; i<4;i++){
        int ptt = (int)get_free_page();
        int pde = 0b111 | ptt;
        pdt[i] = pde;
        int* ptt_arr = (int*)ptt;
        
        for(int j=0;j<0x400;j++){
            int* item = &ptt_arr[j];
            int virtual_addr = j * 0x1000;
            virtual_addr = virtual_addr + i * 0x400 * 0x1000;
            *item = 0b111 | virtual_addr;
        }
        
    }
    set_cr3((u64)pdt);
    enable_page();
}