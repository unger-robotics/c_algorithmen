#!/bin/sh
# ju -- 2026 -- check-memory.sh
# Gleiche Quellen und Abhängigkeiten wie im normalen Build. make test prüft
# auch die interaktiven Beispiele mit festen Eingaben und Zeitgrenze.
set -eu
cd "$(dirname "$0")/.."
export UBSAN_OPTIONS=print_stacktrace=1
case "$(uname -s)" in
  Linux) export ASAN_OPTIONS=detect_leaks=1 ;;
  *)     export ASAN_OPTIONS=detect_leaks=0 ;;
esac
out=build/san
make BUILD="$out" SAN="-fsanitize=address,undefined -fno-sanitize-recover=all" all test
find src \( -name '*.c' -o -name '*.cpp' \) > "$out/programmquellen"
while IFS= read -r quelle; do
  name=${quelle#src/}
  bin="$out/${name%.*}"
  echo "run: $quelle"
  "$bin" </dev/null >/dev/null
  if grep -q 'trace_begin(' "$quelle"; then
    "$bin" --trace "$out/demo.json" </dev/null >/dev/null
  fi
done < "$out/programmquellen"
echo "Speicher-Check bestanden."
