---
titel: "Code-Kommentar-Konventionen: Fahrzeugtechnik und Robotik"
typ: referenz
tags: [kommentare, doxygen, misra, python, ros2]
verwandt: ["[[namenskonventionen_fahrzeugtechnik_robotik]]"]
status: überarbeitet
datum: 2027-01-01
---

# Code-Kommentar-Konventionen: Fahrzeugtechnik und Robotik

**Ausgabe 4 · 1. Januar 2027** · Projektleitfaden für C17, C++17 und Python 3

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

**Doxygen** erzeugt aus markierten Kommentaren eine Dokumentation. Anforderungen kennt es seit Version 1.16.0 vom 05.01.2026 (van Heesch o. J.a, Abschn. Release 1.16.0), `@satisfies` verweist vom Code auf die Anforderung und `@verifies` vom Test (van Heesch o. J.b). Für öffentliche Schnittstellen verwendet dieses Projekt `/** … */` oder `///`, für kurze Begründungen im Code `//`. Bei getrennter Deklaration und Definition steht der Vertrag im öffentlichen Header. Doppelte Beschreibungen können auseinanderlaufen.

### Rückverfolgbarkeit nach Automotive SPICE

Automotive SPICE ist ein Modell zur Bewertung von Entwicklungsprozessen. Version 4.1 unterscheidet in SWE.3.BP4 drei Beziehungen. Für alle drei ist die inhaltliche Konsistenz zu prüfen (VDA 2026, S. 49):

| Beziehung | Formulierung im Prozessmodell |
| --- | --- |
| Feinentwurf ↔ Softwarearchitektur | In beiden Richtungen nachvollziehbar |
| Entwickelte Softwareeinheit ↔ Feinentwurf | In beiden Richtungen nachvollziehbar |
| Feinentwurf und Softwareanforderung | Rückverfolgbarkeit, im betreffenden Satz ohne ausdrücklichen Zusatz „bidirektional“ |

Eine Kennung im Kommentar erleichtert die Suche, der Verweis allein belegt aber keine Konsistenz (VDA 2026, S. 49, Note 10). Für die fachliche Prüfung müssen auch Entwurf, Implementierung, Test und tatsächliches Testergebnis zusammenpassen. Das folgende Beispiel zeigt nur die Verknüpfung von Anforderung, Code und Test.

### Durchgängiges Beispiel für C++17 und Doxygen ab 1.16.0

Die Funktion begrenzt eine Anforderung für die **Vorwärtsfahrt**. Ein leerer Rückgabewert meldet ungültige Daten. Die Reaktion des Gesamtsystems muss separat festgelegt werden. Alle Kennungen und Zahlen im folgenden Code sind Beispiele:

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

**Warum vorab prüfen?** Für `std::clamp` darf die Untergrenze die Obergrenze nicht überschreiten. Bei vertauschten Grenzen ist das Verhalten undefiniert (cppreference.com o. J.). Ein einzelner beobachteter Rückgabewert wäre keine verlässliche Vorhersage. Ein gültiger Wert von 0 m/s² und ein fehlender Wert müssen unterscheidbar bleiben.

**Ältere Doxygen-Versionen** können eine eigene Liste über einen Alias im Doxyfile erzeugen. Dazu die drei neuen Befehle im Beispiel durch passende Listeneinträge wie `@req REQ-042 Implementierung` ersetzen. Die Liste unterscheidet die Rollen nur über den eingetragenen Text.

```text
ALIASES += "req=\xrefitem req \"Anforderung\" \"Anforderungen\""
```

### MISRA-Abweichungen

MISRA umfasst Regeln für die Softwareentwicklung in C und C++. Maßgeblich sind Ausgabe, Projektvorgaben und die nach *MISRA Compliance:2020* im Projekt geltende Einstufung (MISRA 2020, S. 15):

| Einstufung | Umgang mit einem Verstoß |
| --- | --- |
| Mandatory | Keine Abweichung zulässig. |
| Required | Nur im Rahmen einer formal begründeten und genehmigten Abweichung. |
| Advisory | Verstoß erfassen und bewerten. Allein aus dieser Einstufung folgt kein formeller Abweichungsbericht. |

