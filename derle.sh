#!/bin/sh
set -eu
cd "$(dirname "$0")"
g++ -O2 -std=c++17 -fno-exceptions -fno-rtti -fno-math-errno -Wall -o Veraxis src/main.cpp -Wl,--as-needed -l:libSDL2-2.0.so.0 -l:libGL.so.1 -lz -lm
