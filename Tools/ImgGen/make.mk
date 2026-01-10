TOOLS_IMGGEN_CPP_SRCS := $(shell find Tools/ImgGen/Src/ -name '*.cpp')
TOOLS_IMGGEN_CPP_OBJS := $(TOOLS_IMGGEN_CPP_SRCS:%=$(OBJDIR)/%.o)

TOOLS_IMGGEN_CXXFLAGS   := -std=c++23 -ITools/ImgGen/Src
TOOLS_IMGGEN_LDCXXFLAGS := #-fuse-ld=lld

ifeq ($(CONFIG), debug)
TOOLS_IMGGEN_CXXFLAGS += -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
else ifeq ($(CONFIG), release)
TOOLS_IMGGEN_CXXFLAGS += -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
else ifeq ($(CONFIG), dist)
TOOLS_IMGGEN_CXXFLAGS += -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
endif

$(TOOLS_IMGGEN_CPP_OBJS): $(OBJDIR)/%.o: %
	mkdir -p $(dir $@)
	$(CXX) $(TOOLS_IMGGEN_CXXFLAGS) -c -o $@ $<
	echo Compiled $<

$(BINDIR)/Tools/ImgGen: $(TOOLS_IMGGEN_CPP_OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(TOOLS_IMGGEN_LDCXXFLAGS) -o $@ $(TOOLS_IMGGEN_CPP_OBJS)
	echo Linked $@

Tools/ImgGen: $(BINDIR)/Tools/ImgGen