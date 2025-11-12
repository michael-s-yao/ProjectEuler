CXX = g++
CXXFLAGS = -std=c++14 -Wall
SRCDIR = src
OUTDIR = bin
SRCS := $(wildcard $(SRCDIR)/*.cpp)
EXES := $(patsubst $(SRCDIR)/%.cpp,$(OUTDIR)/%,$(SRCS))
NAMES := $(notdir $(basename $(SRCS)))

all: $(EXES)

$(OUTDIR)/%: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(NAMES): %: $(OUTDIR)/%
	@true

clean:
	rm -rf $(OUTDIR) && mkdir -p $(OUTDIR)
