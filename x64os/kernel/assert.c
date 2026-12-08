#include "../include/assert.h"
#include "../include/linux/kernel.h"      

__attribute__((noreturn))
void panic_assert(const char* file, int line, const char* expr){
    printk("Assertion failed: %s\n\tat %s:%d\n", expr, file, line);
    asm volatile("cli");
    for(;;)
        asm volatile("hlt");
}
