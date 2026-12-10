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
; 0位时钟 1位键盘 2位接连INT 3位串行口2 4位串行口1 5位并行口2 6位软盘 7位并行口1
.enable_8259a_main:
    mov al, 11111011b
    out 21h, al

; 屏蔽从芯片所有中断响应
; 0位实时钟 1位INT0AH 2、3、7位保留 4位 PS2鼠标 5位协处理器 6位硬盘 
.disable_8259a_slave:
    mov al, 11111101b
    out 0a1h, al

.enable_rtc:
    ; RTC寄存器B
    mov al, 0x0b
    ; 阻断NMI
    or al, 0x80
    out 0x70, al

    ; 设置寄存器B，禁止周期性中断，开放更新结束后中断，BCD码，24小时制
    ; 7:SET（更新周期禁止） 
    ; 6:PIE（周期性中断允许）
    ; 5:AIE（闹钟中断允许） 
    ; 4:UIE（更新周期结束中断允许） 
    ; 3:SQWE（方波输出允许） 
    ; 2:DM（数据模式） 
    ; 1:HF（时间格式） 
    ; 0:DSLSWS（老软件的夏令营支持）
    mov al, 0x52
    out 0x71, al

    ; 通过读，清零寄存器C，防止相关位被置位，导致对应的中断不再发生（非必须，稳妥写法）
    mov al, 0x0c
    out 0x70, al
    in al, 0x71

    ; 读8259从片的IMR寄存器，清除bit 0
    in al, 0xa1
    and al, 0xfe
    out 0xa1, al

.end_kernel64_main:
    call kernel64_main
    jmp $