# Frequently Asked Questions

## Getting Started

### Q: I'm new to unit testing. Where should I start?
**A:** Start with the [TUTORIAL.md](../TUTORIAL.md) file. It's designed for complete beginners and walks you through every concept step by step.

### Q: Why use Google Test for C code when it's a C++ framework?
**A:** 
- Google Test is mature, stable, and well-documented
- It integrates seamlessly with C code using `extern "C"`
- Excellent IDE support and CI/CD integration
- Rich assertion library and helpful error messages
- Large community and extensive examples

### Q: Can I use this with other testing frameworks?
**A:** Yes! The principles apply to any testing framework. The C code structure is designed to be testable with any framework (CUnit, Unity, Check, etc.).

## Testing Concepts

### Q: What's the difference between unit tests and integration tests?
**A:**
- **Unit Tests**: Test individual functions in isolation
- **Integration Tests**: Test how multiple components work together
- This tutorial focuses on unit tests, which are faster and easier to debug

### Q: What code coverage percentage should I aim for?
**A:**
- **Beginners**: Start with 70% line coverage
- **Good Practice**: Aim for 85%+ line coverage  
- **Advanced**: 90%+ with branch coverage
- **Remember**: Quality matters more than percentage!

### Q: Should I write tests before or after writing code?
**A:**
- **Test-Driven Development (TDD)**: Write tests first, then code
- **Traditional**: Write code first, then tests
- **Recommendation**: Try both approaches and see what works for you

## Technical Issues

### Q: I get "gtest/gtest.h: No such file or directory" error
**A:**
```bash
# Install Google Test
sudo apt-get install libgtest-dev cmake

# Verify installation
find /usr -name "gtest.h" 2>/dev/null
```

### Q: Tests compile but crash with segmentation fault
**A:**
Common causes:
- Null pointer access: Check function parameters
- Array bounds: Ensure array indices are valid
- Uninitialized variables: Initialize all variables before use
- Use valgrind to debug: `valgrind ./test_runner`

### Q: Coverage report shows 0% coverage
**A:**
```bash
# Ensure you compiled with coverage flags
make clean
make coverage

# Run tests to generate coverage data  
./test_runner

# Check for .gcda files
ls -la *.gcda *.gcno
```

### Q: Tests are very slow. How can I speed them up?
**A:**
- Keep tests focused and independent
- Avoid unnecessary file I/O in every test
- Use test fixtures efficiently
- Run tests in parallel if possible
- Profile your tests to find bottlenecks

## Best Practices

### Q: How do I test functions that use file I/O?
**A:**
```cpp
class FileIOTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test files
        std::ofstream file("test_data.csv");
        file << "test,data,here\n";
        file.close();
    }
    
    void TearDown() override {
        // Clean up test files
        std::remove("test_data.csv");
        std::remove("output.csv");
    }
};
```

### Q: How do I test functions that use random numbers?
**A:**
- Use dependency injection to pass random number generators
- Seed with known values for predictable tests
- Test behavior with known inputs, not random ones

### Q: How do I test error conditions effectively?
**A:**
```cpp
// Test invalid inputs
TEST(FunctionTest, InvalidInput_ReturnsError) {
    EXPECT_EQ(my_function(NULL), -1);
    EXPECT_EQ(my_function(""), -1);
}

// Test boundary conditions
TEST(FunctionTest, BoundaryValues_HandledCorrectly) {
    EXPECT_EQ(my_function_with_limits(0), expected_result);
    EXPECT_EQ(my_function_with_limits(MAX_VALUE), expected_result);
    EXPECT_EQ(my_function_with_limits(MAX_VALUE + 1), -1);
}
```

### Q: How many assertions should I have per test?
**A:**
- **Generally**: One logical concept per test
- **Multiple assertions**: OK if testing the same behavior
- **Guideline**: If one assertion fails, others should fail too
- **Example**: Testing a function's return value AND output parameters

