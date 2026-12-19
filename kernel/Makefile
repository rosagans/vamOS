# =============================================================================
# Variables

# Build tools
KERNEL_SIZE = 16384
NASM = nasm -f elf32 -dN=$(KERNEL_SIZE)
# Для отладки через gdb можно добавить: -g -F dwarf
CFLAGS = -g -std=c99 -m32 -O2 -ffreestanding -no-pie -fno-pie -mno-sse -fno-stack-protector -DKERNEL_SIZE=$(KERNEL_SIZE) -DDEBUG

C_SOURCES = $(wildcard src/*.c)
C_OBJECTS = $(patsubst src/%.c, .tmp/%.c.o, $(C_SOURCES))

ASM_SOURCES = $(filter-out src/boot.asm, $(wildcard src/*.asm))
ASM_OBJECTS = $(patsubst src/%.asm, .tmp/%.asm.o, $(ASM_SOURCES))

# Итоговый список объектников для линковщика (boot.o идет первым!)
OBJECTS = .tmp/boot.asm.o $(ASM_OBJECTS) $(C_OBJECTS)


# =============================================================================
# Tasks

all: clean build test

.tmp/os.bin: $(OBJECTS)
	ld $(OBJECTS) -T link.ld -m elf_i386 -o .tmp/os.elf
	objcopy -I elf32-i386 -O binary .tmp/os.elf .tmp/os.bin

# Общее правило для всех ASM-файлов (boot.asm, interrupts.asm, utils.asm и т.д.)
.tmp/%.asm.o: src/%.asm
	$(NASM) $< -o $@

.tmp/%.c.o: src/%.c
	gcc $(CFLAGS) -c $< -o $@

boot.img: .tmp/os.bin
	dd if=/dev/zero of=boot.img bs=1024 count=1440
	dd if=.tmp/os.bin of=boot.img conv=notrunc

build: boot.img

clean:
	rm -f *.img
	rm -rf .tmp
	mkdir -p .tmp

test: build
	qemu-system-i386 -cpu pentium2 -m 1g -fda boot.img -monitor stdio -device VGA

debug: clean build
	qemu-system-i386 -cpu pentium2 -m 1g -fda boot.img -s -S -d int -D qemu.log -no-reboot &
	gdb -x .gdbinit

.PHONY: all build clean test debug