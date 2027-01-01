# Fahrzeugtechnik und Robotik – Software, Standards und Lernprioritäten

Ausgabe 4 · 1. Januar 2027 · Lernplan für die C-Algorithmen

**Leitfrage · Wie lässt sich eine Fahrzeug- oder Roboterfunktion vom Modell bis zum geprüften Mikrocontroller entwickeln?**

Als erste durchgängige Aufgabe eignet sich die abstandsabhängige Motorfreigabe am CAN-Lernprüfstand. Die Messdaten lassen sich in Python auswerten, die Betriebszustände in Stateflow modellieren und die Freigabelogik in C17 testen. Anschließend lässt sich dieselbe Prüfmethode auf den mobilen Roboter übertragen.

Die Versionsangaben sind Empfehlungen für die Projektarbeit. Die tatsächlich installierten Versionen wurden nicht ausgelesen. **P1** bedeutet jetzt praktisch anwenden, **P2** im nächsten Projektschritt vertiefen und **P3** bei konkretem Bedarf ergänzen.

### Wie die vier Leitfäden zusammenarbeiten

| Frage | Dokument | Ergebnis |
| --- | --- | --- |
| Was soll die Funktion leisten? | Dieser Lernplan, Abschnitt 3 | CAN-01 mit sieben Grundfällen und vier Ergänzungen |
| Wie heißen die Eingaben? | [Namenskonventionen](namenskonventionen_fahrzeugtechnik_robotik.md) | `distance_mm`, `sample_age_ms`, `is_sample_valid` |
| Wo steht die genaue Grenze? | [Kommentarregeln](kommentar_konventionen_fahrzeugtechnik_robotik.md) | Vertrag am öffentlichen Funktionskopf mit Einheit und Vergleichsoperator |
| Wie wird eine Änderung geprüft? | [Lokale Tests und Git](Python-C-Cpp-lokal-testen-mit-Git.md) | Grundfälle T01 bis T07, Z01 bis Z03 und T08 prüfen, Ergebnisse festhalten und gezielt committen |

## 1. Umgebung der Übungen

Die C-Beispiele nutzen C17, die zwei C++-Grundlagen C++17. Die Python-Werkzeuge prüfen die Terminalausgaben und die JSON-Daten. Der Web-Player stellt die Ereignisse aus den C-Programmen dar. `make all` baut die Programme, `make check` führt die lokalen Prüfungen aus.

Eine Übung besteht aus einer Anforderung, einem reproduzierbaren Eingabefall, einem erwarteten Ergebnis und einem Test. Die Berechnung liegt in `lib/`. Die Programme in `src/` wählen die Beispiele und schreiben Ausgaben. Die bisherigen eigenständigen Lehrprogramme behalten ihre Pfade und Schnittstellen. C23, C++20, MATLAB und ROS 2 sind optionale Vertiefungen.

## 2. Standards und Richtlinien

| Dokument | Was regelt es? | Praktische Anwendung | Priorität |
|---|---|---|---|
| ISO/IEC 9899:2018 · C17 (Free Software Foundation o. J.) | Syntax und Verhalten der Sprache C | Datentypen, Zeiger und Ganzzahlarithmetik verstehen | P1 |
| MISRA C:2025 | Regeln und Empfehlungen zur Verwendung von C in kritischen Systemen | Typumwandlungen, Speicherzugriffe und Kontrollfluss prüfen | P2 |
| ISO 26262:2018, besonders Teil 6 | Funktionale Sicherheit bei der Entwicklung von Fahrzeugsoftware | Anforderungen mit Entwurf, Implementierung und Tests verknüpfen | P2 |
| ISO/IEC 9899:2024 · C23 (Free Software Foundation o. J.) | Neuere Ausgabe des C-Sprachstandards | Neue Funktionen getrennt auf Compilerunterstützung prüfen | P3 |

MISRA C:2025 deckt laut Herausgeber C11, C18 und frühere C-Versionen ab (MISRA o. J.). Deshalb ist C17 für die MISRA-Übungen die geeignete Grundlage. Die Einhaltung von Codierregeln allein belegt keine funktionale Sicherheit.

