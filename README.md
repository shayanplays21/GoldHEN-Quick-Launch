# GoldHEN Payloads

A native PS4 payload menu for firmware 9.00 with GoldHEN 2.4b18.

## Built-in payloads

The PKG downloads and bundles these firmware-9.00 payloads during the build:

- App2USB
- Backup
- Disable ASLR
- Disable Updates
- App Dumper
- Enable Updates
- FTP Server
- History Blocker
- Restore
- ToDex

These are utility payloads compiled for the PS4 9.00 host by hippie68 from the projects credited in the upstream payload collection. The upstream source and attribution list is here:
https://github.com/hippie68/hippie68.github.io#sources-of-all-payloads

The payload binaries are fetched from the upstream `900/` directory at build time. GoldHEN itself is not included: this app is intended to run after GoldHEN is already active. Do not send `goldhen.bin` or PPPwn stage-2 binaries through the ordinary BinLoader menu.

## Custom payloads

Place additional raw PS4 `.bin` files in:

    /data/GoldHEN-Quick-Launch/

The app scans that folder as well as its built-in `/app0/payloads/` folder. Use GoldHEN FTP (port 2121) or a file manager to copy custom files.

## Controls

- D-pad Up/Down: select
- X: send selected payload
- Circle: refresh
- Options: exit

GoldHEN BinLoader must be enabled on TCP port 9090. The app sends raw payload bytes to the local BinLoader. A successful transfer does not guarantee that the payload executed. Only use payloads intended for firmware 9.00; incompatible payloads can crash the console.

## Build and testing

GitHub Actions downloads the built-in payloads, verifies that each is non-empty and starts with the raw PS4 payload entry byte, then packages them into the PKG. A successful CI build verifies compilation and package structure, not real-console operation.
