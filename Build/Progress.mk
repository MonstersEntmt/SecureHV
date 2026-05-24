PROGRESS_TOTAL :=
MAKEARGS       += PROGRESS_TOTAL

COUNTFILE := Bin/Count
ifndef PROGRESS
ifeq ($(PROGRESS_TOTAL),)
PROGRESS_TOTAL := $(shell $(call MAKESAFE,$(MAKECMDGOALS) -nrR PROGRESS="COUNTTHIS") | grep -c "COUNTTHIS")
$(shell rm -f "$(COUNTFILE)")
endif
define PROGRESS
python3 Build/Progress.py "$(COUNTFILE)" $(PROGRESS_TOTAL) $(1)
endef
endif