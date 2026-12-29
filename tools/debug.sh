#!/bin/sh
# ju -- 2026 -- debug.sh
# Auto-Debug: baut EIN Programm mit Debug-Symbolen (.dSYM, echte Datei:Zeile-
# Backtraces auf macOS) und laesst es nicht-interaktiv unter lldb laufen. Auf
# macOS linkt clang die DWARF-Infos nicht ins Executable, sondern hinterlegt
# eine Debug-Map auf die .o-Dateien — der Einschritt-Build loescht die aber
# sofort. Darum hier .o behalten + dsymutil, sonst gaebe es keine Zeilennummern.
# Laeuft das Programm sauber durch -> normale Ausgabe; stuerzt es ab (Segfault/
# Assert) -> automatischer vollstaendiger Backtrace, dann Ende.
#   sh tools/debug.sh <pfad-ohne-endung> [programm-argumente...]
set -eu
cd "$(dirname "$0")/.."

NAME="${1:?Aufruf: make debug NAME=<pfad> [ARGS=...]}"
shift  # Rest = Argumente fuer das Programm (z. B. --trace /tmp/t.json)

OUT="build/dbg/$NAME"
make BUILD=build/dbg "$OUT"
dsymutil "$OUT"                # self-contained .dSYM mit Datei:Zeile-Infos

# Nicht-interaktiv: run; bei Absturz -> Backtrace + quit, sonst laeuft es durch.
exec lldb --batch \
  -o run \
  -k 'thread backtrace all' \
  -k 'quit' \
  -- "./$OUT" "$@"
