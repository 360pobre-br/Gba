#!/bin/sh
# Compila a ROM de teste. Precisa de clang, lld e llvm-objcopy.
set -e
cd "$(dirname "$0")"
FLAGS="--target=armv4t-none-eabi -mcpu=arm7tdmi"
clang $FLAGS -c crt0.s -o crt0.o
clang $FLAGS -mthumb -ffreestanding -fno-builtin -O1 -c main.c -o main.o
ld.lld -T gba.ld crt0.o main.o -o test.elf
mkdir -p ../roms
llvm-objcopy -O binary test.elf ../roms/gbatest.gba
python3 -I - <<'PY'
p = "../roms/gbatest.gba"
d = bytearray(open(p, "rb").read())
d[0xBD] = (-(sum(d[0xA0:0xBD]) + 0x19)) & 255
open(p, "wb").write(d)
PY
rm -f crt0.o main.o test.elf
echo "ok: roms/gbatest.gba"
