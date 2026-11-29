# GoldHEN Quick Launch

A small PS4 homebrew shortcut for opening the PS4 Internet Browser at a host selector page. The selector contains the six user-approved host links and a Custom URL field.

## Included hosts

- Nazky PSFree — https://nazky.github.io/PSFree/
- WebKitty — https://webkitty.arabpixel.net/
- Raw13G — https://raw13g.github.io/
- GamerHack G2All — https://gamerhack.github.io/g2all/
- Karo218 — https://karo218.ir/
- PS4Boot — https://ps4boot.github.io/

The app calls `sceSystemServiceLaunchWebBrowser()` to open the hosted selector. The selector then navigates to the selected host. Custom URLs are limited to HTTP/HTTPS.

## Build

The GitHub Actions workflow downloads OpenOrbis PS4 Toolchain v0.5.4, builds the homebrew ELF/SELF, packages it as a PKG, and deploys the selector page to GitHub Pages.

1. Open the repository's **Actions** tab.
2. Run **Build GoldHEN Quick Launch** using **Run workflow**, or push a commit to `main`.
3. Download the `GoldHEN-Quick-Launch-PS4-PKG` artifact from the completed run.

If GitHub Pages has not been enabled for this repository, set **Settings → Pages → Build and deployment → Source → GitHub Actions**, then rerun the workflow.

## Install

This is a homebrew PKG, not an official PlayStation application. Installing it requires an already-enabled homebrew environment and a package installer. It does not exploit the console, install GoldHEN, or bypass firmware security. The browser shortcut is designed around the user's PS4 9.00 setup; the selector itself is ordinary static HTML.

## Important limitations

- The app requires an internet connection to load the hosted selector and the chosen host.
- A host may be offline, changed, or incompatible at any time. The list is not a guarantee of current exploit compatibility.
- The browser launch call and PKG must still be tested on the actual PS4. A successful GitHub Actions build only proves that the package compiled and packaged.
