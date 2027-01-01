---
titel: "Namenskonventionen: Fahrzeugtechnik und Robotik"
typ: referenz
tags: [namen, cpp, python, ros2, misra]
verwandt: ["[[kommentar_konventionen_fahrzeugtechnik_robotik]]"]
status: überarbeitet
datum: 2027-01-01
---

# Namenskonventionen: Fahrzeugtechnik und Robotik

**Ausgabe 4 · 1. Januar 2027** · Projektleitfaden für C17, C++17 und Python 3

**Leitfrage – Welche Information muss bereits der Name liefern?**

Ein Name soll die Größe, ihre Rolle und bei Zahlen die Einheit erkennen lassen. Bei einem Vergleich von `target_speed_mps` mit `measured_speed_mps` sind Sollwert, Messwert und Einheit sofort erkennbar. Messort, Vorzeichen und Verhalten bei Ausfall stehen in den [Kommentarregeln](kommentar_konventionen_fahrzeugtechnik_robotik.md).

## 1. Schreibweisen für neuen Projektcode

Die Tabelle legt einen **Hausstil** fest. Vorgegebene Schnittstellen, generierter Code und vereinbarte Projektregeln haben Vorrang. Eine Änderung veröffentlichter Namen kann Aufrufer, ROS-Parameterdateien und Auswerteskripte betreffen.

| Element | C17 · Firmware | C++17 · ROS 2 | Python 3 · Auswertung |
| --- | --- | --- | --- |
| Typ oder Klasse | `WheelSample` | `WheelSample` | `WheelSample` |
| Funktion | `wheel_read_speed` | `read_speed` | `read_speed` |
| Messwert | `wheel_speed_mps` | `wheel_speed_mps` | `wheel_speed_mps` |
| Datenfeld | `sample.speed_mps` | `sample.speed_mps` | `sample.speed_mps` |
| Interner Zustand | `static` auf Dateiebene | `speed_mps_` in Klassen | `self._speed_mps` |
| Konstante | `MAX_SPEED_MPS` | `limits::max_speed_mps` | `MAX_SPEED_MPS` |
| Makro | `AMR_ENABLE_TRACE` | `AMR_ENABLE_TRACE` | entfällt |

**C.** Ein Modulpräfix gruppiert öffentliche Funktionen. Für eine vorhandene AUTOSAR-Schnittstelle gilt die spezifizierte Schreibweise, etwa `Can_SetBaudrate` (AUTOSAR 2022, S. 65). Ein C-Bezeichner mit Großbuchstaben wird dadurch allein weder konstant noch zu einem Makro. Für interne Funktionen genügt oft `static`, um den Namen auf die Übersetzungseinheit zu beschränken.

**C++.** Die ROS-2-Kernpakete verwenden `snake_case` für Funktionen, erlaubt ist auch der Google-Stil mit `ComputeTrajectory`. Bei Konstanten ist die ROS-Praxis gemischt (Open Robotics o. J.a, Abschn. Variable Naming und Function and Method Naming). Hier gelten `constexpr` und Kleinbuchstaben im Namensraum. Klassenfelder enden auf `_`, öffentliche Datenfelder einfacher Strukturen bleiben ohne Suffix (Google o. J., Abschn. Variable Names). Beispiele für Dateinamen sind `wheel_sample.hpp` und `wheel_sample.cpp`.

**ESP32 mit Arduino.** Der Präprozessor ersetzt Makros vor der Namensauflösung. `Arduino.h` definiert `DEG_TO_RAD` als Makro (Espressif o. J.), deshalb kann sogar `units::DEG_TO_RAD` fehlschlagen. Ein eigener Name wie `units::radians_per_degree` vermeidet diese Kollision.

**Python.** PEP 8 empfiehlt `CapWords` für Klassen, `snake_case` für Funktionen und Variablen sowie Großbuchstaben für Modulkonstanten (van Rossum et al. 2001, Abschn. Naming Conventions). `_read_raw` kennzeichnet intern verwendete Helfer. Zwei führende Unterstriche wie bei `__speed` lösen im Klassenkontext eine Namensumformung aus, die Kollisionen mit Unterklassen reduzieren soll.

