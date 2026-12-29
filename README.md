# C-Algorithmen für Fahrzeugtechnik und Robotik

**[Web-Player öffnen](https://unger-robotics.github.io/c_algorithmen/)** · [CAN-01](https://unger-robotics.github.io/c_algorithmen/?demo=can01_demo) · [AMR-Routen](https://unger-robotics.github.io/c_algorithmen/?demo=amr_route_demo)

Alle 38 Beispiele laufen direkt im Browser. Für die Online-Version brauchst du weder eine Installation noch ein GitHub-Konto.

Warum liefert ein gültiger Abstand von **500 mm** bei einem Datenalter von **50 ms** einen Sollwert von **0 %**?
Wie findet ein autonomer mobiler Roboter (AMR) einen Umweg, wenn ein Gang gesperrt ist?

Hier kannst du beide Entscheidungen im Terminal nachrechnen, im Browser Schritt für Schritt verfolgen und mit C-Tests überprüfen.
Die Beispiele verwenden simulierte Daten. Die Grenzwerte und Wegkosten sind für die Übungen gewählt.

| Einstieg | Im Programm prüfen | Code und Tests |
| --- | --- | --- |
| [CAN-01 · Motorfreigabe](docs/lernpfad.md#1-can-01) | Vergleiche bei gleichem Abstand die Fälle Z02 und T06. Eine Millisekunde entscheidet über 50 % oder 0 %. | [Demo](src/anwendungen/fahrzeugtechnik/can01_demo.c) · [Entscheidung](lib/can01.c) · [Tests](tests/unit/test_can01.c) |
| [AMR · Routenplanung](docs/lernpfad.md#2-amr-routen) | Sperre D–F. Die Wegkosten steigen von 7 auf 10. Was geschieht, wenn kein Gang mehr nach F führt? | [Demo](src/anwendungen/robotik/amr_route_demo.c) · [Suche](lib/route.c) · [Tests](tests/unit/test_route.c) |

## Lokal testen und eigene Änderungen ansehen

1. Im Projektordner `make lernen` ausführen. Dafür genügen GNU Make und ein C17-Compiler. Auf dem Mac liefern die Xcode Command Line Tools beides. Die Tests laufen vor den beiden Demos.
2. Für den grafischen Vergleich mit Python 3 `make web` starten. Danach [CAN-01](http://127.0.0.1:8000/?demo=can01_demo) oder [AMR-Routen](http://127.0.0.1:8000/?demo=amr_route_demo) öffnen. Mit `Strg+C` endet der lokale Server.

![Der Player zeigt Fall T06. Die gültige Messung ist 50 ms alt. Aus dem Fahrwunsch von 50 Prozent werden 0 Prozent.](docs/bilder/player-can01.png)

Der Player liest 38 gespeicherte Abläufe aus [web/traces](web/traces/). Die C-Programme erzeugen diese JSON-Dateien mit `--trace`.
Nach Änderungen am Code aktualisiert `make traces` die Beispiele. `make web` stellt ausschließlich den Ordner `web/` auf `127.0.0.1` bereit.

- Wähle einen Prüffall über die Schaltflächen über der Darstellung. Bei AMR zeigt die Animation Dijkstra. Die Ergebniszeile vergleicht die Zahl besuchter Knoten mit A*.
- Nutze die Zeitleiste oder die Pfeiltasten für einzelne Schritte. Die Leertaste startet und pausiert die Wiedergabe. Über **Trace laden…** kannst du eine eigene JSON-Datei öffnen.

## Lernen und Fortschritt festhalten

Der [Lernpfad](docs/lernpfad.md) enthält Vorhersagen, Rechenwege und Prüfkriterien für beide Übungen.
Öffne die lokale Datei [kanban_board.html](kanban_board.html) per Doppelklick im Browser. **CAN-Karten** und **AMR-Karten** zeigen jeweils vier Aufgaben zu Demo, Schnittstelle, Berechnung und Tests.

Das Board funktioniert offline. Fortschritt und Notizen bleiben im Browserprofil. Sichere deinen Stand mit **Export**, bevor du Browser, Profil oder Dateipfad wechselst. **Import** liest die JSON-Sicherung wieder ein. Beim Öffnen oder Importieren eines Stands aus Version 1 werden elf neue Dateikarten einmalig ergänzt. Bestehende Ziele und eigene Karten bleiben erhalten.

## Von den Grundlagen zur Anwendung

Die Sammlung umfasst 46 Programme mit eigenem `main()`. Zu den beiden Anwendungen kommen 26 klassische Algorithmen und 18 Grundlagenprogramme, darunter zwei C++17-Beispiele.

| Themenordner | Beispiele |
| --- | --- |
| [Grundlagen](src/grundlagen/) | Bitoperationen, Logik, Schaltung, Eingabeprüfung und Zahlensysteme |
| [Graphen](src/algorithmen/graphen/) | Breitensuche, Tiefensuche und Dijkstra auf dem Wegnetz der AMR-Übung |
| [Datenstrukturen](src/algorithmen/datenstrukturen/) | Verkettete Liste, Stack, Queue, binärer Suchbaum und Hashtabelle |
| [Sortieren](src/algorithmen/sortieren/) | Bubble-, Insertion-, Selection-, Quick-, Merge- und Heapsort |
| [Suchen](src/algorithmen/suchen/) | Lineare und binäre Suche |
| [Rekursion](src/algorithmen/rekursion/) | Fibonacci-Aufrufbaum und Türme von Hanoi |
| [Strings](src/algorithmen/strings/) | Umkehren, Palindrom-Prüfung und naive Textsuche |
| [Mathematik](src/algorithmen/mathematik/) | Sieb des Eratosthenes, Primzahltest und größter gemeinsamer Teiler |
| [Dynamische Programmierung](src/algorithmen/dynprog/) | Fibonacci-Tabelle und 0/1-Rucksack |

## Programme ausführen und testen

`NAME` ist der Pfad unter `src/` ohne Dateiendung. Ein einzelner Trace unter `build/` lässt die gespeicherten Demos unverändert.

```sh
make run NAME=anwendungen/fahrzeugtechnik/can01_demo
make trace NAME=anwendungen/robotik/amr_route_demo OUT=build/amr.json
make run NAME=algorithmen/sortieren/quicksort
make debug NAME=algorithmen/graphen/dijkstra
```

| Befehl | Was er tut |
| --- | --- |
| `make all` | Baut alle C17- und C++17-Programme unter `build/`. |
| `make test` | Prüft die [Bibliothek](lib/) mit [C-Tests](tests/unit/) sowie Eingaben und Fehlerstatus mit [Python 3](tests/cli/check_cli.py). |
| `make doku` | Erzeugt `build/doku/html/index.html` mit Doxygen und prüft öffentliche Funktionen und lokale Markdown-Dateipfade. |
| `make konventionen` | Prüft zusätzlich Namen mit clang-tidy und Python mit Ruff. |
| `make check` | Baut und testet das Projekt, prüft die Konventionen und Dateiformate, vergleicht [Terminalausgaben](tests/golden/) und erzeugt und prüft die Traces. |
| `make memcheck` | Führt Programme und Tests mit AddressSanitizer und UndefinedBehaviorSanitizer aus. Unter Linux kommt LeakSanitizer hinzu. |

Die Browserprüfung läuft separat mit Node.js, npm und Playwright. Für den lokalen Player selbst genügt der Python-Server.

```sh
npm ci
npx playwright install chromium
npm run lint
npm run test:e2e
```

Der [Web-Workflow](.github/workflows/web.yml) prüft den Player unter dem Projektpfad `/c_algorithmen/`. Nach erfolgreichen Webtests auf `main` veröffentlicht GitHub Pages die versionierten Dateien aus `web/`. Das Kanban-Board und persönliche Lernstände gehören nicht zur Website.

## Eigene Übungen entwickeln

Lege ein Programm unter [src/anwendungen](src/anwendungen/) oder [src/algorithmen](src/algorithmen/) an. Gemeinsame C-Funktionen gehören nach [lib](lib/), ihre Quelldateien in `LIB_C` im [Makefile](Makefile). Ergänze passende Tests und eine Karte im Board. Für die Visualisierung beschreiben das [Trace-Schema](docs/trace-schema.md) und die [Entwicklerhinweise](CLAUDE.md) den Ablauf.

### Die vier Projektleitfäden

1. [Fahrzeugtechnik und Robotik – Software, Standards und Lernprioritäten](docs/konventionen/Fahrzeugtechnik-Robotik-Software-und-Standards.md)
2. [Namenskonventionen](docs/konventionen/namenskonventionen_fahrzeugtechnik_robotik.md)
3. [Kommentarregeln und Schnittstellen](docs/konventionen/kommentar_konventionen_fahrzeugtechnik_robotik.md)
4. [Python, C und C++ lokal testen und mit Git sichern](docs/konventionen/Python-C-Cpp-lokal-testen-mit-Git.md)
