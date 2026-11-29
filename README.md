# GoldHEN Quick Launch

A minimal PS4 homebrew launcher project. The app loads the PS4 SystemService module, then asks the built-in browser to open a self-contained host selector.

## What changed in v1.10

- Rebuilt the source layout instead of hand-maintaining a long base64 string in C.
- The selector is now maintained as readable HTML in `assets/selector.html` and embedded automatically during the build.
- **Loads `libSceSystemService.sprx` before calling** `sceSystemServiceLaunchWebBrowser`. The previous version called the browser function without explicitly loading its module, which could crash during startup.
- Removed unused UserService linking and unrelated sample-module files.
- Added source validation before the package build and stricter artifact checks.

## Hosts

- [Nazky PSFree](https://nazky.github.io/PSFree/)
- [WebKitty](https://webkitty.arabpixel.net/)
- [Raw13G](https://raw13g.github.io/)
- [GamerHack G2All](https://gamerhack.github.io/g2all/)
- [Karo218](https://karo218.ir/)
- [PS4Boot](https://ps4boot.github.io/)

The selector also supports a custom HTTP or HTTPS URL.

## Build

The GitHub Actions workflow installs OpenOrbis Toolchain v0.5.4, validates the source, generates the embedded selector header and icon, builds the SELF, creates the PKG, checks the expected outputs, and uploads only the final PKG.

1. Open **Actions**.
2. Select **Build GoldHEN Quick Launch**.
3. Run the workflow or push a commit to `main`.
4. Download the artifact named **GoldHEN-Quick-Launch-v1.10**.

## Install and limitations

This is a homebrew PKG. Installing it requires an already-enabled homebrew environment and a package installer. It does not jailbreak the console or install GoldHEN.

The browser must accept the embedded `data:text/html;base64,` selector URL. The selected host still needs internet access, and host compatibility depends on the console firmware and the host itself.

**Build success is not proof of console runtime success.** The package must still be tested on a PS4. If it fails, report the exact error and whether it appears immediately or after the browser launch attempt.
