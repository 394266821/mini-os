#include "../include/linux/tty.h"
#include "../include/linux/kernel.h"
#include "../include/asm/io.h"

void kernel_main(void){
    console_init();
    char* s = "ziya";
    printk("name: %s\n", s);
    ushort pos = 150;
    uchar cursor_position_high = pos >> 8;
    uchar cursor_position_low = pos & 0xff;
    out_byte(0x3D4, 0xE);
    out_byte(0x3D5, cursor_position_high);
    out_byte(0x3D4, 0xF);
    out_byte(0x3D5, cursor_position_low);
    
    while(true);
}