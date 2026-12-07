%include "common.ziya"
[ORG 0x500]  

[SECTION .data]
KERNEL_ADDR equ 0x1200

ARDS_BUFFER equ 0x7e02
ARDS_TIMES dd 0
ARDS_TIMES_BUFFER equ 0x7e00
CHECK_BUFFER_OFFSET dd 0

[SECTION .gdt]
SEG_BASE equ 0
SEG_LIMIT equ 0xfffff

CODE_SELECTOR equ (1 << 3)
DATA_SELECTOR equ (2 << 3)

gdt_base:
    dd 0, 0

gdt_code:
    dw SEG_LIMIT & 0xffff
    dw SEG_BASE & 0xffff
    db SEG_BASE >> 16 & 0xff
    db 0b1_00_1_1000
    db 0b0_1_00_0000 | (SEG_LIMIT >> 16 & 0xf)
    db SEG_BASE >> 24 & 0xf

gdt_data:
    dw SEG_LIMIT & 0xffff
    dw SEG_BASE & 0xffff
    db SEG_BASE >> 16 & 0xff
    db 0b1_00_1_0010
    db 0b1_1_00_0000 | (SEG_LIMIT >> 16 & 0xf)
    db SEG_BASE >> 24 & 0xf

gdt_ptr:
    dw $ - gdt_base
    dd gdt_base

[SECTION .text]
[BITS 16]
global setup_start
setup_start:
    mov ax, 0
    mov ss, ax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov si, ax

    mov si, prepare_enter_protected_mode_msg
    call print

memory_check:
    xor ebx, ebx
    mov di, ARDS_BUFFER

.mm_loop:
    mov eax, 0xe820
    mov ecx, 20
    mov edx, 0x534D4150
    int 0x15

    jc .memory_check_error
    cmp eax, 0x534D4150
    jne .memory_sign_error
    add di, cx
    inc dword [ARDS_TIMES]

    cmp ebx, 0
    jne .mm_loop

    mov ax, [ARDS_TIMES]
    mov [ARDS_TIMES_BUFFER], ax
    mov [CHECK_BUFFER_OFFSET], di
    jmp .memory_check_success

.memory_sign_error:
    mov si, memory_sign_error_msg
    call print
    jmp $

.memory_check_success:
    mov si, memory_check_success_msg
    call print
    jmp enter_protected_mode

.memory_check_error:
    mov si, memory_check_error_msg
    call print
    jmp $

enter_protected_mode:
    cli
    
    lgdt [gdt_ptr]

    in al, 92h
    or al, 00000010b
    out 92h, al

    mov eax, cr0
    or eax, 1
    mov cr0, eax


    jmp CODE_SELECTOR:protected_mode

print:
    mov ah, 0x0e
    mov bh, 0
    mov bl, 0x01

.loop:
    mov al, [si]
    cmp al, 0
    jz .done
    int 0x10

    inc si
    jmp .loop

.done:
    ret

[BITS 32]
protected_mode:
    mov ax, DATA_SELECTOR
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov esp, 0x9fbff

    mov edi, KERNEL_ADDR
    mov ecx, 3
    mov bl, 30
     
    call read_hd

.load_x64_kernel:
    xor esi, esi
.loop_load_x64_kernel:
    mov eax, 0x20000
    mul esi
    lea edi, [X64_KERNEL_ADDR_BASE + eax]

    mov eax, 256
    mul esi
    lea ecx, [eax + X64_KERNEL_SECTOR_START]

    mov bl, 0

    push esi
    call read_hd
    pop esi
    inc esi
    cmp esi, X64_KERNEL_CONTAIN_SECTORS
    jne .loop_load_x64_kernel

    jmp CODE_SELECTOR:KERNEL_ADDR


read_hd:
    mov dx, 0x1f2
    mov al, bl
    out dx, al

    inc dx
    mov al, cl
    out dx, al

    inc dx
    mov al, ch
    out dx, al

    inc dx 
    shr ecx, 16
    mov al, cl
    out dx, al

    inc dx
    mov al, ch
    or al, 0b1110_0000
    and al, 0b1110_1111
    out dx, al

    inc dx
    mov al, 0x20
    out dx, al

.read_check:
    mov dx, 0x1f7
    in al, dx
    and al, 0b1000_1000
    cmp al, 0b0000_1000
    jnz .read_check    
    mov ecx, 256
     
.read_data:
    mov dx, 0x1f0
    in ax, dx
    mov [edi], ax
    add edi, 2
    loop .read_data
    dec bl
    jnz .read_check
    ret

prepare_enter_protected_mode_msg: 
    db 'Enter Protected Mode...', 10, 13, 0

memory_check_success_msg: 
    db 'Memory Check Success...', 10, 13, 0

memory_check_error_msg: 
    db 'Memory Check Error...', 10, 13, 0

memory_sign_error_msg: 
    db 'Memory Signature Error...', 10, 13, 0