Beispiel für einen Verweis im Code, sofern ein entsprechender Bericht existiert:

```c
/* DEV-012 zu MISRA C:2025 Rule 11.4
 * Die Hardware gibt die Registeradresse vor.
 * Geltungsbereich und Prüfauflagen siehe Abweichungsbericht DEV-012. */
```

Der Bericht hält Umstände, Begründung, Risiken, Maßnahmen und Auflagen fest (MISRA 2020, S. 12). Ein Kommentar allein genehmigt keine Ausnahme. Die Polyspace-Dokumentation zu Regel 11.4 zeigt, warum die Ausgabe wichtig ist. Für 2023 rät die Regel von Konvertierungen zwischen Objektzeigern und Ganzzahltypen ab und ist als Advisory eingestuft (MathWorks 2026a). Für 2025 verbietet sie Konvertierungen zwischen Objektzeigern und arithmetischen Typen und ist Required (MathWorks 2026b).

## 3. Python mit Docstrings

Ein **Docstring** ist eine Zeichenkette als erste Anweisung eines Moduls, einer Klasse oder Funktion. PEP 257 empfiehlt für Funktionen eine knappe Aufforderung (Goodger & van Rossum 2001, Abschn. One-line Docstrings). Hier folgen darauf die Abschnitte `Args`, `Returns` und `Raises` aus dem Stil von Google (Google o. J., Abschn. 3.8.3). Typannotationen beschreiben die erwarteten Typen. Die Werteprüfung bleibt Aufgabe des Codes. Im Beispiel erkennt `math.isfinite` Unendlichkeit und NaN (Python Software Foundation 2027).

### Gierrate im kinematischen Einspurmodell

Das Modell fasst die beiden Vorderräder zu einem virtuellen Rad zusammen. Dessen Lenkwinkel ist weder der Lenkradwinkel noch generell der arithmetische Mittelwert beider Radwinkel. Für die Mitte der Hinterachse gilt bei reinem Rollen die Beziehung $\dot{\psi} = v_x \tan(\delta)/L$ (Corke 2023, S. 130–131). Die Achsen folgen ROS: x nach vorn, y nach links, z nach oben (Foote & Purvis 2010, Abschn. Axis Orientation).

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

Für einen Roboter mit Differenzialantrieb gilt eine andere Kinematik. Dort bestimmen die Differenz der Radgeschwindigkeiten und die Spurweite die Gierrate (Corke 2023, S. 142–143).

## 4. Prüfung und Pflege

- **Warum festhalten.** Ein Kommentar wie „Zeitstempel vor dem Filtern erfassen, damit die Filterlaufzeit sichtbar bleibt“ ist auch bei einer späteren Änderung hilfreich.
- **Annahmen belegen.** Werte als gemessen, aus einem Datenblatt übernommen oder für das Beispiel gewählt kennzeichnen. Bei Messungen Datum, Messpunkt und Versuchs-ID angeben.
- **Altcode entfernen.** Git erhält die Historie. Änderungen mit `TODO(AMR-17)` und bekannte Fehler mit `FIXME(AMR-18)` an ein konkretes Ticket binden. Die Nummern sind Platzhalter.
- **Grenzen testen.** Gültige Grenzwerte, knapp außerhalb liegende Werte, falsche Vorzeichen, NaN („keine Zahl“) und Unendlichkeit berücksichtigen. Kommentare bei geänderter Fehlerreaktion mitprüfen.

### Doxyfile für die Dokumentationsprüfung

Mit `make doku` werden die öffentlichen Header unter `lib/` nach dem [Doxyfile](../../tests/konventionen/Doxyfile) geprüft. Das [Prüfskript](../../tools/check-docs.py) vergleicht danach die Funktionsnamen in den Headern mit dem XML-Index und verlangt eine Kurzbeschreibung pro Funktion. Dazu gehören die Beschreibung mit `@file`, die gültigen Parameter und bei Rückgabewerten ein `@return`. Ein Beispiel ist [route.h](../../lib/route.h). Für die automatische Prüfung steht jeder Funktionsname am Anfang einer eigenen Deklaration mit dem Rückgabetyp in derselben Zeile.

