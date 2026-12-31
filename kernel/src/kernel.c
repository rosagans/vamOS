#include "kernel.h"
#include <stddef.h>
#include "assert.h"
#include "print.h"
#include "interrupts.h"
#include <stdbool.h>
#include "hardareIo.h"
#include "allocator_undead.h"
#include <stdint.h>

#define GATE_TYPE_32_BIT_TRAP   0b111
#define GATE_TYPE_32_BIT_INT    0b110
#define SYSTEM_TIMER            0
#define KEYBOARD                1
#define KEYBOARD_PORT           0x60
#define USER_CODE_SEGMENT       0b00011011      //  in order: index = 00011, Table Indicator = 0, CPL = 11
#define USER_DATA_SEGMENT       0b00100011      //  in order: index = 00100, Table Indicator = 0, CPL = 11
#define USER_STACK_SIZE         4 * 1024
#define SPECIAL_VECTOR          2000


extern void done();
extern void cli();
extern void sti();
extern u8 inb(u8 port);
extern void outb(u8 port, u8 byte);
extern void to_userspace(u32 eip, u32 user_cs, u32 eflags, u32 user_esp, u32 user_ss);
extern u32 get_esp();

int global = 0;

void null_global() {
    global = 0;
}

void testFunc2() {
    printf("HI!");
    done();
}

void testFunc3() {
    for (;;) {
        printf("%d ", global);
        global += 1;
    }
}

void testFunc4() {
    u32 esp = get_esp();
    printf("0x%x", esp);
    done();
}

void testFunc5() {
    // outb(0x80, 0x80);
    done();
}

void testFunc6() {
    testFunc3();
}

void testFunc8() {
    for (global = 1;;global++) {
        printf("%d ", global);
    }
}

extern char KernelCodeDesc[];
void testFunc9() {
    KernelCodeDesc[47] = 0;
}

extern void print_interrupt(u32 value);
void testFunc10() {
    for (;;) {
        print_interrupt(global);
        global += 1;
    }
}

void special_handler(context* ctx) {
    printf("%d ", ctx->eax);
}


// imitating return to userspace from kernel
void jump_to_userspace(void* eip) {
    u32 user_esp = (u32)((uintptr_t)malloc_undead(USER_STACK_SIZE, 16) + (USER_STACK_SIZE));
    u32 eflags = (1 << 9) | (1 << 1); // IF = 1, reserved=1, IOPL = 0
    to_userspace((u32)eip, USER_CODE_SEGMENT, eflags, user_esp - 4, USER_DATA_SEGMENT);
}

void kernel_entry() {
    assert(sizeof(interrupt_descriptor) == 8)

    init_printer();
    init_interrupts(GATE_TYPE_32_BIT_INT, SPECIAL_VECTOR);
    init_pic8259(true);

    set_interrupt_handler(SPECIAL_VECTOR, special_handler);

    // pic8259_enable_device(SYSTEM_TIMER, null_global);

    jump_to_userspace(testFunc5);
}