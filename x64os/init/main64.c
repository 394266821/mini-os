#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"
#include "../mm/memory.c"
#include "../mm/malloc.c"

void kernel64_main(){
    console_init();
    phy_memory_init();
    void *p = kmalloc(1);
    printk("0x%p\n",p);
    kfree_s(p,1);
    p = kmalloc(1);
    printk("0x%p\n",p);
    while(true){
        asm volatile("hlt;");
    };

}
