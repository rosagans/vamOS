set pagination off
set disassembly-flavor intel

symbol-file .tmp/os.elf
set architecture i386
target remote 127.0.0.1:1234

break kernel_entry
continue
layout src