#!/usr/bin/env python3
"""Prüfe lokale Markdown-Verweise und die tatsächlich erzeugte C-Dokumentation."""

import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path
from urllib.parse import unquote, urlsplit


def check_links():
    """Prüfe relative Dateiziele außerhalb von Codeblöcken."""
    count = 0
    for page in [Path("README.md"), Path("CLAUDE.md"), *Path("docs").rglob("*.md")]:
        in_code = False
        for line_no, line in enumerate(page.read_text(encoding="utf-8").splitlines(), 1):
            if line.lstrip().startswith("```"):
                in_code = not in_code
            if in_code:
                continue
            for target in re.findall(r"\[[^\]]*\]\(([^)]+)\)", line):
                url = urlsplit(target)
                if url.scheme or not url.path:
                    continue
                count += 1
                if Path(url.path).is_absolute() or not (page.parent / unquote(url.path)).exists():
                    sys.exit(f"{page}:{line_no}: ungültiger relativer Verweis {target}")
    print(f"Markdown: {count} lokale Dateiverweise geprüft.")


def check_headers(directory):
    """Gleiche öffentliche Funktionsprototypen mit dem aktuellen XML-Index ab."""
    xml_dir = directory / "xml"
    files = ET.parse(xml_dir / "index.xml").findall("compound[@kind='file']")
    by_name = {Path(f.findtext("name")).name: f.get("refid") for f in files}
    count = 0
    for header in sorted(Path("lib").glob("*.h")):
        if header.name not in by_name:
            sys.exit(f"{header} fehlt im Doxygen-Index.")
        tree = ET.parse(xml_dir / (by_name[header.name] + ".xml"))
        functions = tree.findall(".//memberdef[@kind='function']")
        documented = {node.findtext("name") for node in functions
                      if node.find("briefdescription/para") is not None}
        # Die C-Header deklarieren jeden Prototyp auf Dateiebene ohne Einrückung.
        source = header.read_text(encoding="utf-8")
        expected = set(re.findall(r"^\w[\w *]*\s+(\w+)\s*\(", source, re.MULTILINE))
        missing = expected - documented
        if missing:
            sys.exit(f"{header} ohne Kurzbeschreibung im XML: {sorted(missing)}")
        count += len(documented)
    print(f"Doxygen: {count} öffentliche Funktionen dokumentiert.")


if __name__ == "__main__":
    check_links()
    check_headers(Path(sys.argv[1]))
