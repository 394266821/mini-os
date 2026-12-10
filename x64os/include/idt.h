#ifndef TB_X64OS_INCLUDE_IDT_H
#define TB_X64OS_INCLUDE_IDT_H
#include "linux/types.h"

typedef struct _idtr_data_t{
    ushort limit;
    int64 base;
}__attribute__((packed)) idtr_data_t;

typedef struct _idt_item_t{
    short offset0;
    short selector;
    char ist;
    char type:4;
    char segment:1;
    char dpl:2;
    char present:1;
    short offset1;
    int offset2;
    int reserved;
}__attribute__((packed)) idt_item_t;

void idt_init();
void install_idt_item(int index, int64 handler, short selector, char ist, char dpl);

#endif