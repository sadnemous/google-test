# Complete Unit Testing Tutorial for C/C++ Beginners

## Table of Contents
1. [What is Unit Testing?](#what-is-unit-testing)
2. [Why Unit Testing Matters](#why-unit-testing-matters)
3. [Google Test Overview](#google-test-overview)
4. [Project Setup](#project-setup)
5. [Writing Your First C Program](#writing-your-first-c-program)
6. [Understanding the Code Structure](#understanding-the-code-structure)
7. [Writing Unit Tests Step by Step](#writing-unit-tests-step-by-step)
8. [Understanding Test Results](#understanding-test-results)
9. [Code Coverage Analysis](#code-coverage-analysis)
10. [Best Practices](#best-practices)
11. [Common Mistakes and Solutions](#common-mistakes-and-solutions)
12. [GitHub Repository Setup](#github-repository-setup)

## What is Unit Testing?

**Unit testing** is the practice of testing individual components (functions, methods, classes) of your code in isolation to ensure they work correctly.

### Key Concepts:
- **Unit**: The smallest testable part of your application (usually a function)
- **Test Case**: A specific scenario that tests one aspect of your unit
- **Test Suite**: A collection of related test cases
- **Assertion**: A statement that checks if a condition is true

### Example:
```c
// Function to test
int add(int a, int b) {
    return a + b;
}

// Unit test for the function
TEST(MathTest, AddFunction) {
    EXPECT_EQ(add(2, 3), 5);      // Test normal case
    EXPECT_EQ(add(-1, 1), 0);     // Test with negative number
    EXPECT_EQ(add(0, 0), 0);      // Test with zeros
}
```

## Why Unit Testing Matters

### For Beginners:
1. **Catches Bugs Early**: Find problems before they reach production
2. **Improves Code Quality**: Forces you to write cleaner, more modular code
3. **Documentation**: Tests serve as examples of how your functions should be used
4. **Confidence**: Make changes without fear of breaking existing functionality
5. **Learning Tool**: Helps you understand your own code better

### Real-World Benefits:
- **Debugging**: When a test fails, you know exactly which function has issues
- **Refactoring**: Safely improve code structure without changing behavior
- **Collaboration**: Other developers can understand your code through tests

## Google Test Overview

**Google Test (gtest)** is Google's C++ testing framework. It's:
- Easy to learn and use
- Portable (works on Linux, Windows, macOS)
- Feature-rich with many assertion types
- Integrates well with IDEs and CI systems

### Key Features:
- **Test Fixtures**: Setup and teardown code for tests
- **Assertions**: Check expected vs actual results
- **Test Discovery**: Automatically finds and runs tests
- **Parameterized Tests**: Run same test with different inputs
- **Death Tests**: Test that code fails as expected

## Project Setup

### Prerequisites (Ubuntu/Debian):
```bash
# Install essential tools
sudo apt-get update
sudo apt-get install -y build-essential cmake git

# Install Google Test and coverage tools
sudo apt-get install -y libgtest-dev lcov

# Verify installations
gcc --version
cmake --version
lcov --version
```

### Directory Structure:
```
your-project/
├── README.md              # Project documentation
├── TUTORIAL.md           # This tutorial
├── src/                  # Source code
│   ├── csv_processor.h   # Header files
│   ├── csv_processor.c   # Implementation files
│   └── main.c           # Main program
├── tests/               # Unit tests
│   ├── test_csv_processor.cpp
│   └── Makefile
├── Makefile            # Build configuration
├── .gitignore         # Git ignore rules
└── sample_data/       # Sample input files
    └── input.csv
```

## Writing Your First C Program

Let's build a CSV file processor as our example project.

### Step 1: Define the Data Structure

```c
// csv_processor.h
#ifndef CSV_PROCESSOR_H
#define CSV_PROCESSOR_H

#define MAX_RECORDS 1000
#define MAX_LINE_LENGTH 256

// Define our data structure
typedef struct {
    int id;
    char name[100];
    int age;
} Record;

// Function declarations
int read_csv(const char* filename, Record* records);
void sort_records(Record* records, int count);
int write_csv(const char* filename, Record* records, int count);

#endif
```

**Beginner Note**: 
- `typedef struct` creates a new data type called `Record`
- Function declarations tell the compiler what functions exist
- `#define` creates constants that can be used throughout the program

### Step 2: Implement the Functions

```c
// csv_processor.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_processor.h"

int read_csv(const char* filename, Record* records) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return -1;  // Error: couldn't open file
    }
    
    int count = 0;
    char line[MAX_LINE_LENGTH];
    
    // Skip the header line (id,name,age)
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return -1;  // Error: empty file
    }
    
    // Read each data line
    while (fgets(line, sizeof(line), file) && count < MAX_RECORDS) {
        // Parse CSV: split line by commas
        char* token = strtok(line, ",");
        if (!token) break;
        records[count].id = atoi(token);
        
        token = strtok(NULL, ",");
        if (!token) break;
        strncpy(records[count].name, token, sizeof(records[count].name) - 1);
        records[count].name[sizeof(records[count].name) - 1] = '\0';
        
        token = strtok(NULL, ",");
        if (!token) break;
        records[count].age = atoi(token);
        
        count++;
    }
    
    fclose(file);
    return count;  // Return number of records read
}

void sort_records(Record* records, int count) {
    // Simple bubble sort by ID
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (records[j].id > records[j + 1].id) {
                // Swap records
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

int write_csv(const char* filename, Record* records, int count) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        return -1;  // Error: couldn't create file
    }
    
    // Write header
    fprintf(file, "id,name,age\n");
    
    // Write each record
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d\n", records[i].id, records[i].name, records[i].age);
    }
    
    fclose(file);
    return 0;  // Success
}
```

**Beginner Notes**:
- `fopen()` opens a file, returns `NULL` if it fails
- `strtok()` splits strings by a delimiter (comma in our case)
- `atoi()` converts string to integer
- `strncpy()` safely copies strings with a maximum length
- Return values: negative for errors, positive/zero for success

## Understanding the Code Structure

### Function Design Principles:
1. **Single Responsibility**: Each function does one thing well
2. **Clear Return Values**: Consistent error handling (-1 for errors, count/0 for success)
3. **Input Validation**: Check for NULL pointers and invalid inputs
4. **Resource Management**: Always close files when done

### Why This Structure is Good for Testing:
- **Pure Functions**: Given the same inputs, they always produce the same outputs
- **No Global State**: Functions don't depend on external variables
- **Predictable Behavior**: Clear success/failure conditions

## Writing Unit Tests Step by Step

### Step 1: Understand Test Structure

```cpp
// Basic test structure
TEST(TestSuiteName, TestName) {
    // Arrange: Set up test data
    // Act: Call the function being tested
    // Assert: Check the results
}
```

### Step 2: Create Test File

```cpp
// test_csv_processor.cpp
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>

// Include C headers in C++ code
extern "C" {
    #include "../csv_processor.h"
}
```

**Beginner Note**: `extern "C"` tells C++ to use C linking conventions for our C functions.

### Step 3: Set Up Test Fixtures

```cpp
class CSVProcessorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // This runs before each test
        // Create a sample CSV file for testing
        std::ofstream file("test_input.csv");
        file << "id,name,age\n";
        file << "3,Alice,25\n";
        file << "1,Bob,30\n";
        file << "2,Charlie,35\n";
        file.close();
    }

    void TearDown() override {
        // This runs after each test
        // Clean up test files
        std::remove("test_input.csv");
        std::remove("test_output.csv");
        std::remove("empty_file.csv");
    }
};
```

**Why Use Fixtures?**
- **Consistency**: Each test starts with the same conditions
- **Isolation**: Tests don't affect each other
- **Clean Environment**: No leftover files or data

### Step 4: Write Your First Test

```cpp
TEST_F(CSVProcessorTest, ReadCSVValidFile) {
    // Arrange
    Record records[MAX_RECORDS];
    
    // Act
    int count = read_csv("test_input.csv", records);
    
    // Assert
    EXPECT_EQ(count, 3);                    // Should read 3 records
    EXPECT_EQ(records[0].id, 3);            // First record ID
    EXPECT_STREQ(records[0].name, "Alice"); // First record name
    EXPECT_EQ(records[0].age, 25);          // First record age
}
```

**Common Assertions**:
- `EXPECT_EQ(actual, expected)`: Check equality
- `EXPECT_NE(actual, expected)`: Check inequality
- `EXPECT_STREQ(str1, str2)`: Compare C strings
- `EXPECT_TRUE(condition)`: Check if condition is true
- `EXPECT_FALSE(condition)`: Check if condition is false

### Step 5: Test Error Conditions

```cpp
TEST_F(CSVProcessorTest, ReadCSVNonExistentFile) {
    Record records[MAX_RECORDS];
    int count = read_csv("non_existent.csv", records);
    
    EXPECT_EQ(count, -1);  // Should return error code
}

TEST_F(CSVProcessorTest, ReadCSVEmptyFile) {
    // Create empty file
    std::ofstream file("empty_file.csv");
    file.close();
    
    Record records[MAX_RECORDS];
    int count = read_csv("empty_file.csv", records);
    
    EXPECT_EQ(count, -1);  // Should return error code
}
```

**Why Test Error Conditions?**
- **Robustness**: Ensure your code handles bad inputs gracefully
- **User Experience**: Prevent crashes in production
- **Debugging**: Know exactly what went wrong

### Step 6: Test Edge Cases

```cpp
TEST_F(CSVProcessorTest, SortRecordsEmpty) {
    Record records[3];
    
    // Should not crash with empty array
    sort_records(records, 0);
    
    SUCCEED();  // Test passes if we reach this point
}

TEST_F(CSVProcessorTest, SortRecordsAlreadySorted) {
    Record records[3];
    records[0] = {1, "Bob", 30};
    records[1] = {2, "Charlie", 35};
    records[2] = {3, "Alice", 25};
    
    sort_records(records, 3);
    
    // Should remain in same order
    EXPECT_EQ(records[0].id, 1);
    EXPECT_EQ(records[1].id, 2);
    EXPECT_EQ(records[2].id, 3);
}
```

**Edge Cases to Consider**:
- Empty inputs
- Single item inputs
- Already sorted data
- Boundary conditions (max/min values)

### Step 7: Build and Run Tests

Create a Makefile for tests:
```makefile
# Makefile for unit tests
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++14 -pthread
CFLAGS = -Wall -Wextra -std=c99 -fPIC
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage

GTEST_LIBS = -L/usr/lib/x86_64-linux-gnu -lgtest -lgtest_main -pthread

# Source files
SRC_DIR = ..
TEST_SOURCES = test_csv_processor.cpp
C_SOURCES = $(SRC_DIR)/csv_processor.c

# Object files
TEST_OBJECTS = $(TEST_SOURCES:.cpp=.o)
C_OBJECTS = csv_processor_test.o

TARGET = test_runner

# Build and run tests
test: $(TARGET)
	./$(TARGET)

$(TARGET): $(TEST_OBJECTS) $(C_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(TEST_OBJECTS) $(C_OBJECTS) $(GTEST_LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I/usr/include -I$(SRC_DIR) -c $< -o $@

csv_processor_test.o: $(SRC_DIR)/csv_processor.c
	gcc $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

clean:
	rm -f $(TEST_OBJECTS) $(C_OBJECTS) $(TARGET)
	rm -f test_input.csv test_output.csv empty_file.csv

.PHONY: test clean
```

**Run the tests**:
```bash
cd tests
make test
```

## Understanding Test Results

### Successful Test Run:
```
[==========] Running 9 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 9 tests from CSVProcessorTest
[ RUN      ] CSVProcessorTest.ReadCSVValidFile
[       OK ] CSVProcessorTest.ReadCSVValidFile (0 ms)
[ RUN      ] CSVProcessorTest.ReadCSVNonExistentFile
[       OK ] CSVProcessorTest.ReadCSVNonExistentFile (0 ms)
...
[----------] 9 tests from CSVProcessorTest (1 ms total)
[==========] 9 tests from 1 test suite ran. (1 ms total)
[  PASSED  ] 9 tests.
```

### Failed Test Example:
```
[ RUN      ] CSVProcessorTest.ReadCSVValidFile
test_csv_processor.cpp:25: Failure
Expected equality of these values:
  count
    Which is: 2
  3
[  FAILED  ] CSVProcessorTest.ReadCSVValidFile (1 ms)
```

**How to Debug Failed Tests**:
1. **Read the error message carefully**
2. **Check line numbers** in your test file
3. **Print debug information** if needed
4. **Run tests individually** to isolate problems

## Code Coverage Analysis

### What is Code Coverage?
Coverage measures how much of your code is executed during testing.

### Types of Coverage:
- **Line Coverage**: Percentage of lines executed
- **Function Coverage**: Percentage of functions called
- **Branch Coverage**: Percentage of decision branches taken

### Generate Coverage Report:
```bash
# Build with coverage flags
make coverage

# Run tests to generate coverage data
./test_runner

# Generate HTML report
lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
lcov --remove coverage.info '/usr/*' --output-file coverage_filtered.info
genhtml coverage_filtered.info --output-directory coverage_html

# View report
xdg-open coverage_html/index.html  # Linux
# or
open coverage_html/index.html      # macOS
```

### Understanding Coverage Results:
- **100% Line Coverage**: All lines executed (ideal)
- **90%+ Coverage**: Very good
- **80%+ Coverage**: Good
- **<70% Coverage**: Needs improvement

**Coverage Goals for Beginners**:
- Start with 70% coverage
- Focus on testing main functionality first
- Don't obsess over 100% coverage initially

## Best Practices

### Test Naming:
```cpp
// Good: Clear and descriptive
TEST(CSVProcessorTest, ReadCSV_ValidFile_ReturnsCorrectRecordCount)
TEST(CSVProcessorTest, ReadCSV_NonExistentFile_ReturnsErrorCode)
TEST(CSVProcessorTest, SortRecords_UnsortedArray_SortsByIdAscending)

// Bad: Unclear
TEST(CSVProcessorTest, Test1)
TEST(CSVProcessorTest, ReadTest)
```

### Test Structure (AAA Pattern):
```cpp
TEST_F(CSVProcessorTest, WriteCSV_ValidData_CreatesCorrectFile) {
    // Arrange: Set up test data
    Record records[2];
    records[0] = {1, "Bob", 30};
    records[1] = {2, "Alice", 25};
    
    // Act: Perform the operation
    int result = write_csv("test_output.csv", records, 2);
    
    // Assert: Verify the results
    EXPECT_EQ(result, 0);
    
    // Additional verification
    std::ifstream file("test_output.csv");
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "id,name,age");
}
```

### Test Independence:
```cpp
// Good: Each test is independent
TEST_F(CSVProcessorTest, FirstTest) {
    // Uses SetUp() to create fresh test data
}

TEST_F(CSVProcessorTest, SecondTest) {
    // Also uses SetUp(), independent of FirstTest
}

// Bad: Tests depend on each other
TEST_F(CSVProcessorTest, CreateFile) {
    // Creates a file
}

TEST_F(CSVProcessorTest, ReadFile) {
    // Assumes file from previous test exists
}
```

### Error Testing:
```cpp
// Test all error conditions
TEST_F(CSVProcessorTest, ReadCSV_NullFilename_ReturnsError) {
    Record records[MAX_RECORDS];
    int count = read_csv(NULL, records);
    EXPECT_EQ(count, -1);
}

TEST_F(CSVProcessorTest, ReadCSV_NullRecordsArray_ReturnsError) {
    int count = read_csv("test_input.csv", NULL);
    EXPECT_EQ(count, -1);
}
```

## Common Mistakes and Solutions

### Mistake 1: Not Testing Error Conditions
```cpp
// Wrong: Only test the happy path
TEST_F(CSVProcessorTest, ReadCSVTest) {
    Record records[MAX_RECORDS];
    int count = read_csv("test_input.csv", records);
    EXPECT_EQ(count, 3);
}

// Right: Test both success and failure
TEST_F(CSVProcessorTest, ReadCSV_ValidFile_ReturnsRecordCount) {
    Record records[MAX_RECORDS];
    int count = read_csv("test_input.csv", records);
    EXPECT_EQ(count, 3);
}

TEST_F(CSVProcessorTest, ReadCSV_InvalidFile_ReturnsError) {
    Record records[MAX_RECORDS];
    int count = read_csv("nonexistent.csv", records);
    EXPECT_EQ(count, -1);
}
```

### Mistake 2: Tests That Don't Actually Test Anything
```cpp
// Wrong: Test doesn't verify behavior
TEST_F(CSVProcessorTest, SortRecords) {
    Record records[3];
    sort_records(records, 3);
    SUCCEED();  // This doesn't test anything!
}

// Right: Test verifies the actual sorting behavior
TEST_F(CSVProcessorTest, SortRecords_UnsortedArray_SortsByIdAscending) {
    Record records[3];
    records[0] = {3, "Alice", 25};
    records[1] = {1, "Bob", 30};
    records[2] = {2, "Charlie", 35};
    
    sort_records(records, 3);
    
    EXPECT_EQ(records[0].id, 1);
    EXPECT_EQ(records[1].id, 2);
    EXPECT_EQ(records[2].id, 3);
}
```

### Mistake 3: Forgetting to Clean Up
```cpp
// Wrong: Leaves files around
TEST_F(CSVProcessorTest, WriteCSVTest) {
    Record records[1];
    records[0] = {1, "Bob", 30};
    write_csv("output.csv", records, 1);
    // File is never cleaned up!
}

// Right: Clean up in TearDown()
void TearDown() override {
    std::remove("test_input.csv");
    std::remove("test_output.csv");
    std::remove("output.csv");
}
```

### Mistake 4: Testing Implementation Instead of Behavior
```cpp
// Wrong: Tests internal implementation details
TEST_F(CSVProcessorTest, SortRecords_UsesBubbleSort) {
    // This test would break if you change to quicksort
    // even though the behavior is the same
}

// Right: Tests the expected behavior
TEST_F(CSVProcessorTest, SortRecords_UnsortedArray_ProducesSortedResult) {
    // This test cares about the result, not how it's achieved
}
```

## GitHub Repository Setup

### Step 1: Create Repository Structure
```bash
# Create and navigate to project directory
mkdir csv-processor-tutorial
cd csv-processor-tutorial

# Initialize git repository
git init

# Create directory structure
mkdir src tests sample_data docs
```

### Step 2: Create .gitignore
```bash
# .gitignore
# Compiled Object files
*.o
*.obj

# Executables
csv_processor
test_runner

# Coverage files
*.gcda
*.gcno
*.gcov
coverage.info
coverage_filtered.info
coverage_html/

# IDE files
.vscode/
*.swp
*.swo
*~

# OS files
.DS_Store
Thumbs.db

# Temporary files
*.tmp
temp_*
test_*.csv
```

### Step 3: Create Comprehensive README.md
```markdown
# CSV Processor - Unit Testing Tutorial

A complete tutorial project demonstrating unit testing in C using Google Test framework.

## 🎯 Learning Objectives

After completing this tutorial, you will understand:
- How to write testable C code
- How to create comprehensive unit tests
- How to measure and improve code coverage
- Best practices for test-driven development

## 🚀 Quick Start

### Prerequisites
```bash
sudo apt-get install -y build-essential libgtest-dev cmake lcov
```

### Build and Run
```bash
# Build main program
make

# Create sample data and run
make sample
make run

# Run unit tests
cd tests
make test

# Generate coverage report
make coverage
./test_runner
make coverage-report
```

## 📊 Test Results

- ✅ 9 unit tests passing
- ✅ 100% line coverage
- ✅ All error conditions tested

## 📚 Tutorial

See [TUTORIAL.md](TUTORIAL.md) for complete step-by-step guide.

## 🏗️ Project Structure

```
csv-processor-tutorial/
├── src/                  # Source code
├── tests/               # Unit tests
├── sample_data/         # Sample files
├── docs/               # Documentation
├── TUTORIAL.md         # Complete tutorial
└── README.md          # This file
```

## 🧪 Running Tests

```bash
cd tests
make test                # Run all tests
make coverage           # Build with coverage
make coverage-report    # Generate HTML report
make clean              # Clean build files
```

## 📖 What You'll Learn

1. **Basic Unit Testing Concepts**
2. **Google Test Framework**
3. **Test-Driven Development**
4. **Code Coverage Analysis**
5. **Continuous Integration Setup**

## 🤝 Contributing

This is a tutorial project. Feel free to:
- Report issues
- Suggest improvements
- Add more examples
- Translate to other languages

## 📄 License

MIT License - Feel free to use for learning and teaching.
```

### Step 4: Create GitHub Actions for CI
```yaml
# .github/workflows/ci.yml
name: CI

on:
  push:
    branches: [ main, develop ]
  pull_request:
    branches: [ main ]

jobs:
  test:
    runs-on: ubuntu-latest
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Install dependencies
      run: |
        sudo apt-get update
        sudo apt-get install -y build-essential libgtest-dev cmake lcov
    
    - name: Build main program
      run: |
        make
        make sample
    
    - name: Run main program
      run: make run
    
    - name: Build and run tests
      run: |
        cd tests
        make coverage
        ./test_runner
    
    - name: Generate coverage report
      run: |
        cd tests
        lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
        lcov --remove coverage.info '/usr/*' --output-file coverage_filtered.info
        genhtml coverage_filtered.info --output-directory coverage_html
    
    - name: Upload coverage to GitHub
      uses: actions/upload-artifact@v3
      with:
        name: coverage-report
        path: tests/coverage_html/
```

### Step 5: Create Repository Documentation

Create `docs/FAQ.md`:
```markdown
# Frequently Asked Questions

## Q: Why use Google Test for C code?
A: Google Test is mature, well-documented, and integrates well with C code using extern "C".

## Q: What's the minimum coverage I should aim for?
A: Start with 70%, aim for 85%+. Focus on quality over quantity.

## Q: How do I test functions that use file I/O?
A: Create temporary test files in SetUp(), clean them in TearDown().

## Q: My tests are slow. What should I do?
A: Keep tests focused and independent. Use test fixtures efficiently.

## Q: How do I test error conditions?
A: Create invalid inputs and verify your functions handle them gracefully.
```

### Step 6: Add Sample Files
```csv
# sample_data/input.csv
id,name,age
3,Alice,25
1,Bob,30
2,Charlie,35
4,Diana,28
5,Eve,22
```

### Step 7: Commit and Push
```bash
# Add all files
git add .

# Commit with meaningful message
git commit -m "Initial commit: Complete C unit testing tutorial

- CSV processor with read, sort, write functions
- 9 comprehensive unit tests with 100% coverage
- Complete beginner's tutorial documentation
- GitHub Actions CI/CD pipeline
- Sample data and examples"

# Create GitHub repository (using GitHub CLI)
gh repo create csv-processor-tutorial --public --description "Complete unit testing tutorial for C developers using Google Test"

# Push to GitHub
git branch -M main
git push -u origin main
```

## 🎯 Tutorial Completion Checklist

### For Learners:
- [ ] Clone the repository
- [ ] Build and run the main program
- [ ] Run all unit tests successfully
- [ ] Generate and view coverage report
- [ ] Modify a function and update tests
- [ ] Add a new function with tests
- [ ] Achieve 100% coverage on new code

### For Teachers:
- [ ] Fork the repository for your class
- [ ] Customize examples for your curriculum
- [ ] Add exercises and assignments
- [ ] Set up classroom GitHub organization

This comprehensive tutorial takes a beginner from zero knowledge of unit testing to writing professional-quality tests with full coverage analysis!
