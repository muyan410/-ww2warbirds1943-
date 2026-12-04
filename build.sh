#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

echo "[0a/3] Building ww2net.dll ..."
gcc -O2 -shared -o ww2net.dll ww2net.c -lws2_32

echo "[0b/3] Building ww2gfx.dll ..."
gcc -O2 -shared -o ww2gfx.dll ww2gfx.c -lopengl32 -lgdi32 -luser32

echo "[1/3] Syntax check..."
gcc -fsyntax-only ww2.c -finput-charset=UTF-8

echo "[2/3] Resources..."
mkdir -p build
windres app.rc -O coff -o build/app.res

echo "[3/3] Building ww2.exe ..."
gcc ww2.c build/app.res -O2 \
  -finput-charset=UTF-8 -fexec-charset=UTF-8 \
  -o ww2.exe -Wl,--stack,16777216 \
  -lglfw3 -lglew32 -lopengl32 -lws2_32 -lgdi32 -luser32 \
  -lkernel32 -lwinmm -limm32 -static-libgcc

echo "Build OK."
