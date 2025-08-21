# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage

# Source files
SOURCES = csv_processor.c main.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = csv_processor

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build with coverage support
coverage: CFLAGS += $(COVERAGE_FLAGS)
coverage: $(TARGET)

# Create sample input file
sample: input.csv

input.csv:
	@echo "id,name,age" > input.csv
	@echo "3,Alice,25" >> input.csv
	@echo "1,Bob,30" >> input.csv
	@echo "2,Charlie,35" >> input.csv
	@echo "Sample input.csv created"

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) *.gcda *.gcno *.gcov output.csv

# Run the program
run: $(TARGET) input.csv
	./$(TARGET)

.PHONY: all clean run sample coverage
