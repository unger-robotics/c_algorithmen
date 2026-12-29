---
titel: "Namenskonventionen: Fahrzeugtechnik und Robotik"
typ: referenz
tags: [namen, cpp, python, ros2, misra]
verwandt: ["[[kommentar_konventionen_fahrzeugtechnik_robotik]]"]
status: überarbeitet
datum: 2026-12-29
---

# Namenskonventionen: Fahrzeugtechnik und Robotik

**Ausgabe 3 · 29. Dezember 2026** · Projektleitfaden für C17, C++17 und Python 3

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

**C.** Ein Modulpräfix gruppiert öffentliche Funktionen. Für eine vorhandene AUTOSAR-Schnittstelle gilt die spezifizierte Schreibweise, etwa `Can_SetBaudrate`. Ein C-Bezeichner mit Großbuchstaben wird dadurch allein weder konstant noch zu einem Makro. Für interne Funktionen genügt oft `static`, um den Namen auf die Übersetzungseinheit zu beschränken.

**C++.** Die ROS-2-Kernpakete verwenden häufig `snake_case` für Funktionen. Auch der Google-Stil mit `ComputeTrajectory` kommt vor. Bei Konstanten ist die ROS-Praxis gemischt. Hier gelten `constexpr` und Kleinbuchstaben im Namensraum. Klassenfelder enden auf `_`, öffentliche Datenfelder einfacher Strukturen bleiben ohne Suffix. Beispiel für Dateinamen sind `wheel_sample.hpp` und `wheel_sample.cpp`.

**ESP32 mit Arduino.** Der Präprozessor ersetzt Makros vor der Namensauflösung. Wenn `DEG_TO_RAD` definiert ist, kann sogar `units::DEG_TO_RAD` fehlschlagen. Ein eigener Name wie `units::radians_per_degree` vermeidet diese Kollision.

**Python.** PEP 8 empfiehlt `CapWords` für Klassen, `snake_case` für Funktionen und Variablen sowie Großbuchstaben für Modulkonstanten. `_read_raw` kennzeichnet intern verwendete Helfer. Zwei führende Unterstriche wie bei `__speed` lösen im Klassenkontext eine Namensumformung aus, die Kollisionen mit Unterklassen reduzieren soll.

### Reservierte Bezeichner in C und C++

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
- **Einheiten an Übergängen prüfen.** 36 km/h entsprechen 10 m/s. 100 Hz entsprechen 10 ms bzw. 0,01 s. ROS REP 103 nutzt SI-Einheiten. Das konkrete Nachrichtenformat kann Sekunden und Nanosekunden getrennt führen. Bei bestehenden Feldern wie `Twist.linear.x` bleibt der Feldname erhalten.
- **Koordinaten benennen.** Für einen fahrzeugfesten ROS-Körperrahmen gilt üblicherweise x vorwärts, y links, z oben. Im Kamerarahmen mit Suffix `_optical` zeigt z vorwärts, x rechts und y abwärts. Ein Frame ist das Bezugssystem einer Größe.
- **Transformationen nach ihrer Wirkung auf Punkte benennen.** Bei `lookupTransform("odom", "base_link", time)` steht das Ziel zuerst. Der Projektname lautet `tf_odom_from_base_link`. Liegt der Ursprung von `base_link` bei (2, 0, 0) m in `odom` und sind die Achsen parallel und gleichgerichtet, wird aus (1, 0, 0) m in `base_link` der Punkt (3, 0, 0) m in `odom`.
- **Verben und bekannte Kürzel nutzen.** `publish_imu_data` beschreibt die Aktion, `imu_sample` das Objekt. Bei Zahlenwerten begründet der Kommentar die Herkunft des Grenzwerts.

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

## Quellen und Reichweite

- [ROS 2 Jazzy · Code style](https://docs.ros.org/en/jazzy/The-ROS2-Project/Contributing/Code-Style-Language-Versions.html) und [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html#Naming) zur Einordnung der Stilvarianten.
- [REP 103](https://www.ros.org/reps/rep-0103.html#axis-orientation) und [tf2 Jazzy · BufferCore::lookupTransform](https://docs.ros.org/en/jazzy/p/tf2/generated/classtf2_1_1BufferCore.html) zu Achsen und Transformationsrichtung.
- [SEI CERT C · DCL37-C](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/declarations-and-initialization-dcl/dcl37-c/) und [C++-Arbeitsentwurf · lex.name](https://eel.is/c++draft/lex.name) zu reservierten Namen.
- [AUTOSAR · Can_SetBaudrate im CAN Driver R22-11](https://www.autosar.org/fileadmin/standards/R22-11/CP/AUTOSAR_SWS_CANDriver.pdf#page=65) und [Espressif · Arduino.h](https://github.com/espressif/arduino-esp32/blob/master/cores/esp32/Arduino.h) als Beispiele für vorgegebene Namen.
- [PEP 8](https://peps.python.org/pep-0008/#naming-conventions), [clang-tidy](https://clang.llvm.org/extra/clang-tidy/checks/readability/identifier-naming.html) und [Ruff](https://docs.astral.sh/ruff/rules/#pep8-naming-n).

Die Beispiele und Grenzwerte sind didaktisch gewählt. Die vollständigen Normtexte von ISO 26262 und MISRA wurden nicht geprüft. Eine Einstufung nach Sicherheitsintegritätslevel oder eine Konformitätsaussage lässt sich aus dieser Stilwahl nicht ableiten.
