[SECTION .data]
msg_1:
    db 'Start Detecting CPU...', 10, 13, 0

format_1:
    db 'CPU Max Function Number: 0x%08X', 10, 13, 0

PML5_check_msg_1: 
    db 'No Support PML5, continue..', 10, 13, 0

PML5_check_msg_2: 
    db 'Support PML5, continue..', 10, 13, 0

old_cpu_msg:
    db 'Old CPU, end..', 10, 13, 0

no_support_x64_msg:
    db 'No Support X64, end..', 10, 13, 0

support_x64_msg:
    db 'Support X64, end..', 10, 13, 0

cpu_info_title:
    db 'CPU Info: ', 0

cpu_info:
    times 48 db 0

cpu_info_end:
    db 10, 13, 0

vir_addr_size: dd 0
max_vir_add_size: dd 0
vir_addr_size_format: db 'Virtual Address Size: %d', 10, 13, 0
max_vir_addr_size_format: db 'Max Virtual Address Size: %d', 10, 13, 0

[SECTION .text]
[BITS 32]

extern printk

global x64_cpu_check
x64_cpu_check:
    push msg_1
    call printk
    add esp, 4

.cpu_check:
    mov eax, 0x80000000
    cpuid
    cmp eax, 0x80000000
    jb .old_cpu

    push eax
    push format_1
    call printk
    add esp, 8

    mov eax, 0x80000001
    cpuid
    bt edx, 29
    jnc .no_support_x64

    push support_x64_msg
    call printk
    add esp, 4

    mov eax, 0x80000002
    cpuid
    mov [cpu_info + 4 * 0], eax
    mov [cpu_info + 4 * 1], ebx
    mov [cpu_info + 4 * 2], ecx
    mov [cpu_info + 4 * 3], edx
    
    mov eax, 0x80000003
    cpuid
    mov [cpu_info + 4 * 4], eax
    mov [cpu_info + 4 * 5], ebx
    mov [cpu_info + 4 * 6], ecx
    mov [cpu_info + 4 * 7], edx

    mov eax, 0x80000004
    cpuid
    mov [cpu_info + 4 * 8], eax
    mov [cpu_info + 4 * 9], ebx
    mov [cpu_info + 4 * 10], ecx
    mov [cpu_info + 4 * 11], edx

    push cpu_info_title
    call printk
    add esp, 4

    push cpu_info
    call printk
    add esp, 4

    push cpu_info_end
    call printk
    add esp, 4

.return:
    ret

.no_support_x64:
    push no_support_x64_msg
    call printk
    add esp, 4
    jmp .end

.old_cpu:
    push old_cpu_msg
    call printk
    add esp, 4
    jmp .end

.end:
    jmp $