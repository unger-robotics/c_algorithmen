# Python, C und C++ lokal testen und mit Git sichern

Ausgabe 4 · 1. Januar 2027 · [Lernplan und Testtabelle CAN-01](Fahrzeugtechnik-Robotik-Software-und-Standards.md)

**Leitfrage · Welche Änderung ist durch welchen Test abgedeckt?**

## 1. Arbeitsverzeichnis prüfen

Wechsle ins Verzeichnis mit dem [Makefile](../../Makefile). Alle folgenden Aufrufe verwenden dieses eine Repository.

```sh
pwd
git rev-parse --show-toplevel
git status --short --branch
cc --version
c++ --version
make --version
python3 --version
```

Das Makefile setzt `-std=c17` und `-std=c++17` ausdrücklich, denn GCC übersetzt C seit Version 15 ohne diese Angabe als C23 (Free Software Foundation 2026, Abschn. C23). Python 3 führt die Terminaltests und die JSON-Prüfung mit der Standardbibliothek aus. Für den Konventionscheck kommen clang-tidy, Doxygen und Ruff hinzu. Für die Browserprüfung sind Node.js, npm und Chromium für Playwright erforderlich.

## 2. Unabhängiger Vergleich für CAN-01

Dieser Block läuft mit Python 3 ohne Zusatzpakete und ohne Kursverzeichnis. Sage zuerst die Ergebnisse für T03 und Z01 voraus. Vergleiche dann deine Vorhersage mit der Ausgabe. Der Fahrwunsch im Beispiel beträgt immer 50 %.

```bash
python3 - <<'PY'
"""Vergleiche die CAN-01-Referenz mit festen Erwartungswerten."""

STOP_DISTANCE_MM = 200
TIMEOUT_MS = 50
REQUEST_PCT = 50


def reference_command_pct(
    has_sample: bool, is_sample_valid: bool, distance_mm: int, sample_age_ms: int
) -> int:
    """Liefere den Sollwert in Prozent für die Übung CAN-01.

    Abstand und Alter sind ganze Zahlen in mm und ms.
    Ein negatives Alter sperrt die Freigabe.
    Ohne Nachricht haben Abstand und Alter keine Bedeutung.
    """
    if not has_sample or not is_sample_valid:
        return 0
    if distance_mm <= STOP_DISTANCE_MM or not 0 <= sample_age_ms < TIMEOUT_MS:
        return 0
    return REQUEST_PCT


# ID, Empfang, Signal gültig, Abstand in mm, Alter in ms, Soll in %
cases = [
    ("T01", False, False, 0, 0, 0),
    ("T02", True, True, 201, 49, 50),
    ("T03", True, True, 200, 10, 0),
    ("T04", True, True, 199, 10, 0),
    ("T05", True, False, 500, 10, 0),
    ("T06", True, True, 500, 50, 0),
    ("T07", True, True, 500, 60, 0),
    ("Z01", True, True, 201, 10, 50),
    ("Z02", True, True, 500, 49, 50),
    ("Z03", False, True, 500, 10, 0),
]

failures = 0
for case_id, *inputs, expected_pct in cases:
    actual_pct = reference_command_pct(*inputs)
    passed = actual_pct == expected_pct
    failures += int(not passed)
    print(case_id, "OK" if passed else "FEHLER", expected_pct, actual_pct)
raise SystemExit(1 if failures else 0)
PY
```

**Erwartung** – Zehn Zeilen mit `OK` und Exitcode 0. Die letzten beiden Zahlen jeder Zeile sind Soll- und Istwert in Prozent. Z01 und Z02 prüfen je eine Grenze isoliert. Z03 simuliert widersprüchliche Eingaben. Auch bei scheinbar plausiblen Restdaten verhindert der fehlende Empfang die Freigabe.

**Zusatzfall T08.** Ein Fahrwunsch von 37 % bei 201 mm und 49 ms muss bei gültigem Empfang genau 37 % ergeben. Diese Probe erkennt eine konstante Ausgabe von 50 %. Das obige Python-Beispiel prüft nur den ursprünglichen Satz mit festem Fahrwunsch.

## 3. Lokale Prüfung

