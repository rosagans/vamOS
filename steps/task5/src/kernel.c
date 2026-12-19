#include "kernel.h"
#include <stddef.h>
#include "assert.h"
#include "print.h"
#include "interrupts.h"
#include <stdbool.h>
#include "hardareIo.h"

#define GATE_TYPE_32_BIT_TRAP   0b111
#define GATE_TYPE_32_BIT_INT    0b110
#define SYSTEM_TIMER            0
#define KEYBOARD                1
#define KEYBOARD_PORT          0x60


extern void done();
extern void cli();
extern void sti();
extern u8 inb(u8 port);
extern void outb(u8 port, u8 byte);

int global = 0;

static void delay() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 50000; j++) {
      outb(0x80, 0x80);
    }
    printf("%d ", i);
  }
  printf("\n");
}


static void inc_global_handler(context* ctx) {
    printf("%d ", global++);
    if (global <= 500) {
        send_eoi(SYSTEM_TIMER);
        // sti();
    }
    // send_eoi(SYSTEM_TIMER);
    // done();

    // pic8259_disable_device(SYSTEM_TIMER);
    // delay();
    // sti();
    // delay();
}

static void keyboard_output_handler(context* ctx) {
    u8 scannedChar = inb(KEYBOARD_PORT);
    printf("%x ", scannedChar);
    // send_eoi(KEYBOARD);
    // sti();
    // done();
}

static void null_global_handler(context* ctx) {
    global = 0;
}





void kernel_entry() {
    assert(sizeof(interrupt_descriptor) == 8)

    init_printer();
    init_interrupts(GATE_TYPE_32_BIT_INT);
    init_pic8259(true);
    pic8259_enable_device(SYSTEM_TIMER, inc_global_handler);
    // pic8259_enable_device(SYSTEM_TIMER, inc_global_handler);
    
    
    sti();
    // while (true) {
    //     printf("%d ", global++);
    // }
    done();
}