[SECTION .text]
[BITS 64]

extern kernel64_main

global _start
_start:

.init_8259a:
    ; 向主发送ICW1
    ; 00010001  0位代表要发送ICW4，1位代表级联，2位代表8字节中断向量，3位不知道，后四位为0001
    mov al, 11h
    out 20h, al

    ; 向从发送ICW1
    out 0a0h, al

    ; 向主片发送ICW2，代表主片从哪个中断索引开始， 这里是从0x20开始
    mov al, 20h
    out 21h, al

    ; 向从片发送ICW2，代表从片从0x28开始 
    mov al, 28h
    out 0a1h, al

    ; 向主片发送ICW3，主片级联位置是3，其它位为0，所以是0x04 IR3级联从片，0无从片
    ; 00000100 第三位
    mov al, 04h
    out 21h, al

    ; 向从片发送ICW3，从片的级联位置是2，这个只有低三位是有效的 0-7代表对应的引脚
    mov al, 02h
    out 0a1h, al
    
    ; 向主片发送ICW4
    mov al, 03h
    out 21h, al

    ; 向从片发送ICW4
    out 0a1h, al

; 屏蔽所有中断，只接受时钟中断
; 0位时钟 1位键盘
.enable_8259a_main:
    mov al, 11111101b
    out 21h, al

; 屏蔽从芯片所有中断响应
.disable_8259a_slave:
    mov al, 11111111b
    out 0a1h, al

.end_kernel64_main:
    call kernel64_main
    jmp $