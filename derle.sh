#!/bin/sh
set -eu
cd "$(dirname "$0")"
export LC_ALL=C

if [ ! -f src/main.cpp ]; then
  echo 'Kaynak kodu bulunamadı. ZIP dosyasını tamamen çıkart.' >&2
  exit 1
fi

# Compare contents so extracting an older ZIP cannot leave a stale executable.
stamp=build/Veraxis.sources
sources=$(sha256sum derle.sh src/*.cpp src/*.hpp)
if [ "${1:-}" = --if-needed ] && [ -s ./Veraxis ] && [ -f "$stamp" ] &&
   [ "$(cat "$stamp")" = "$sources" ]; then
  exit 0
fi

install_hint='sudo apt install build-essential libsdl2-2.0-0 libgl1 zlib1g-dev'
if ! command -v g++ >/dev/null 2>&1; then
  printf '%s\n' 'g++ bulunamadı. Zorin OS / Ubuntu için gereken paketleri kurup tekrar başlat.' "$install_hint" >&2
  exit 1
fi

echo 'VERAXIS derleniyor. Bu işlem birkaç dakika sürebilir...' >&2
mkdir -p build
work=$(mktemp -d build/derle.XXXXXX)
trap 'rm -rf "$work"' EXIT
trap 'exit 1' HUP INT TERM
if ! g++ -O2 -std=c++17 -fno-exceptions -fno-rtti -fno-math-errno -Wall -o "$work/Veraxis" src/main.cpp -Wl,--as-needed -l:libSDL2-2.0.so.0 -l:libGL.so.1 -lz -lm 2>"$work/derle.log"; then
  mv "$work/derle.log" build/derle.log
  tail -n 15 build/derle.log >&2
  printf '%s\n' 'Derleme başarısız. Ayrıntılar build/derle.log dosyasında.' 'Zorin OS / Ubuntu için gereken paketler' "$install_hint" >&2
  exit 1
fi
printf '%s\n' "$sources" > "$work/sources"
mv "$work/derle.log" build/derle.log
mv "$work/Veraxis" ./Veraxis
mv "$work/sources" "$stamp"
echo 'Derleme tamamlandı.' >&2
