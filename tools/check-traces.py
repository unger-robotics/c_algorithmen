#!/usr/bin/env python3
"""Prüfe Trace-Schema, Manifest und Vollständigkeit der Demo-Traces."""

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TRACES = ROOT / "web" / "traces"
SRC = ROOT / "src"

# erlaubte views = die im Frontend registrierten Renderer
VIEWS = {"can01", "array", "tree", "graph", "bits", "logik", "lotto", "schaltung"}

errors = []


def err(msg):
    """Sammle einen Fehler für die Gesamtausgabe."""
    errors.append(msg)


def check_examples(name, events):
    """Prüfe die Ergebnisse der beiden Anwendungen im tatsächlich gezeigten Trace."""
    if name == "can01_demo":
        expected = {"T01": 0, "T02": 50, "T03": 0, "T04": 0, "T05": 0,
                    "T06": 0, "T07": 0, "Z01": 50, "Z02": 50, "Z03": 0, "T08": 37}
        rows = [e for e in events if e["t"] == "sample"]
        if [e.get("id") for e in rows] != list(expected):
            err("CAN-01: Fallfolge weicht vom Lernplan ab")
            return
        for row in rows:
            valid = row.get("has_sample") == 1 and row.get("is_sample_valid") == 1
            if not all(type(row.get(k)) is int and row[k] >= 0 for k in (
                    "distance_mm", "sample_age_ms", "requested_percent", "command_percent")):
                err(f"CAN-01: unvollständige Messung {row}")
                continue
            allowed = valid and row["distance_mm"] > 200 and row["sample_age_ms"] < 50
            command = row["requested_percent"] if allowed else 0
            if not row.get("reason") or row["command_percent"] != command or command != expected[row["id"]]:
                err(f"CAN-01: falsche Entscheidung {row}")
    elif name == "amr_route_demo":
        paths = []
        for event in events:
            if event["t"] == "graphCase":
                paths.append([])
            elif event["t"] == "path" and paths:
                paths[-1].append(event.get("ids"))
        if paths != [[[0, 2, 3, 5]], [[0, 2, 5]], []]:
            err(f"AMR: unerwartete Pfade {paths}")


def check_trace(path):
    """Prüfe Felder und Ereignisse einer einzelnen JSON-Datei."""
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (json.JSONDecodeError, UnicodeDecodeError) as e:
        err(f"{path.name}: kein gueltiges JSON ({e})")
        return
    if not isinstance(data, dict) or data.get("algo") != path.stem:
        err(f"{path.name}: Dateiname und Algorithmus passen nicht zusammen")
        return
    for field, typ in (("algo", str), ("titel", str), ("view", str),
                       ("init", dict), ("events", list)):
        if field not in data:
            err(f"{path.name}: Pflichtfeld '{field}' fehlt")
        elif not isinstance(data[field], typ):
            err(f"{path.name}: Feld '{field}' hat falschen Typ "
                f"(erwartet {typ.__name__})")
    if isinstance(data.get("view"), str) and data["view"] not in VIEWS:
        err(f"{path.name}: unbekannte view '{data['view']}' "
            f"(erlaubt: {', '.join(sorted(VIEWS))})")
    events = data.get("events")
    if isinstance(events, list):
        if not events:
            err(f"{path.name}: 'events' ist leer")
        for i, ev in enumerate(events):
            if not isinstance(ev, dict) or not isinstance(ev.get("t"), str):
                err(f"{path.name}: event[{i}] hat kein String-Feld 't'")
                return
        check_examples(path.stem, events)
        if [i for i, ev in enumerate(events) if ev["t"] == "done"] != [len(events) - 1]:
            err(f"{path.name}: kein abschliessendes 'done'-Event")


def main():
    """Vergleiche Traces, Manifest und Quellprogramme."""
    if not TRACES.is_dir():
        err("web/traces/ fehlt — erst 'make traces' ausfuehren")
        print("\n".join(errors))
        return 1

    trace_files = sorted(p for p in TRACES.glob("*.json")
                         if p.name != "manifest.json")

    # 1. Schema je Trace
    for p in trace_files:
        check_trace(p)

    # 2. Manifest-Konsistenz
    manifest = TRACES / "manifest.json"
    referenced = set()
    if not manifest.exists():
        err("manifest.json fehlt")
    else:
        try:
            m = json.loads(manifest.read_text(encoding="utf-8"))
            for a in m.get("algorithmen", []):
                datei = a.get("datei")
                if not isinstance(datei, str) or datei in referenced:
                    err(f"manifest: ungültiger oder doppelter Dateiname {datei}")
                    continue
                referenced.add(datei)
                if not (TRACES / datei).exists():
                    err(f"manifest: verweist auf fehlende Datei '{datei}'")
                for key in ("kategorie", "titel", "datei"):
                    if not a.get(key):
                        err(f"manifest: Eintrag ohne '{key}': {a}")
        except json.JSONDecodeError as e:
            err(f"manifest.json: kein gueltiges JSON ({e})")
    for p in trace_files:
        if p.name not in referenced:
            err(f"{p.name}: existiert, ist aber nicht im Manifest")

    # 3. gen-traces-Vollstaendigkeit: jede tracende Quelle hat einen Trace
    have = {p.stem for p in trace_files}
    stems = set()
    for src in sorted(SRC.rglob("*.c")):
        text = src.read_text(encoding="utf-8", errors="replace")
        if "trace_begin(" not in text:
            continue
        if src.stem in stems:
            err(f"Doppelter Trace-Name im Quellcode: {src.stem}")
        stems.add(src.stem)
        if src.stem not in have:
            err(f"{src.relative_to(ROOT)}: kein "
                f"{src.stem}.json — run-Zeile in tools/gen-traces.sh fehlt?")

    if errors:
        print(f"check-traces: {len(errors)} Problem(e):")
        for e in errors:
            print("  -", e)
        return 1
    print(f"check-traces: {len(trace_files)} Traces ok, "
          f"Manifest und gen-traces vollstaendig.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
