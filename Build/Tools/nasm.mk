NASMPATH   ?= /usr/bin
NASMPREFIX ?=
NASMSUFFIX ?=

NASM := "$(NASMPATH)/$(NASMPREFIX)nasm$(NASMSUFFIX)"

ifeq ($(shell command -v $(NASM) >/dev/null 2>&1 && echo ok),)
$(error Requires $(NASM) to point to nasm)
endif

NASM_MAJOR := $(shell $(NASM) -v | sed 's/^[^0-9]*\([0-9]\+\).*/\1/')

ifeq ($(shell [ $(NASM_MAJOR) -ge 3 ] && echo ok),)
$(error nasm version $(NASM_MAJOR) is too old, need at least 3)
endif

ifeq ($(CONFIG), debug)
CONFIG_NASMFLAGS := -O0 -gdwarf -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
else ifeq ($(CONFIG), release)
CONFIG_NASMFLAGS := -Ox -gdwarf -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
else ifeq ($(CONFIG), dist)
CONFIG_NASMFLAGS := -Ox -DBUILD_CONFIG=BUILD_CONFIG_DIST
endif

CONFIGURE_OPTIONS += NASMPATH NASMPREFIX NASMSUFFIX