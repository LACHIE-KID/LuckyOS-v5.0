#!/bin/bash

echo "[1/5] Assembling boot.asm..."
nasm -f elf32 boot.asm -o boot.o
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

echo "[2/5] Compiling Kernel & C files..."
gcc -m32 -c kernel.c -o kernel.o -std=c99 -ffreestanding -O2 -Wall -Wextra
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

gcc -m32 -c objc_runtime.c -o objc_runtime.o -std=c99 -ffreestanding -O2 -Wall -Wextra
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

gcc -m32 -c os.c -o os.o -std=c99 -ffreestanding -O2 -Wall -Wextra
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

echo "[3/5] Compiling Objective-C file time.m..."
gcc -m32 -x objective-c -c time.m -o time.o -std=gnu99 -ffreestanding -fgnu-runtime -fno-nil-receivers -Wno-objc-root-class -O2 -Wall -Wextra
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

echo "[4/5] Linking kernel.bin..."
ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o os.o time.o objc_runtime.o
if [ $? -ne 0 ]; then
    echo "stop compile error"
    exit 1
fi

echo "[5/5] Launching Lucky OS 5..."
qemu-system-i386 -kernel kernel.bin -drive file=os.bin,format=raw,index=0,media=disk


clear