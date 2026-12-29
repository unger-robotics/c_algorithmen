---
titel: "Code-Kommentar-Konventionen: Fahrzeugtechnik und Robotik"
typ: referenz
tags: [kommentare, doxygen, misra, python, ros2]
verwandt: ["[[namenskonventionen_fahrzeugtechnik_robotik]]"]
status: überarbeitet
datum: 2026-12-29
---

# Code-Kommentar-Konventionen: Fahrzeugtechnik und Robotik

**Ausgabe 3 · 29. Dezember 2026** · Projektleitfaden für C17, C++17 und Python 3

**Leitfrage – Was muss beim Aufruf einer Funktion bekannt sein, damit ihr Ergebnis richtig verwendet wird?**

Ein guter Schnittstellenkommentar nennt Bedeutung, Einheit, Bezug, gültigen Bereich und Fehlerreaktion. Im Funktionskörper erklärt ein kurzer Kommentar die technische Entscheidung. Die Schreibweise der Bezeichner folgt den [Namenskonventionen](namenskonventionen_fahrzeugtechnik_robotik.md).

## 1. Was gehört wohin?

| Ort | Inhalt | Beispiel |
| --- | --- | --- |
| Name | Größe und Einheit | `sample_age_ms` |
| Schnittstelle | Vertrag zwischen Aufrufer und Funktion | „Gültig bis einschließlich 30 ms, sofern ein Zeitstempel vorliegt.“ |
| Implementierung | Grund für eine Entscheidung | „Zeitstempel beim Empfang erfassen, damit die Warteschlangenzeit mitzählt.“ |
| Anforderung oder Versuchsbericht | Herkunft eines Grenzwerts | Gewählte Laborgrenze, Messung mit Versuchs-ID oder Datenblatt mit Revision und Seite |
| Test | Eingabe und erwartetes Verhalten | Bei 29, 30 und 31 ms jeweils wahr, wahr und falsch |

Die 30 ms sind ein Beispiel. Eine Hauptschleife mit 100 Hz hat eine Sollperiode von 10 ms. Welche Verzögerung zulässig ist, hängt zusätzlich von Sensor, Übertragung und geforderter Reaktion ab.

## 2. C und C++ mit Doxygen

**Doxygen** erzeugt aus markierten Kommentaren eine Dokumentation. Für öffentliche Schnittstellen verwendet dieses Projekt `/** … */` oder `///`, für kurze Begründungen im Code `//`. Bei getrennter Deklaration und Definition liegt der Vertrag am öffentlichen Header. Doppelte Beschreibungen können auseinanderlaufen.

### Rückverfolgbarkeit nach Automotive SPICE

Automotive SPICE ist ein Modell zur Bewertung von Entwicklungsprozessen. Version 4.0, SWE.3.BP4, unterscheidet drei Beziehungen. Für alle drei ist die inhaltliche Konsistenz zu prüfen.

| Beziehung | Formulierung im Prozessmodell |
| --- | --- |
| Feinentwurf ↔ Softwarearchitektur | In beiden Richtungen nachvollziehbar |
| Entwickelte Softwareeinheit ↔ Feinentwurf | In beiden Richtungen nachvollziehbar |
| Feinentwurf und Softwareanforderung | Rückverfolgbarkeit, im betreffenden Satz ohne ausdrücklichen Zusatz „bidirektional“ |

Eine Kennung im Kommentar erleichtert die Suche. Für die fachliche Prüfung müssen auch Entwurf, Implementierung, Test und tatsächliches Testergebnis zusammenpassen. Das folgende Beispiel zeigt nur die Verknüpfung von Anforderung, Code und Test.

### Durchgängiges Beispiel für C++17 und Doxygen ab 1.16.0

Die Funktion begrenzt eine Anforderung für die **Vorwärtsfahrt**. Ein leerer Rückgabewert meldet ungültige Daten. Die Reaktion des Gesamtsystems muss separat festgelegt werden. Alle Kennungen und Zahlen sind Beispiele.

