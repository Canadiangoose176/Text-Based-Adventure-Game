# Compiler and Flags
CXX = g++
CXXVERSION = -std=c++17
CXXFLAGS = -Wall -Wextra $(CXXVERSION) -g -Iinclude
CXXWITHCOVERAGEFLAGS = $(CXXFLAGS) -fprofile-arcs -ftest-coverage
LINKFLAGS = -lgtest -lpthread

# Directories
SRC_DIR = src/project
TEST_DIR = test
INCLUDE_DIR = include
INCLUDE = -I$(INCLUDE_DIR)

# Source Files
MAIN_SOURCE = src/project/main1.cpp  # Your game's main file
SRC_FILES = $(filter-out $(MAIN_SOURCE), $(wildcard $(SRC_DIR)/*.cpp))  # All except main1.cpp
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)  # All test files

# Executables
PROJECT = project
GTEST = test_$(PROJECT)

# Default Target
.DEFAULT_GOAL: all

# Main Build Target (game executable)
$(PROJECT): $(SRC_FILES) $(MAIN_SOURCE)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Test Build Target (test executable)
$(GTEST): $(TEST_SOURCES) $(SRC_FILES)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LINKFLAGS)

# Test Execution
test: $(GTEST)
	./$(GTEST)

# Coverage Report
coverage: clean
	$(CXX) $(CXXWITHCOVERAGEFLAGS) -o $(GTEST) $(TEST_SOURCES) $(SRC_FILES) $(LINKFLAGS)
	./$(GTEST)
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage

# Cleanup
clean:
	rm -f $(PROJECT) $(GTEST) *.o *.gcno *.gcda coverage.info
	rm -rf coverage

# Static Analysis
static:
	cppcheck --enable=all $(SRC_DIR) $(TEST_DIR) $(INCLUDE_DIR)

# Style Check
style:
	cpplint $(SRC_DIR)/* $(TEST_DIR)/* $(INCLUDE_DIR)/*

.PHONY: all test clean coverage static style