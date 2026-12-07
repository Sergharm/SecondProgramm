CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic
TARGET := predator_prey
SOURCES := src/main.cpp src/animal.cpp src/simulation.cpp
HEADERS := $(wildcard include/*.hpp)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) -std=c++17 $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	$(RM) $(TARGET)