```cpp
/** @file brake_request.cpp
 *  @brief Rechenbeispiel zur Begrenzung einer Bremsanforderung.
 */
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <optional>

/** @requirement REQ-042 Bremsanforderung bei Vorwärtsfahrt
 *  Für endliche Eingaben mit Untergrenze <= 0 ist die Anforderung
 *  auf das geschlossene Intervall von Untergrenze bis 0 zu begrenzen.
 *  Für alle anderen Eingaben ist ein leerer Wert zurückzugeben.
 */

/**
 * @brief Begrenzt die Längsbeschleunigung bei Vorwärtsfahrt.
 * @param[in] requested_accel_mps2 Sollwert in m/s², x positiv nach vorn.
 * @param[in] min_accel_mps2 Untergrenze in m/s², höchstens null.
 * @return Begrenzter Sollwert in m/s² oder leer bei ungültiger Eingabe.
 * @satisfies REQ-042 Prüft Eingaben vor der Begrenzung.
 */
std::optional<double> clamp_brake_request(
  double requested_accel_mps2, double min_accel_mps2)
{
  // NaN ist ungeordnet. Eine positive Untergrenze vertauscht die Grenzen.
  if (!std::isfinite(requested_accel_mps2) ||
    !std::isfinite(min_accel_mps2) || min_accel_mps2 > 0.0)
  {
    return std::nullopt;
  }
  return std::clamp(requested_accel_mps2, min_accel_mps2, 0.0);
}

/**
 * @brief Prüft Grenzen, Zwischenwerte und ungültige Eingaben.
 * @verifies REQ-042 Prüft das beobachtbare Rückgabeverhalten.
 */
void test_brake_request()
{
  const double nan_value = std::numeric_limits<double>::quiet_NaN();
  const double infinity = std::numeric_limits<double>::infinity();
  assert(clamp_brake_request(-9.0, -8.0) == -8.0);
  assert(clamp_brake_request(-8.0, -8.0) == -8.0);
  assert(clamp_brake_request(-5.0, -8.0) == -5.0);
  assert(clamp_brake_request(0.0, -8.0) == 0.0);
  assert(clamp_brake_request(2.0, -8.0) == 0.0);
  assert(clamp_brake_request(-5.0, 0.0) == 0.0);
  assert(!clamp_brake_request(-5.0, 8.0));
  assert(!clamp_brake_request(nan_value, -8.0));
  assert(!clamp_brake_request(-5.0, nan_value));
  assert(!clamp_brake_request(infinity, -8.0));
  assert(!clamp_brake_request(-5.0, -infinity));
}

/**
 * @brief Führt die Prüffälle für die Bremsanforderung aus.
 * @return 0, wenn alle Prüfungen bestanden sind.
 */
int main()
{
  test_brake_request();
  return 0;
}
```

Speichere das Beispiel als `brake_request.cpp`. Übersetze es ohne `NDEBUG`, damit die Prüfungen mit `assert` aktiv bleiben. Bei Erfolg endet das Programm ohne Ausgabe mit dem Rückgabewert 0.

```bash
c++ -std=c++17 -Wall -Wextra brake_request.cpp -o brake_request && ./brake_request
```

**Warum vorab prüfen?** Für `std::clamp` darf die Untergrenze die Obergrenze nicht überschreiten. Bei vertauschten Grenzen ist das Verhalten undefiniert. Ein einzelner beobachteter Rückgabewert wäre keine verlässliche Vorhersage. Ein gültiger Wert von 0 m/s² und ein fehlender Wert müssen unterscheidbar bleiben.

**Ältere Doxygen-Versionen** können eine eigene Liste über einen Alias im Doxyfile erzeugen. Dazu die drei neuen Befehle im Beispiel durch passende Listeneinträge wie `@req REQ-042 Implementierung` ersetzen. Die Liste unterscheidet die Rollen nur über den eingetragenen Text.

```text
ALIASES += "req=\xrefitem req \"Anforderung\" \"Anforderungen\""
```

### MISRA-Abweichungen

MISRA umfasst Regeln für die Softwareentwicklung in C und C++. Maßgeblich sind Ausgabe, Projektvorgaben und die im Projekt geltende Einstufung nach *MISRA Compliance:2020*.

