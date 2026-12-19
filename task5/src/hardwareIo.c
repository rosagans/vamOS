#include "kernel.h"
#include "interrupts.h"
#include "assert.h"
#include "stdbool.h"

#define PIC1_COMMAND            0x20
#define PIC1_DATA               0x21
#define PIC2_COMMAND            0xA0
#define PIC2_DATA               0xA1
#define ICW1_SOLO               0b00000010          // выставляем бит не каскада
#define ICW1_INIT               0b00010000          // начинаем настройку 8259
#define ICW1_ICW4               0b00000001          // выставляем бит, что планируется ICW4
#define PIC1_ICW2               0x20                // Начальный вектор для PIC1
#define PIC2_ICW2               0x28                // Начальный вектор для PIC2
#define PIC1_ICW3               0b00000100          // slave подключен под индексом 2
#define PIC2_ICW3               0x02                // slave подключен под индексом 2
#define ICW4_INIT               0x1                 // fully nested mode и не AEOI
#define ICW4_ENABLE_AEOI        0x2                 // включает AEOI


extern void outb(u8 port, u8 byte);
extern void io_wait();
extern u8 inb(u8 port);
extern void* get_idtr();


void init_pic8259(bool aeoi) {
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    outb(PIC1_DATA, PIC1_ICW2);
    io_wait();
    outb(PIC2_DATA, PIC2_ICW2);
    io_wait();
    outb(PIC1_DATA, PIC1_ICW3);
    io_wait();
    outb(PIC2_DATA, PIC2_ICW3);
    io_wait();
    if (aeoi) {
        outb(PIC1_DATA, ICW4_INIT | ICW4_ENABLE_AEOI);
        io_wait();
        outb(PIC2_DATA, ICW4_INIT | ICW4_ENABLE_AEOI);
    } else {
        outb(PIC1_DATA, ICW4_INIT);
        io_wait();
        outb(PIC2_DATA, ICW4_INIT);
    }
    io_wait();
    outb(PIC1_DATA, 0xff);                                     // игнорируем запросы от всех прерываний
    io_wait();
    outb(PIC2_DATA, 0xff);                                     // игнорируем запросы от всех прерываний
    io_wait();
}


void pic8259_enable_device(u8 new_io, interrupt_handler_t handler) {
    assert(new_io <= 15)
    if (new_io <= 7) {
        u8 current_mask = inb(PIC1_DATA);
        outb(PIC1_DATA, current_mask & ~(1 << new_io));
    } else {
        u8 current_mask = inb(PIC2_DATA);
        outb(PIC2_DATA, current_mask & ~(1 << (new_io - 8)));
    }

    if (handler == NULL) {
        return;
    }
    set_interrupt_handler(0x20 + new_io, handler);
    io_wait();
}

void pic8259_disable_device(u8 new_io) {
    assert(new_io <= 15)
    if (new_io <= 7) {
        u8 current_mask = inb(PIC1_DATA);
        outb(PIC1_DATA, current_mask | (1 << new_io));
    } else {
        u8 current_mask = inb(PIC2_DATA);
        outb(PIC2_DATA, current_mask | (1 << (new_io - 8)));
    }
    io_wait();
}


void send_eoi(u8 io) {
    assert(io <= 15)
    if (io > 7) {
        outb(PIC2_COMMAND, 0x20);
    }
    outb(PIC1_COMMAND, 0x20);
    io_wait();
    
}

