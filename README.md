# GoldHEN Quick Launch

A small PS4 homebrew PKG that opens the PS4's built-in browser on a selector page with six host shortcuts and a custom URL field.

## v1.12 changes

This version follows the actual PS4 browser sample and the OpenOrbis homebrew package layout instead of dynamically loading SystemService by hand.

- Initializes `sceUserServiceInitialize(NULL)` before launching the browser.
- Calls `sceSystemServiceLaunchWebBrowser(uri, NULL)` using the normal linked system-library import.
- Links both `libSceSystemService` and `libSceUserService`.
- Includes the OpenOrbis runtime package files: `sce_sys/about/right.sprx`, `sce_module/libc.prx`, and `sce_module/libSceFios2.prx`.
- Opens the selector through the Git-Forge HTML Preview service, which fetches the commit-pinned HTML file and renders it as a web page. This avoids the `data:` URI and avoids jsDelivr's documented `text/plain` response for HTML files.
- Uses a visible custom URL text field, which is easier to operate with the PS4 on-screen keyboard than a JavaScript prompt.

## Reference implementations

The browser call and UserService initialization follow the [PS4 browser sample in ps4-payload-dev/sdk](https://github.com/ps4-payload-dev/sdk/blob/908baf5b1ac3b48bac0bebf213753d65e25e3c77/samples/browser/main.c) and its [Makefile](https://github.com/ps4-payload-dev/sdk/blob/908baf5b1ac3b48bac0bebf213753d65e25e3c77/samples/browser/Makefile).

The package layout follows the [OpenOrbis hello_world sample Makefile](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/samples/hello_world/Makefile) and the [RommPS PS4 homebrew package recipe](https://github.com/s0liton/RommPS/blob/9d2df37dc69eb501c225210163266ddd83febde5/platform/ps4/ps4.mk).

## Hosts

- [Nazky PSFree](https://nazky.github.io/PSFree/)
- [WebKitty](https://webkitty.arabpixel.net/)
- [Raw13G](https://raw13g.github.io/)
- [GamerHack G2All](https://gamerhack.github.io/g2all/)
- [Karo218](https://karo218.ir/)
- [PS4Boot](https://ps4boot.github.io/)

## Build

GitHub Actions installs OpenOrbis Toolchain v0.5.4, validates the source, builds the ELF and SELF, checks the required dynamic imports, stages the OpenOrbis runtime modules, builds the PKG, checks the package layout, and uploads the final PKG.

Download the artifact named **GoldHEN-Quick-Launch-v1.12** from the successful workflow run.

## Limitations

This is a homebrew PKG. Installing it requires an already-enabled homebrew environment and a package installer. It does not jailbreak the console or install GoldHEN.

A successful build proves compilation and package structure, not that the browser opens on a physical PS4. The selector also relies on the external HTML Preview service to fetch the public page. Hardware testing is still required.
