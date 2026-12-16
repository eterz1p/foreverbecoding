;nasm example.asm
;
; edi - Holds the index of the data item being examined
; ebx - Lowest data item stored.
; eax - Current data item
;
section .data
data_items:
    dd 688, 67, 44, 7, 45, 75, 54, 2, 44, 33, 22, 11, 66, 999
section .text
global _start
_start:
    mov edi, 0
    mov eax, [data_items + edi*4]
    mov ebx, eax
start_loop:
    cmp eax, 999
    je  loop_exit
    inc edi
    mov eax, [data_items + edi*4]
    cmp eax, ebx ; eax = DEST, ebx = SRC | DEST - SRC | 64 | 3 
    jge start_loop
    mov ebx, eax
    jmp start_loop
loop_exit:
    mov eax, 60
    mov edi, ebx
    syscall   
 
