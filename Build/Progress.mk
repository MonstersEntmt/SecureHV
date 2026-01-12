COUNTFILE ?= $(OBJDIR)/Count
ifndef PROGRESS
TOTAL := $(shell $(MAKE) $(MAKECMDGOALS) CONFIG=$(CONFIG) ARCH=$(ARCH) --no-print-directory -nrRf $(firstword $(MAKEFILE_LIST)) PROGRESS="COUNTTHIS" | grep -c "COUNTTHIS")
$(shell rm -f "$(COUNTFILE)")
define PROGRESS
$(PROGRESS_SH) "$(COUNTFILE)" $(TOTAL) $(1)
endef
endif