| Einstufung | Umgang mit einem Verstoß |
| --- | --- |
| Mandatory | Keine Abweichung zulässig. |
| Required | Nur im Rahmen einer formal begründeten und genehmigten Abweichung. |
| Advisory | Verstoß erfassen und bewerten. Allein aus dieser Einstufung folgt kein formeller Abweichungsbericht. |

Beispiel für einen Verweis im Code, sofern ein entsprechender Bericht existiert.

```c
/* DEV-012 zu MISRA C:2025 Rule 11.4
 * Die Hardware gibt die Registeradresse vor.
 * Geltungsbereich und Prüfauflagen siehe Abweichungsbericht DEV-012. */
```

Der Bericht hält Umstände, Begründung, Risiken, Maßnahmen und Auflagen fest. Ein Kommentar allein genehmigt keine Ausnahme. Die Polyspace-Dokumentation zu Regel 11.4 zeigt, warum die Ausgabe wichtig ist. Sie beschreibt für 2023 eine Empfehlung zu Ganzzahl- und Objektzeigerkonvertierungen, für 2025 eine strengere Formulierung mit arithmetischen Typen.

## 3. Python mit Docstrings

Ein **Docstring** ist die erste Zeichenkette eines Moduls, einer Klasse oder Funktion. PEP 257 empfiehlt für Funktionen eine knappe Aufforderung. Hier folgen darauf die Google-Abschnitte `Args`, `Returns` und `Raises`. Typannotationen beschreiben die erwarteten Typen. Die Werteprüfung bleibt Aufgabe des Codes.

### Gierrate im kinematischen Einspurmodell

Das Modell fasst die beiden Vorderräder zu einem virtuellen Rad zusammen. Dessen Lenkwinkel ist weder der Lenkradwinkel noch generell der arithmetische Mittelwert beider Radwinkel. Für die Mitte der Hinterachse gilt bei reinem Rollen die Beziehung $\dot{\psi} = v_x \tan(\delta)/L$.

```python
"""Berechne die Gierrate eines Fahrzeugs mit Vorderradlenkung."""

import math


def compute_yaw_rate(
    velocity_mps: float, steering_angle_rad: float, wheelbase_m: float
) -> float:
    """Berechne die Gierrate für reines Rollen ohne Schräglauf.

    Args:
        velocity_mps: Geschwindigkeit an der Hinterachsmitte in m/s,
            vorwärts positiv, rückwärts negativ.
        steering_angle_rad: Winkel des virtuellen Vorderrads in rad,
            links positiv, Betrag kleiner als π/2.
        wheelbase_m: Positiver Radstand in m.

    Returns:
        Gierrate in rad/s um die nach oben gerichtete z-Achse.
        Bei Vorwärtsfahrt und Linkseinschlag ist sie positiv.

    Raises:
        ValueError: Bei nicht endlichen Werten, ungültiger Geometrie
            oder einem nicht endlichen Ergebnis.
    """
    inputs = (velocity_mps, steering_angle_rad, wheelbase_m)
    if not all(math.isfinite(value) for value in inputs):
        raise ValueError("Alle Eingaben müssen endlich sein.")
    if wheelbase_m <= 0.0:
        raise ValueError("Der Radstand muss positiv sein.")
    if abs(steering_angle_rad) >= math.pi / 2:
        raise ValueError("Der Winkelbetrag muss kleiner als π/2 sein.")

    yaw_rate_radps = velocity_mps * math.tan(steering_angle_rad) / wheelbase_m
    if not math.isfinite(yaw_rate_radps):
        raise ValueError("Die Gierrate ist nicht endlich.")
    return yaw_rate_radps
```

**Rechenprobe** – Mit 2 m/s, 2,5 m Radstand und 0,6 rad Lenkwinkel ergibt sich rund 0,5473 rad/s. Die Näherung mit dem Winkel anstelle seines Tangens liefert 0,4800 rad/s, also rund 12,3 % weniger, bezogen auf den Modellwert. Bei −2 m/s kehrt sich das Vorzeichen um. Die Grenze π/2 schützt vor der Singularität der Formel. Der tatsächliche mechanische Anschlag ist gesondert zu prüfen.

