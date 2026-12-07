#ifndef ZIYA_OSKERNEL_TECH_STDARG_H
#define ZIYA_OSKERNEL_TECH_STDARG_H

// 64 位是 SysV AMD64 ABI:varargs 的参数分两处 ——
//   前 6 个整型参数在 rdi/rsi/rdx/rcx/r8/r9,第 7 个起在栈上,
//   两块之间还隔着返回地址。
// 所以 va_list 是个结构体(寄存器保存区 reg_save_area + 栈溢出区 overflow_arg_area),
// 手写的 char* 只能顺序读一整块连续内存,必然错位。
// 直接用 GCC 内置的 va_list,让编译器按 ABI 建好寄存器保存区。
typedef __builtin_va_list va_list;
#define va_start(p, count) __builtin_va_start(p, count)
#define va_arg(p, t)       __builtin_va_arg(p, t)
#define va_end(p)          __builtin_va_end(p)

#endif
