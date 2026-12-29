/* player.js — generischer Trace-Player.
 * Lädt einen JSON-Trace, wählt anhand von trace.view einen Renderer aus
 * window.RENDERERS und steuert Wiedergabe (Play/Pause/Step/Tempo/Timeline).
 * Renderer-Vertrag:  factory(canvas, trace) -> { reset(), apply(event), draw() }
 */
(function () {
  "use strict";

  var canvas  = document.getElementById("canvas");
  var elStatus= document.getElementById("status");
  var elStep  = document.getElementById("step");
  var elTotal = document.getElementById("total");
  var elTL    = document.getElementById("timeline");
  var elSpeed = document.getElementById("speed");
  var elMeta  = document.getElementById("meta");
  var elSelect= document.getElementById("algo");
  var elFile  = document.getElementById("file");
  var btnPlay = document.getElementById("play");
  var btnFwd  = document.getElementById("fwd");
  var btnBack = document.getElementById("back");
  var btnReset= document.getElementById("reset");

  var trace = null, renderer = null;
  var cases = document.getElementById("cases");
  var loadId = 0;
  var caseSteps = [];

  // Jeder Knopf springt zum Ergebnis der Variante, die Timeline bleibt frei.
  function buildCases(events) {
    cases.replaceChildren();
    caseSteps = [];
    events.forEach(function (ev, i) {
      if (ev.t !== "sample" && ev.t !== "graphCase") return;
      var last = i + 1;
      if (ev.t === "graphCase") {
        while (last < events.length && events[last].t !== "graphCase" && events[last].t !== "done") last++;
      }
      var button = document.createElement("button");
      button.type = "button";
      button.textContent = ev.t === "sample" ? ev.id : ev.label;
      button.addEventListener("click", function () { pause(); seek(last); });
      caseSteps.push({ button: button, start: i + 1, end: last });
      cases.appendChild(button);
    });
    cases.hidden = caseSteps.length === 0;
  }
  var cursor = 0;          // 0 = Startzustand, k = nach events[0..k-1]
  var playing = false, timer = null;

  /* ---- Wiedergabe-Kern --------------------------------------------------- */

  function setTrace(t) {
    if (!Array.isArray(t.events) || !t.events.length) throw new Error("Keine Ereignisse");
    pause();
    trace = t;
    var factory = (window.RENDERERS || {})[t.view];
    if (!factory) {
      status("Kein Renderer für view=\"" + t.view + "\" vorhanden.");
      renderer = null; return;
    }
    canvas.hidden = t.view === "can01";
    document.getElementById("can01").hidden = !canvas.hidden;
    buildCases(t.events);
    renderer = factory(canvas, t);
    cursor = 0;
    elTotal.textContent = t.events.length;
    elTL.max = t.events.length;
    elMeta.textContent = t.titel + "  ·  " + t.events.length + " Schritte  ·  view: " + t.view;
    seek(caseSteps.length ? caseSteps[0].end : 0);
  }

  // Vollständiger Replay von init bis k (idempotent) — für Slider/Reset.
  function seek(k) {
    if (!renderer) return;
    k = Math.max(0, Math.min(k, trace.events.length));
    renderer.reset();
    for (var i = 0; i < k; i++) renderer.apply(trace.events[i]);
    cursor = k;
    renderer.draw();
    sync(cursor > 0 ? trace.events[cursor - 1] : null);
  }

  // Ein Schritt vor (inkrementell, schnell) — für Play/Step.
  function stepForward() {
    if (!renderer || cursor >= trace.events.length) { pause(); return; }
    var ev = trace.events[cursor];
    renderer.apply(ev);
    cursor++;
    renderer.draw();
    sync(ev);
    if (cursor >= trace.events.length) pause();
  }

  function sync(ev) {
    elStep.textContent = cursor;
    elTL.value = cursor;
    caseSteps.forEach(function (item, index) {
      var next = caseSteps[index + 1];
      item.button.setAttribute("aria-pressed", String(cursor >= item.start && (!next || cursor < next.start)));
    });
    // Die letzte Messung bzw. Wegbeschreibung auch nach „done“ lesbar lassen.
    if (ev && ev.t === "done" && cursor > 1 && (caseSteps.length || trace.events[cursor - 2].t === "note")) {
      ev = trace.events[cursor - 2];
    }
    status(describe(ev));
  }

  function play() {
    if (!renderer || cursor >= trace.events.length) return;
    playing = true; btnPlay.classList.add("active"); btnPlay.textContent = "⏸";
    schedule();
  }
  function pause() {
    playing = false; btnPlay.classList.remove("active"); btnPlay.textContent = "▶";
    if (timer) { clearTimeout(timer); timer = null; }
  }
  function schedule() {
    if (!playing) return;
    var sps = parseInt(elSpeed.value, 10) || 20;     // Schritte pro Sekunde
    timer = setTimeout(function () {
      stepForward();
      schedule();
    }, 1000 / sps);
  }

  /* ---- Statuszeile: Event -> deutscher Text ------------------------------ */

  function describe(ev) {
    if (!ev) return "Startzustand.";
    switch (ev.t) {
      case "sample": return ev.id + " · " + ev.requested_percent + " % → " + ev.command_percent + " % · " + ev.reason;
      case "graphCase": return ev.label;
      case "note":        return ev.text;
      case "done":        return "Fertig.";
      case "compare":     return "Vergleiche Position " + ev.i + " und " + ev.j + ".";
      case "swap":        return "Tausche Position " + ev.i + " und " + ev.j + ".";
      case "set":         return "Setze Position " + ev.i + " = " + ev.val + ".";
      case "highlight":   return "Hervorgehoben: " + (ev.idx || []).join(", ") + ".";
      case "markSorted":  return (trace && trace.view === "lotto")
                                 ? "Zahl " + (ev.i + 1) + " gezogen."
                                 : "Position " + ev.i + " ist endgültig einsortiert.";
      case "pointer":     return "Zeiger „" + ev.name + "“ → Position " + ev.i + ".";
      case "found":       return "Gefunden an Position " + ev.i + ".";
      case "addNode":     return "Neuer Knoten " + ev.id +
                                 (ev.val !== undefined ? " (Wert " + ev.val + ")" : "") + ".";
      case "removeNode":  return "Entferne Knoten " + ev.id + ".";
      case "addEdge":     return "Kante " + ev.from + " → " + ev.to +
                                 (ev.w !== undefined ? " (Gewicht " + ev.w + ")" : "") + ".";
      case "visit":       return "Besuche Knoten " + ev.id + ".";
      case "compareNode": return "Vergleiche mit Knoten " + ev.id + " (Wert " + ev.val + ").";
      case "bucket":      return "Bucket " + ev.idx + ": [" + (ev.ids || []).join(", ") + "].";
      case "frontier":    return "Warteschlange: [" + (ev.ids || []).join(", ") + "].";
      case "relax":       return "Relaxiere Kante " + ev.from + " → " + ev.to + " (Distanz " + ev.dist + ").";
      case "setDist":     return "Distanz von Knoten " + ev.id + " = " + ev.dist + ".";
      case "path":        return "Kürzester Pfad: " + (ev.ids || []).join(" → ") + ".";
      case "circuit":     return "Kombination " + ev.z + " / 128 — Lampe " + (ev.lampe ? "AN" : "aus") + ".";
      case "bitrow":      return "Reihe: " + ev.label + ".";
      case "bitcol":      return "Diese Bit-Spalte verknüpfen.";
      case "bitset":      return "Ergebnisbit = " + ev.val + ".";
      case "trow":        return "E1=" + ev.v[0] + ", E2=" + ev.v[1] + "  →  UND=" + ev.v[2] +
                                 ", ODER=" + ev.v[3] + ", XOR=" + ev.v[4] + ", NEG=" + ev.v[5] + ".";
      default:            return ev.t;
    }
  }

  function status(msg) { elStatus.textContent = msg || ""; }

  /* ---- Laden -------------------------------------------------------------- */

  function loadManifest() {
    fetch("traces/manifest.json")
      .then(function (r) { if (!r.ok) throw new Error("kein manifest"); return r.json(); })
      .then(function (m) {
        var groups = {};
        (m.algorithmen || []).forEach(function (a) {
          (groups[a.kategorie] = groups[a.kategorie] || []).push(a);
        });
        elSelect.innerHTML = "";
        Object.keys(groups).forEach(function (kat) {
          var og = document.createElement("optgroup");
          og.label = kat;
          groups[kat].forEach(function (a) {
            var o = document.createElement("option");
            o.value = a.datei; o.textContent = a.titel;
            og.appendChild(o);
          });
          elSelect.appendChild(og);
        });
        if (elSelect.options.length) {
          var requested = new URLSearchParams(location.search).get("demo");
          elSelect.value = requested + ".json";
          if (!elSelect.value) elSelect.selectedIndex = 0;
          loadTrace(elSelect.value);
        }
      })
      .catch(function () {
        status("Kein Manifest gefunden. Lade einen Trace über „Trace laden…“ " +
               "oder starte den Server mit  make web.");
      });
  }

  function loadTrace(datei) {
    var id = ++loadId;
    pause();
    fetch("traces/" + datei)
      .then(function (r) { return r.json(); })
      .then(function (t) { if (id === loadId) setTrace(t); })
      .catch(function () { if (id === loadId) status("Konnte traces/" + datei + " nicht laden."); });
  }

  /* ---- Bedienelemente ----------------------------------------------------- */

  btnPlay.addEventListener("click", function () { playing ? pause() : play(); });
  btnFwd .addEventListener("click", function () { pause(); stepForward(); });
  btnBack.addEventListener("click", function () { pause(); seek(cursor - 1); });
  btnReset.addEventListener("click", function () { pause(); seek(0); });
  elTL.addEventListener("input", function () { pause(); seek(parseInt(elTL.value, 10)); });
  elSelect.addEventListener("change", function () { loadTrace(elSelect.value); });
  elFile.addEventListener("change", function (e) {
    var f = e.target.files[0]; if (!f) return;
    var id = ++loadId;
    var rd = new FileReader();
    rd.onload = function () {
      if (id !== loadId) return;
      try { setTrace(JSON.parse(rd.result)); }
      catch (err) { status("Ungültiges JSON: " + err.message); }
    };
    rd.readAsText(f);
  });

  document.addEventListener("keydown", function (e) {
    if (e.target.closest("button, input, select")) return;
    if (e.key === " ")      { e.preventDefault(); playing ? pause() : play(); }
    else if (e.key === "ArrowRight") { pause(); stepForward(); }
    else if (e.key === "ArrowLeft")  { pause(); seek(cursor - 1); }
  });

  loadManifest();
})();
