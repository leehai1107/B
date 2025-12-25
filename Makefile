# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
LDFLAGS = -L./raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
INCLUDES = -I./raylib/src

# Directories
SRC_DIR = src
BUILD_DIR = build

# Files
TARGET = $(BUILD_DIR)/game.exe
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: $(BUILD_DIR) $(TARGET)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Link
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo Build complete!

# Compile
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Run the game
run: $(TARGET)
	$(TARGET)

# Clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean run
