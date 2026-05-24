LLVMPATH   ?= /usr/bin
LLVMPREFIX ?=
LLVMSUFFIX ?=

CC  := "$(LLVMPATH)/$(LLVMPREFIX)clang$(LLVMSUFFIX)"
CXX := "$(LLVMPATH)/$(LLVMPREFIX)clang++$(LLVMSUFFIX)"
LD  := "$(LLVMPATH)/$(LLVMPREFIX)ld.lld$(LLVMSUFFIX)"

ifeq ($(shell command -v $(CC) >/dev/null 2>&1 && echo ok),)
$(error Requires $(CC) to point to clang 21 or newer)
endif
ifeq ($(shell command -v $(CXX) >/dev/null 2>&1 && echo ok),)
$(error Requires $(CXX) to point to clang++ 21 or newer)
endif
ifeq ($(shell command -v $(LD) >/dev/null 2>&1 && echo ok),)
$(error Requires $(LD) to point to ld.lld 21 or newer)
endif

CC_MAJOR  := $(shell $(CC) -dumpversion | sed 's/^\([0-9]\+\).*/\1/')
CXX_MAJOR := $(shell $(CXX) -dumpversion | sed 's/^\([0-9]\+\).*/\1/')
LD_MAJOR  := $(shell $(LD) -v | sed 's/^[^0-9]*\([0-9]\+\).*/\1/')

ifeq ($(shell [ $(CC_MAJOR) -ge 21 ] && echo ok),)
$(error clang version $(CC_MAJOR) is too old, need at least 21)
endif
ifeq ($(shell [ $(CXX_MAJOR) -ge 21 ] && echo ok),)
$(error clang++ version $(CXX_MAJOR) is too old, need at least 21)
endif
ifeq ($(shell [ $(LD_MAJOR) -ge 21 ] && echo ok),)
$(error ld.lld version $(LD_MAJOR) is too old, need at least 21)
endif

COMPILER_NAME := Clang

ifeq ($(CONFIG), debug)
CONFIG_CFLAGS     := -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
CONFIG_CXXFLAGS   := -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
else ifeq ($(CONFIG), release)
CONFIG_CFLAGS     := -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
CONFIG_CXXFLAGS   := -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
else ifeq ($(CONFIG), dist)
CONFIG_CFLAGS     := -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
CONFIG_CXXFLAGS   := -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
CONFIG_LDCXXFLAGS :=
CONFIG_LDFLAGS    :=
endif

CONFIGURE_OPTIONS += LLVMPATH LLVMPREFIX LLVMSUFFIX