# Trace-Schema

Ein **Trace** enthält den Anfangszustand und die Schritte eines Programms als JSON. Die 38 visualisierten Programme erzeugen ihn mit `--trace <datei>` über [`lib/trace.h`](../lib/trace.h). Ohne diese Option bleibt die Aufzeichnung inaktiv.

Die [Anwenderdokumentation](Anwenderdoku.md) erklärt die Wiedergabe. Die [Entwicklerdokumentation](Entwicklerdoku.md#einen-eigenen-trace-erzeugen) zeigt ein komplettes C-Programm mit Trace.

## Aufbau

Speichere das folgende Minimalbeispiel als `tausch.json` und öffne es über **Trace laden…**. Nach Schritt 2 stehen die Werte in der Reihenfolge 2, 5.

```json
{
  "algo":  "tausch",
  "titel": "Zwei Werte ordnen",
  "view":  "array",
  "init":  { "array": [5, 2] },
  "events": [
    { "t": "compare", "i": 0, "j": 1 },
    { "t": "swap",    "i": 0, "j": 1 },
    { "t": "markSorted", "i": 0 },
    { "t": "markSorted", "i": 1 },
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

Der [Player](../web/js/player.js) wendet beim Vorwärtsschritt genau ein Ereignis an. Beim Rückwärtsschritt und beim Verschieben der Zeitleiste baut er den Zustand von `init` bis zur gewünschten Position neu auf. Schritt 0 ist der Anfangszustand. Indizes beginnen bei 0.

Die Schaltfläche für `sample` springt zur jeweiligen Messung. Bei `graphCase` springt sie zum letzten Schritt der Variante vor der nächsten Variante oder vor `done`. Beim Laden zeigt der Player bereits das erste dieser Ergebnisse.

Das [Manifest](../web/traces/manifest.json) enthält pro Eintrag `kategorie`, `titel` und `datei`. Der Direktlink zum [AMR-Beispiel](https://unger-robotics.github.io/c_algorithmen/?demo=amr_route_demo) verwendet `?demo=amr_route_demo`. Der Player sucht `amr_route_demo.json` in der Auswahlliste. Fehlt die Kennung, wählt er den ersten Eintrag.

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

Die [CAN-01-Demo](../src/anwendungen/fahrzeugtechnik/can01_demo.c) übergibt elf Prüffälle nacheinander an `trace_can01`. Je Fall entsteht ein `sample`, anschließend genau ein `done` für die gesamte Datei. Die Ansicht gibt das C-Ergebnis wieder. Alle Zahlen bezeichnen simulierte Eingaben oder Ausgaben.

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

Jeder Trace endet mit genau einem `done`. [check-traces.py](../tools/check-traces.py) kontrolliert die Pflichtfelder, das Manifest, die Fallfolge und Sollwerte von CAN-01 sowie die drei Pfadergebnisse der AMR-Demo. Die Wegkosten prüfen die [Routentests](../tests/unit/test_route.c). Beim Laden über eine Datei bleiben die Daten im Browser.

## Trace erzeugen und prüfen

Für einen einzelnen Versuch genügt eine Datei unter `build/`. `python3 -m json.tool` prüft die JSON-Syntax.

```sh
make trace NAME=algorithmen/sortieren/bubblesort OUT=build/bubblesort.json
python3 -m json.tool build/bubblesort.json
```

Für die gesamte Sammlung erzeugt `make traces` die Dateien unter `web/traces/` neu. Prüfe sie anschließend mit `python3 tools/check-traces.py`. Bei einem Öffnungs- oder Schreibfehler muss das Programm mit Fehlerstatus enden. Eine teilweise geschriebene Datei vor einer Übernahme neu erzeugen.
