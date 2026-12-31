---
titel: "C-Algorithmen anwenden"
untertitel: "Anwenderdokumentation für Fahrzeugtechnik und Robotik"
tags: [Web-Player, CAN-01, AMR, Kanban]
---

# C-Algorithmen anwenden

**KI:** OpenAI Codex (GPT-6) · **Version:** 2026-12-31

Jan Unger · Text, Abbildungen und Traces [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) · Code MIT

## Der erste Versuch im Browser

Öffne den [Player im Messlabor](https://www.messlabor.cloud/c-algorithmen/) oder auf [GitHub Pages](https://unger-robotics.github.io/c_algorithmen/). Die 38 Beispiele laufen ohne Anmeldung. Unten im Player findest du beide PDF-Handbücher zum Download und den **Lernpfad** mit den Rechenwegen. Über **Messlabor** gelangst du zur [Projektkarte](https://www.messlabor.cloud/#c-algorithmen).

1. Wähle oben unter **Algorithmus** den Eintrag **CAN-01 · Motorfreigabe**.
2. Tippe auf **Z02**. Lies den Abstand, das Datenalter und den Sollwert ab.
3. Wechsle zu **T06**. Der Abstand bleibt bei 500 mm, das Alter steigt von 49 auf 50 ms. Der Sollwert fällt von 50 % auf 0 %.

> [!NOTE] Grenzen der Übung
>
> Die Simulation verwendet Beispieldaten (Unger 2026). Die Werte 200 mm und 50 ms sind Übungswerte. Ein Sollwert von 0 % sagt nichts darüber aus, ob ein Fahrzeug mechanisch zum Stillstand gekommen ist.

<!-- Seitenwechsel -->

## Wiedergabe steuern

Wähle **Bubblesort** und gehe zum Schritt **20 von 63**. Gelb markiert die verglichenen Werte, Grün einen bereits einsortierten Wert. Die Positionen beginnen bei null.

![Schritt 20 vergleicht 5 und 8 an den Positionen 2 und 3. Die 9 steht bereits am Ende.](bilder/player-bubblesort.png)

| Bedienelement | Wirkung |
| :--- | :--- |
| Erste Taste | Zurück zum Anfang |
| Zweite und vierte Taste | Einen Schritt zurück oder vor |
| Dritte Taste | Abspielen oder pausieren |
| Zeitleiste | Zu einem beliebigen Schritt springen |
| Tempo | Schritte pro Sekunde einstellen |

Am Rechner steuern Leertaste und Pfeiltasten die Wiedergabe. Klicke zuvor neben die Bedienelemente, damit kein Regler oder Knopf den Tastaturfokus hat.

<!-- Seitenwechsel -->

## CAN-01 – Wann wird der Fahrwunsch gesperrt?

Die [CAN-01-Simulation](https://www.messlabor.cloud/c-algorithmen/?demo=can01_demo) verwendet vorbereitete Messwerte. **Fahrwunsch** ist der angeforderte Prozentwert. **Sollwert** ist der Befehl, den die Logik nach der Prüfung ausgibt.

![Im Fall T06 ist der Inhalt gültig. Der Messwert ist mit 50 ms bereits zu alt.](bilder/player-can01.png)

### Ändere jeweils eine Größe

Lies in der linken Spalte das erste Beispiel, sage den zweiten Sollwert voraus und wähle dann den zweiten Fall. Abstand und Alter haben jeweils eine eigene Grenze.

| Fälle | Was ändert sich? | Sollwert |
| :--- | :--- | :--- |
| T03 und Z01 | Bei 10 ms steigt der Abstand von 200 auf 201 mm. | 0 % auf 50 % |
| Z02 und T06 | Bei 500 mm steigt das Alter von 49 auf 50 ms. | 50 % auf 0 % |
| T02 und T08 | Bei 201 mm und 49 ms sinkt der Wunsch auf 37 %. | 50 % auf 37 % |

**Gleicher Sollwert, andere Ursache.** T05 meldet einen ungültigen Messwert. In Z03 fehlt der Empfang, obwohl die gespeicherten Werte plausibel aussehen. Prüfe deshalb immer auch die Begründung.

<!-- Seitenwechsel -->

## AMR – Welcher Gang bleibt offen?

Ein autonomer mobiler Roboter (AMR) soll von **A** nach **F** fahren. Öffne das [Wegnetz](https://www.messlabor.cloud/c-algorithmen/?demo=amr_route_demo) und wähle **Alle Gänge frei**. Die Zahlen an den Linien geben die Kosten der einzelnen Gänge an. Die blauen Zahlen bei den Knoten zeigen die bisher ermittelten Kosten ab A.

![Die grüne Route von A über C und D nach F hat die Kosten 4 + 1 + 2 = 7.](bilder/player-amr.png)

### Drei Varianten zum Nachrechnen

1. **Alle Gänge frei.** Vergleiche A–C–F mit A–C–D–F. Die erste Route hat nur zwei Gänge, kostet aber 4 + 6 = 10. Der zusätzliche Knoten D spart drei Kosteneinheiten.
2. **D–F gesperrt.** Der Gang zwischen D und F fehlt. Jetzt führt der günstigste Weg über C direkt nach F. Die Kosten steigen auf 10.
3. **Ziel F abgetrennt.** Kein Gang führt mehr nach F. Die Anzeige meldet „Ziel unerreichbar“. Eine grüne Route darf nicht stehen bleiben.

### Was zeigt der Vergleich mit A*?

Die Animation zeigt Dijkstra. Die Ergebniszeile vergleicht die Zahl besuchter Knoten. Bei freien Gängen besucht Dijkstra sechs Knoten und A* vier. Beide ermitteln die Kosten 7.

Die Tasten über dem Wegnetz zeigen das Ergebnis. Mit **Zurück zum Anfang** und **Ein Schritt vor** kannst du die Suche verfolgen. Die Zeichnung ist nicht maßstäblich.

<!-- Seitenwechsel -->

## Den eigenen Lernstand sichern

Für das **Kanban-Board** brauchst du eine lokale Kopie. Öffne das [Projekt auf GitHub](https://github.com/unger-robotics/c_algorithmen), wähle **Code** und **Download ZIP**. Entpacke das Archiv.

### Eine Lerneinheit mit vier Karten

1. Öffne `kanban_board.html` per Doppelklick. Wähle **CAN-Karten** oder **AMR-Karten**. Ein neues Board enthält insgesamt 61 Dateikarten.
2. Notiere deine Vermutung. Wähle **Online öffnen** oder bei laufendem Server **Lokal öffnen**.
3. Verschiebe die Karte über die Pfeile von **Offen** nach **In Arbeit**.
4. Setze die Häkchen für **gelesen**, **verstanden**, **nachgebaut** und **Test**. Das vierte Häkchen verschiebt die Karte automatisch nach **Verstanden**.

**Roadmap** zeigt den Fortschritt je Thema. Unter **SMART** formulierst du Lernziele, unter **ToDo** sammelst du offene Aufgaben.

### Browser oder Gerät wechseln

Der Stand gehört zum Browserprofil und zum Dateipfad. Beim Wechsel kann ein leeres Board erscheinen. Die elf neuen Karten ergänzt das Board bei Ständen aus Version 1 einmalig.

| Schritt | Handlung und Kontrolle |
| :--- | :--- |
| Sichern | Klicke **Export** und bewahre die Datei `kanban-c_algorithmen.json` außerhalb des Projektordners auf. |
| Wiederherstellen | Sichere den Zielstand vor dem Ersetzen. Wähle die Datei über **Import**. |
| Prüfen | Lade das Board neu und prüfe Notiz und Häkchen einer bekannten Karte. |

> [!WARNING] Vor dem Zurücksetzen
>
> **Reset** verwirft den aktuellen Fortschritt. **PDF** öffnet den Druckdialog. Nur der JSON-Export lässt sich wieder als Lernstand importieren.

<!-- Seitenwechsel -->

## Lokal arbeiten und Probleme lösen

Für die lokale Wiedergabe genügen Python 3 und Make. Starte den Server im Projektordner mit der Datei `Makefile`.

```sh
make web
```

Lass das Terminal offen und öffne auf **demselben Rechner** die [lokale Startseite](http://127.0.0.1:8000/). **Strg+C** beendet den Server. Auf dem Smartphone verweist `127.0.0.1` auf das Smartphone selbst. Verwende dort den öffentlichen Player.

Ein **Trace** ist eine JSON-Datei mit den Schritten eines Programms. Öffne über **Trace laden…** `web/traces/bubblesort.json`. Gehe drei Schritte vor. Nach dem Hinweis und dem ersten Vergleich tauschen 5 und 2 die Plätze. Die ausgewählte Datei wird im Browser gelesen.

### Wenn etwas nicht funktioniert

| Beobachtung | Abhilfe |
| :--- | :--- |
| „Verbindung abgelehnt“ bei `127.0.0.1` | Starte `make web` oder nutze den öffentlichen Link auf Seite 1. |
| „Kein Manifest gefunden“ | Öffne die Serveradresse. Der Direktaufruf von `web/index.html` kann blockiert sein. |
| „Ungültiges JSON“ oder keine Ereignisse | Lade eine einzelne Demo aus `web/traces/`. Board-Dateien gehören in **Import**. |
| Wiedergabe bleibt am Ende stehen | Springe an den Anfang und drücke erneut die Wiedergabetaste. |
| Das Board meldet ein Speicherproblem | Sichere neue Eingaben über **Export**. Behalte frühere Sicherungen. |

## Quellen

Unger, J. (2026). *C-Algorithmen für Fahrzeugtechnik und Robotik*. [Projektstand 16d91f2](https://github.com/unger-robotics/c_algorithmen/commit/16d91f2). Player, Beispieldaten, Bildschirmaufnahmen und Kanban-Board. Stand 29. Dezember 2026.