### Python mit Ruff

Die [Ruff-Regeln](../../ruff.toml) prüfen Namen und Docstrings nach dem Google-Stil. `convention` schaltet die Regeln ab, die nicht zu diesem Stil gehören (Astral o. J.). `make konventionen` verbindet die Prüfung mit clang-tidy und Doxygen. Für die fachliche Bedeutung bleiben Rechenproben und Grenztests erforderlich.

## 5. Reichweite

Die vollständigen MISRA-Sprachregelwerke und ISO 26262 lagen für diese Prüfung nicht vor. Die Laborbeispiele dienen der Softwareprüfung und begründen keine Freigabe für den Fahrzeugbetrieb.

# Quellen

Alle Webseiten abgerufen am 01.01.2027.

Astral (o. J.): *Ruff: Settings.* Gelesen ist der Abschnitt lint.pydocstyle. Online unter [docs.astral.sh](https://docs.astral.sh/ruff/settings/#lint_pydocstyle_convention).

Corke, P. (2023): *Robotics, Vision and Control. Fundamental Algorithms in Python.* 3. Aufl. Cham: Springer. DOI 10.1007/978-3-031-06469-2.

cppreference.com (o. J.): *std::clamp.* Online unter [cppreference.com](https://en.cppreference.com/cpp/algorithm/clamp).

Foote, T.; Purvis, M. (2010): *REP 103 – Standard Units of Measure and Coordinate Conventions.* ROS Enhancement Proposal, erstellt am 7. Oktober 2010. Online unter [reps.openrobotics.org](https://reps.openrobotics.org/rep-0103/).

Goodger, D.; van Rossum, G. (2001): *PEP 257 – Docstring Conventions.* Stand 17.04.2024. Online unter [peps.python.org](https://peps.python.org/pep-0257/).

Google (o. J.): *Google Python Style Guide.* Online unter [google.github.io](https://google.github.io/styleguide/pyguide.html#38-comments-and-docstrings).

MathWorks (2026a): *MISRA C:2023 Rule 11.4.* Dokumentation zu Polyspace Bug Finder, R2026b. Online unter [mathworks.com](https://www.mathworks.com/help/bugfinder/ref/misrac2023rule11.4.html).

MathWorks (2026b): *MISRA C:2025 Rule 11.4.* Dokumentation zu Polyspace Bug Finder, R2026b. Online unter [mathworks.com](https://www.mathworks.com/help/bugfinder/ref/misrac2025rule11.4.html).

MISRA (2020): *MISRA Compliance:2020. Achieving compliance with MISRA Coding Guidelines.* Nuneaton: HORIBA MIRA. ISBN 978-1-906400-26-2. Online unter [misra.org.uk](https://misra.org.uk/app/uploads/2021/06/MISRA-Compliance-2020.pdf).

Python Software Foundation (2027): *math – Mathematical functions.* Python 3.15.3 documentation, Stand 01.01.2027. Online unter [docs.python.org](https://docs.python.org/3/library/math.html#math.isfinite).

van Heesch, D. (o. J.a): *Doxygen: Changelog.* Handbuch zu Version 1.19.0. Online unter [doxygen.nl](https://www.doxygen.nl/manual/changelog.html#log_1_16_0).

van Heesch, D. (o. J.b): *Doxygen: Requirements.* Handbuch zu Version 1.19.0. Online unter [doxygen.nl](https://www.doxygen.nl/manual/requirements.html).

VDA (2026): *Automotive SPICE. Process Reference Model, Process Assessment Model.* Version 4.1 vom 24.08.2026, VDA Working Group 13. Online unter [vda-qmc.de](https://vda-qmc.de/wp-content/uploads/2026/09/Automotive-SPICE-PAM-v41.pdf#page=49).
