# MEGA BEAT - Makefile del progetto
# Usa SGDK (makefile.gen) con il compilatore m68k di Ubuntu tramite l'adattatore m68k-sgdk-gcc.
#   make          compila la ROM release   -> rom/megabeat.bin
#   make debug    compila la ROM debug     -> rom/megabeat_debug.bin
#   make test     compila e lancia i test automatici sugli emulatori
#   make assets   rigenera la grafica dalle sorgenti (sprite, effetti, fondale)
#   make clean    cancella i file intermedi

GDK ?= /home/user/sgdk
export GDK
export PATH := /opt/sgdk-bin:$(PATH)
export PREFIX ?= m68k-linux-gnu-
export LIBGCC ?= $(GDK)/lib/libgcc.a
export CC := m68k-sgdk-gcc

ROM       := rom/megabeat.bin
ROM_DEBUG := rom/megabeat_debug.bin
SGDK_MAKE := $(MAKE) --no-print-directory -f $(GDK)/makefile.gen

.PHONY: all release debug test clean dirs assets

all: release

# SGDK scrive sempre in out/: out e' un collegamento a build/, cosi' i file intermedi stanno in build/
dirs:
	@mkdir -p build rom
	@[ -L out ] || ln -s build out

release: dirs
	@$(SGDK_MAKE) release
	@python3 tools/fix_header.py build/rom.bin $(ROM)

debug: dirs
	@$(SGDK_MAKE) debug
	@python3 tools/fix_header.py build/debug/rom.bin $(ROM_DEBUG)

test: release
	@python3 tools/test_rom.py $(ROM)

assets:
	@python3 tools/build_sprites.py res/player/hero.json
	@python3 tools/build_sprites.py res/enemies/enemy.json
	@python3 tools/make_effects.py
	@python3 tools/bg_convert.py res/backgrounds/source/provvisorio_rgb.png res/backgrounds/provvisorio.png --repeat 4

clean:
	@rm -rf build/* res/*.h $(ROM) $(ROM_DEBUG)
