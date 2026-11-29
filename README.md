# GoldHEN Quick Launch

A self-contained PS4 homebrew launcher for PS4 firmware 9.00. It opens the built-in Internet Browser to an embedded selector page. The selector is stored inside the app as a data URL: no website, web hosting, GitHub Pages, or separate selector download is required.

## Included hosts
- Nazky PSFree — https://nazky.github.io/PSFree/
- WebKitty — https://webkitty.arabpixel.net/
- Raw13G — https://raw13g.github.io/
- GamerHack G2All — https://gamerhack.github.io/g2all/
- Karo218 — https://karo218.ir/
- PS4Boot — https://ps4boot.github.io/

The embedded selector also has a Custom URL option. It accepts only URLs beginning with http:// or https://.

## Build
The GitHub Actions workflow downloads OpenOrbis PS4 Toolchain v0.5.4, builds the homebrew ELF/SELF, packages it as a PKG, and uploads the PKG artifact.

1. Open the repository's **Actions** tab.
2. Run **Build GoldHEN Quick Launch** using **Run workflow**, or push a commit to main.
3. Download the **GoldHEN-Quick-Launch-PS4-PKG** artifact from the completed run.

## Install and limitations
This is a homebrew PKG, not an official PlayStation application. Installing it requires an already-enabled homebrew environment and a package installer. It does not exploit the console, install GoldHEN, or bypass firmware security.

The selector is embedded in the PKG, so it does not need internet access to display. Internet access is required to open a selected host. The target PS4 browser's support for data: URLs must be verified; if it refuses the embedded page, a native on-console menu implementation will be needed instead. Host uptime and exploit compatibility are not guaranteed.