### Reservierte Bezeichner in C und C++

Für C gilt die Zusammenfassung im CERT-Standard (Software Engineering Institute o. J.), für C++ der Arbeitsentwurf (WG21 o. J., Abschn. 5.11):

| Beispiel | Sprachregel |
| --- | --- |
| `_Speed`, `__speed` | In beiden Sprachen für die Implementierung reserviert. |
| `speed__mps` | In C++ auch im Inneren reserviert. C kennt diese allgemeine Doppelunterstrichregel im Inneren nicht. |
| `_speed` | In C auf Dateiebene im gewöhnlichen und im Tag-Namensraum reserviert, in C++ im globalen Namensraum. Eine lokale Variable fällt allein wegen dieser Schreibweise nicht darunter. |
| `speed_mps_` | Der einzelne abschließende Unterstrich ist unproblematisch. |

**Projektregel für C und C++** – Eigene Namen beginnen mit einem Buchstaben und enthalten keine doppelten Unterstriche. Das vereinfacht das Review. Weitere reservierte Bibliotheksnamen und etwaige MISRA-Vorgaben sind gesondert zu prüfen.

## 2. Größen und Bezugssysteme

| Frage im Review | Geeigneter Name | Bedeutung |
| --- | --- | --- |
| Rohwert oder physikalische Größe? | `encoder_ticks`, `wheel_distance_m` | Zählimpulse vor und Weg nach der Umrechnung |
| Betrag oder gerichtete Größe? | `speed_mps`, `velocity_x_mps` | Betrag ≥ 0 oder vorzeichenbehaftete x-Komponente |
| Welcher Zeitbezug? | `loop_period_ms`, `sample_age_ms` | Sollperiode und tatsächliches Messwertalter |
| Welcher Winkel? | `steering_angle_rad`, `yaw_rate_radps` | Lenkwinkel in rad und Gierrate in rad/s |
| Welcher Zustand? | `has_gnss_fix`, `is_sample_valid` | Positive Ja/Nein-Frage mit eindeutigem Bezug |

- **Vorzeichen festlegen.** Bei x nach vorn ist Bremsen während der Vorwärtsfahrt mit negativer Längsbeschleunigung verbunden. Beim Abbremsen einer Rückwärtsfahrt ist sie positiv. Ein Verzögerungsbetrag wie `decel_magnitude_mps2` ist mindestens null. Ein Divisor im Bremswegmodell muss strikt positiv sein.
- **Einheiten an Übergängen prüfen.** 36 km/h entsprechen 10 m/s. 100 Hz entsprechen 10 ms bzw. 0,01 s. ROS nutzt SI-Einheiten (Foote & Purvis 2010, Abschn. Units). Das konkrete Nachrichtenformat kann Sekunden und Nanosekunden getrennt führen. Bei bestehenden Feldern wie `Twist.linear.x` bleibt der Feldname erhalten.
- **Koordinaten benennen.** Für einen fahrzeugfesten ROS-Körperrahmen gilt üblicherweise x vorwärts, y links, z oben. Im Kamerarahmen mit Suffix `_optical` zeigt z vorwärts, x rechts und y abwärts (Foote & Purvis 2010, Abschn. Axis Orientation und Suffix Frames). Ein Frame ist das Bezugssystem einer Größe.
- **Transformationen nach ihrer Wirkung auf Punkte benennen.** Bei `lookupTransform("odom", "base_link", time)` steht das Ziel zuerst (Open Robotics o. J.b). Der Projektname lautet `tf_odom_from_base_link`. Liegt der Ursprung von `base_link` bei (2, 0, 0) m in `odom` und sind die Achsen parallel und gleichgerichtet, wird aus (1, 0, 0) m in `base_link` der Punkt (3, 0, 0) m in `odom`.
- **Verben und bekannte Kürzel nutzen.** `publish_imu_data` beschreibt die Aktion, `imu_sample` das Objekt.

## 3. Praxisbeispiele

### C17 · Alter eines Messwerts

