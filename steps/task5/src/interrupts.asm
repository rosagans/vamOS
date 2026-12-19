[BITS 32]

KERNEL_DATA_SEGMENT equ 0x10

[EXTERN universal_handler]
[GLOBAL collect_context]
collect_context:
    push ds
    push es
    push fs
    push gs
    pusha
    cld

    mov ax, KERNEL_DATA_SEGMENT
    mov ss, ax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebx, esp
    and esp, 0xFFFFFFF0
    sub esp, 12
    push ebx
    call universal_handler

    mov esp, ebx
    popa
    pop gs
    pop fs
    pop es
    pop ds
    add esp, 8  ; vector and error code 
    iret