#!/bin/sh
# MinGW-w64 ile derleme (Linux veya MSYS2)
set -e
CC=x86_64-w64-mingw32-gcc
RC=x86_64-w64-mingw32-windres
mkdir -p dist
$RC src/oyunmodu.rc -O coff -o dist/om.o
$CC -Os -s -static -mwindows -D__USE_MINGW_ANSI_STDIO=1 src/oyunmodu.c dist/om.o -o dist/OyunModu.exe -lgdi32 -ldwmapi -lpowrprof -ladvapi32 -lmsimg32
$RC src/hizmetkapat.rc -O coff -o dist/hk.o
$CC -Os -s -static src/hizmetkapat.c dist/hk.o -o dist/HizmetKapat.exe -ladvapi32
rm dist/om.o dist/hk.o
