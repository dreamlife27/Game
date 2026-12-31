#!/bin/sh
set -eu
cd "$(dirname "$0")"
exec sh ./baslat.sh --demo58 "$@"
