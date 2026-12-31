#!/bin/sh
# Exercise the launcher without recompiling the whole game on each branch.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
root="$tmp/Game main"
mkdir -p "$root/src" "$tmp/bin"
cp baslat.sh demo.sh derle.sh "$root/"
ln -s "$PWD/data" "$PWD/shaders" "$root/"
touch "$root/src/main.cpp" "$root/src/game.hpp"
cat >"$tmp/bin/g++" <<'COMPILER'
#!/bin/sh
set -eu
while [ "$1" != -o ]; do shift; done
echo build >> count
[ ! -f fail ] || exit 1
printf '%s\n' '#!/bin/sh' 'printf "%s\\n" "$@"' > "$2"
chmod +x "$2"
COMPILER
chmod +x "$tmp/bin/g++"
export PATH="$tmp/bin:$PATH"
cd "$tmp"
test "$(sh "$root/baslat.sh" --hafif 'iki kelime')" = "$(printf '%s\n' --hafif 'iki kelime')"
test "$(sh "$root/demo.sh" --sessiz)" = "$(printf '%s\n' --demo58 --sessiz)"
test "$(wc -l < "$root/count")" -eq 1
echo change > "$root/src/game.hpp"
touch -t 200001010000 "$root/src/game.hpp"
sh "$root/baslat.sh"
test "$(wc -l < "$root/count")" -eq 2
touch "$root/fail"
echo change > "$root/src/main.cpp"
if sh "$root/baslat.sh" 2>"$tmp/error"; then exit 1; fi
grep -q 'Derleme başarısız' "$tmp/error"
test -x "$root/Veraxis"
rm "$root/fail"
sh "$root/baslat.sh"
test "$(wc -l < "$root/count")" -eq 4
echo 'PASS baslat.sh'
