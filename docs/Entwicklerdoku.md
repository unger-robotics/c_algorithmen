---
titel: "C-Algorithmen entwickeln"
untertitel: "Entwicklerdokumentation für Fahrzeugtechnik und Robotik"
tags: [C17, C++17, JSON, Playwright, GitHub Pages]
---

# C-Algorithmen entwickeln

**KI:** OpenAI Codex (GPT-6) · **Version:** 2026-12-31

Jan Unger · Text, Abbildungen und Traces [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) · Code MIT

## Vom C-Programm zur Darstellung

Der Einstieg ist `make lernen` im Projektordner. Der Befehl baut und testet die Freigabelogik und die Routensuche. Danach laufen beide Demos. Für CAN-01 müssen 15 Fälle bestehen, für das Wegnetz alle 256 Sperrkombinationen.

1. **Berechnen.** Die Module in `lib/` entscheiden über Freigabe und Weg. Die Programme in `src/anwendungen/` liefern die Eingaben.
2. **Aufzeichnen.** Mit `--trace` schreibt das C-Programm den Anfangszustand und jeden Schritt als JSON. `web/traces/manifest.json` enthält die Auswahlliste.
3. **Anzeigen.** `web/js/player.js` wählt die Ansicht und spielt die Ereignisse ab. Vergleiche bei Abweichungen C-Ergebnis, JSON-Datei und zuletzt die Anzeige.

Als Bezug für die Übungen dient der Programmstand `16d91f2` (Unger 2026a).

<!-- Seitenwechsel -->

## Projekt einrichten

Für beide Fachanwendungen genügen GNU Make und ein C17-Compiler. Bei vorhandener Projektkopie genügt der letzte Befehl im Projektstamm.

```sh
git clone https://github.com/unger-robotics/c_algorithmen.git
cd c_algorithmen
make lernen
```

### Geprüfte Entwicklungsumgebung

Auf dem lokalen Prüfrechner waren am 29. Dezember 2026 folgende Versionen installiert.

| Arbeitsbereich | Verwendete Versionen |
| :--- | :--- |
| System und Versionsverwaltung | macOS 27.3.1 auf arm64, Git 2.54.0 |
| Übersetzen und Linken | GNU Make 3.81, Apple Clang 21.0.0, zusätzlich GCC 16.2.0, C17 und C++17 |
| Automatische Prüfungen | Python 3.9.6, Ruff 0.17.8, clang-tidy 23.1.8, Doxygen 1.18.0 |
| Browserprüfungen | Node.js 24.24.0, npm 11.21.3, ESLint 9.39.4, Playwright 1.61.0 |
| Handbücher | Pandoc 3.15, XeLaTeX aus TeX Live 2026, qpdf 12.4.4 |

### Was das Makefile findet

`make all` baut jede C- und C++-Quelle unter `src/` als eigenes Programm. Unter `build/` entstehen 18 Grundlagenprogramme, 26 klassische Algorithmen und zwei Anwendungen.

Trage C-Module aus `lib/` in `LIB_C` ein. Das Archiv `build/liblernen.a` liefert die benötigten Objekte für C-Programme und Tests. C++ wird separat gelinkt. Mit `-MMD -MP` schreibt der Compiler die Headerabhängigkeiten nach `build/obj/`.

> [!TIP] Alternative Compiler getrennt halten
>
> Nutze bei installiertem GCC 16 `make all test BUILD=build/gcc16 CC=gcc-16 CXX=g++-16`. Geänderte Compileroptionen allein erzwingen keinen Neubau.

<!-- Seitenwechsel -->

## Schnittstellen der Fachanwendungen

### CAN-01 prüft die erste zutreffende Bedingung

`can01_decide` in `lib/can01.c` übernimmt eine Momentaufnahme. Der Aufrufer liefert bereits dekodierte Daten und ein geprüftes Alter in Millisekunden. Das Ergebnis enthält den Befehl `command_percent` und die Ursache `reason`.

| Erste zutreffende Bedingung | Ergebnisgrund |
| :--- | :--- |
| Noch kein Empfang | `CAN01_NO_SAMPLE` |
| Messwert ungültig | `CAN01_INVALID_SAMPLE` |
| Alter mindestens 50 ms | `CAN01_STALE` |
| Abstand höchstens 200 mm | `CAN01_TOO_CLOSE` |
| Fahrwunsch über 100 % | `CAN01_INVALID_REQUEST` |
| Alle Prüfungen bestanden | `CAN01_ALLOWED` |

In den ersten fünf Fällen beträgt der Befehl 0 %. Bei Freigabe bleibt der Wunsch erhalten. Ein gültiger Wunsch von 0 % zeigt, warum der Test zusätzlich den Grund prüfen muss. `tests/unit/test_can01.c` enthält die Grenzpaare T03/Z01 und Z02/T06 sowie T08 mit 37 %. Die Übung enthält weder einen CAN-Treiber noch eine physische Motorsteuerung.

