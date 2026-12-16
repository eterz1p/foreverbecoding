
; example.asm
section .data

section .text
global _start

_start:
    push 3            ; push base
    push 2            ; push exponent
    call power        ; call power function
    add esp, 8        ; clean up arguments from stack
    pop ebx           ; pop first answer into EBX (saved earlier)
    add ebx, eax      ; add returned value (in EAX) to EBX
    mov eax, 1        ; syscall number for exit
    int 0x80          ; make kernel syscall

;--------------------------------------------------
; Function: power
; Computes base^exponent (exponent >= 1)
; Inputs:
;   [EBP+8]  → base
;   [EBP+12] → exponent
; Output:
;   EAX → result
; Registers used:
;   EBX → base
;   ECX → exponent
;   EAX → temporary storage
; Stack:
;   [EBP-4] → current result
;--------------------------------------------------
power:
    push ebp           ; save old base pointer
    mov ebp, esp       ; set new base pointer
    sub esp, 4         ; allocate local storage

    mov ebx, [ebp+8]   ; load base
    mov ecx, [ebp+12]  ; load exponent
    mov [ebp-4], ebx   ; initialize result = base

power_loop_start:
    cmp ecx, 1         ; if exponent == 1, done
    je power_end
    mov eax, [ebp-4]   ; load current result
    imul eax, ebx      ; multiply result * base (signed multiply)
    mov [ebp-4], eax   ; store updated result
    dec ecx            ; decrement exponent
    jmp power_loop_start

power_end:
    mov eax, [ebp-4]   ; move result to EAX (return value)
    mov esp, ebp       ; restore ESP
    pop ebp            ; restore EBP
    ret
     

