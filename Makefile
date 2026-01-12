.SILENT:
.SECONDEXPANSION:
MAKEFLAGS += --output-sync=target
MAKESAFE  := $(MAKE)

PROGRESS_SH := ./Build/Progress.sh

ifneq ($(words $(MAKECMDGOALS)), 1)
.DEFAULT_GOAL = all
%:
	$(MAKE) $@ --no-print-directory -rRf $(firstword $(MAKEFILE_LIST))
else

CONFIG ?= dist
ARCH   ?= x86_64

CC  := clang
CXX := clang++
LD  := ld.lld

COMPILER_NAME := Clang

BINDIR := Bin/$(CONFIG)-$(ARCH)
OBJDIR := Bin/Int-$(CONFIG)-$(ARCH)

OUTPUT_DIRS      :=
DEFINITION_FILES :=

ifeq ($(CONFIG), debug)
CONFIG_CFLAGS     := -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
CONFIG_CXXFLAGS   := -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
CONFIG_NASMFLAGS  := -O0 -gdwarf -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
CONFIG_QEMUARGS   := -debugcon stdio
else ifeq ($(CONFIG), release)
CONFIG_CFLAGS     := -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
CONFIG_CXXFLAGS   := -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
CONFIG_NASMFLAGS  := -Ox -gdwarf -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
CONFIG_QEMUARGS   := -debugcon stdio
else ifeq ($(CONFIG), dist)
CONFIG_CFLAGS     := -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
CONFIG_CXXFLAGS   := -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
CONFIG_NASMFLAGS  := -Ox -DBUILD_CONFIG=BUILD_CONFIG_DIST
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
CONFIG_QEMUARGS   :=
endif

include Build/$(ARCH).mk
include Build/Progress.mk

include Tools/make.mk
include HV/make.mk
include Build/Boot.mk

ifndef SKIP_DEFINITIONS
-include $(DEFINITION_FILES)
endif

$(sort $(OUTPUT_DIRS)):
	mkdir -p $@

.PHONY: clean
clean:
	rm -rf $(BINDIR)
	rm -rf $(OBJDIR)

.PHONY: all configure
all: HV Drive.img
configure: all

endif