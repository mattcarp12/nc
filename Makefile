# Default compiler and flags
CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude -DLOCAL

# Build target directory
BUILD_DIR := /tmp/leetcode_builds

.PHONY: run clean

# Usage: make run FILE=path/to/solution.cpp
run:
ifndef FILE
	$(error Please specify a file to run. Example: make run FILE=problems/two_sum.cpp)
endif
	@mkdir -p $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(FILE) -o $(BUILD_DIR)/app
	@$(BUILD_DIR)/app