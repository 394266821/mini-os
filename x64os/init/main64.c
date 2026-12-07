#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"

void kernel64_main(void){
    console_init();
    printk("Enter Long Mode...%d,%d,%d,%d,%d,%d,%d",1,2,3,4,5,6,7);
    while(1);
}