# C-Algorithmen für Fahrzeugtechnik und Robotik

**[38 Demos im Messlabor](https://www.messlabor.cloud/c-algorithmen/)** · [CAN-01](https://www.messlabor.cloud/c-algorithmen/?demo=can01_demo) · [AMR-Routen](https://www.messlabor.cloud/c-algorithmen/?demo=amr_route_demo) · [GitHub Pages](https://unger-robotics.github.io/c_algorithmen/)

Warum liefert eine gültige Abstandsmessung von **500 mm** nach **50 ms** einen Sollwert von **0 %**?
Wie findet ein autonomer mobiler Roboter (AMR) einen Umweg, wenn ein Gang gesperrt ist?

Öffne die [Projektkarte im Messlabor](https://www.messlabor.cloud/#c-algorithmen) oder starte direkt mit einer der beiden Übungen. Alle **38 Demos** laufen ohne Installation und Anmeldung im Browser. Die C-Programme erzeugen die Abläufe mit simulierten Daten. Die Grenzwerte und Wegkosten sind für die Übungen gewählt.

## Das passende Handbuch

| Handbuch | GitHub | Messlabor |
| --- | --- | --- |
| Anwenderhandbuch · 6 Seiten | [PDF ansehen](web/pdf/anwenderhandbuch.pdf) | [PDF herunterladen](https://www.messlabor.cloud/c-algorithmen/pdf/anwenderhandbuch.pdf) |
| Entwicklerhandbuch · 7 Seiten | [PDF ansehen](web/pdf/entwicklerhandbuch.pdf) | [PDF herunterladen](https://www.messlabor.cloud/c-algorithmen/pdf/entwicklerhandbuch.pdf) |

Auch unten im [Player auf GitHub Pages](https://unger-robotics.github.io/c_algorithmen/) kannst du beide PDFs herunterladen.

## Lernpfad und Quellen

| Ich möchte … | Einstieg |
| --- | --- |
| den Player bedienen, eigene Dateien laden oder meinen Fortschritt sichern | [Anwenderdokumentation](docs/Anwenderdoku.md) |
| die Grenzfälle und Wegkosten selbst nachrechnen | [Lernpfad mit Kontrollwerten](docs/lernpfad.md) |
| die Programme bauen, eine Übung entwickeln oder GitHub Pages prüfen | [Entwicklerdokumentation mit ausführbarem C-Beispiel](docs/Entwicklerdoku.md) |
| eine JSON-Datei für den Player erzeugen | [Trace-Schema und Ereignisse](docs/trace-schema.md) |

## Zwei Versuche zum Einstieg

| Einstieg | Im Programm prüfen | Code und Tests |
| --- | --- | --- |
| [CAN-01 · Motorfreigabe](docs/lernpfad.md#1-can-01) | Vergleiche bei gleichem Abstand die Fälle Z02 und T06. Eine Millisekunde entscheidet über 50 % oder 0 %. | [Demo](src/anwendungen/fahrzeugtechnik/can01_demo.c) · [Entscheidung](lib/can01.c) · [Tests](tests/unit/test_can01.c) |
| [AMR · Routenplanung](docs/lernpfad.md#2-amr-routen) | Sperre D–F. Die Wegkosten steigen von 7 auf 10. Was geschieht, wenn kein Gang mehr nach F führt? | [Demo](src/anwendungen/robotik/amr_route_demo.c) · [Suche](lib/route.c) · [Tests](tests/unit/test_route.c) |

## Lokal testen und eigene Änderungen ansehen

1. Im Projektordner `make lernen` ausführen. Dafür genügen GNU Make und ein C17-Compiler. Auf dem Mac liefern die Xcode Command Line Tools beides. Die Tests laufen vor den beiden Demos.
2. Für den grafischen Vergleich mit Python 3 `make web` starten. Danach [CAN-01](http://127.0.0.1:8000/?demo=can01_demo) oder [AMR-Routen](http://127.0.0.1:8000/?demo=amr_route_demo) öffnen. Mit `Strg+C` endet der lokale Server.

![Der Player zeigt Fall T06. Die gültige Messung ist 50 ms alt. Aus dem Fahrwunsch von 50 Prozent werden 0 Prozent.](docs/bilder/player-can01.png)

Der Player liest die gespeicherten Abläufe aus [web/traces](web/traces/). Nach Änderungen am C-Code aktualisiert `make traces` die JSON-Dateien. Lade anschließend den Player neu.
`make web` stellt ausschließlich `web/` auf dem jeweiligen Rechner bereit. Öffne auf einem anderen Gerät den [öffentlichen Player](https://unger-robotics.github.io/c_algorithmen/).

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
| `make doku` | Erzeugt die C-Referenz unter `build/doku/html/index.html` und prüft mit Doxygen und Python die Funktionsdokumentation und lokale Markdown-Dateipfade. |
| `make handbuecher` | Setzt beide A4-Handbücher für die lokale Vorschau. |
| `make handbuecher-web` | Setzt die Handbücher neu und aktualisiert beide Downloads und ihre Prüfsummen. |
| `make check-handbuecher` | Vergleicht Quellen, Bilder, Satzskript und PDFs mit dem geprüften Stand. |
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

Der [Web-Workflow](.github/workflows/web.yml) prüft den Player unter `/c_algorithmen/`. Nach erfolgreichen Webtests auf `main` veröffentlicht GitHub Pages die versionierten Dateien aus `web/`. Das Messlabor übernimmt denselben Stand in einem eigenen Schritt unter `/c-algorithmen/`. [So prüfst du beide Adressen](docs/Entwicklerdoku.md#öffentliche-abnahme-nach-der-veröffentlichung). Das Kanban-Board und persönliche Lernstände bleiben lokal.

## Handbücher als PDF erstellen

Die Quellen stehen in [docs](docs/). Für die PDF-Ausgabe verwendet [tools/handbuecher.sh](tools/handbuecher.sh) das Makefile, die Schriften und den AMR-Stil aus [schreiben_md_pdf, Stand 25ebe04](https://github.com/unger-robotics/schreiben_md_pdf/commit/25ebe04). Benötigt werden Git, GNU Make, Python 3, Pandoc ab 3.10, XeLaTeX mit den Paketen der Vorlage und qpdf.

Falls die Vorlage noch fehlt, klone sie einmal neben dieses Projekt. Führe die Befehle im Stammordner von `c_algorithmen` aus.

```sh
git clone https://github.com/unger-robotics/schreiben_md_pdf.git ../schreiben_md_pdf
make handbuecher
```

Bei einer vorhandenen Kopie an anderer Stelle genügt `make handbuecher SCHREIBEN_MD_PDF=/pfad/zu/schreiben_md_pdf`. Der Build liest die festgelegte Revision aus der lokalen Git-Historie. Er verändert die Vorlage nicht.

Nach der Prüfung von Struktur und Sprungzielen liegen `Anwenderdoku.pdf` und `Entwicklerdoku.pdf` unter `output/pdf/`. Dieser Vorschauordner bleibt lokal.

Für die Veröffentlichung `make handbuecher-web` ausführen und die beiden Ausgaben in [web/pdf](web/pdf/) prüfen. Stimmen Seitenzahlen, Abbildungen und Links, die PDFs mit den geänderten Quellen und [Prüfsummen](docs/handbuecher.sha256) gemeinsam committen. `make check` und die Webtests prüfen den Stand ohne LaTeX. Bei geänderten Seitenzahlen auch diese Tabelle und die Projektkarte aktualisieren.

## Eigene Übungen entwickeln

Das [Beispiel zur Minimumsuche](docs/Entwicklerdoku.md#einen-eigenen-trace-erzeugen) vergleicht fünf Abstandswerte. Du kannst es unter `build/` ausprobieren, bevor du es in die Sammlung aufnimmst. Gemeinsame C-Funktionen gehören nach [lib](lib/), ihre Quelldateien in `LIB_C` im [Makefile](Makefile).

### Die vier Projektleitfäden

1. [Fahrzeugtechnik und Robotik – Software, Standards und Lernprioritäten](docs/konventionen/Fahrzeugtechnik-Robotik-Software-und-Standards.md)
2. [Namenskonventionen](docs/konventionen/namenskonventionen_fahrzeugtechnik_robotik.md)
3. [Kommentarregeln und Schnittstellen](docs/konventionen/kommentar_konventionen_fahrzeugtechnik_robotik.md)
4. [Python, C und C++ lokal testen und mit Git sichern](docs/konventionen/Python-C-Cpp-lokal-testen-mit-Git.md)

## Nutzungsrechte

Eigene Programme und der Player stehen unter MIT. Lehrmaterial, Screenshots, Schalterzeichnung und Traces sind unter CC BY 4.0 nutzbar.

[Lizenz](LICENSE) · [Nutzungsrechte](docs/nutzungsrechte.md) · [Drittlizenzen und KI-Mitwirkung](DRITTLIZENZEN.md)
