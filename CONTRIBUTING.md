# Contributing to CSV Processor Tutorial

Thank you for your interest in contributing to this unit testing tutorial! This project aims to help C/C++ developers learn unit testing with Google Test.

## 🎯 Ways to Contribute

### 1. Improve Documentation
- Fix typos or unclear explanations
- Add more detailed examples
- Translate to other languages
- Create video tutorials or additional resources

### 2. Enhance Code Examples
- Add more test cases
- Improve error handling
- Add new features to demonstrate testing concepts
- Optimize existing code

### 3. Extend the Tutorial
- Add advanced testing topics
- Include more testing frameworks
- Add examples for different platforms
- Create exercises and solutions

### 4. Report Issues
- Found a bug? Report it!
- Tutorial unclear? Let us know!
- Missing important concepts? Suggest additions!

## 🚀 Getting Started

### Prerequisites
- Basic C/C++ knowledge
- Git installed
- GitHub account
- Ubuntu/Linux environment (preferred)

### Setup Development Environment
```bash
# Fork and clone the repository
git clone https://github.com/your-username/csv-processor-tutorial.git
cd csv-processor-tutorial

# Install dependencies
sudo apt-get install -y build-essential libgtest-dev cmake lcov

# Test the current setup
make && make sample && make run
cd unit_tests && make test
```

## 📝 Contribution Guidelines

### Code Style
- **C Code**: Follow K&R style with 4-space indentation
- **C++ Tests**: Follow Google C++ Style Guide
- **Comments**: Use clear, concise comments for complex logic
- **Naming**: Use descriptive function and variable names

### Example Code Style:
```c
// Good C style
int read_csv(const char* filename, Record* records) {
    if (!filename || !records) {
        return -1;
    }
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    
    // Process file...
    fclose(file);
    return count;
}
```

```cpp
// Good C++ test style
TEST_F(CSVProcessorTest, ReadCSV_ValidFile_ReturnsCorrectCount) {
    // Arrange
    Record records[MAX_RECORDS];
    
    // Act
    int count = read_csv("test_input.csv", records);
    
    // Assert
    EXPECT_EQ(count, 3);
    EXPECT_EQ(records[0].id, 3);
    EXPECT_STREQ(records[0].name, "Alice");
}
```

### Documentation Style
- Use clear, beginner-friendly language
- Include code examples for concepts
- Add "Beginner Note" sections for complex topics
- Use proper Markdown formatting

### Commit Messages
Follow conventional commits format:
```
type(scope): description

feat(tests): add boundary condition tests for sort function
fix(docs): correct typo in installation instructions  
docs(tutorial): add section on debugging test failures
refactor(build): simplify Makefile structure
```

Types:
- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation changes
- `style`: Code style changes
- `refactor`: Code refactoring
- `test`: Adding tests
- `chore`: Maintenance tasks

## 🧪 Testing Your Contributions

### Before Submitting
1. **Test main program**:
   ```bash
   make clean && make && make sample && make run
   ```

2. **Test unit tests**:
   ```bash
   cd unit_tests
   make clean && make test
   ```

3. **Test coverage**:
   ```bash
   cd unit_tests
   make clean && make coverage && ./test_runner
   make gcov-report
   ```

4. **Check CI compatibility**:
   ```bash
   # Simulate CI environment
   docker run -it ubuntu:22.04
   # Install dependencies and test
   ```

### Testing Documentation Changes
- Read through entire sections for clarity
- Test all code examples
- Check all links work
- Verify Markdown rendering

## 📋 Pull Request Process

### 1. Create Feature Branch
```bash
git checkout -b feature/improve-error-testing
# or
git checkout -b fix/compilation-error-ubuntu20
# or  
git checkout -b docs/add-debugging-section
```

### 2. Make Your Changes
- Follow the style guidelines
- Add tests for new features
- Update documentation as needed

### 3. Test Thoroughly
```bash
# Test everything works
make clean && make && make sample && make run
cd unit_tests && make clean && make test && make gcov-report
```

### 4. Commit and Push
```bash
git add .
git commit -m "feat(tests): add comprehensive error handling tests

- Add tests for null pointer inputs
- Add tests for invalid file formats
- Add tests for memory allocation failures
- Update documentation with new test patterns"

git push origin feature/improve-error-testing
```

### 5. Create Pull Request
- Use descriptive title and description
- Reference any related issues
- Include screenshots for UI changes
- Mark as draft if work in progress

### Pull Request Template
```markdown
## Description
Brief description of changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Documentation update
- [ ] Refactoring
- [ ] Other (specify)

## Testing
- [ ] Main program builds and runs
- [ ] All unit tests pass
- [ ] Coverage report generates
- [ ] Documentation is accurate

## Checklist
- [ ] Code follows style guidelines
- [ ] Self-review completed
- [ ] Comments added for complex code
- [ ] Documentation updated
- [ ] Tests added/updated
```

## 🐛 Reporting Issues

### Bug Reports
Include:
- **Environment**: OS, compiler version, dependencies
- **Steps to reproduce**: Exact commands run
- **Expected behavior**: What should happen
- **Actual behavior**: What actually happens
- **Error messages**: Full error output
- **Additional context**: Screenshots, logs, etc.

### Feature Requests
Include:
- **Problem**: What problem does this solve?
- **Solution**: Proposed solution
- **Alternatives**: Other solutions considered
- **Examples**: Code examples if applicable

### Documentation Issues
Include:
- **Section**: Which part of documentation
- **Problem**: What's unclear or wrong
- **Suggestion**: How to improve it
- **Audience**: Who would benefit

## 🏆 Recognition

Contributors will be:
- Added to CONTRIBUTORS.md
- Mentioned in release notes
- Given credit in documentation

## 📚 Resources

### Learning Resources
- [Google Test Primer](https://google.github.io/googletest/primer.html)
- [Google Test Advanced Guide](https://google.github.io/googletest/advanced.html)
- [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)

### Development Tools
- [Valgrind](https://valgrind.org/) - Memory debugging
- [GDB](https://www.gnu.org/software/gdb/) - Debugging
- [Clang-format](https://clang.llvm.org/docs/ClangFormat.html) - Code formatting

## ❓ Questions?

- **Documentation Questions**: Create an issue with "question" label
- **Code Questions**: Start a discussion in GitHub Discussions
- **General Help**: Check the [FAQ](docs/FAQ.md) first

## 🙏 Thank You!

Every contribution helps make this tutorial better for learners worldwide. Whether it's fixing a typo, adding an example, or improving explanations, your help is appreciated!

---

*This project is for educational purposes. We welcome contributions from developers of all skill levels.*
