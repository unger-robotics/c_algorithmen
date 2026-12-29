#!/usr/bin/env python3
"""Teste die Eingabeprogramme und Trace-Fehler ohne Benutzereingriff."""

import subprocess
import sys
import tempfile
from pathlib import Path
import unittest

BUILD = Path(sys.argv.pop(1) if len(sys.argv) > 1 else "build").resolve()
INPUT = BUILD / "grundlagen/eingabe-user-pruefen"
NUMBERS = INPUT.with_name(INPUT.name + "-v02")
DIJKSTRA = BUILD / "algorithmen/graphen/dijkstra"


def run_demo(executable, *args, data=b"", discard=False):
    """Begrenze die Laufzeit auch bei einer Endlosschleife am Dateiende."""
    return subprocess.run([executable, *args], input=data, timeout=3,
                          stdout=subprocess.DEVNULL if discard else subprocess.PIPE,
                          stderr=subprocess.PIPE)


class CliTest(unittest.TestCase):
    """Prüfe die Schnittstelle zum Terminal."""

    def test_eof(self):
        """Beende auch einen unvollständigen Dialog am Dateiende."""
        for program, data in [(INPUT, b""), (INPUT, b"A\nB\nC\n"),
                              (NUMBERS, b""), (NUMBERS, b"17\n")]:
            with self.subTest(program=program.name, data=data):
                result = run_demo(program, data=data, discard=True)
                self.assertEqual(result.returncode, 0, result.stderr)

    def test_text_length_and_second_round(self):
        """Prüfe die Längengrenze und einen erneuten Durchlauf."""
        for size in (49, 50, 51):
            with self.subTest(size=size):
                text = b"x" * size
                data = (b"A\nB\nC\n" + text + b"\n" +
                        (b"kurz\n" if size > 50 else b"") +
                        b"0\n255\nj\nD\nE\nF\nneu\n1\n42\nn\n")
                result = run_demo(INPUT, data=data)
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertIn(b"Text: " + (text if size <= 50 else b"kurz") + b"\n", result.stdout)
                self.assertIn(b"Text: neu\n", result.stdout)
                self.assertIn(b"Zahlen: 1 42", result.stdout)
                self.assertNotIn(b"x" * 51, result.stdout)

    def test_invalid_number_and_last_line(self):
        """Verwirf fehlerhafte Eingaben und akzeptiere die letzte Zahl ohne LF."""
        result = run_demo(NUMBERS, data=b"-1\n256\n10x\n\n" + b"9" * 100 + b"\n0\r\n255")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn(b"Zahlen: 0 255", result.stdout)

    def test_missing_trace(self):
        """Melde einen fehlenden Dateinamen oder Ordner als Fehler."""
        with tempfile.TemporaryDirectory() as temp:
            for args in [("--trace",), ("--trace", Path(temp) / "fehlt/out.json")]:
                result = run_demo(DIJKSTRA, *args)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(b"trace", result.stderr.lower())


if __name__ == "__main__":
    unittest.main()
