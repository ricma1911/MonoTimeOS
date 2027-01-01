CC = gcc
CFLAGS = -std=c2x -Wall -Werror -Wextra -I. -ffreestanding -nostdlib -nostartfiles 

iso: copy_grub_cfg
	grub-mkrescue -o monotimeos.iso isodir

copy_grub_cfg: copy_elf 
	cp -r bootloader/grub isodir/boot/

copy_elf: mkdir_boot
	cp -r kernel.elf isodir/boot/

mkdir_boot: mkdir 
	mkdir -p isodir/boot

mkdir: kernel.elf 
	mkdir -p isodir

kernel.elf: main.o boot.o vga.o idt_combined.o io.o serial.o apic.o apic_as.o paging.o paging_as.o gdt.o gdt_as.o ioapic.o
	$(CC) $(CFLAGS) -Wl,--build-id=none -no-pie -T linker.ld $^ -o kernel.elf

main.o: kernel/main.c
	$(CC) $(CFLAGS) -fno-pie -c $< -o main.o

apic.o: arch/x86_64/apic/apic.c 
	$(CC) $(CFLAGS) -c $< -o apic.o

apic_as.o: arch/x86_64/apic/apic.S
	$(CC) $(CFLAGS) -c $< -o apic_as.o

ioapic.o: arch/x86_64/ioapic/ioapic.c arch/x86_64/ioapic/ioapic.h
	$(CC) $(CFLAGS) -c $< -o ioapic.o

paging.o: arch/x86_64/paging/paging.c 
	$(CC) $(CFLAGS) -c $< -o paging.o

paging_as.o: arch/x86_64/paging/paging.S 
	$(CC) $(CFLAGS) -c $< -o paging_as.o

io.o: kernel/io.c
	$(CC) $(CFLAGS) -c $< -o io.o

vga.o: drivers/video/vga.c
	$(CC) $(CFLAGS) -c $< -o vga.o

serial.o: drivers/serial/serial.c
	$(CC) $(CFLAGS) -c $< -o serial.o

gdt_as.o: arch/x86_64/gdt/gdt.S
	$(CC) $(CFLAGS) -c $< -o gdt_as.o

gdt.o: arch/x86_64/gdt/gdt.c
	$(CC) $(CFLAGS) -c $< -o gdt.o

idt_combined.o: idt.o idt_load.o interrupt_handlers.o idt_test.o
	$(CC) $(CFLAGS) -Wl,-r -no-pie $^ -o idt_combined.o

idt_test.o: arch/x86_64/idt/tests/idt_test.c 
	$(CC) $(CFLAGS) -c $< -o idt_test.o

interrupt_handlers.o: arch/x86_64/idt/interrupt_handlers.c 
	$(CC) $(CFLAGS) -c $< -o interrupt_handlers.o

idt_load.o: arch/x86_64/idt/idt.S
	$(CC) $(CFLAGS) -c $< -o idt_load.o

idt.o: arch/x86_64/idt/idt.c
	$(CC) $(CFLAGS) -c $< -o idt.o

boot.o: arch/x86_64/boot.S
	$(CC) $(CFLAGS) -fno-pie -c $^ -o boot.o

clean:
	rm -rf *.o *.elf *.log *.iso isodir