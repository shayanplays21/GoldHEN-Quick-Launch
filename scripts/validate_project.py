from pathlib import Path
main=Path("src/main.cpp").read_text()
make=Path("Makefile").read_text()
readme=Path("README.md").read_text()
assert "sceSystemServiceLaunchWebBrowser" not in main
assert "scePadReadState" in main and "ORBIS_PAD_BUTTON_CROSS" in main
assert "/data/GoldHEN-Quick-Launch" in main and "htons(9090)" in main
assert "0xE9" in main and "MAX_PAYLOAD" in main
assert "libSceVideoOut" in make and "libScePad" in make
assert "does not open the PS4 browser" in readme
print("Native source validation passed.")