### AMR unterscheidet Kosten, Sperre und Fehler

`route_empty_graph` initialisiert die Kostenmatrix. `ROUTE_NO_EDGE` kennzeichnet einen fehlenden Gang. Gewicht 0 ist zulässig. Für einen ungerichteten Gang müssen beide Matrixeinträge übereinstimmen.

- `ROUTE_FOUND` erlaubt die Auswertung von Weg und Kosten. Bei Start gleich Ziel besteht der Weg aus einem Knoten und kostet 0.
- `ROUTE_UNREACHABLE` liefert einen leeren Weg. Zeichne für diesen Fall keinen Pfad.
- `ROUTE_INVALID` meldet ungültige Eingaben, etwa einen Knoten außerhalb der Matrix oder eine inkonsistente Schätzung.

Dijkstra wählt nach `g`, A* nach `g + h`. Für Ziel F gilt `h(F) = 0`. Entlang jeder Kante darf `h(u)` höchstens das Gewicht plus `h(v)` betragen. Der optionale `RouteObserver` meldet die Schritte an die Darstellung. Für reine Berechnungen reicht `NULL`.

<!-- Seitenwechsel -->

## Einen eigenen Trace erzeugen

**Übung.** Ermittle den kleinsten von fünf synthetischen Abstandswerten. Speichere den folgenden Quelltext nach `make lernen` als `build/minimum.c`. Der Versuch bleibt außerhalb der automatisch erfassten Programme.

```c
/* ju -- 2026 -- minimum.c */
#include "trace.h"
#include <stdio.h>

int main(int argc, char **argv) {
  const int distance_mm[] = {415, 201, 328, 199, 300};
  const int count = (int)(sizeof distance_mm / sizeof distance_mm[0]);
  int best = 0;

  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("minimum", "Kleinster Abstand in mm", "array");
  trace_init_array(distance_mm, count);
  for (int i = 1; i < count; ++i) {
    trace_compare(best, i);
    if (distance_mm[i] < distance_mm[best]) best = i;
  }
  trace_found(best);
  trace_done();
  printf("Minimum %d mm, Index %d\n", distance_mm[best], best);
  return trace_finish();
}
```

### Kompilieren und nachprüfen

```sh
cc -std=c17 -Wall -Wextra -Werror -Ilib build/minimum.c \
  build/liblernen.a -lm -o build/minimum
./build/minimum --trace build/minimum.json
python3 -m json.tool build/minimum.json
```

Die Ausgabe lautet `Minimum 199 mm, Index 3`. Die Datei enthält vier Vergleiche, ein `found` an Index 3 und genau ein abschließendes `done`. Öffne die Datei über **Trace laden…** im Player. Beim fünften Schritt muss der vierte Balken markiert sein. Die Indizes beginnen bei null.

`trace_init` liefert 0 bei normalem Terminalbetrieb, 1 bei aktiver Aufzeichnung und einen negativen Wert beim Öffnungsfehler. Der Rückgabewert von `trace_finish` macht auch spätere Schreibfehler am Prozessstatus erkennbar.

<!-- Seitenwechsel -->

## Eine Übung in die Sammlung aufnehmen

1. **Programm.** Lege die erprobte Quelle beispielsweise unter `src/algorithmen/suchen/minimum.c` ab. Der Dateiname ohne Endung muss für Traces im ganzen Projekt eindeutig sein. Verwende dieselbe Kennung in `trace_begin`.
2. **Tests.** Ergänze für wiederverwendbare Berechnungen einen C-Test unter `tests/unit/`. Entscheide ausdrücklich, welcher Index bei gleichen Minima erwartet wird. Im Beispiel bleibt wegen `<` der erste Treffer erhalten.
3. **Terminalausgabe.** Trage `algorithmen/suchen/minimum` in `tests/golden/PROGRAMS` ein. Vergleiche das Ergebnis fachlich, bevor du die erwartete Ausgabe in `tests/golden/algorithmen_suchen_minimum.txt` speicherst.
4. **Player.** Ergänze in `tools/gen-traces.sh` die Zeile `run algorithmen/suchen/minimum Suchen "Kleinster Abstand"`. `make traces` erzeugt JSON und Manifest. Prüfe mit `git diff -- web/traces` und `git status --short` auch neu erzeugte Dateien.
5. **Board.** Ergänze die Dateikarte in `kanban_board.html`. Verwende den Projektpfad als stabile ID. Bei einem Versionswechsel müssen vorhandene Lernstände ihre Notizen, eigenen Karten und Löschungen behalten.

### Lokale Abnahme

| Befehl | Umfang |
| :--- | :--- |
| `make test` | C-Tests und Terminaltests für Dateiende, Längengrenzen und Trace-Fehler |
| `make konventionen` | Namen in C/C++, Python-Stil, Doxygen und lokale Markdown-Dateipfade |
| `make check` | Build, Tests, Konventionen, Dateihygiene, Referenzausgaben und Traces |
| `make memcheck` | ASan und UBSan in `build/san/`, unter Linux zusätzlich LSan |

