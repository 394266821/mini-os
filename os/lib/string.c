#include "../include/string.h"

void* memcpy(void* dest, const void* src, unsigned int n){
    char* d = (char*)dest;
    const char* s = (const char*)src;

    while (n--) *d++ = *s++;
    return dest;
}

// 字符串长度:返回结尾 '\0' 之前的字符个数
size_t strlen(const char* s){
    const char* p = s;

    while (*p) p++;
    return p - s;
}

void* memset(void* dest, const char c, unsigned int n){
    char* d = (char*) dest;
    while(n--)*d++ = c;
    return dest;
}
