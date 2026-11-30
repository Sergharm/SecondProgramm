CXX        ?= g++
PYTHON     ?= python3
GCOV       ?= gcov
CLANG_TIDY ?= clang-tidy

CPPFLAGS += -Isrc
CXXFLAGS ?= -O2
WARNINGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror
TESTFLAGS := -std=c++17 -O2 -Itests

APP       := build/app
TESTS     := build/tests
SRC       := $(wildcard src/*.cpp)
OBJ       := $(patsubst src/%.cpp,build/obj/%.o,$(SRC))
LIB_OBJ   := $(filter-out build/obj/main.o,$(OBJ))
TEST_SRC  := $(wildcard tests/test_*.cpp) tests/bench.cpp
CATCH_OBJ := build/obj/catch.o

.PHONY: all build test bench lint coverage clean

all: build
build: $(APP)

$(APP): $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/obj/%.o: src/%.cpp | build/obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(WARNINGS) -MMD -MP -c $< -o $@

$(CATCH_OBJ): tests/catch_amalgamated.cpp tests/catch_amalgamated.hpp | build/obj
	$(CXX) $(TESTFLAGS) -c $< -o $@

$(TESTS): $(LIB_OBJ) $(CATCH_OBJ) $(TEST_SRC) $(wildcard src/*.h) tests/catch_amalgamated.hpp
	$(CXX) $(CPPFLAGS) $(TESTFLAGS) $(LDFLAGS) -o $@ $(TEST_SRC) $(LIB_OBJ) $(CATCH_OBJ) $(LDLIBS)

test: $(TESTS)
	./$(TESTS) '~[bench]'

bench: $(TESTS)
	./$(TESTS) '[bench]'

lint:
	$(CXX) $(CPPFLAGS) $(WARNINGS) -fsyntax-only $(SRC)
	$(CLANG_TIDY) --checks='-*,clang-analyzer-*' --warnings-as-errors='*' $(SRC) -- $(CPPFLAGS) -std=c++17

coverage:
	CXX="$(CXX)" GCOV="$(GCOV)" $(PYTHON) tests/coverage_html.py

build/obj:
	mkdir -p $@

clean:
	rm -rf build

-include $(OBJ:.o=.d)
