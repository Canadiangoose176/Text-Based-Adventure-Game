# Revision History -- at the bottom of the document
################################################################################
# Compiler and Flags
CXX = g++
CXXVERSION = -std=c++17
CXXFLAGS = -Wall -Wextra $(CXXVERSION) -g -Iinclude
CXXWITHCOVERAGEFLAGS = $(CXXFLAGS) -fprofile-arcs -ftest-coverage
LINKFLAGS = -lgtest -lpthread

# Directories
SRC_DIR = src
PROJECT_SRC_DIR = src/project
GTEST_DIR = test
SRC_INCLUDE = include
INCLUDE = -I$(SRC_INCLUDE)

# Source Files
PROJECT_SOURCES = $(wildcard $(PROJECT_SRC_DIR)/*.cpp)
TEST_SOURCES = $(wildcard $(GTEST_DIR)/*.cpp)
MAIN_SOURCE = $(PROJECT_SRC_DIR)/main1.cpp  # Your specific main file

# Executables
PROJECT = project
GTEST = test_$(PROJECT)

# Pipeline Variables
VERSION = 1.0.0

################################################################################
# Targets
################################################################################

# Main project build (excludes test files)
$(PROJECT): $(filter-out $(TEST_SOURCES), $(PROJECT_SOURCES))
	$(CXX) $(CXXFLAGS) -o $@ $^

# Test executable build (excludes main1.cpp)
$(GTEST): $(filter-out $(MAIN_SOURCE), $(PROJECT_SOURCES)) $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LINKFLAGS)

# Pipeline-compatible targets
.PHONY: version
version:
	@echo "Version: $(VERSION)"
	@echo "Git Commit: $(shell git rev-parse --short HEAD)"
	@echo "Build Date: $(shell date)"
	@echo "Compiler: $(shell $(CXX) --version | head -n 1)"
	doxygen --version
	cppcheck --version
	cpplint --version
	gcov --version
	lcov --version
	valgrind --version

.PHONY: docs
docs:
	doxygen docs/code/doxyfile

# Test targets
.PHONY: test
test: $(GTEST)
	./$(GTEST)

.PHONY: memcheck
memcheck: $(GTEST)
	valgrind --tool=memcheck --leak-check=full --error-exitcode=1 ./$(GTEST)

.PHONY: coverage
coverage: clean
	$(CXX) $(CXXWITHCOVERAGEFLAGS) -o $(GTEST) $(filter-out $(MAIN_SOURCE), $(PROJECT_SOURCES)) $(TEST_SOURCES) $(LINKFLAGS)
	./$(GTEST)
	lcov --capture --directory . --output-file coverage.info --rc lcov_branch_coverage=1
	lcov --extract coverage.info "*$(PROJECT_SRC_DIR)/*" -o coverage.info
	genhtml coverage.info --output-directory coverage

.PHONY: static
static:
	cppcheck --verbose --enable=all $(PROJECT_SRC_DIR) $(GTEST_DIR) $(SRC_INCLUDE) --suppress=missingInclude --error-exitcode=1

.PHONY: style
style:
	cpplint $(PROJECT_SRC_DIR)/* $(GTEST_DIR)/* $(SRC_INCLUDE)/*

# Cleanup
.PHONY: clean
clean:
	rm -f $(PROJECT) $(GTEST) *.o *.gcno *.gcda coverage.info
	rm -rf coverage docs/code/html

.PHONY: all
all: $(PROJECT) test

.DEFAULT_GOAL = all