#ifndef ZIYA_OSKERNEL_TECH_STRING_H
#define ZIYA_OSKERNEL_TECH_STRING_H

#include "linux/types.h"

void* memcpy(void* dest, const void* src, unsigned int n);
size_t strlen(const char* s);
void* memset(void* dest, const char c, unsigned int n);

#endif
