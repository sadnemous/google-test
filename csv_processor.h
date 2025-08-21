#ifndef CSV_PROCESSOR_H
#define CSV_PROCESSOR_H

#define MAX_RECORDS 1000
#define MAX_LINE_LENGTH 256

typedef struct {
    int id;
    char name[100];
    int age;
} Record;

int read_csv(const char* filename, Record* records);
void sort_records(Record* records, int count);
int write_csv(const char* filename, Record* records, int count);

#endif
