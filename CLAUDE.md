# Entwicklerhinweise für C-Algorithmen

Die [README](README.md) beschreibt den Einstieg. Die [Anwenderdokumentation](docs/Anwenderdoku.md) erklärt Player und Board. Die [Entwicklerdokumentation](docs/Entwicklerdoku.md) enthält den Aufbau, die Werkzeugversionen und einen ausführbaren Beispiel-Trace. Der [Lernpfad](docs/lernpfad.md) enthält die fachlichen Sollwerte für CAN-01 und AMR. Die Aufgaben laufen mit simulierten Daten und ohne Hardware.

## Programmaufbau

- Jede `.c`- und `.cpp`-Datei in `src/` besitzt ein eigenes `main()`. GNU Make ab 3.81 findet die Dateien automatisch und baut sie unter `build/` mit gleicher Verzeichnisstruktur. Verwende C17 bzw. C++17.
- Die acht Themenordner in [src/algorithmen](src/algorithmen/) und die [Grundlagen](src/grundlagen/) bleiben eigenständige Beispiele. Anwendungsprogramme liegen unter [src/anwendungen](src/anwendungen/).
- Wiederverwendbare Berechnungen gehören in [lib](lib/). Neue C-Module explizit in `LIB_C` im [Makefile](Makefile) eintragen. Das Archiv `build/liblernen.a` liefert die benötigten Module für die C-Programme und C-Tests. Die C++-Beispiele werden separat gelinkt. Der Compiler erzeugt Headerabhängigkeiten mit `-MMD -MP`.
- [CAN-01](lib/can01.h) liefert Sollwert und Grund. [Die Routensuche](lib/route.h) unterscheidet gefundene Wege, unerreichbare Ziele und ungültige Daten. Bei einer Sperre keine Kante mit Kosten null eintragen. Dijkstra und A* verwenden denselben Suchkern und optionale Rückruffunktionen für die Anzeige.
- [C-Tests](tests/unit/) haben je ein eigenes `main()`. `make test` und `make memcheck` finden sie automatisch. Interaktive Programme zusätzlich in [tests/cli/check_cli.py](tests/cli/check_cli.py) mit festen Eingaben, Dateiende und Zeitgrenze testen.

## Neue Demonstration

1. Einen eindeutigen Dateinamen wählen. [tools/gen-traces.sh](tools/gen-traces.sh) verwendet den Dateinamen ohne Verzeichnisse als Kennung. Reihenfolge und Gruppierung der `run`-Zeilen bestimmen die Auswahl im Player.
2. [trace.h](lib/trace.h) einbinden. Wenn `trace_init(argc, argv) < 0` gilt, mit Fehlerstatus abbrechen. Ohne `--trace` läuft das Programm im Terminal. Auf `trace_begin` folgen die Initialisierung über `trace_init_*`, die Ereignisse und `trace_done()`. Einen Fehler von `trace_finish()` an den Aufrufer weitergeben.
3. Das [Trace-Schema](docs/trace-schema.md) beschreibt die acht Ansichten. [player.js](web/js/player.js) wählt über `trace.view` eine Funktion aus `window.RENDERERS`. Neue Ansichten in `web/index.html` registrieren und [die Prüfung](tools/check-traces.py) erweitern. Ein `graphCase` beginnt ein neues Wegnetz, ein `sample` stellt einen CAN-01-Fall dar.
4. Eine `run`-Zeile ergänzen, `make traces` ausführen und die Änderungen an [Traces und Manifest](web/traces/) prüfen. Deterministische Ausgaben in [tests/golden/PROGRAMS](tests/golden/PROGRAMS) eintragen. Nur bei beabsichtigten Änderungen `sh tools/check-golden.sh --update` nach `make all` verwenden und alle Unterschiede prüfen.
5. Die Dateikarte im [Kanban-Board](kanban_board.html) ergänzen. Ein Dateipfad ist die stabile Karten-ID. Neue Karten für bestehende Lernstände über eine Versionsänderung ergänzen und den Import mit alten Ständen testen.

## Lokal prüfen

```sh
make lernen
make check
make memcheck
make run NAME=algorithmen/graphen/dijkstra
make trace NAME=anwendungen/robotik/amr_route_demo OUT=build/amr.json
make web
```

`make web` bindet nur `127.0.0.1:8000` und stellt `web/` bereit. Das Board wird direkt als Datei geöffnet.
`make debug NAME=algorithmen/graphen/dijkstra` verwendet auf dem Mac `lldb` und `dsymutil`. Zusätzliche Argumente über `ARGS` angeben.

