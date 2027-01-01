#!/bin/sh
# ju -- 2026 -- handbuecher.sh
# Die Vorlage und ihre Schriften bleiben im separaten Git-Repository.
set -eu
cd "$(dirname "$0")/.."
vorlage=${1:-}
stand=76b3b0f4e9e640ac621415a0bb27445c3e53dea5
if [ -z "$vorlage" ] || ! git -C "$vorlage" cat-file -e "$stand:latex/Makefile" 2>/dev/null; then
  echo "Vorlage unger-robotics/schreiben_md_pdf mit Stand $stand erforderlich." >&2
  echo "Aufruf: make handbuecher SCHREIBEN_MD_PDF=/pfad/zu/schreiben_md_pdf" >&2
  exit 1
fi

# Nur die festgelegte Fassung aus Git lesen, auch bei lokalen Vorlagenänderungen.
arbeit=$(mktemp -d "${TMPDIR:-/tmp}/c-algorithmen.XXXXXXXX")
trap 'rm -rf "$arbeit"' EXIT
git -C "$vorlage" archive --output="$arbeit/vorlage.tar" "$stand" Makefile latex/
tar -xf "$arbeit/vorlage.tar" -C "$arbeit"
mkdir -p "$arbeit/docs/bilder"
cp docs/bilder/player-bubblesort.png docs/bilder/player-can01.png docs/bilder/player-amr.png "$arbeit/docs/bilder/"

# LuaLaTeX schreibt bei eingebetteten Grafiken einen zweiten Eintrag /Group. qpdf warnt
# davor mit Exitcode 3. Nur diese Warnung ist zugelassen, jede andere bricht ab.
pdf_pruefen() {
  status=0
  meldung=$(LC_ALL=C qpdf --check "$1" 2>&1) || status=$?
  if [ "$status" -eq 0 ]; then return 0; fi
  if [ "$status" -eq 3 ] && ! printf '%s\n' "$meldung" | grep '^WARNING:' |
     grep -Fvq 'dictionary has duplicated key /Group;'; then return 0; fi
  printf '%s\n' "$meldung" >&2
  return 1
}

for name in Anwenderdoku Entwicklerdoku; do
  # GitHub zeigt normales Markdown. Nur die Satzkopie erhält LaTeX-Befehle.
  sed -E '
    /^```/,/^```/b
    /`/b
    s/^<!-- Seitenwechsel -->$/\\clearpage/
    s/([0-9]+) mm([^[:alpha:]]|$)/\\qty{\1}{\\milli\\metre}\2/g
    s/([0-9]+) ms([^[:alpha:]]|$)/\\qty{\1}{\\milli\\second}\2/g
  ' "docs/$name.md" > "$arbeit/docs/$name.md"
  make -s -C "$arbeit" "docs/$name.pdf"
  pdf="$arbeit/docs/$name.pdf"
  pdf_pruefen "$pdf"
  qpdf --no-warn --warning-exit-0 --json=2 --json-key=qpdf "$pdf" > "$arbeit/links.json"
  python3 "$arbeit/latex/linkziele.py" < "$arbeit/links.json"
done

mkdir -p output/pdf
cp "$arbeit/docs/Anwenderdoku.pdf" "$arbeit/docs/Entwicklerdoku.pdf" output/pdf/
echo "Beide geprüften Handbücher liegen in output/pdf/."
