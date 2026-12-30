# Lernpfad für Fahrzeugtechnik und Robotik

Starte im [Messlabor](https://www.messlabor.cloud/c-algorithmen/) oder auf [GitHub Pages](https://unger-robotics.github.io/c_algorithmen/). Sage für jede Übung zuerst das Ergebnis voraus. Die [Anwenderdokumentation](Anwenderdoku.md) zeigt die Bedienelemente und erklärt, wie du deinen Lernstand sicherst.
Wenn du mit einer lokalen Kopie arbeitest, halte deine Vermutung auf der ersten Karte im [Kanban-Board](../kanban_board.html) fest.
Prüfe sie mit `make lernen` im Projektordner. Nach Änderungen am C-Code erzeugt `make traces` die Abläufe neu. Starte `make web` und öffne den [lokalen Player](http://127.0.0.1:8000/).
Öffne anschließend die übrigen drei Karten für Schnittstelle, Berechnung und Tests.

## 1 CAN-01

**Wann sperrt die Simulation den Fahrwunsch?** Im [Player für CAN-01](https://www.messlabor.cloud/c-algorithmen/?demo=can01_demo) kannst du direkt zwischen den folgenden Fällen wechseln.
Lies zuerst nur die beiden mittleren Spalten und sage den Sollwert voraus.

| Vergleich | Was bleibt gleich? | Was ändert sich? | Sollwert |
| --- | --- | --- | --- |
| T03 → Z01 | Empfang, gültiger Wert, 10 ms, Wunsch 50 % | Abstand von 200 auf 201 mm | 0 % → 50 % |
| Z02 → T06 | Empfang, gültiger Wert, 500 mm, Wunsch 50 % | Alter von 49 auf 50 ms | 50 % → 0 % |
| T02 → T08 | Empfang, gültiger Wert, 201 mm, 49 ms | Wunsch von 50 auf 37 % | 50 % → 37 % |
| T01 → Z03 | Kein Empfang, Wunsch 50 % | Gespeicherte Daten sehen in Z03 gültig aus | 0 % → 0 % |

**Warum genau diese Paare?** Das erste Paar prüft `distance_mm > 200`, das zweite `sample_age_ms < 50`.
T08 deckt einen fest programmierten Rückgabewert von 50 % auf. Z03 zeigt, warum die Prüfung auf Empfang vor der Auswertung der übrigen Felder steht.
Vergleiche zusätzlich T05 mit T06. Beide liefern 0 %, aber bei T05 ist der Inhalt ungültig und bei T06 ist eine gültige Nachricht zu alt.

1. Lies die [Eingaben und Einheiten](../lib/can01.h). Die Funktion bekommt bereits dekodierte Daten und ein berechnetes Alter.
2. Verfolge in [can01_decide](../lib/can01.c), welcher Prüfzweig zuerst greift. Wie unterscheiden sich 0 % Fahrwunsch und 0 % wegen einer Sperre?
3. Suche in den [15 Testfällen](../tests/unit/test_can01.c) die vier Ergänzungen zu den elf [Demo-Fällen](../src/anwendungen/fahrzeugtechnik/can01_demo.c). Sie prüfen Wünsche von 0, 100 und 101 % sowie das größtmögliche Datenalter des Typs `uint32_t`. Entscheidend sind Sollwert **und** Begründung.

**Übertragung auf einen Prüfstand.** Angenommen, eine Nachricht wie `0x310` kommt planmäßig alle 100 ms an.
Bei Empfang zum Zeitpunkt 0 ms würde die Übungslogik den Wert schon ab 50 ms sperren. Bis zum nächsten planmäßigen Empfang blieben 50 ms.
Sendetakt und zulässiges Alter müssen deshalb für die jeweilige Anwendung getrennt festgelegt werden.
Diese Simulation liest keinen CAN-Bus und steuert keinen Motor. Aus dem Sollwert 0 % lässt sich kein mechanischer Stillstand ableiten.

**Lernziel erreicht**, wenn du beide Grenzpaare, T08 und Z03 vorhersagen und die jeweilige Entscheidung anhand der Eingaben begründen kannst.

## 2 AMR-Routen

**Welcher Weg von A nach F hat die geringsten Kosten?** Öffne den [AMR-Player](https://www.messlabor.cloud/c-algorithmen/?demo=amr_route_demo).
Wähle die drei Varianten nacheinander. Die Zahlen an den Kanten des [Wegnetzes](../src/algorithmen/graphen/beispielgraph.h) sind Kosten ohne physikalische Einheit.
Die blauen Werte `d` zeigen die bisher ermittelten Kosten ab A. Die Zeichnung ist nicht maßstäblich.

![Bei freien Gängen ist der günstigste Weg A–C–D–F grün eingezeichnet. Die Kosten sind 4 + 1 + 2.](bilder/player-amr.png)

| Variante | Günstigster Weg | Rechnung | Besuchte Knoten bei Dijkstra | Bei A* |
| --- | --- | --- | --- | --- |
| Alle Gänge frei | A–C–D–F | 4 + 1 + 2 = 7 | 6 | 4 |
| D–F gesperrt | A–C–F | 4 + 6 = 10 | 6 | 5 |
| Ziel F abgetrennt | Kein Weg | Keine endlichen Kosten | 5 | 5 |

Bei freiem Netz hat A–C–F weniger Kanten als A–C–D–F. Trotzdem ist der Weg um drei Einheiten teurer.
Hier liegt der Unterschied zwischen der [Breitensuche](../src/algorithmen/graphen/bfs.c), die Kanten zählt, und [Dijkstra](../src/algorithmen/graphen/dijkstra.c), der Gewichte berücksichtigt.

### Was ändert A*?

Dijkstra wählt den offenen Knoten mit den kleinsten bisherigen Kosten `g`. A* berücksichtigt zusätzlich eine Schätzung `h` für den Restweg und wählt nach `g + h`.
In der [AMR-Demo](../src/anwendungen/robotik/amr_route_demo.c) gelten für A bis F die Schätzwerte `6, 6, 3, 2, 4, 0`.
Nach dem Start hat B den Wert `2 + 6 = 8` und C den Wert `4 + 3 = 7`. Dijkstra wählt B, A* wählt C.

Die [Suchfunktion](../lib/route.c) prüft `h(F) = 0` und für jede Kante `h(u) ≤ Kosten(u,v) + h(v)`.
Sperrungen entfernen Kanten. Für die verbleibenden Kanten gilt die Bedingung weiterhin.
Die Animation zeigt Dijkstra. Beide Verfahren verwenden denselben Suchkern. Die Zahl der besuchten Knoten allein belegt keinen Laufzeitvorteil.

### Wie lässt sich das Ergebnis unabhängig prüfen?

Die [Routentests](../tests/unit/test_route.c) vergleichen für alle 256 Sperrkombinationen der acht Gänge die Ergebnisse mit Floyd-Warshall.
Sie prüfen Dijkstra für alle Start-Ziel-Paare und A* mit den Schätzwerten für Ziel F.
Zum Nachvollziehen reichen zunächst drei Sonderfälle aus dem [Rückgabevertrag](../lib/route.h).

- **Start gleich Ziel** ergibt einen Knoten und Kosten 0.
- **Kante mit Gewicht 0** ist befahrbar. Erst `ROUTE_NO_EDGE` kennzeichnet einen fehlenden Gang.
- **Unerreichbares Ziel** ergibt `ROUTE_UNREACHABLE` und einen leeren Pfad. Ein alter Weg darf im Player nicht stehen bleiben.

**Lernziel erreicht**, wenn du beide Wegkosten nachrechnen, die erste Auswahl von B oder C erklären und das abgetrennte Ziel von einem Weg mit Kosten 0 unterscheiden kannst.

## Ideen für eigene Anschlussübungen

Für den ersten eigenen Versuch zeigt die [Entwicklerdokumentation](Entwicklerdoku.md#einen-eigenen-trace-erzeugen), wie du aus fünf Abstandswerten das Minimum bestimmst und den Verlauf im Player prüfst. Vergleiche anschließend den kleinsten Wert mit dem Median.

| Aufgabe | Ausgangspunkt | Selbstkontrolle |
| --- | --- | --- |
| Sensordaten in einem Ringpuffer sammeln und den Median bestimmen | [Queue](../src/algorithmen/datenstrukturen/queue.c) und [Insertionsort](../src/algorithmen/sortieren/insertionsort.c) | Nach mehr als 64 Schreib- und Lesevorgängen stimmt die Reihenfolge. Der Median von 498, 500, 3000, 501 und 499 mm ist 500 mm. |
| Zwischen zwei Stützstellen einer Fahrzeugkennlinie interpolieren | [Binäre Suche](../src/algorithmen/suchen/binaeresuche.c) | Exakte Stützstellen, Zwischenwerte und Eingaben außerhalb der Tabelle getrennt prüfen. |
| Radwege eines Differenzialantriebs auswerten | [Grundlagen](../src/grundlagen/) und [Einheiten in Namen](konventionen/namenskonventionen_fahrzeugtechnik_robotik.md) | Bei gleichen Radwegen bleibt die Richtung gleich. Bei entgegengesetzt gleichen Radwegen bleibt die Achsmitte im idealen Modell am Ort. |

[Zurück zur Projektübersicht](../README.md)
