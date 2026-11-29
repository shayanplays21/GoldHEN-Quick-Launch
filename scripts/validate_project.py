#!/usr/bin/env python3
"""Fast source-level checks run before packaging."""
from pathlib import Path
import re

html = Path("assets/selector.html").read_text(encoding="utf-8")
main = Path("src/main.c").read_text(encoding="utf-8")
required = {
    "Nazky PSFree": "https://nazky.github.io/PSFree/",
    "WebKitty": "https://webkitty.arabpixel.net/",
    "Raw13G": "https://raw13g.github.io/",
    "GamerHack G2All": "https://gamerhack.github.io/g2all/",
    "Karo218": "https://karo218.ir/",
    "PS4Boot": "https://ps4boot.github.io/",
}
for label, url in required.items():
    assert label in html, f"Missing host label: {label}"
    assert url in html, f"Missing host URL: {url}"
assert "function customUrl()" in html
assert "sceKernelLoadStartModule" in main
assert "libSceSystemService.sprx" in main
assert "sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL)" in main
assert re.search(r'#include\s+"selector\.h"', main)
print("Source validation passed.")