## 3. Was behandelt ISO 26262 Teil 6?

**ISO 26262-6:2018 – Produktentwicklung auf Softwareebene** beschreibt, wie sicherheitsbezogene Anforderungen an Fahrzeugsoftware spezifiziert, umgesetzt und überprüft werden. Funktionale Sicherheit betrifft hier Risiken, die durch Fehlverhalten elektrischer oder elektronischer Fahrzeugsysteme entstehen können.

Gelesen sind nur Inhaltsverzeichnis und Katalogeintrag der Norm. Die Normenreihe richtet sich an sicherheitsbezogene Systeme in Serienstraßenfahrzeugen (ISO 26262-6:2018, Katalogeintrag). Am privaten Prüfstand dient der Ablauf als Lernmethode. Für den Roboter oder den Prüfstand ergibt sich daraus keine automatische Einstufung nach ISO 26262.

### Vom Sicherheitsziel zum Test

Die linke Spalte folgt den Abschnitten 5 bis 11 der Norm (ISO 26262-6:2018, Inhaltsverzeichnis), die Übertragung ist [KI-Ergänzung]:

| Arbeitsschritt nach Teil 6 | Übertragung auf den CAN-Lernprüfstand | Ergebnis für das Laborheft |
|---|---|---|
| Entwicklung vorbereiten | Werkzeuge, Codierregeln und Prüfverfahren festlegen | Prüfplan |
| Software-Sicherheitsanforderungen festlegen | Definieren, wann ein Abstandswert ungültig oder veraltet ist und wie schnell die Software reagieren muss | Nummerierte Anforderung |
| Softwarearchitektur entwerfen | CAN-Empfang, Datenprüfung, Freigabe und Motorausgabe trennen | Blockdiagramm und Schnittstellen |
| Softwareeinheiten entwerfen und implementieren | Freigabefunktion mit Abstand, Gültigkeit und Datenalter als Eingaben entwickeln | C17-Modul |
| Einzelne Einheiten verifizieren | Grenzwerte und Fehlerfälle mit vorgegebenen Eingaben testen | Automatisierte Modultests |
| Software integrieren und verifizieren | Zusammenspiel von CAN-Empfang, Zeitüberwachung und Freigabe testen | Protokoll mit Zeitstempeln |
| Eingebettete Software testen | Verhalten auf dem ESP32-S3 am abgesicherten Prüfstand überprüfen | Messkurve und Soll-Ist-Vergleich |

**Verifikation** bedeutet hier, anhand von Prüfungen nachzuweisen, dass eine festgelegte Anforderung erfüllt ist. **Rückverfolgbarkeit** bedeutet, vom Testergebnis über den Testfall bis zur ursprünglichen Anforderung zurückgehen zu können.

### Übung CAN-01 · Wann muss die Motorfreigabe entfallen?

Die folgenden Werte sind frei gewählte Übungswerte für eine Simulation. Sie sind keine Vorgaben der ISO 26262 und keine Freigabe für einen realen Antrieb.

**Anforderung CAN-01.** Bei fehlender Nachricht, ungültigem Messwert, einem Abstand von höchstens 200 mm, einem negativen Datenalter oder einem Datenalter ab 50 ms muss die Freigabelogik bei ihrer nächsten Ausführung den Sollwert auf 0 % setzen. Das gilt auch beim Start vor der ersten gültigen Nachricht. Für die Übung liegt ein Fahrwunsch von 50 % an. Alle übrigen Freigaben gelten als erfüllt.

| Test | Abstand | Datenalter | Messwert gültig | Erwarteter Sollwert |
|---|---:|---:|---|---:|
| T01 · Start ohne Nachricht | – | – | Nein | 0 % |
| T02 · Knapp oberhalb der Grenze | 201 mm | 49 ms | Ja | 50 % |
| T03 · Exakt an der Abstandsgrenze | 200 mm | 10 ms | Ja | 0 % |
| T04 · Unterhalb der Grenze | 199 mm | 10 ms | Ja | 0 % |
| T05 · Ungültiges Signal | 500 mm | 10 ms | Nein | 0 % |
| T06 · Zeitgrenze erreicht | 500 mm | 50 ms | Ja | 0 % |
| T07 · Nachricht ausgeblieben | 500 mm | 60 ms | Ja | 0 % |

