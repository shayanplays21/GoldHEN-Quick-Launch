TITLE := GoldHEN Payloads
VERSION := 3.00
TITLE_ID := BREW00991
CONTENT_ID := IV0000-BREW00991_00-QUICKLAUNCH00001
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
INTDIR := build
CFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -Wall -Wextra -Wno-unused-parameter -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include
CXXFLAGS := $(CFLAGS) -isystem $(TOOLCHAIN)/include/c++/v1
LIBS := -lc -lkernel -lc++ -lSceVideoOut -lSceUserService -lScePad
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crt1.o
PKGTOOL := $(TOOLCHAIN)/bin/linux/PkgTool.Core
CREATE_FSELF := $(TOOLCHAIN)/bin/linux/create-fself
CREATE_GP4 := $(TOOLCHAIN)/bin/linux/create-gp4
BUILTIN_PAYLOADS := app2usb.bin backup.bin disable_aslr.bin disable_updates.bin dumper.bin enable_updates.bin ftp.bin history_blocker.bin restore.bin todex.bin
BUILTIN_FILES := $(addprefix payloads/,$(BUILTIN_PAYLOADS))
.PHONY: all clean payloads
all: $(CONTENT_ID).pkg
$(INTDIR):
	mkdir -p $(INTDIR)
payloads:
	mkdir -p payloads
payloads/%.bin: | payloads
	curl -fL --retry 3 "https://raw.githubusercontent.com/hippie68/hippie68.github.io/main/900/$*.bin" -o "$@"
$(INTDIR)/main.o: src/main.cpp src/graphics.h | $(INTDIR)
	clang++ $(CXXFLAGS) -Isrc -o $@ $<
$(INTDIR)/graphics.o: src/graphics.cpp src/graphics.h | $(INTDIR)
	clang++ $(CXXFLAGS) -Isrc -o $@ $<
eboot.bin: $(INTDIR)/main.o $(INTDIR)/graphics.o
	ld.lld $(INTDIR)/main.o $(INTDIR)/graphics.o -o $(INTDIR)/launcher.elf $(LDFLAGS)
	readelf -d $(INTDIR)/launcher.elf > $(INTDIR)/dynamic-dependencies.txt
	grep -q 'libSceVideoOut' $(INTDIR)/dynamic-dependencies.txt
	grep -q 'libScePad' $(INTDIR)/dynamic-dependencies.txt
	$(CREATE_FSELF) -in=$(INTDIR)/launcher.elf -out=$(INTDIR)/launcher.oelf --eboot "eboot.bin" --paid 0x3800000000000011
sce_sys/param.sfo: Makefile
	mkdir -p sce_sys
	$(PKGTOOL) sfo_new $@
	$(PKGTOOL) sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKGTOOL) sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKGTOOL) sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	$(PKGTOOL) sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(PKGTOOL) sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKGTOOL) sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(PKGTOOL) sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(PKGTOOL) sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKGTOOL) sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKGTOOL) sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'
sce_sys/about/right.sprx: Makefile
	mkdir -p sce_sys/about
	test -s $(TOOLCHAIN)/src/modules/right.sprx
	cp $(TOOLCHAIN)/src/modules/right.sprx $@
sce_module/libc.prx: Makefile
	mkdir -p sce_module
	test -s $(TOOLCHAIN)/src/modules/libc.prx
	cp $(TOOLCHAIN)/src/modules/libc.prx $@
sce_module/libSceFios2.prx: Makefile
	mkdir -p sce_module
	test -s $(TOOLCHAIN)/src/modules/libSceFios2.prx
	cp $(TOOLCHAIN)/src/modules/libSceFios2.prx $@
pkg.gp4: eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx sce_module/libc.prx sce_module/libSceFios2.prx $(BUILTIN_FILES)
	@for f in $(BUILTIN_FILES); do test -s "$$f" || { echo "Empty payload: $$f"; exit 1; }; first="$$(od -An -tx1 -N1 "$$f" | xargs)"; echo "Checking $$f (first byte $$first)"; test "$$first" = "e9" || { echo "Unexpected entry byte in payload: $$f"; exit 1; }; done
	$(CREATE_GP4) -out $@ --content-id=$(CONTENT_ID) --files "eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx sce_module/libc.prx sce_module/libSceFios2.prx $(BUILTIN_FILES)"
$(CONTENT_ID).pkg: pkg.gp4
	$(PKGTOOL) pkg_build $< .
clean:
	rm -rf $(INTDIR) eboot.bin pkg.gp4 $(CONTENT_ID).pkg sce_sys/param.sfo sce_sys/about/right.sprx sce_module/libc.prx sce_module/libSceFios2.prx