- `make check` umfasst Build, Tests, Projektkonventionen, Hygiene, Referenzausgaben und Traces. Für die strengeren Warnungen aus der statischen Analyse bei Bedarf neu bauen.

```sh
make -B all test WARN="-Wall -Wextra -Wno-missing-field-initializers -Wshadow -Wconversion -Wsign-conversion -Werror"
git diff --exit-code -- web/traces ':(exclude)web/traces/mitZuruecklegen.json'
```

- Das Lotto-Beispiel nutzt `rand()` und ist von der C-Bibliothek abhängig. Die übrigen Traces sollen nach einem erneuten Lauf unverändert bleiben.
- `make memcheck` baut separat unter `build/san/`. AddressSanitizer und UndefinedBehaviorSanitizer laufen auch auf macOS. LeakSanitizer ist unter Linux aktiviert.
- Für die Browserprüfung einmalig `npm ci` und `npx playwright install chromium` ausführen. `npm run lint` und `npm run test:e2e` prüfen Player und Tests. Playwright startet einen eigenen lokalen Server für den Player und öffnet das Board in isolierten Browserprofilen.
- Die [Workflows](.github/workflows/) prüfen Build, Analyse, Dateihygiene und Browser. Die zusätzliche lokale Namensprüfung verwendet [namen.yaml](tests/konventionen/namen.yaml). Sie ist unabhängig von der allgemeinen `.clang-tidy`-Konfiguration.

## Dokumentationspflege

- Aktualisiere bei geänderten Bedienelementen die Anwenderdokumentation und die zugehörigen Bildschirmaufnahmen. Gleiche bei geänderten Beispielen die Entwicklerdokumentation, den Lernpfad, das [Trace-Schema](docs/trace-schema.md) und die Tests ab.
- `make doku` prüft Markdown-Dateipfade und C-Schnittstellen. `make handbuecher` setzt die beiden Anleitungen über [tools/handbuecher.sh](tools/handbuecher.sh) mit der festgelegten Git-Version von `unger-robotics/schreiben_md_pdf`. Die [README](README.md#handbücher-als-pdf-erstellen) beschreibt die Einrichtung.
- Bearbeite die Markdown-Quellen unter `docs/`. Die Kommentare `<!-- Seitenwechsel -->` legen nur im PDF einen Seitenwechsel fest. Prüfe nach dem Satz auch die Seitenumbrüche und ausgehenden URLs. Die Vorschau unter `output/pdf/` bleibt lokal. Mit `make handbuecher-web` beide PDFs unter `web/pdf/` und `docs/handbuecher.sha256` aktualisieren. Seitenzahlen in README und Projektkarte abgleichen. Mit `make check-handbuecher` prüfen und gemeinsam mit den Quellen committen.

## GitHub Pages

Der [Web-Workflow](.github/workflows/web.yml) verpackt den versionierten Inhalt von `web/` und testet ihn unter `/c_algorithmen/`.
Bei Pushes auf `main` und manuellen Läufen auf `main` im Originalrepository veröffentlicht der Job `deploy` nach bestandenen Webprüfungen das getestete Paket.
Pull Requests erhalten keine Berechtigung zur Veröffentlichung. Das persönliche Board bleibt eine lokale Datei.

So prüfst du die [öffentliche Seite](https://unger-robotics.github.io/c_algorithmen/) in einem frischen Browserprofil. Der Schrägstrich am Ende der URL gehört zum Projektpfad.

```sh
PLAYER_URL=https://unger-robotics.github.io/c_algorithmen/ npm run test:e2e -- tests/e2e/player.spec.js
```

Falls die Startseite oder eine Fachanwendung nach der Veröffentlichung ausfällt, den betroffenen Commit auf `main` mit einem Gegencommit zurücknehmen. Anschließend den Web-Workflow und beide Direktlinks erneut prüfen.

## Konventionen

Die [vier Projektleitfäden](docs/konventionen/) gelten für Fachbegriffe, Einheiten, Namensgebung, Kommentare und Tests.
Schreibe deutsche Erklärungen, verwende UTF-8 mit LF, zwei Leerzeichen Einzug in C und die Kopfzeile `// ju -- 2026 -- <datei>`.
Öffentliche Funktionen in `lib/*.h` mit Doxygen dokumentieren. `make doku` prüft den XML-Index und lokale Markdown-Dateipfade.
Die bestehende Funktion `drittePotenz` bleibt als dokumentierte Ausnahme aufrufbar. Bewahre die lesbare Ausrichtung von Lehrbeispielen und die dokumentierte Sollausgabe in den Grundlagen.
