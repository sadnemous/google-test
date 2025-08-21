#include <stdio.h>
#include <stdlib.h>
#include "csv_processor.h"

int main() {
    Record records[MAX_RECORDS];
    
    int count = read_csv("input.csv", records);
    if (count < 0) {
        printf("Error reading input.csv\n");
        return 1;
    }
    
    printf("Read %d records from input.csv\n", count);
    
    sort_records(records, count);
    printf("Sorted records by ID\n");
    
    if (write_csv("output.csv", records, count) < 0) {
        printf("Error writing output.csv\n");
        return 1;
    }
    
    printf("Written %d records to output.csv\n", count);
    return 0;
}
