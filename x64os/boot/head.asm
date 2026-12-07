[SECTION .text]
[BITS 64]

extern kernel64_main

global _start
_start:
    call kernel64_main
    jmp $
