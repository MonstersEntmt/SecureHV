BINDIR := Tools/Bin/$(CONFIG)-$(ARCH)
OBJDIR := Tools/Bin/Int-$(CONFIG)-$(ARCH)

include Tools/make.mk

.PHONY: all compile-db-workspace configure-workspace
all: Tools
compile-db-workspace: Tools
configure-workspace: