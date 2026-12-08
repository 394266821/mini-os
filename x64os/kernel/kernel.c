#include "../include/linux/kernel.h"

inline u64 get_cr3(){
    u64 i;
    asm volatile("mov %0, cr3;":"=a"(i));
    return i;
}

inline void set_cr3(u64 v){
    asm volatile("mov cr3, rax;"::"a"(v));
}

inline void enable_page(){
    asm volatile("mov rax, cr0; bts rax, 31; mov cr0, rax;");
}