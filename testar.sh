#!/bin/sh
# Compila o nucleo no PC/Linux, roda a ROM de teste e confere o resultado.
set -e
cd "$(dirname "$0")"
mkdir -p build
${CXX:-g++} -std=c++98 -O2 -Wall -o build/gbatest platform/host/main.cpp core/*.cpp
OUT=$(build/gbatest roms/gbatest.gba 200 build/tela.ppm 17)
echo "$OUT"
echo "$OUT" | grep -q "resultado=0x600D0000" || { echo "FALHOU: autotestes"; exit 1; }
echo "$OUT" | grep -q "x=232" || { echo "FALHOU: controle"; exit 1; }
echo "$OUT" | grep -q "naozero=0 " && { echo "FALHOU: audio"; exit 1; }
echo "TUDO OK"