### Q: Should I test private/static functions?
**A:**
- **Unit Testing Philosophy**: Test public interfaces
- **If you must**: Make functions non-static for testing
- **Better**: Test through public functions that use them
- **Alternative**: Create separate modules for complex internal logic

## Debugging Tests

### Q: My test fails but I don't understand why
**A:**
1. **Read error messages carefully**:
   ```
   Expected equality of these values:
     actual_value
       Which is: 5
     expected_value
       Which is: 3
   ```

2. **Add debug output**:
   ```cpp
   printf("Debug: count = %d, expected = %d\n", count, expected);
   ```

3. **Run single test**:
   ```bash
   ./test_runner --gtest_filter="CSVProcessorTest.ReadCSVValidFile"
   ```

4. **Use a debugger**:
   ```bash
   gdb ./test_runner
   (gdb) run
   (gdb) bt  # backtrace when it crashes
   ```

### Q: How do I test for memory leaks?
**A:**
```bash
# Use valgrind
valgrind --leak-check=full ./test_runner

# Use AddressSanitizer (compile with -fsanitize=address)
export ASAN_OPTIONS=detect_leaks=1
./test_runner
```

## Project Organization

### Q: How should I organize my test files?
**A:**
```
project/
├── src/
│   ├── module1.c
│   ├── module1.h  
│   ├── module2.c
│   └── module2.h
├── tests/
│   ├── test_module1.cpp
│   ├── test_module2.cpp
│   └── test_main.cpp
└── Makefile
```

### Q: Should I have one big test file or many small ones?
**A:**
- **Many small files**: Easier to maintain and navigate
- **One per module**: Generally good practice
- **Group related tests**: Use test fixtures and suites

### Q: How do I handle test data files?
**A:**
```
tests/
├── data/           # Test data directory
│   ├── valid_input.csv
│   ├── invalid_input.csv
│   └── expected_output.csv
├── test_module.cpp
└── Makefile
```

## Continuous Integration

### Q: How do I set up automated testing?
**A:** See the GitHub Actions workflow in `.github/workflows/ci.yml`. It automatically:
- Builds your code
- Runs all tests  
- Generates coverage reports
- Fails if tests fail

### Q: My tests pass locally but fail in CI
**A:**
Common causes:
- Different environments (paths, dependencies)
- File system differences (case sensitivity)
- Timing issues in tests
- Missing test data files

## Advanced Topics

### Q: How do I test concurrent/multi-threaded code?
**A:**
- This tutorial focuses on single-threaded code
- For threading: Use Google Test's thread-safe assertions
- Consider specialized tools for concurrent testing
- Test thread safety with tools like ThreadSanitizer

### Q: How do I mock external dependencies?
**A:**
- This tutorial uses simple file I/O (easy to test)
- For complex dependencies: Consider dependency injection
- Use mocking frameworks like Google Mock
- Design code to be testable (avoid hard dependencies)

### Q: How do I measure performance in tests?
**A:**
```cpp
#include <chrono>

TEST(PerformanceTest, SortingIsFastEnough) {
    auto start = std::chrono::high_resolution_clock::now();
    
    // Function under test
    sort_records(large_array, 10000);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    EXPECT_LT(duration.count(), 100);  // Should complete in <100ms
}
```

## Getting Help

### Q: Where can I get more help?
**A:**
- **Google Test Documentation**: https://google.github.io/googletest/
- **Stack Overflow**: Tag your questions with `googletest` and `c`
- **GitHub Issues**: Report bugs or ask questions in this repository
- **Community Forums**: Reddit r/C_Programming, r/cpp

### Q: How can I contribute to this tutorial?
**A:**
1. Fork the repository
2. Make improvements or add examples
3. Submit a pull request
4. Help others in the issues section

### Q: I found a bug in the tutorial. What should I do?
**A:**
1. Check if it's already reported in GitHub Issues
2. Create a new issue with:
   - Clear description of the problem
   - Steps to reproduce
   - Expected vs actual behavior
   - Your system information

Remember: The best way to learn unit testing is by doing it! Start with simple tests and gradually work your way up to more complex scenarios.
