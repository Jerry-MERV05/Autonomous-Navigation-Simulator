# Autonomous Navigation Simulator
# Build configuration

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude -MMD -MP

BUILD_DIR = build

# Component object files
OBJECTS = $(BUILD_DIR)/environment.o $(BUILD_DIR)/robot.o

# Test executables
ENV_TEST = $(BUILD_DIR)/test_environment
ROBOT_TEST = $(BUILD_DIR)/test_robot

# Dependency files
DEPS = $(OBJECTS:.o=.d) \
       $(BUILD_DIR)/test_environment.d \
       $(BUILD_DIR)/test_robot.d

.PHONY: all test test-environment test-robot clean

# Default: compile components
all: $(OBJECTS)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile Environment tests
$(BUILD_DIR)/test_environment.o: tests/test_environment.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile Robot tests
$(BUILD_DIR)/test_robot.o: tests/test_robot.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link Environment test executable
$(ENV_TEST): $(BUILD_DIR)/test_environment.o $(BUILD_DIR)/environment.o
	$(CXX) $^ -o $@

# Link Robot test executable
$(ROBOT_TEST): $(BUILD_DIR)/test_robot.o $(OBJECTS)
	$(CXX) $^ -o $@

# Run Environment tests
test-environment: $(ENV_TEST)
	./$(ENV_TEST)

# Run Robot tests
test-robot: $(ROBOT_TEST)
	./$(ROBOT_TEST)

# Run all tests
test: test-environment test-robot

# Remove generated files
clean:
	rm -rf $(BUILD_DIR)

# Automatically track header dependencies
-include $(DEPS)
