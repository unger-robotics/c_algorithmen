/* ju -- 2026 -- can01.h */
/** @file can01.h
 *  @brief CAN-01 für synthetische, bereits dekodierte Daten einer Laborübung.
 *  Kein CAN-Treiber. 0 % beschreibt den Befehl, keinen mechanischen Stillstand.
 */
#ifndef CAN01_H
#define CAN01_H
#include <stdbool.h>
#include <stdint.h>

/// Gewählte Übungsgrenze in mm. Gleichheit sperrt.
#define CAN01_STOP_DISTANCE_MM 200U
/// Gewählte Altersgrenze in ms. Gleichheit sperrt.
#define CAN01_TIMEOUT_MS 50U

/// Momentaufnahme vor einem Aufruf der Freigabelogik.
typedef struct {
  bool has_sample;           ///< Seit Start mindestens eine Nachricht empfangen.
  bool is_sample_valid;      ///< Signal der letzten Nachricht ist gültig.
  uint32_t distance_mm;      ///< Dekodierter Abstand in mm, nur bei gültigem Empfang.
  uint32_t sample_age_ms;    ///< Alter seit Empfang in ms, Zeitbasis vorab prüfen.
  uint32_t requested_percent; ///< Fahrwunsch von 0 bis 100 Prozent.
} Can01Input;

/// Erstes zutreffendes Prüfergebnis in der Reihenfolge der Abfragen.
typedef enum {
  CAN01_NO_SAMPLE,       ///< Auch plausible Restdaten sind ohne Empfang wertlos.
  CAN01_INVALID_SAMPLE,  ///< Der Sender markiert die Messung als ungültig.
  CAN01_STALE,           ///< Zeitgrenze erreicht oder überschritten.
  CAN01_TOO_CLOSE,       ///< Abstand ist höchstens 200 mm.
  CAN01_INVALID_REQUEST, ///< Fahrwunsch liegt außerhalb der Übung.
  CAN01_ALLOWED          ///< Alle Bedingungen erfüllt.
} Can01Reason;

/// Ausgabewert und Begründung bleiben auch beim Wunsch 0 % unterscheidbar.
typedef struct {
  uint32_t command_percent; ///< Freigegebener Wunsch oder 0 %.
  Can01Reason reason;       ///< Ursache der Entscheidung.
} Can01Result;

/**
 * @brief Prüfe Empfang, Qualität, Alter, Abstand und Wunsch für einen Aufruf.
 * @param input Momentaufnahme. Fehlerhafte Zeitbasis als ungültig melden.
 * @return Wunsch bei gültigem Empfang, Alter unter 50 ms, Abstand über 200 mm
 *         und Wunsch bis 100 %, sonst 0 % mit Sperrgrund.
 */
Can01Result can01_decide(Can01Input input);

#endif