```c
#include <stdbool.h>
#include <stdint.h>

/** Gilt einschließlich der Altersgrenze. Beide Angaben in ms. */
bool wheel_is_sample_fresh(uint32_t sample_age_ms, uint32_t max_age_ms)
{
    return sample_age_ms <= max_age_ms;
}
```

Der Aufrufer prüft vorab, ob ein Messwert vorliegt und die Zeitbasis gültig ist. Bei einer **gewählten** Grenze von 30 ms ergeben 29, 30 und 31 ms die Werte wahr, wahr und falsch. Aus der Sollperiode allein folgt keine zulässige Altersgrenze.

### C++17 · Anhalteweg bei Vorwärtsfahrt

Das Rechenmodell nimmt konstante Geschwindigkeit während der Reaktionszeit und danach einen konstanten Verzögerungsbetrag an. Es dient der Plausibilitätsprüfung und enthält keine Freigabe für eine Bremsfunktion.

```cpp
#include <cmath>
#include <optional>

namespace braking
{
class StoppingModel
{
public:
  explicit StoppingModel(double reaction_time_s)
  : reaction_time_s_(reaction_time_s)
  {
  }

  /// Liefert den Weg in m oder einen leeren Wert bei ungültigen Daten.
  std::optional<double> compute_stopping_distance_m(
    double speed_mps, double decel_magnitude_mps2) const
  {
    if (!std::isfinite(speed_mps) || speed_mps < 0.0 ||
      !std::isfinite(reaction_time_s_) || reaction_time_s_ < 0.0 ||
      !std::isfinite(decel_magnitude_mps2) || decel_magnitude_mps2 <= 0.0)
    {
      return std::nullopt;
    }
    const double reaction_distance_m = speed_mps * reaction_time_s_;
    const double braking_distance_m =
      (0.5 * speed_mps / decel_magnitude_mps2) * speed_mps;
    const double distance_m = reaction_distance_m + braking_distance_m;
    if (!std::isfinite(distance_m)) {
      return std::nullopt;
    }
    return distance_m;
  }

private:
  double reaction_time_s_;
};
}  // namespace braking
```

**Rechenprobe** – Bei 10 m/s, 0,5 s und 5 m/s² ergeben sich 5 m Reaktionsweg und 10 m Bremsweg, zusammen **15 m**. Der Testwert von 5 m/s² ist eine Modellannahme. Bei Stillstand und gültigen Parametern beträgt der Weg 0 m. Negative Reaktionszeit oder ein Verzögerungsbetrag von null ergeben einen leeren Rückgabewert.

### Python · Lenkwinkel und Spurabweichung

```python
"""Prüfe Sollwerte mit beispielhaften Laborgrenzen."""

import math

MAX_STEERING_ANGLE_RAD = 0.65
MAX_LATERAL_OFFSET_M = 0.35


def clamp_steering_angle(requested_angle_rad: float) -> float:
    """Begrenze den Winkel in rad oder melde ValueError bei NaN und ±∞."""
    if not math.isfinite(requested_angle_rad):
        raise ValueError("Lenkwinkel muss endlich sein.")
    limit_rad = MAX_STEERING_ANGLE_RAD
    return max(-limit_rad, min(requested_angle_rad, limit_rad))


def is_within_lane(
    lateral_offset_m: float, max_offset_m: float = MAX_LATERAL_OFFSET_M
) -> bool:
    """Prüfe die Querablage in m einschließlich beider Grenzen.

    Raises:
        ValueError: Bei nicht endlichen Werten oder negativer Toleranz.
    """
    if not math.isfinite(lateral_offset_m):
        raise ValueError("Querablage muss endlich sein.")
    if not math.isfinite(max_offset_m) or max_offset_m < 0.0:
        raise ValueError("Toleranz muss endlich und nicht negativ sein.")
    return abs(lateral_offset_m) <= max_offset_m
```

**Prüffälle** – Aus −0,8 rad werden −0,65 rad. Bei ±0,35 m gilt die Spurgrenze noch als eingehalten, bei 0,351 m als überschritten. Ungültige Eingaben bleiben durch die Ausnahme von einer gültigen Grenzüberschreitung unterscheidbar.

