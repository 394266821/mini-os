#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"
#include "../mm/memory.c"
#include "../mm/malloc.c"
#include "../include/idt.h"
#include "../include/time.h"

void kernel64_main(){
    console_init();
    idt_init();
    phy_memory_init();
    time_init();
    while(true){
        asm volatile("sti;");
        asm volatile("hlt;");
    };

}