`make check` erzeugt die Traces neu. Die Lottoziehung kann je nach C-Bibliothek abweichen. Die Browserprüfungen laufen separat. Änderungen am Board erfordern auch einen Test mit einem alten Export.

<!-- Seitenwechsel -->

## Browser und Veröffentlichung prüfen

### Lokaler Test

Bei eingerichtetem Playwright genügen die letzten beiden Befehle.

```sh
npm ci
npx playwright install chromium
npm run lint
npm run test:e2e
```

Playwright startet den Testserver auf Port 38246. Sechs Tests prüfen Player und Downloads, vier das lokale Board. Für die manuelle Kontrolle dient `make web` auf Port 8000.

### Ein Player an zwei Adressen

Der Workflow `.github/workflows/web.yml` testet die Dateien aus `web/` unter `/c_algorithmen/`. Nur erfolgreiche Webtests auf `main` im Originalprojekt erlauben die Veröffentlichung auf GitHub Pages. Pull Requests bleiben davon ausgenommen.

Das Messlabor übernimmt denselben Stand unter `/c-algorithmen/`. Der Player lädt beide Handbücher aus `pdf/` auf der jeweiligen Website. Board und Lernstände bleiben lokal.

### Öffentliche Abnahme nach der Veröffentlichung

```sh
for url in https://unger-robotics.github.io/c_algorithmen/ \
           https://www.messlabor.cloud/c-algorithmen/
do
  PLAYER_URL="$url" npm run test:e2e -- tests/e2e/player.spec.js || exit 1
done
```

Die Tests prüfen 38 Abläufe, Direktlinks und schmale Displays. Sie vergleichen die Downloads mit `web/pdf/`. Teste auch beide PDFs auf der [Projektkarte](https://www.messlabor.cloud/#c-algorithmen).

- **Falsches Beispiel.** Vergleiche `?demo=` mit dem Dateinamen im Manifest ohne `.json`.
- **Veralteter Inhalt.** Vergleiche die Website mit `web/` des freigegebenen Commits.
- **Fehlerhafte Veröffentlichung.** Stelle im Messlabor die gesicherte Fassung wieder her. Korrigiere den fehlerhaften Commit auf GitHub und prüfe beide Seiten erneut.

<!-- Seitenwechsel -->

## Dokumentation neu bauen

### Schnittstellen und Handbücher

`make doku` erzeugt die Referenz der öffentlichen C-Funktionen unter `build/doku/html/index.html`. Doxygen verarbeitet die Header aus `lib/`. `tools/check-docs.py` vergleicht den XML-Index mit den Deklarationen und kontrolliert relative Dateipfade in Markdown.

Für `make handbuecher` benötigt der Rechner zusätzlich Pandoc ab 3.10, XeLaTeX mit den Paketen der Vorlage, qpdf und eine lokale Git-Kopie von `schreiben_md_pdf` (Unger 2026b). Falls die Vorlage noch fehlt, klone sie einmal neben den Projektordner.

```sh
git clone https://github.com/unger-robotics/schreiben_md_pdf.git \
  ../schreiben_md_pdf
make handbuecher
```

Liegt die Vorlage anderswo, übergib den Pfad mit `SCHREIBEN_MD_PDF`.

```sh
make handbuecher SCHREIBEN_MD_PDF=/pfad/zu/schreiben_md_pdf
```

Die Vorlage `25ebe04` liefert Schriften und Filter. qpdf prüft die PDF-Struktur, `linkziele.py` die Sprungziele. Die lokalen Ausgaben liegen unter `output/pdf/`.

Für die Veröffentlichung baut `make handbuecher-web` beide PDFs neu. Prüfe die Seitenzahlen und nimm `web/pdf/`, `docs/handbuecher.sha256` und die geänderten Quellen gemeinsam in den Commit auf. Mit `make check-handbuecher` prüfst du den Stand ohne LaTeX.

### Pflege nach Änderungen

Halte README, Handbücher, Lernpfad und Trace-Schema mit den Demos synchron. Prüfe Abbildungen, Tabellen und externe Links nach den Leitfäden in `docs/konventionen/`.

## Quellen

Unger, J. (2026a). *C-Algorithmen für Fahrzeugtechnik und Robotik*. [Programmstand 16d91f2](https://github.com/unger-robotics/c_algorithmen/commit/16d91f2). Quellcode, Tests und Workflows. 29. Dezember 2026.

Unger, J. (2026b). *Notizen als PDF im AMR-Stil*. [Vorlagenstand 25ebe04](https://github.com/unger-robotics/schreiben_md_pdf/commit/25ebe04). Makefile, Satzregeln und Werkzeuge. Abgerufen am 31. Dezember 2026.
