CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I./src
TARGET = build/game

SRC_DIR = src
BUILD_DIR = build

# Automatically find every .cpp file
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

# Convert src/file.cpp into build/file.o
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Default target
all: $(TARGET)

# Link object files
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

# Compile each .cpp file
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Include automatically generated header dependencies
-include $(OBJECTS:.o=.d)

# Remove generated files
clean:
	rm -rf $(BUILD_DIR)

# Rebuild everything
rebuild: clean all

.PHONY: all clean rebuild

