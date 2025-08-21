#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_processor.h"

int read_csv(const char* filename, Record* records) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    
    int count = 0;
    char line[MAX_LINE_LENGTH];
    
    // Skip header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return -1;
    }
    
    while (fgets(line, sizeof(line), file) && count < MAX_RECORDS) {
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
    return count;
}

void sort_records(Record* records, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (records[j].id > records[j + 1].id) {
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
        return -1;
    }
    
    fprintf(file, "id,name,age\n");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d\n", records[i].id, records[i].name, records[i].age);
    }
    
    fclose(file);
    return 0;
}
