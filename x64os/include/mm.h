#ifndef TB_X64OS_INCLUDE_CC_H
#define TB_X64OS_INCLUDE_CC_H

#include "linux/types.h"

typedef struct{
    unsigned int base_addr_low;
    unsigned int base_addr_high;
    unsigned int length_low;
    unsigned int length_high;
    unsigned int type;
}check_memory_item_t;

typedef struct{
    unsigned short times;
    check_memory_item_t* data;
}check_memory_info_t;

#endif