Für einen Roboter mit Differenzialantrieb gilt eine andere Kinematik. Dort bestimmen die Differenz der Radgeschwindigkeiten und die Spurweite die Gierrate.

## 4. Prüfung und Pflege

- **Warum festhalten.** Ein Kommentar wie „Zeitstempel vor dem Filtern erfassen, damit die Filterlaufzeit sichtbar bleibt“ ist auch bei einer späteren Änderung hilfreich.
- **Annahmen belegen.** Werte als gemessen, aus einem Datenblatt übernommen oder für das Beispiel gewählt kennzeichnen. Bei Messungen Datum, Messpunkt und Versuchs-ID angeben.
- **Altcode entfernen.** Git erhält die Historie. Änderungen mit `TODO(AMR-17)` und bekannte Fehler mit `FIXME(AMR-18)` an ein konkretes Ticket binden. Die Nummern sind Platzhalter.
- **Grenzen testen.** Gültige Grenzwerte, knapp außerhalb liegende Werte, falsche Vorzeichen, NaN („keine Zahl“) und Unendlichkeit berücksichtigen. Kommentare bei geänderter Fehlerreaktion mitprüfen.

### Doxyfile für die Dokumentationsprüfung

Mit `make doku` werden die öffentlichen Header unter `lib/` nach dem [Doxyfile](../../tests/konventionen/Doxyfile) geprüft. Das [Prüfskript](../../tools/check-docs.py) vergleicht danach die Funktionsnamen in den Headern mit dem XML-Index und verlangt eine Kurzbeschreibung pro Funktion. Dazu gehören die Beschreibung mit `@file`, die gültigen Parameter und bei Rückgabewerten ein `@return`. Ein Beispiel ist [route.h](../../lib/route.h). Für die automatische Prüfung steht jeder Funktionsname am Anfang einer eigenen Deklaration mit dem Rückgabetyp in derselben Zeile.

### Python mit Ruff

Die [Ruff-Regeln](../../ruff.toml) prüfen Namen und Docstrings nach dem Google-Stil. `make konventionen` verbindet die Prüfung mit clang-tidy und Doxygen. Für die fachliche Bedeutung bleiben Rechenproben und Grenztests erforderlich.

## Quellen und Reichweite

- [VDA QMC · Automotive SPICE 4.0](https://vda-qmc.de/wp-content/uploads/2023/12/Automotive-SPICE-PAM-v40.pdf#page=50), SWE.3.BP4, insbesondere Hinweise 8 und 9.
- Doxygen-Handbuch zu [Anforderungen](https://www.doxygen.nl/manual/requirements.html), [Neuerungen in 1.16.0](https://www.doxygen.nl/manual/changelog.html#log_1_16_0) und [Warnungen](https://www.doxygen.nl/manual/config.html#cfg_warnings).
- [MISRA Compliance:2020](https://misra.org.uk/app/uploads/2021/06/MISRA-Compliance-2020.pdf), Abschnitte 4 und 5. Ergänzend die Werkzeugdokumentation zu Regel 11.4 für [C:2023](https://www.mathworks.com/help/bugfinder/ref/misrac2023rule11.4.html) und [C:2025](https://www.mathworks.com/help/bugfinder/ref/misrac2025rule11.4.html).
- [C++ · std::clamp](https://en.cppreference.com/cpp/algorithm/clamp), [Python · math.isfinite](https://docs.python.org/3/library/math.html#math.isfinite).
- [PEP 257](https://peps.python.org/pep-0257/), [Google Python Style Guide](https://google.github.io/styleguide/pyguide.html#38-comments-and-docstrings), [Ruff · Docstring-Stil festlegen](https://docs.astral.sh/ruff/settings/#lint_pydocstyle_convention).
- [MathWorks · bicycleKinematics](https://www.mathworks.com/help/nav/ref/bicyclekinematics.html) und [ROS REP 103](https://www.ros.org/reps/rep-0103.html#axis-orientation) für Modellbezug und Achsen.

Die vollständigen MISRA-Sprachregelwerke und ISO 26262 lagen für diese Prüfung nicht vor. Die Laborbeispiele dienen der Softwareprüfung und begründen keine Freigabe für den Fahrzeugbetrieb.
