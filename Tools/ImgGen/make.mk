IMGGEN_CPP_SRCS := $(shell find Tools/ImgGen/Src/ -name '*.cpp')
IMGGEN_CPP_OBJS := $(IMGGEN_CPP_SRCS:%=$(OBJDIR)/%.o)

OUTPUT_DIRS += $(dir $(IMGGEN_CPP_OBJS))
OUTPUT_DIRS += $(BINDIR)/

IMGGEN_CXXFLAGS   := -std=c++23 -ITools/ImgGen/Src $(CONFIG_CXXFLAGS)
IMGGEN_LDCXXFLAGS := $(CONFIG_LDCXXFLAGS)

DEFINITION_FILES += $(IMGGEN_CPP_OBJS:%.o=%.d)

$(IMGGEN_CPP_OBJS): $$(dir $$@)
	$(CXX) $(IMGGEN_CXXFLAGS) -MMD -MP -c -o $@ $(@:$(OBJDIR)/%.o=%)
	$(call PROGRESS,'Compiled $(@:$(OBJDIR)/%.o=%)')

$(BINDIR)/ImgGen: $(IMGGEN_CPP_OBJS) | $$(dir $$@)
	$(CXX) $(IMGGEN_LDCXXFLAGS) -o $@ $(IMGGEN_CPP_OBJS)
	$(call PROGRESS,'Linked $@')

.PHONY: ImgGen
ImgGen: $(BINDIR)/ImgGen