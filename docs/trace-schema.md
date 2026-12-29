# Trace-Schema

Ein **Trace** ist eine JSON-Datei, die der Web-Player (`web/`) abspielt. Jeder
C-Algorithmus erzeugt sie mit `--trace <datei>` über die Bibliothek
[`lib/trace.h`](../lib/trace.h). Ohne das Flag laufen die `trace_*`-Aufrufe als
No-Op und das Programm verhält sich wie ein normales Terminal-Programm.

## Aufbau

```json
{
  "algo":  "bubblesort",
  "titel": "Bubblesort",
  "view":  "array",
  "init":  { "array": [5, 2, 8, 1, 9, 3] },
  "events": [
    { "t": "compare", "i": 0, "j": 1 },
    { "t": "swap",    "i": 0, "j": 1 },
    { "t": "markSorted", "i": 5 },
    { "t": "done" }
  ]
}
```

| Feld     | Bedeutung |
|----------|-----------|
| `algo`   | technischer Name (Dateiname ohne Endung) |
| `titel`  | Anzeigename im Player |
| `view`   | `"array"`, `"tree"`, `"graph"`, `"bits"`, `"schaltung"`, `"logik"`, `"lotto"` oder `"can01"` |
| `init`   | Startzustand (bei `array`: `{ "array": [...] }`; optional `labels` oder `layout`, sonst `{}`) |
| `events` | abspielbare Schrittfolge |

Der Player baut aus `init` den Anfangszustand und wendet die `events` der Reihe
nach an. Ein Slider/Step setzt den Cursor; gezeichnet wird durch erneutes
Abspielen von `init` bis zum Cursor (idempotenter Replay). **Unbekannte
Event-Typen werden ignoriert** (vorwärtskompatibel).

## Event-Typen

### universell (alle Sichten)
| `t` | Felder | Wirkung |
|-----|--------|---------|
| `note` | `text` | Erklärtext in der Statuszeile |
| `done` | — | Algorithmus fertig |

### view `array` — Sortieren, Suchen
| `t` | Felder | Wirkung | `trace.h` |
|-----|--------|---------|-----------|
| `compare` | `i`,`j` | zwei Balken vergleichen (gelb) | `trace_compare` |
| `swap` | `i`,`j` | Werte an `i`,`j` tauschen | `trace_swap` |
| `set` | `i`,`val` | Balken `i` auf `val` setzen | `trace_set` |
| `highlight` | `idx[]` | Indexmenge markieren (z. B. Pivot) | `trace_highlight` |
| `markSorted` | `i` | Balken `i` endgültig platziert (grün) | `trace_mark_sorted` |
| `pointer` | `name`,`i` | benannter Zeiger (`lo`,`hi`,`mid`) | `trace_pointer` |
| `found` | `i` | Treffer (Suche) | `trace_found` |

### view `tree` — verkettete Liste, Stack, Queue, BST, Hashtabelle
| `t` | Felder | Wirkung | `trace.h` |
|-----|--------|---------|-----------|
| `addNode` | `id`,`val`,`parent?`,`pos?` | Knoten anlegen (`pos`=`left`/`right`) | `trace_node` |
| `removeNode` | `id` | Knoten entfernen | `trace_remove_node` |
| `addEdge` | `from`,`to` | Kante (Listen-`next`/Baum-Kind) | `trace_edge` |
| `visit` | `id` | Knoten hervorheben | `trace_visit` |
| `compareNode` | `id`,`val` | Vergleich an Knoten (BST-Suche) | `trace_compare_node` |
| `bucket` | `idx`,`ids[]` | Hash-Bucket-Belegung | `trace_bucket` |

### view `graph` — BFS, DFS, Dijkstra
| `t` | Felder | Wirkung | `trace.h` |
|-----|--------|---------|-----------|
| `addNode` | `id`,`label`,`x?`,`y?` | Graph-Knoten (optionale feste Position) | `trace_gnode` |
| `addEdge` | `from`,`to`,`w?`,`dir?` | Kante (Gewicht, gerichtet) | `trace_gedge` |
| `visit` | `id` | Knoten besucht | `trace_visit` |
| `frontier` | `ids[]` | aktuelle Queue/Stack-Front | `trace_frontier` |
| `relax` | `from`,`to`,`dist` | Dijkstra-Kantenrelaxation | `trace_relax` |
| `setDist` | `id`,`dist` | Distanzlabel aktualisieren | `trace_set_dist` |
| `path` | `ids[]` | finalen Pfad hervorheben | `trace_path` |
| `graphCase` | `label` | neues Wegnetz beginnen und alle alten Knoten, Wege und Kosten löschen | `trace_graph_case` |

Bei der [AMR-Demo](../src/anwendungen/robotik/amr_route_demo.c) trennt `graphCase` die drei Varianten. Im letzten Fall folgt auf die erfolglose Suche eine Meldung ohne `path`. Bei Start gleich Ziel wäre dagegen eine einzelne ID ein gültiger Pfad. Der interne Anfangswert 1 000 000 000 erscheint im Graphen als ∞.

### Ansicht `can01`

Ein [CAN-01-Aufruf](../src/anwendungen/fahrzeugtechnik/can01_demo.c) erzeugt mit `trace_can01` genau ein Ereignis `sample`. Die Ansicht gibt das C-Ergebnis wieder. Alle Zahlen bezeichnen simulierte Eingaben oder Ausgaben.

| Feld | Bedeutung |
|---|---|
| `id` | T01 bis T07, Z01 bis Z03 oder T08 |
| `has_sample`, `is_sample_valid` | Empfang und Signalqualität, je 0 oder 1 |
| `distance_mm`, `sample_age_ms` | Abstand in mm und Alter in ms. Bei fehlendem Empfang sind dies unbenutzte Restwerte. |
| `requested_percent`, `command_percent` | Fahrwunsch und berechneter Sollwert in Prozent |
| `reason` | Begründung aus dem C-Programm |

### Weitere Ansichten

| Ansicht | Felder und Ereignisse |
|---|---|
| `bits` | `bitrow` mit `id`, `label` und `bits[]` legt eine Reihe an. `bitcol` markiert `col`. `bitset` ändert `val` an `id` und `col`. −1 bezeichnet eine leere Zelle. |
| `logik` | `trow` hängt `v[]` mit E1, E2, UND, ODER, XOR und der Negation von E1 an. |
| `schaltung` | `circuit` enthält die Nummer `z`, die Schalterstellungen `s[]` und den Zustand `lampe`. |
| `lotto` | `init.array` enthält 1 bis 49. Ein Ereignis `markSorted` mit Index `i` markiert die Zahl `i + 1`. Ziehen mit Zurücklegen erlaubt Wiederholungen. |

Jeder Trace endet mit genau einem `done`. [check-traces.py](../tools/check-traces.py) prüft zusätzlich die Fallfolge und Ergebnisse beider Fachanwendungen. Beim Laden über eine Datei bleiben die Daten im Browser.

## Trace erzeugen

```sh
make trace NAME=algorithmen/sortieren/bubblesort OUT=web/traces/bubblesort.json
python3 -m json.tool web/traces/bubblesort.json   # validieren
```
