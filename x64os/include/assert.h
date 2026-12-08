#ifndef TB_X64OS_INCLUDE_ASSERT_H
#define TB_X64OS_INCLUDE_ASSERT_H

void panic_assert(const char* file, int line, const char* expr);
#define assert(expr) ((expr) ? (void)0 : panic_assert(__FILE__, __LINE__, #expr))

#endif