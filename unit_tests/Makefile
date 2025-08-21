# Google Test Unit Tests Makefile

# Compiler settings
CXX = g++
CC = gcc
CXXFLAGS = -Wall -Wextra -std=c++14 -pthread
CFLAGS = -Wall -Wextra -std=c99 -fPIC

# Coverage flags for gcov/lcov
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage

# Google Test settings - using system installation
GTEST_INCLUDE = -I/usr/include
GTEST_LIBS = -L/usr/lib/x86_64-linux-gnu -lgtest -lgtest_main -pthread

# Source files
SRC_DIR = ..
TEST_SOURCES = test_csv_processor.cpp
C_SOURCES = $(SRC_DIR)/csv_processor.c

# Object files
TEST_OBJECTS = $(TEST_SOURCES:.cpp=.o)
C_OBJECTS = csv_processor_test.o

# Target executable
TARGET = test_runner

# Default target: build and run tests
all: $(TARGET)

# Build the test executable
$(TARGET): $(TEST_OBJECTS) $(C_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(TEST_OBJECTS) $(C_OBJECTS) $(GTEST_LIBS)

# Compile test source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(GTEST_INCLUDE) -I$(SRC_DIR) -c $< -o $@

# Compile C source files for testing
csv_processor_test.o: $(SRC_DIR)/csv_processor.c
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

# Build with coverage support
coverage: CFLAGS += $(COVERAGE_FLAGS)
coverage: CXXFLAGS += $(COVERAGE_FLAGS)
coverage: $(TARGET)

# Run tests
test: $(TARGET)
	./$(TARGET)

# Generate coverage report using gcov
gcov-report: coverage test
	@echo "Generating gcov coverage report..."
	gcov csv_processor_test.gcda -o .
	@echo "Coverage files generated:"
	@ls -la *.gcov

# Generate HTML coverage report using lcov
lcov-report: coverage test
	@echo "Generating lcov HTML coverage report..."
	# Create coverage data file
	lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
	# Filter out system headers (keep our source files)
	lcov --remove coverage.info '/usr/*' --output-file coverage_filtered.info --ignore-errors unused
	# Generate HTML report
	genhtml coverage_filtered.info --output-directory coverage_html
	@echo "HTML coverage report generated in coverage_html/"
	@echo "Open coverage_html/index.html in your browser to view the report"

# Install Google Test (Ubuntu/Debian) - simplified version
install-gtest:
	@echo "Installing Google Test..."
	@echo "Please run the following commands manually:"
	@echo "sudo apt-get update"
	@echo "sudo apt-get install -y libgtest-dev cmake build-essential"
	@echo ""
	@echo "If that doesn't work due to repository issues, try:"
	@echo "sudo apt-get install -y libgtest-dev cmake build-essential --fix-missing"

# Install coverage tools
install-coverage-tools:
	@echo "Installing coverage tools..."
	sudo apt-get install -y gcov lcov
	@echo "Coverage tools installation completed"

# Clean build artifacts and coverage files
clean:
	rm -f $(TEST_OBJECTS) $(C_OBJECTS) $(TARGET)
	rm -f *.gcda *.gcno *.gcov coverage.info coverage_filtered.info
	rm -rf coverage_html
	rm -f test_input.csv test_output.csv empty_file.csv

# Run tests with verbose output
test-verbose: $(TARGET)
	./$(TARGET) --gtest_output=xml:test_results.xml

# Complete test and coverage workflow
full-report: clean coverage test gcov-report lcov-report
	@echo ""
	@echo "🎉 Complete test and coverage analysis finished!"
	@echo "📊 Coverage Summary:"
	@grep "Lines executed" *.gcov | head -1 || echo "Coverage data generated"
	@echo "📁 HTML Report: Open coverage_html/index.html in your browser"
	@echo ""

# Show help
help:
	@echo "Available targets:"
	@echo "  all              - Build test executable (default)"
	@echo "  test             - Build and run tests"
	@echo "  coverage         - Build with coverage support"
	@echo "  gcov-report      - Generate gcov coverage report"
	@echo "  lcov-report      - Generate HTML coverage report"
	@echo "  full-report      - Complete test + coverage workflow"
	@echo "  install-gtest    - Install Google Test framework"
	@echo "  install-coverage-tools - Install gcov and lcov"
	@echo "  test-verbose     - Run tests with XML output"
	@echo "  clean            - Clean build artifacts"
	@echo "  help             - Show this help message"

.PHONY: all test coverage gcov-report lcov-report full-report install-gtest install-coverage-tools clean test-verbose help
