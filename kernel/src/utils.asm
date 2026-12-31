[BITS 32]


[GLOBAL print_interrupt]
print_interrupt:
    mov eax, dword[esp + 4]
    int 0x30
    ret


[GLOBAL to_userspace]
to_userspace:

    mov ax, 0b00100011          ; USER_DATA_SEGMENT, RPL = 11
    mov ds, ax
    mov es, ax
    mov gs, ax
    mov fs, ax

    add esp, 4
    iret

[GLOBAL get_esp]
get_esp:
    mov eax, esp
    add eax, 4                  ; want correct esp without return address
    ret


[GLOBAL done]
done:
    jmp done

[GLOBAL cli]
cli:
    cli
    ret


[GLOBAL sti]
sti:
    sti
    ret