CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -Iinclude
BUILD_DIR := build

CORE_SRC := \
	src/cpu.cpp \
	src/memory.cpp \
	src/load.cpp \
	src/network.cpp \
	src/disk.cpp \
	src/process.cpp \
	src/format.cpp \
	src/dashboard.cpp

.PHONY: all test clean

all: $(BUILD_DIR)/procmon

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/procmon: $(BUILD_DIR) src/main.cpp $(CORE_SRC)
	$(CXX) $(CXXFLAGS) src/main.cpp $(CORE_SRC) -o $@

$(BUILD_DIR)/procmon_tests: $(BUILD_DIR) tests/test_parsers.cpp $(CORE_SRC)
	$(CXX) $(CXXFLAGS) tests/test_parsers.cpp $(CORE_SRC) -o $@

test: $(BUILD_DIR)/procmon_tests
	./$(BUILD_DIR)/procmon_tests

clean:
	rm -rf $(BUILD_DIR)
