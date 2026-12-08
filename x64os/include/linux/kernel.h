#ifndef ZIYA_OSKERNEL_TECH_KERNEL_H
#define ZIYA_OSKERNEL_TECH_KERNEL_H

#include "../stdarg.h"
#include "types.h"

// -nostdinc 环境下没有 stdbool.h,自己定义
#define true  1
#define false 0

int printk(const char* fmt, ...);
int vsprintf(char* buf, const char* fmt, va_list args);

u64 get_cr3();
void set_cr3(u64 v);
void enable_page();

#endif