### Eindeutiger Vertrag für alle Sprachvarianten

Bei Freigabe übernimmt die Funktion den angeforderten Fahrwunsch, sonst liefert sie 0 %. In der Tabelle beträgt der Fahrwunsch 50 %. Ein weiterer Test mit 37 % erkennt, ob die Funktion versehentlich immer 50 % zurückgibt, wenn sie die Fahrt freigibt.

Im Testmodell zeigt `has_sample` den Empfang an, `is_sample_valid` beschreibt die Signalqualität der zuletzt empfangenen Nachricht. Bei T01 bleiben Abstand und Alter unbenutzt. Für T05 liegt eine Nachricht vor, deren Inhalt ungültig ist. Bei T06 und T07 war das Signal gültig, ist jetzt aber zu alt.

Ein negatives Alter weist auf einen Zeitstempel in der Zukunft hin. Die Python-Referenz prüft das Alter direkt. In C muss der Aufrufer die Zeitangaben vor der Übergabe prüfen, da der Datentyp für das Alter nur Werte ab null zulässt.

**Freigabe** gilt genau dann, wenn alle vier Bedingungen erfüllt sind.

```text
has_sample AND is_sample_valid AND distance_mm > 200 AND 0 <= sample_age_ms < 50
```

| Größe | Letzter gesperrter bzw. freigegebener Wert | Nächster ganzzahliger Wert |
| --- | --- | --- |
| Abstand bei 10 ms | 200 mm → 0 % | 201 mm → 50 % |
| Alter bei 500 mm | 49 ms → 50 % | 50 ms → 0 % |

In beiden Zeilen liegt eine gültige Nachricht vor. Vergleiche T03 mit **Z01** und **Z02** mit T06. In jedem Paar ändert sich genau eine Eingabe. **Z03** prüft, dass ohne Empfang selbst bei scheinbar gültigen Restdaten keine Freigabe erfolgt. Der zusätzliche Fahrwunsch prüft die Durchleitung eines variablen Werts.

| Test | Empfang | Gültig | Abstand | Alter | Wunsch | Soll |
|---|---|---|---:|---:|---:|---:|
| Z01 | Ja | Ja | 201 mm | 10 ms | 50 % | 50 % |
| Z02 | Ja | Ja | 500 mm | 49 ms | 50 % | 50 % |
| Z03 | Nein | Ja | 500 mm | 10 ms | 50 % | 0 % |
| T08 | Ja | Ja | 201 mm | 49 ms | 37 % | 37 % |

**Busplan und Simulation getrennt halten.** Ein 100-ms-Sendetakt, beispielsweise bei der Prüfstandsnachricht `0x310`, ist länger als die 50-ms-Übungsgrenze. Ein normal eintreffender Wert würde damit bereits vor der nächsten planmäßigen Nachricht als veraltet gelten. Nachrichtendekodierung und Fehlerkennungen gehören in eine eigene Aufgabe. CAN-01 verarbeitet bereits bewertete Eingänge.

**Abgleich mit dem Namensblatt.** Dort gilt für die eigenständige Übung `sample_age_ms <= max_age_ms` mit einem eingeschlossenen Höchstalter von 30 ms. CAN-01 verwendet eine Ausschaltgrenze von 50 ms. Ein direkter Aufruf von `wheel_is_sample_fresh(age, 50)` würde T06 falsch bewerten. Für CAN-01 eignet sich der Name `timeout_ms` zusammen mit `sample_age_ms < timeout_ms`.

### Zeitverhalten

Bei 100 Hz beträgt die nominelle Zyklusdauer 10 ms. Die Zeitgrenze von 50 ms entspricht fünf solchen Intervallen. Der tatsächliche Zeitpunkt der Reaktion hängt auch von der Lage des Empfangszeitpunkts im Zyklus und von Verzögerungen ab. Bei idealem Zeitraster treffe eine gültige Nachricht mit 500 mm bei 3 ms ein. Ohne weitere Nachrichten beträgt das Alter bei der Prüfung nach 50 ms erst 47 ms und nach 60 ms bereits 57 ms. Erst dann sperrt die Logik. Empfang, Prüfzeitpunkt und Änderung am Ausgang im Versuch getrennt erfassen. Eine neue ungültige Nachricht sperrt bereits beim nächsten Aufruf, auch wenn die alte gültige Nachricht jünger als 50 ms ist.

**Entscheidende Grenze des Beispiels.** Ein Sollwert von 0 % beweist keinen mechanischen Stillstand. Bremsverhalten, Restbewegung, zulässige Gesamtreaktionszeit und Wiederanlauf benötigen eigene Anforderungen und Prüfungen. Die Testtabelle enthält erwartete Ergebnisse, keine Messwerte.

Die [C-Entscheidung](../../lib/can01.c) und die [15 Prüfungen](../../tests/unit/test_can01.c) laufen mit `make lernen`. Der [Demolauf](../../src/anwendungen/fahrzeugtechnik/can01_demo.c) zeigt elf der Fälle im Terminal und im Web-Player.

## 4. AMR-Routen auf dem Wegnetz

Der [Beispielgraph](../../src/algorithmen/graphen/beispielgraph.h) enthält sechs Knoten. Die Gewichte sind abstrakte Kosten. Die Koordinaten dienen der Anzeige. Die [Routenberechnung](../../lib/route.h) unterscheidet fehlende Verbindungen von Kanten mit Kosten null. Die [Tests](../../tests/unit/test_route.c) vergleichen Knotenfolge, Kosten und Status.

| Situation | Erwartetes Ergebnis |
|---|---|
| Alle Gänge frei | A → C → D → F mit Kosten 7 |
| Gang D–F gesperrt | A → C → F mit Kosten 10 |
| Ziel F abgetrennt | Kein Pfad und eigener Status für ein unerreichbares Ziel |
| Start und Ziel A | Genau ein Knoten mit Kosten 0 |
| Kante C–F kostet null | A → C → F mit Kosten 4 |

BFS bestimmt die kleinste Kantenzahl. Dijkstra berücksichtigt unterschiedliche Kosten. Die [AMR-Demo](../../src/anwendungen/robotik/amr_route_demo.c) vergleicht Dijkstra mit A*. Für A* nutzt sie geprüfte Untergrenzen für die Restkosten nach F. Der gezeichnete Abstand im Player ist dafür ohne Bezug zu den Gewichten ungeeignet.

## 5. Was gehört ins Laborheft?

Je Lauf Git-Stand mit lokalen Änderungen, Betriebssystem, Compiler mit Sprachmodus, Test-ID, Eingaben, Sollwert, Istwert und Ergebnis festhalten. Rechnerlauf, Messungen am Prüfstand und Fahrversuch getrennt protokollieren.

## 6. Reichweite

Die Einordnung dient der Lehre. Das Projekt führt keine Normprüfung und keine Hardwarefreigabe durch.

# Quellen

Alle Webseiten abgerufen am 01.01.2027.

Free Software Foundation (o. J.): *Language Standards Supported by GCC.* Using the GNU Compiler Collection, Abschn. 2. Online unter [gcc.gnu.org](https://gcc.gnu.org/onlinedocs/gcc/Standards.html).

ISO 26262-6:2018: *Road vehicles – Functional safety – Part 6: Product development at the software level.* Gelesen sind nur das Inhaltsverzeichnis, online unter [din.de](https://www.din.de/de/mitwirken/normenausschuesse/naautomobil/veroeffentlichungen/wdc-beuth:din21:300423967/toc-3032791/download), und der Katalogeintrag, online unter [boutique.afnor.org](https://www.boutique.afnor.org/standard/iso-26262-62018/road-vehicles-functional-safety-part-6-product-development-at-the-software-level/article/870323/xs128657).

MISRA (o. J.): *MISRA C.* Online unter [misra.org.uk](https://misra.org.uk/misra-c/).
