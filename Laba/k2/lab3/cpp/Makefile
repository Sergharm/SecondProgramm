CXX       ?= g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Isrc
TESTFLAGS := -std=c++17 -O1 -Isrc -Itests

# Windows (cmd/PowerShell) и Linux/macOS используют разные команды и расширения.
ifeq ($(OS),Windows_NT)
  EXT := .exe
  PY  ?= python
else
  EXT :=
  PY  ?= python3
endif

APP   := build/app$(EXT)
TESTS := build/tests$(EXT)

SRC      := $(wildcard src/*.cpp)
OBJ      := $(patsubst src/%.cpp,build/obj/%.o,$(SRC))
LIB_OBJ  := $(filter-out build/obj/main.o,$(OBJ))
TEST_SRC := $(wildcard tests/test_*.cpp) tests/bench.cpp

.PHONY: all build test bench lint coverage clean

all: build

build: $(APP)

$(APP): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/obj/%.o: src/%.cpp src/*.h | build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/obj/catch.o: tests/catch_amalgamated.cpp | build/obj
	$(CXX) $(TESTFLAGS) -c $< -o $@

$(TESTS): $(LIB_OBJ) build/obj/catch.o $(TEST_SRC) tests/catch_amalgamated.hpp
	$(CXX) $(TESTFLAGS) -o $@ $(TEST_SRC) $(LIB_OBJ) build/obj/catch.o

test: $(TESTS)
	$(TESTS) "~[bench]"

bench: $(TESTS)
	$(TESTS) "[bench]"

lint:
	$(CXX) $(CXXFLAGS) -fsyntax-only $(SRC)
	clang-tidy $(SRC) -- -std=c++17 -Isrc

coverage:
	$(PY) tests/coverage_html.py

build/obj:
ifeq ($(OS),Windows_NT)
	if not exist build\obj mkdir build\obj
else
	mkdir -p build/obj
endif

clean:
ifeq ($(OS),Windows_NT)
	if exist build rmdir /s /q build
	if exist coverage rmdir /s /q coverage
	if exist coverage_obj rmdir /s /q coverage_obj
else
	rm -rf build coverage coverage_obj
endif
