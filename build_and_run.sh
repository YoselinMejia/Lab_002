#!/bin/bash
set -e # Esto hace que el script se detenga si hay un error

echo "Cleaning up..."
rm -f *.o *.elf

echo "Assembling root.s..."
arm-none-eabi-gcc -c -mcpu=arm926ej-s -g root.s -o root.o

echo "Compiling layers..."
arm-none-eabi-gcc -c -mcpu=arm926ej-s -g os.c -o os.o
arm-none-eabi-gcc -c -mcpu=arm926ej-s -g string.c -o string.o
arm-none-eabi-gcc -c -mcpu=arm926ej-s -g stdio.c -o stdio.o
arm-none-eabi-gcc -c -mcpu=arm926ej-s -g main.c -o main.o

echo "Linking object files..."
LIBGCC=$(arm-none-eabi-gcc -print-libgcc-file-name) #libreria matemática
arm-none-eabi-ld -T linker.ld root.o os.o string.o stdio.o main.o "$LIBGCC" -o calculator.elf

echo "Starting QEMU..."
qemu-system-arm -M versatilepb -m 128M -nographic -kernel calculator.elf