| Aufruf im Projektstamm | Was tatsächlich läuft |
|---|---|
| `make lernen` | CAN-01 und AMR testen und die beiden Fachanwendungen im Terminal ausführen. |
| `make all` | Alle Programme unter `src/` bauen. Jede Quelle besitzt einen eigenen Einstiegspunkt. |
| `make test` | Alle [C-Unit-Tests](../../tests/unit/) sowie die [Kommandozeilentests](../../tests/cli/check_cli.py) ausführen. |
| `make memcheck` | Getrennter Build in `build/san/`. AddressSanitizer und UndefinedBehaviorSanitizer, unter Linux zusätzlich LeakSanitizer. |
| `make konventionen` | Namen in C und C++, Python-Stil, relative Markdown-Dateipfade und Doxygen-Ausgabe prüfen. |
| `make doku` | Doxygen erzeugt `build/doku/html/index.html`. Der XML-Abgleich sucht fehlende öffentliche Funktionen. |
| `make handbuecher` | [Anwenderdokumentation](../Anwenderdoku.md) und [Entwicklerdokumentation](../Entwicklerdoku.md) mit der [PDF-Vorlage](../../README.md#handbücher-als-pdf-erstellen) bauen und die internen Sprungziele prüfen. |
| `make check` | Bauen, testen, Konventionen und Hygiene prüfen, Terminalausgaben vergleichen und Demo-Traces erzeugen und prüfen. |
| `make debug NAME=algorithmen/graphen/dijkstra` | Ein Programm mit lldb und dsymutil auf dem Mac untersuchen. |

```sh
make check
make memcheck
git diff -- web/traces
```

Die Referenzausgaben unter [tests/golden](../../tests/golden/) stammen von deterministischen Programmen. Erst die fachliche Erwartung unabhängig prüfen. Bei einer beabsichtigten Änderung nur die betroffenen Referenzdateien anpassen. Die Lottoziehung kann je C-Bibliothek abweichen.

Für Web-Änderungen die Werkzeuge aus der Sperrdatei einrichten und den Browserlauf separat prüfen. Die erstmalige Installation kann Netzwerkzugriff benötigen.

```sh
npm ci
npx playwright install chromium
npm run lint
npm run test:e2e
```

## 4. Gezielter lokaler Commit

Beispiel für eine zusammengehörige Änderung an Routenberechnung und Test.

```sh
git status --short --branch
git add -- lib/route.c tests/unit/test_route.c
git diff --cached --check
git diff --cached
```

Was nach `git add` noch geändert wird, fehlt in dieser Anzeige und im Commit (Chacon & Straub 2014, Abschn. 2.2). Erst nach Prüfung aller vorgemerkten Dateien lokal committen. Ein Commit überträgt keine Dateien an GitHub.

```sh
git commit -m "test: Umweg bei gesperrtem Gang prüfen"
git show --stat -1
```

## 5. Fehler eingrenzen

- Bei fehlendem Make-Ziel Arbeitsordner und Schreibweise mit dem Makefile vergleichen. Ohne Zielangabe führt Make das erste Ziel der Datei aus (Free Software Foundation o. J., Abschn. 9.2).
- Wenn clang-tidy außerhalb des Suchpfads liegt, kann `make konventionen TIDY=/pfad/zu/clang-tidy` den Pfad setzen. Auf dem Mac prüft das Makefile zusätzlich die üblichen Homebrew-Pfade.
- Bei einer Abweichung zuerst Test-ID, Einheit und Grenzoperator kontrollieren. Die T06-Grenze von 50 ms gehört zur Simulation.
- Wenn Doxygen keine Funktion anzeigt, zuerst `@file`, dann `@brief`, Parameter und Rückgabedokumentation am öffentlichen Header prüfen.

Für eigene Module gelten die [Namenskonventionen](namenskonventionen_fahrzeugtechnik_robotik.md) und die [Kommentarregeln](kommentar_konventionen_fahrzeugtechnik_robotik.md).

# Quellen

Alle Webseiten abgerufen am 01.01.2027.

Chacon, S.; Straub, B. (2014): *Pro Git.* 2. Aufl. New York: Apress. Gelesen ist Abschnitt 2.2, Änderungen nachverfolgen und im Repository speichern, in der deutschen Übersetzung. Online unter [git-scm.com](https://git-scm.com/book/de/v2/Git-Grundlagen-%C3%84nderungen-nachverfolgen-und-im-Repository-speichern).

Free Software Foundation (2026): *C Standards Support in GCC.* GNU Project, Stand 21.07.2026. Online unter [gcc.gnu.org](https://gcc.gnu.org/projects/c-status.html).

Free Software Foundation (o. J.): *GNU make.* Handbuch, gelesen ist Abschnitt 9.2, Arguments to Specify the Goals. Online unter [gnu.org](https://www.gnu.org/software/make/manual/html_node/Goals.html).
