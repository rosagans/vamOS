#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include "kernel.h"


#pragma pack(push, 1)

typedef struct {
    u16     offset_15_00        : 16;
    u16     segment_selector    : 16;
    u8      reserved            :  5;
    u8      zero3b              :  3;
    u8      type                :  3;
    u8      D                   :  1;
    u8      zero1b              :  1;
    u8      DPL                 :  2;
    u8      P                   :  1;
    u16     offset_31_16        : 16;
} interrupt_descriptor;

typedef struct {
    u32     edi;
    u32     esi;
    u32     ebp;
    u32     esp;
    u32     ebx;
    u32     edx;
    u32     ecx;
    u32     eax;

    u32     gs;
    u32     fs;
    u32     es;
    u32     ds;

    u32     vector;

    u32     error_code;
    u32     eip;
    u32     cs;
    // u8     eflags[32];

    u32     CF              : 1;
    u32     reserved1       : 1;
    u32     PF              : 1;
    u32     reserved2       : 1;
    u32     AF              : 1;
    u32     reserved3       : 1;
    u32     ZF              : 1;
    u32     SF              : 1;
    u32     TF              : 1;
    u32     IF              : 1;
    u32     DF              : 1;
    u32     OF              : 1;
    u32     IOPL            : 2;
    u32     rest_flags      : 18;

    // Optimal part: exists only when collected from user to kernel
    u32     user_esp;
    u16     user_ss;
    u16     padding;

} context;

typedef struct {
    u8      raw_data[15];
} tramplin;

typedef struct {
    u16     limit;
    u32     addr;
} idtr_reg;

#pragma pack(pop)

typedef void (*interrupt_handler_t)(context* ctx);

void universal_handler(context* ctx);
void init_interrupts(u8 GATE_TYPE, u8 special_vector);
void set_interrupt_handler(u8 vector, interrupt_handler_t handler);


#endif