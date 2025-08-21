#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>

extern "C" {
    #include "../csv_processor.h"
}

class CSVProcessorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test input file
        std::ofstream file("test_input.csv");
        file << "id,name,age\n";
        file << "3,Alice,25\n";
        file << "1,Bob,30\n";
        file << "2,Charlie,35\n";
        file.close();
    }

    void TearDown() override {
        // Clean up test files
        std::remove("test_input.csv");
        std::remove("test_output.csv");
        std::remove("empty_file.csv");
    }
};

TEST_F(CSVProcessorTest, ReadCSVValidFile) {
    Record records[MAX_RECORDS];
    int count = read_csv("test_input.csv", records);
    
    EXPECT_EQ(count, 3);
    EXPECT_EQ(records[0].id, 3);
    EXPECT_STREQ(records[0].name, "Alice");
    EXPECT_EQ(records[0].age, 25);
    
    EXPECT_EQ(records[1].id, 1);
    EXPECT_STREQ(records[1].name, "Bob");
    EXPECT_EQ(records[1].age, 30);
    
    EXPECT_EQ(records[2].id, 2);
    EXPECT_STREQ(records[2].name, "Charlie");
    EXPECT_EQ(records[2].age, 35);
}

TEST_F(CSVProcessorTest, ReadCSVNonExistentFile) {
    Record records[MAX_RECORDS];
    int count = read_csv("non_existent.csv", records);
    
    EXPECT_EQ(count, -1);
}

TEST_F(CSVProcessorTest, ReadCSVEmptyFile) {
    // Create empty file
    std::ofstream file("empty_file.csv");
    file.close();
    
    Record records[MAX_RECORDS];
    int count = read_csv("empty_file.csv", records);
    
    EXPECT_EQ(count, -1);
}

TEST_F(CSVProcessorTest, SortRecordsById) {
    Record records[3];
    records[0] = {3, "Alice", 25};
    records[1] = {1, "Bob", 30};
    records[2] = {2, "Charlie", 35};
    
    sort_records(records, 3);
    
    EXPECT_EQ(records[0].id, 1);
    EXPECT_STREQ(records[0].name, "Bob");
    
    EXPECT_EQ(records[1].id, 2);
    EXPECT_STREQ(records[1].name, "Charlie");
    
    EXPECT_EQ(records[2].id, 3);
    EXPECT_STREQ(records[2].name, "Alice");
}

TEST_F(CSVProcessorTest, SortRecordsAlreadySorted) {
    Record records[3];
    records[0] = {1, "Bob", 30};
    records[1] = {2, "Charlie", 35};
    records[2] = {3, "Alice", 25};
    
    sort_records(records, 3);
    
    EXPECT_EQ(records[0].id, 1);
    EXPECT_EQ(records[1].id, 2);
    EXPECT_EQ(records[2].id, 3);
}

TEST_F(CSVProcessorTest, SortRecordsEmpty) {
    Record records[3];
    
    // Should not crash with empty array
    sort_records(records, 0);
    
    SUCCEED();
}

TEST_F(CSVProcessorTest, WriteCSVValidData) {
    Record records[2];
    records[0] = {1, "Bob", 30};
    records[1] = {2, "Alice", 25};
    
    int result = write_csv("test_output.csv", records, 2);
    
    EXPECT_EQ(result, 0);
    
    // Verify file contents
    std::ifstream file("test_output.csv");
    std::string line;
    
    std::getline(file, line);
    EXPECT_EQ(line, "id,name,age");
    
    std::getline(file, line);
    EXPECT_EQ(line, "1,Bob,30");
    
    std::getline(file, line);
    EXPECT_EQ(line, "2,Alice,25");
    
    file.close();
}

TEST_F(CSVProcessorTest, WriteCSVInvalidPath) {
    Record records[1];
    records[0] = {1, "Bob", 30};
    
    int result = write_csv("/invalid/path/output.csv", records, 1);
    
    EXPECT_EQ(result, -1);
}

TEST_F(CSVProcessorTest, WriteCSVEmptyData) {
    Record records[1];
    
    int result = write_csv("test_output.csv", records, 0);
    
    EXPECT_EQ(result, 0);
    
    // Verify only header is written
    std::ifstream file("test_output.csv");
    std::string line;
    
    std::getline(file, line);
    EXPECT_EQ(line, "id,name,age");
    
    EXPECT_FALSE(std::getline(file, line));
    file.close();
}
