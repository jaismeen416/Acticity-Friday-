// PID: 730708186
// I pledge the COMP211 honor code.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUFFER_SIZE 128
#define INITIAL_NUM_LINES 5

char* readline(void);
char** readlines(int* num_lines);
void printlines(char** lines, int num_lines);
void freelines(char** lines, int num_lines);
int cmp(const void* a, const void* b);

int main(void) {
    int num_lines = 0;
    char** lines = readlines(&num_lines);

    qsort(lines, num_lines, sizeof(char*), cmp);
    printlines(lines, num_lines);
    freelines(lines, num_lines);
    return 0;
}

int cmp(const void* a, const void* b) {
    const char* str1 = *(const char**)a;
    const char* str2 = *(const char**)b;
    return strcmp(str1, str2);
}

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

char** readlines(int* num_lines) {
    int capacity = INITIAL_NUM_LINES;
    char** lines = malloc(capacity * sizeof(char*));
    if (!lines) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }

    *num_lines = 0;
    char* line;
    while ((line = readline()) != NULL) {
        if (*num_lines >= capacity) {
            capacity *= 2;  // double array size
            char** temp = realloc(lines, capacity * sizeof(char*));
            if (!temp) {
                fprintf(stderr, "out of memory\n");
                exit(1);
            }
            lines = temp;
        }
        lines[*num_lines] = line;
        (*num_lines)++;
    }
    return lines;
}

void printlines(char** lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("%s", lines[i]);
    }
}

void freelines(char** lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }
    free(lines);
}