## 4. Automatische Prüfung

Mit `make konventionen-c` und `make konventionen-cpp` prüft clang-tidy die [Namensregeln des Projekts](../../tests/konventionen/namen.yaml) für Quellen in `src/`, die Bibliothek und die C-Tests. Beide Sprachen verwenden den Modus des Makefiles. Die getrennte [.clang-tidy](../../.clang-tidy) bleibt für allgemeine Hinweise zuständig.

Neue öffentliche Funktionen bekommen ein Modulpräfix wie `route_dijkstra`. Interne Helfer wie `lies_zeile` bleiben lokal. Für bestehende Aufrufer bleibt `drittePotenz` als dokumentierte Ausnahme erhalten. Der POSIX-Schalter in `test_trace.c` hat eine vorgegebene Schreibweise. Dateipfade im Kanban-Board und technische Namen im Trace bleiben stabil.

Für Python prüft `make konventionen-python` die [Ruff-Konfiguration](../../ruff.toml). Ob eine Zeit in Millisekunden oder Sekunden vorliegt, muss ein Test mit bekannter Erwartung klären.


## 5. Reichweite

Die Beispiele und Grenzwerte sind didaktisch gewählt. Die vollständigen Normtexte von ISO 26262 und MISRA wurden nicht geprüft. Eine Einstufung nach Sicherheitsintegritätslevel oder eine Konformitätsaussage lässt sich aus dieser Stilwahl nicht ableiten.

# Quellen

Alle Webseiten abgerufen am 01.01.2027.

AUTOSAR (2022): *Specification of CAN Driver.* Dokument 11, Release R22-11 vom 24.11.2022. Online unter [autosar.org](https://www.autosar.org/fileadmin/standards/R22-11/CP/AUTOSAR_SWS_CANDriver.pdf#page=65).

Espressif (o. J.): *Arduino.h.* Quelltext aus arduino-esp32, Zweig master. Online unter [github.com](https://github.com/espressif/arduino-esp32/blob/master/cores/esp32/Arduino.h).

Foote, T.; Purvis, M. (2010): *REP 103 – Standard Units of Measure and Coordinate Conventions.* ROS Enhancement Proposal, erstellt am 7. Oktober 2010. Online unter [reps.openrobotics.org](https://reps.openrobotics.org/rep-0103/).

Google (o. J.): *Google C++ Style Guide.* Online unter [google.github.io](https://google.github.io/styleguide/cppguide.html#Naming).

Open Robotics (o. J.a): *Code style and language versions.* ROS 2 Documentation, Jazzy, gelesen im Quelltext. Online unter [github.com](https://github.com/ros2/ros2_documentation/blob/jazzy/source/The-ROS2-Project/Contributing/Code-Style-Language-Versions.rst).

Open Robotics (o. J.b): *buffer_core.hpp.* Quelltext des Pakets tf2 aus geometry2, Zweig jazzy. Gelesen ist die Beschreibung von lookupTransform. Online unter [github.com](https://github.com/ros2/geometry2/blob/jazzy/tf2/include/tf2/buffer_core.hpp).

Software Engineering Institute (o. J.): *DCL37-C. Do not declare or define a reserved identifier.* SEI CERT C Coding Standard, zitiert ISO/IEC 9899:2024, Abschn. 6.4.2.1. Online unter [cmu-sei.github.io](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/declarations-and-initialization-dcl/dcl37-c/).

van Rossum, G.; Warsaw, B.; Coghlan, A. (2001): *PEP 8 – Style Guide for Python Code.* Stand 04.04.2025. Online unter [peps.python.org](https://peps.python.org/pep-0008/#naming-conventions).

WG21 (o. J.): *Working Draft, Programming Languages – C++.* Arbeitsentwurf der Arbeitsgruppe ISO/IEC JTC1/SC22/WG21, gelesen ist Abschnitt 5.11, Identifiers. Online unter [eel.is](https://eel.is/c++draft/lex.name).
