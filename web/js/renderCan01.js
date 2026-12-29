/* CAN-01 zeigt ausschließlich die von C berechneten Entscheidungen. */
(function () {
  "use strict";
  window.RENDERERS = window.RENDERERS || {};
  window.RENDERERS.can01 = function () {
    var sample;
    function reset() { sample = null; }
    function apply(event) {
      if (event.t === "sample") sample = event;
    }
    function show(id, value) { document.getElementById(id).textContent = value; }
    function draw() {
      show("sample-id", sample ? sample.id : "Start");
      show("sample-reason", sample ? sample.reason : "Wähle einen Prüffall.");
      show("received", sample ? (sample.has_sample ? "Ja" : "Nein") : "–");
      show("valid", sample ? (sample.is_sample_valid ? "Ja" : "Nein") : "–");
      show("distance", sample ? sample.distance_mm + " mm" : "–");
      show("age", sample ? sample.sample_age_ms + " ms" : "–");
      show("request", sample ? sample.requested_percent + " %" : "–");
      show("command", sample ? sample.command_percent + " %" : "–");
      document.getElementById("can01").dataset.state =
        !sample ? "start" : sample.command_percent > 0 ? "active" : "zero";
      document.getElementById("raw-hint").hidden = !sample || !!sample.has_sample;
    }
    return { reset: reset, apply: apply, draw: draw };
  };
})();
