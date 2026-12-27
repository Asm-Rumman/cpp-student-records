CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iinclude
SRC      := src/student.cpp src/record_book.cpp src/csv_io.cpp
BUILD    := build

all: $(BUILD)/records

$(BUILD)/records: $(SRC) src/main.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/tests: $(SRC) tests/test_main.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -Itests -o $@ $^

test: $(BUILD)/tests
	./$(BUILD)/tests

run: $(BUILD)/records
	./$(BUILD)/records data/sample.csv

clean:
	rm -rf $(BUILD)

.PHONY: all test run clean
