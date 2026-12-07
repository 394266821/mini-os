#include "../include/stdarg.h"
#include "../include/linux/kernel.h"
#include "../include/string.h"

#define is_digit(c) ((c) >= '0' && (c) <= '9')

static int skip_atoi(const char **s){
    int i = 0;
    while(is_digit(**s))
        i = i * 10 + *((*s)++) - '0';
    return i;
}

#define ZEROPAD 1
#define SIGN 2
#define PLUS 4
#define SPACE 8
#define LEFT 16
#define SPECIAL 32
#define SMALL 64

// 32 位下的除法:x86 的 div 只能"除以内存操作数或立即数",不能除以寄存器,
// 而 div $4 是 x86-64 的写法(64 位立即数),32 位汇编不过。
// 这里直接用 C 的 % 和 /,编译器会把它们合并成一条 div 指令。
#define do_div(n, base)({ \
int __res = (n) % (base); \
(n) = (n) / (base); \
__res; })

// num 用 unsigned long:%x/%X/%u/%o 传进来的值最高位可能是 1,
// 如果用 int 接,num 就是负数,num % base 也是负数,
// digits[负数] 会读到字符串前面的内存,打印出空格/乱码。
// 只有 %d/%i 才按有符号数处理(靠 SIGN 标志区分)。
static char* number(char* str, unsigned long num, int base, int size, int precision, int type){
    char c, sign, tmp[36];
    const char* digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i;
    if (type&SMALL) digits="0123456789abcdefghijklmnopqrstuvwxyz";
    if (type&LEFT) type &= ~ZEROPAD;
    if (base<2 || base>36)
        return 0;
    c = (type & ZEROPAD) ? '0': ' ';
    if (type&SIGN && (long)num < 0){
        sign = '-';
        num = -(long)num;      // 取绝对值(转回无符号后就是正数)
    } else{
        sign=(type&PLUS) ? '+':((type&SPACE) ? ' ': 0);
    }
    if (sign) size--;

    if (type&SPECIAL){
        if(base == 16){
            *str++ = '0';
            *str++ = (type&SMALL) ? 'x' : 'X';
        }else if(base == 8){
            *str++ = '0';
        }
    }

    i = 0;
    if(num == 0){
        tmp[i++] = '0';
    }else{
        while(num != 0){
            tmp[i++] = digits[num % base];   // num 是无符号,下标必在 [0, base)
            num /= base;
        }
    }

    if(i > precision) precision = i;
    size -= i;
    if(size < 0) size = 0;

    // 宽度不够时补齐:c 为 '0'(ZEROPAD)或 ' ';LEFT 留到最后补在右边
    if(!(type&LEFT)){
        while(size--) *str++ = c;
    }
    if(sign) *str++ = sign;
    while(i < precision) *str++ = '0';
    while(i-- > 0) *str++ = tmp[i];
    // 右边补空格
    if(type&LEFT){
        while(size--) *str++ = c;
    }

    return str;
}

int vsprintf(char *buf, const char *fmt, va_list args){
    int len;
    int i;
    char* str;
    char* s;
    int* ip;

    int flags;
    int field_width;
    int precision;
    int qualifier;

    for (str=buf ; *fmt ; ++fmt){
        if(*fmt != '%'){
            *str++ = *fmt;
            continue;
        }

        flags = 0;
        repeat:
        ++fmt;
        switch(*fmt){
            case '-': flags |= LEFT; goto repeat;
            case '+': flags |= PLUS; goto repeat;
            case ' ': flags |= SPACE; goto repeat;
            case '#': flags |= SPECIAL; goto repeat;
            case '0': flags |= ZEROPAD; goto repeat;
        }

        field_width = -1;
        if(is_digit(*fmt)){
            field_width = skip_atoi(&fmt);
        } else if(*fmt == '*'){
            field_width = va_arg(args, int);
            if(field_width < 0){
                field_width = -field_width;
                flags |= LEFT;
            }
        }

        precision = -1;
        if(*fmt == '.'){
            ++fmt;
            if(is_digit(*fmt)){
                precision = skip_atoi(&fmt);
            } else if(*fmt == '*'){
                precision = va_arg(args, int);
            }
            if(precision < 0){
                precision = 0;
            }
        }

        qualifier = -1;
        if(*fmt == 'h' || *fmt == 'l' || *fmt == 'L'){
            qualifier = *fmt;
            ++fmt;
        }

        switch(*fmt){
            case 'c':
                if(!(flags & LEFT)){
                    while(--field_width > 0)
                        *str++ = ' ';
                }
                *str++ = (unsigned char)va_arg(args, int);
                if(flags & LEFT){
                    while(--field_width > 0)
                        *str++ = ' ';
                }
                break;
            case 's':
                s = va_arg(args, char*);
                len = strlen(s);
                if(precision < 0){
                    precision = len;
                } else if(len > precision){
                    len = precision;
                }

                if(!(flags & LEFT)){
                    while(len < field_width--)
                        *str++ = ' ';
                }
                for (i = 0; i < len; ++i){
                    *str++ = *s++;
                }
                if(flags & LEFT){
                    while(len < field_width--)
                        *str++ = ' ';
                }
                break;
            case 'o':
                str = number(str, (unsigned long)va_arg(args, unsigned int), 8, field_width, precision, flags);
                break;
            case 'p':
                if (field_width == -1){
                    field_width = 8;
                    flags |= ZEROPAD;
                }
                str = number(str, (unsigned long) va_arg(args, void*), 16, field_width, precision, flags);
                break;

            case 'x':
                flags |= SMALL;
            case 'X':
                str = number(str, (unsigned long)va_arg(args, unsigned int), 16, field_width, precision, flags);
                break;

            case 'd':
            case 'i':
                flags |= SIGN;
                // %d 要按有符号数取:先取 int 再符号扩展,否则 -16 会被当成正的 4294967280
                str = number(str, (unsigned long)(long)va_arg(args, int), 10, field_width, precision, flags);
                break;
            case 'u':
                str = number(str, (unsigned long)va_arg(args, unsigned int), 10, field_width, precision, flags);
                break;
            
            case 'n':
                ip = va_arg(args, int*);
                *ip = (str - buf);
                break;
            
            default:
                if(*fmt != '%'){
                    *str++ = '%';
                }
                if(*fmt){
                    *str++ = *fmt;
                }else {
                    --fmt;
                }
                break;
                
        }
    }
    *str = '\0';
    return str - buf;
}
