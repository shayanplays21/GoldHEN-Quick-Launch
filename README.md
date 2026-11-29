# GoldHEN Quick Launch

A minimal PS4 homebrew launcher. It opens the PS4 built-in browser on a selector page containing six host shortcuts and a custom URL option.

## v1.11 runtime fix

The browser API is **not** linked as a normal SystemService dependency. The app now:

1. Loads /system/common/lib/libSceSystemService.sprx using sceKernelLoadStartModule.
2. Resolves sceSystemServiceLaunchWebBrowser from that module with sceKernelDlsym.
3. Checks both calls for errors and checks that the resolved function pointer is non-null.
4. Calls the resolved function with the selector URL.

This follows the PS4 userland module-loading and symbol-resolution model documented by PS4 SDK references. The build also inspects the ELF dynamic dependencies and fails if a direct libSceSystemService dependency sneaks back in.

## Hosts

- [Nazky PSFree](https://nazky.github.io/PSFree/)
- [WebKitty](https://webkitty.arabpixel.net/)
- [Raw13G](https://raw13g.github.io/)
- [GamerHack G2All](https://gamerhack.github.io/g2all/)
- [Karo218](https://karo218.ir/)
- [PS4Boot](https://ps4boot.github.io/)

The selector also supports a custom HTTP or HTTPS URL.

## Build

The GitHub Actions workflow installs OpenOrbis Toolchain v0.5.4, validates the source, generates the selector header and package icon, builds the ELF/SELF/PKG, checks the ELF dependencies and package contents, and uploads the final PKG.

Download the artifact named **GoldHEN-Quick-Launch-v1.11** from the successful workflow run.

## Limitations

This is a homebrew PKG. Installing it requires an already-enabled homebrew environment and a package installer. It does not jailbreak the console or install GoldHEN.

The build can verify compilation, ELF dependencies, and package structure, but it cannot emulate the PS4 browser or prove the launcher works on physical firmware. Hardware testing is still required.
