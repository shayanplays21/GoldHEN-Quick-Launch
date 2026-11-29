from pathlib import Path
main=Path("src/main.cpp").read_text()
make=Path("Makefile").read_text()
readme=Path("README.md").read_text()
assert "sceSystemServiceLaunchWebBrowser" not in main
assert "scePadReadState" in main and "ORBIS_PAD_BUTTON_CROSS" in main
assert "/data/GoldHEN-Quick-Launch" in main and "htons(9090)" in main
assert "0xE9" in main and "MAX_PAYLOAD" in main
assert "/app0/payloads" in main and "files[i].name" in main
assert "BUILTIN_PAYLOADS" in make and "payloads/%.bin" in make
assert "app2usb.bin" in make and "history_blocker.bin" in make
assert "libSceVideoOut" in make and "libScePad" in make
assert "Built-in payloads" in readme and "firmware 9.00" in readme.lower()
print("Native source validation passed.")