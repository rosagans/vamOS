#ifndef HARWARE_H
#define HARDWARE_H

#include "kernel.h"

void init_pic8259(bool aeoi);
void pic8259_enable_device(u8 new_io, interrupt_handler_t handler);
void send_eoi(u8 io);
void pic8259_disable_device(u8 new_io);



#endif