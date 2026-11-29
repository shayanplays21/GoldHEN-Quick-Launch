#!/usr/bin/env python3
"""Turn the selector HTML into a compact C data-URL constant."""
import base64
import pathlib
import sys

source = pathlib.Path(sys.argv[1])
destination = pathlib.Path(sys.argv[2])
encoded = base64.b64encode(source.read_bytes()).decode("ascii")
chunks = [encoded[i:i + 96] for i in range(0, len(encoded), 96)]
lines = ['#ifndef SELECTOR_H', '#define SELECTOR_H', '',
         'static const char SELECTOR_URL[] =']
lines.extend('    "' + chunk + '"' for chunk in chunks)
lines[-1] += ';'
lines.extend(['', '#endif', ''])
destination.parent.mkdir(parents=True, exist_ok=True)
destination.write_text("\n".join(lines), encoding="ascii")
