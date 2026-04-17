CXX      ?= g++
CXXFLAGS  = -std=c++17 -Wall -Wextra -O2
SRCDIR    = src
TESTDIR   = test
BUILDDIR  = _build

SRC  = $(SRCDIR)/whenwords.cpp
TEST = $(TESTDIR)/test.cpp
BIN  = $(BUILDDIR)/WhenwordsTest

.PHONY: all test clean

all: test

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(BIN): $(SRC) $(TEST) $(SRCDIR)/whenwords.h $(TESTDIR)/lest.hpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -I$(SRCDIR) -I$(TESTDIR) -o $@ $(SRC) $(TEST)

test: $(BIN)
	$(BIN)

clean:
	rm -rf $(BUILDDIR)
