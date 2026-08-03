all:

	nasm -f bin src/boot.s -o build/boot.bin
	i686-elf-gcc -ffreestanding -c src/kernel.c -o build/kernel.o
	i686-elf-ld -o build/kernel.bin -Ttext 0x10000 build/kernel.o --oformat binary
	copy /b build\boot.bin + build\kernel.bin bin\FREAKOS.img

run: all
	qemu-system-x86_64 -drive format=raw,file=bin\FREAKOS.img