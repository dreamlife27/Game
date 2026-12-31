#!/bin/sh
set -eu
cd "$(dirname "$0")"
if [ "$(uname -m)" != "x86_64" ]; then
  echo 'Hazır oyun dosyası 64 bit Intel veya AMD işlemci gerektiriyor.' >&2
  exit 1
fi
if [ ! -f ./data/mesh20.bin ] || [ ! -f ./data/bake20.rgb ] || [ ! -f ./data/pbr19.rgb ] || [ ! -f ./data/pbr19-nr.rgb ] || [ ! -f ./data/tempera.rgb ] || [ ! -f ./data/sokak.rgb ] || [ ! -f ./data/kam.rgb ] || [ ! -f ./data/life.rgb ] || [ ! -f ./data/skyline.rgb ] || [ ! -f ./data/mantle.rgb ] || [ ! -f ./data/brush.rgb ] || [ ! -f ./data/terrain.kd ] || [ ! -f ./data/faces.rgb ] || [ ! -f ./data/details.rgb ] || [ ! -f ./data/type.kd ] || [ ! -f ./shaders/scene.frag ]; then
  echo 'Arşivi klasörleriyle birlikte tamamen çıkart ve yeniden dene.' >&2
  exit 1
fi
sh ./derle.sh --if-needed
if [ ! -x ./Veraxis ]; then chmod u+x ./Veraxis; fi
if command -v ldd >/dev/null 2>&1; then
  missing=$(LC_ALL=C ldd ./Veraxis 2>&1 | grep 'not found' || true)
  if [ -n "$missing" ]; then
    printf '%s\n' "$missing" >&2
    echo 'Eksik çalışma kitaplıkları için Zorin OS terminalinde şu komutu kullanabilirsin.' >&2
    echo 'sudo apt install libsdl2-2.0-0 libgl1 zlib1g' >&2
    exit 1
  fi
fi
use_nvidia=1
for arg in "$@"; do
  if [ "$arg" = "--intel" ]; then use_nvidia=0; fi
done
if [ "$use_nvidia" -eq 1 ] && [ -z "${__NV_PRIME_RENDER_OFFLOAD:-}" ] && command -v nvidia-smi >/dev/null 2>&1; then
  if nvidia-smi -L >/dev/null 2>&1; then
    export __NV_PRIME_RENDER_OFFLOAD=1
    export __GLX_VENDOR_LIBRARY_NAME=nvidia
    export __VK_LAYER_NV_optimus=NVIDIA_only
    echo 'NVIDIA GPU algılandı: yüksek performanslı PRIME offload etkin (--intel ile kapatılabilir).'
  fi
fi
exec ./Veraxis "$@"
