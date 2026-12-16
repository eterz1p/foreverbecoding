;nasm example.asm
;
; edi - Holds the index of the data item being examined
; ebx - Largest data item found
; eax - Current data item
;
section .data
data_items:
    dd 3, 67, 34, 222, 45, 75, 54, 34, 44, 33, 22, 11, 66, 0
section .text
global _start
_start:
    mov edi, 0
    mov eax, [data_items + edi*4]
    mov ebx, eax
start_loop:
    cmp eax, 0
    je  loop_exit
    inc edi
    mov eax, [data_items + edi*4]
    cmp eax, ebx
    jle start_loop
    mov ebx, eax
    jmp start_loop
loop_exit:
    mov eax, 60
    mov edi, ebx
    syscall   
    
