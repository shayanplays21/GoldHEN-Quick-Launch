#!/usr/bin/env python3
"""Source and packaging checks for the PS4 homebrew launcher."""
from pathlib import Path

html = Path("assets/selector.html").read_text(encoding="utf-8")
main = Path("src/main.c").read_text(encoding="utf-8")
makefile = Path("Makefile").read_text(encoding="utf-8")
workflow = Path(".github/workflows/build.yml").read_text(encoding="utf-8")

required_hosts = {
    "Nazky PSFree": "https://nazky.github.io/PSFree/",
    "WebKitty": "https://webkitty.arabpixel.net/",
    "Raw13G": "https://raw13g.github.io/",
    "GamerHack G2All": "https://gamerhack.github.io/g2all/",
    "Karo218": "https://karo218.ir/",
    "PS4Boot": "https://ps4boot.github.io/",
}
for label, url in required_hosts.items():
    assert label in html, f"Missing host label: {label}"
    assert url in html, f"Missing host URL: {url}"

assert 'id="custom-url"' in html and "function openCustom()" in html
assert "https://cdn.jsdelivr.net/gh/shayanplays21/GoldHEN-Quick-Launch@" in main
assert "/assets/selector.html" in main
assert "sceUserServiceInitialize(NULL)" in main
assert "sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL)" in main
assert "sceUserServiceTerminate()" in main
assert "sceKernelLoadStartModule" not in main
assert "sceKernelDlsym" not in main
assert "-lSceSystemService" in makefile
assert "-lSceUserService" in makefile
for path in (
    "sce_sys/about/right.sprx",
    "sce_module/libc.prx",
    "sce_module/libSceFios2.prx",
):
    assert path in makefile, f"Missing packaged system module: {path}"
assert "libSceSystemService" in makefile
assert "libSceUserService" in makefile
assert "GoldHEN-Quick-Launch-v1.12" in workflow
print("Source and package-layout validation passed.")
