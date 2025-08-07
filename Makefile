CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wno-unused-parameter -Iinclude `llvm-config --cxxflags` -fsanitize=address -g
LDFLAGS := `llvm-config --ldflags --system-libs --libs all`
SOURCES := $(wildcard src/*.cpp)
BUILD_DIR := build
OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
EXECUTABLE := $(BUILD_DIR)/brainfuck_compiler

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

test: all
	./run_tests.sh

clean:
	rm -rf $(BUILD_DIR)
	rm -f testcases/*/test_executable testcases/*/actual.out

format:
	clang-format -i $(SOURCES)

.PHONY: all clean test format
