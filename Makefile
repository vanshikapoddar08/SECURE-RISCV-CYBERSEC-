CC=riscv64-unknown-elf-gcc

CFLAGS=-march=rv32im -mabi=ilp32 -nostdlib -ffreestanding

all: nodeA.elf nodeB.elf

nodeA.elf:
	$(CC) $(CFLAGS) \
	startup.s \
	uart.c \
	packet.c \
	nodeA/main.c \
	-T linker.ld \
	-o nodeA.elf

nodeB.elf:
	$(CC) $(CFLAGS) \
	startup.s \
	uart.c \
	packet.c \
	nodeB/main.c \
	-T linker.ld \
	-o nodeB.elf

clean:
	rm -f *.elf