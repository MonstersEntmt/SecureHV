.SILENT:
.SECONDEXPANSION:
MAKEFLAGS += --output-sync=target
MAKEARGS  :=

.DEFAULT_GOAL = all

WORKSPACE ?=

ifneq ($(MAKECMDGOALS),pre-configure)
	ifneq ($(WORKSPACE),)
-include Bin/$(WORKSPACE)-configure.mk
	else
-include Bin/configure.mk
	endif
endif

CONFIG               ?= dist
ARCH                 ?= x86_64
TOOLSET              ?= llvm
COMPILE_DB           ?= compile_commands.json
COMPILE_DB_WSL_AWARE ?= no
SKIP_DEFINITIONS     ?= no
MAKEARGS             += CONFIG ARCH TOOLSET COMPILE_DB COMPILE_DB_WSL_AWARE WORKSPACE SKIP_DEFINITIONS
CONFIGURE_OPTIONS    := CONFIG ARCH TOOLSET COMPILE_DB COMPILE_DB_WSL_AWARE
OUTPUT_DIRS          :=
DEFINITION_FILES     :=

MAKESAFE = $(MAKE) --no-print-directory $(foreach var,$(MAKEARGS),$(var)="$($(var))") $(1) -f $(firstword $(MAKEFILE_LIST)) $(2)
RUNMAKE  = +$(MAKESAFE)

include Build/Progress.mk

COMPILE_DB_ARGS :=
ifeq ($(COMPILE_DB_WSL_AWARE), yes)
COMPILE_DB_ARGS += --wsl
endif

ifneq ($(WORKSPACE),)

include Build/Toolsets/$(TOOLSET).mk
include Build/Arches/$(ARCH).mk

include Build/Workspaces/$(WORKSPACE).mk

ifneq ($(SKIP_DEFINITIONS), yes)
-include $(DEFINITION_FILES)
endif

$(sort $(OUTPUT_DIRS)):
	mkdir -p $@

.PHONY: clean pre-configure Bin/$(WORKSPACE)-configure.mk
clean:
	rm -rf $(BINDIR)
	rm -rf $(OBJDIR)
Bin/$(WORKSPACE)-configure.mk:
	mkdir -p Bin/
	printf "# Auto generated\n" > $@
	printf "$(foreach var,$(CONFIGURE_OPTIONS),$(var) := $($(var))\n)" >> $@
	$(call PROGRESS,'Built $@')
pre-configure: Bin/$(WORKSPACE)-configure.mk

else

$(sort $(OUTPUT_DIRS)):
	mkdir -p $@

.PHONY: all clean run pre-configure-hv pre-configure-tools Bin/configure.mk pre-configure compile-db-hv compile-db-tools compile-db-workspaces compile-db configure-workspace-hv configure-workspace-tools configure
all:
	$(call RUNMAKE,WORKSPACE=HV all)
clean:
	$(call RUNMAKE,WORKSPACE=HV clean)
run:
	$(call RUNMAKE,WORKSPACE=HV run)
pre-configure-hv:
	$(call RUNMAKE,SKIP_DEFINITIONS=yes WORKSPACE=HV pre-configure)
pre-configure-tools:
	$(call RUNMAKE,SKIP_DEFINITIONS=yes WORKSPACE=Tools pre-configure)
Bin/configure.mk:
	mkdir -p Bin/
	printf "# Auto generated\n" > $@
	printf "$(foreach var,$(CONFIGURE_OPTIONS),$(var) := $($(var))\n)" >> $@
	$(call PROGRESS,'Built $@')
pre-configure: Bin/configure.mk pre-configure-hv pre-configure-tools
compile-db-hv:
	$(call RUNMAKE,SKIP_DEFINITIONS=yes WORKSPACE=HV compile-db-workspace)
compile-db-tools:
	$(call RUNMAKE,SKIP_DEFINITIONS=yes WORKSPACE=Tools compile-db-workspace)
compile-db-workspaces: compile-db-hv compile-db-tools
compile-db:
	mkdir -p $(dir COMPILE_DB)/
	$(call RUNMAKE,--dry-run SKIP_DEFINITIONS=yes compile-db-workspaces) | python3 Build/CompileDB.py $(COMPILE_DB_ARGS) > $(COMPILE_DB)
	$(call PROGRESS,'Built compile_commands.json')
configure-workspace-hv:
	$(call RUNMAKE,WORKSPACE=HV configure-workspace)
configure-workspace-tools:
	$(call RUNMAKE,WORKSPACE=Tools configure-workspace)
configure: compile-db configure-workspace-hv configure-workspace-tools

endif