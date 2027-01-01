# Herkunft und Drittlizenzen · c_algorithmen

[Projektlizenz](LICENSE) · [Nutzungsrechte](docs/nutzungsrechte.md) · Stand 31.12.2026

## Herkunft der Bilder

Jan Unger bestätigte am 31.12.2026 die eigene Urheberschaft aller fünf Dateien. Die [Schalterlogik](docs/bilder/schaltung.jpg) ist eine Handzeichnung. Die Bildschirmaufnahmen zeigen den eigenen Player für [AMR](docs/bilder/player-amr.png), [Bubble Sort](docs/bilder/player-bubblesort.png), [CAN01](docs/bilder/player-can01.png) und [Dijkstra](docs/bilder/player-dijkstra.png). Für die eigenen Bildanteile gilt CC BY 4.0.

## Daten, Player und Ausgabe

`web/traces/*.json` umfasst 38 Programmabläufe und das [Manifest](web/traces/manifest.json). Eigene Datensammlungen und Darstellungen sind nach [CC BY 4.0](web/lizenzen/CC-BY-4.0.txt) nutzbar, soweit Rechte bestehen. Der [Player](web/index.html) selbst steht unter [MIT](web/lizenzen/MIT.txt).

[91 Lockfile-Einträge](LICENSES/npm.tsv) betreffen die Entwicklung. ESLint, Playwright und zugehörige Pakete werden zur Prüfung eingesetzt. Die [Pages-Konfiguration](.github/workflows/web.yml) prüft Lizenzkopien und publiziert das Webverzeichnis ohne `node_modules`. Auch der lokale Messlabor-Export enthält beide Texte.

Der [Handbuchbau](tools/handbuecher.sh) nutzt die [Satzvorlage](https://github.com/unger-robotics/schreiben_md_pdf/tree/76b3b0f) mit ihren separaten Schrift- und Kennzeichenregeln. [Anwenderhandbuch](web/pdf/anwenderhandbuch.pdf) und [Entwicklerhandbuch](web/pdf/entwicklerhandbuch.pdf) enthalten eine Rechtezeile.

## KI-Mitwirkung

Im Projektverlauf nennt der Commit [`df9d76e`](https://github.com/unger-robotics/c_algorithmen/commit/df9d76e) Claude in seiner Mitwirkungszeile. Dieser Nachweis gilt für den betreffenden Beitrag. Am 31.12.2026 unterstützte OpenAI Codex die Arbeiten im Bereich Player-Hinweise, Traces und Handbücher. Die Zuordnung fremder Inhalte richtet sich weiterhin nach ihrer Quelle.
