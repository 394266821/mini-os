#include "../include/stdarg.h"
#include "../include/linux/kernel.h"
#include "../include/linux/tty.h"

char printk_buff[1024] = {0};

// 64 位下 printk 用 C 写:GCC 的 va_start 会按 SysV ABI 自动建好
// 寄存器保存区(6 个通用寄存器)+ 栈溢出区指针,前 6 个和第 7 个以后的参数都能正确取到。
// 之前用汇编 trampoline 压栈再把栈顶当 va_list,只能顺序读一整块连续内存,
// 中间隔着返回地址,参数会整体错位一格。
int printk(const char* fmt, ...){
    va_list args;
    int i;

    va_start(args, fmt);
    i = vsprintf(printk_buff, fmt, args);
    va_end(args);

    console_write(printk_buff, i);
    return i;
}
