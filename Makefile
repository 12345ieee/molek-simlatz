CXX ?= g++
CXXFLAGS ?= -O2 -std=c++23
LDFLAGS ?= -s

HEADERS = $(wildcard *.hpp)

.PHONY: all clean debug

molek-simlatz: main.cpp sim.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) main.cpp sim.cpp -o $@

molek-traz: main_trace.cpp sim.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) main_trace.cpp sim.cpp -o $@

libmoleksymlaz.so: moleksymlaz.cpp sim.cpp moleksymlaz.h $(HEADERS)
	$(CXX) $(CXXFLAGS) -fPIC -shared moleksymlaz.cpp sim.cpp -o $@

all: molek-simlatz molek-traz libmoleksymlaz.so

clean:
	rm -f molek-simlatz molek-traz libmoleksymlaz.so

debug: LDFLAGS = -g
debug: molek-simlatz
