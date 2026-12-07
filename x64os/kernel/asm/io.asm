; 64 位(SysV AMD64 ABI)版本:
;   第 1 个整型参数在 rdi,第 2 个在 rsi
;   不能沿用 32 版的 [ebp+8] —— 64 位序言 push rbp; mov rbp,rsp 之后,
;   [rbp+8] 是【返回地址】,[rbp+16] 才是第 1 个参数。
[BITS 64]
[SECTION .text]

global in_byte
in_byte:
    xor eax, eax
    mov edx, edi            ; port
    in  al, dx
    ret

global in_word
in_word:
    xor eax, eax
    mov edx, edi            ; port
    in  ax, dx
    ret

global out_byte
out_byte:
    mov edx, edi            ; port
    mov eax, esi            ; value
    out dx, al
    ret

global out_word
out_word:
    mov edx, edi            ; port
    mov eax, esi            ; value
    out dx, ax
    ret
