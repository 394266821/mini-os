#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"
#include "../mm/memory.c"

void kernel64_main(void){
    console_init();
    
    phy_memory_init();
    
    print_check_memory_info();
    
    int *p = (int*)get_free_page();
    printk("%x\n", p);
    p = get_free_page();
    printk("%x\n", p);
    free_page((void*)p);
    p = get_free_page();
    printk("%x\n", p);

    while(true){
        asm volatile("hlt;");
    };
}