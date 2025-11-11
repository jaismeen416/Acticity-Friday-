// PID: 730708186
// I pledge the COMP211 honor code.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUFFER_SIZE 128
#define NUM_LINES_BUFFER_SIZE 5

// Function declarations
char* readline(void);
char** readlines(int* num_lines);
void printlines(char** lines, int num_lines);
void freelines(char** lines, int num_lines);
int cmp(const void* a, const void* b);

int main(void) {
    int num_lines = 0;
    char** lines = readlines(&num_lines);

    // Sort the lines alphabetically (ASCII order)
    qsort(lines, num_lines, sizeof(char*), cmp);

    // Print all sorted lines
    printlines(lines, num_lines);

    // Free memory
    freelines(lines, num_lines);
    return 0;
}

// Comparison function for qsort
int cmp(const void* a, const void* b) {
    const char* str1 = *(const char**)a;
    const char* str2 = *(const char**)b;
    return strcmp(str1, str2);
}

// Read one line
char* readline(void) {
    char* buffer = malloc(LINE_BUFFER_SIZE);
    if (!buffer) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    if (fgets(buffer, LINE_BUFFER_SIZE, stdin) == NULL) {
        free(buffer);
        return NULL;
    }
    return buffer;
}

// Read multiple lines (up to NUM_LINES_BUFFER_SIZE)
char** readlines(int* num_lines) {
    char** lines = malloc(NUM_LINES_BUFFER_SIZE * sizeof(char*));
    if (!lines) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }

    *num_lines = 0;
    char* line;
    while ((line = readline()) != NULL && *num_lines < NUM_LINES_BUFFER_SIZE) {
        lines[*num_lines] = line;
        (*num_lines)++;
    }
    return lines;
}

// Print all lines
void printlines(char** lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("%s", lines[i]);
    }
}

// Free memory
void freelines(char** lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }
    free(lines);
}
