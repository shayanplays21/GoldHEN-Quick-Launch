# GoldHEN Quick Launch — Native PS4 payload manager

Native OpenOrbis application for PS4 firmware 9.00 with GoldHEN 2.4b18. It does not open the PS4 browser.

## Controls
- D-pad Up/Down: select a payload
- X: send selected payload
- Circle: refresh files
- Options: exit

## Payload directory
Put compatible raw PS4 .bin payloads in:

    /data/GoldHEN-Quick-Launch/

The app creates the directory on first run. Transfer files using GoldHEN FTP on port 2121 or a file manager. The app scans regular .bin files and displays up to 128 entries. It rejects empty files, files larger than 64 MiB, and files that do not begin with the raw PS4 payload entry marker (0xE9).

## Sending
The app connects to 127.0.0.1:9090 and sends the selected file's raw bytes over TCP. GoldHEN's BinLoader server must be enabled in GoldHEN settings. A completed TCP transfer does not prove the payload executed successfully.

GoldHEN documents BinLoader on port 9090 and warns that it is experimental; incompatible payloads can crash the console. Use payloads built for your exact firmware from trusted sources. The supplied GoldHEN archive contains GoldHEN itself and PPPwn stage2 binaries, not a ready-made menu of ordinary userland payloads. Do not treat goldhen.bin or stage2_9.00.bin as normal BinLoader payloads.

## Build
Requires OpenOrbis PS4 Toolchain v0.5.4, clang/clang++, lld, make, and .NET 6 runtime. Set OO_PS4_TOOLCHAIN to the toolchain root and run make. GitHub Actions builds the PKG; a successful CI build still requires real-console testing.