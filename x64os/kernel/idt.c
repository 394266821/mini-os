#include "../include/idt.h"
#include "../include/linux/kernel.h"

static idt_item_t idt_table[256] = {0};
static idtr_data_t idtr_data;
extern void clock_handler_entry();
extern void keymap_handler_entry();
extern void rtc_handler_entry();

void general_interrupt_handler(){
    printk("error\n");
    while(true);
}

void clock_interrupt_handler(){
    printk("Clock!\n");
}

void idt_init(){
    int64 handler = (int64)general_interrupt_handler;
    for(int i=0; i < 256; i++){
        install_idt_item(i, handler, 0x18, 0, 0);
    }
    install_idt_item(0x20, (int64)clock_handler_entry, 0x18, 0, 0);
    install_idt_item(0x21, (int64)keymap_handler_entry, 0x18, 0, 0);
    install_idt_item(0x28, (int64)rtc_handler_entry, 0x18, 0, 0);
    idtr_data.limit = sizeof(idt_table) - 1;
    idtr_data.base = (int64)&idt_table;
    asm volatile("lidt idtr_data;");
}

void install_idt_item(int index, int64 handler, short selector, char ist, char dpl){
    idt_item_t* item = &idt_table[index];
    item->dpl = dpl;
    item->offset0 = handler & 0xffff;
    item->offset1 = handler >> 16 & 0xffff;
    item->offset2 = handler >> 32 & 0xffffffff;
    item->selector = selector;   
    item->ist = ist;
    item->type = 0b1110;
    item->segment = 0;
    item->present = 1;
    
}