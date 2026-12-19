[BITS 32]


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