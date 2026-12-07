#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"
#include "../mm/memory.c"

void kernel64_main(void){
    console_init();
    
    print_check_memory_info();

    while(true){
        asm volatile("hlt;");
    };
}