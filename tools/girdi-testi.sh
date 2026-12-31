#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT
g++ -Isrc -O0 -std=c++17 tools/girdi-testi.cpp -o "$temp/test" -l:libSDL2-2.0.so.0 -l:libGL.so.1 -lz -lm
export XDG_DATA_HOME="$temp/save" SDL_AUDIODRIVER=dummy
"$temp/test"
