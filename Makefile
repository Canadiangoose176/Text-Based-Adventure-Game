# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -std=c++17 -g -Iinclude

# Source files
SRC_DIR = src/project
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)

# Object files
OBJ_FILES = $(SRC_FILES:.cpp=.o)

# Output executable
TARGET = project

# Default rule: Compile the program
all: $(TARGET)

# Link object files into the final executable and remove them afterward
$(TARGET): $(OBJ_FILES)
	$(CXX) $(OBJ_FILES) -o $(TARGET)
	rm -f $(OBJ_FILES)  # Remove .o files after linking

# Compile .cpp files into .o files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule to remove compiled files
clean:
	rm -f $(OBJ_FILES) $(TARGET)

# Phony targets (not real files)
.PHONY: all clean
