// PID: 730708186
// I pledge the COMP211 honor code.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26
#define MAX_HEIGHT 10

// Function prototypes
void process_input(int counts[]);
void print_counts(const int counts[]);
void print_percents(const int counts[]);
void print_histogram(const int counts[]);

int main(void) {
    int counts[ALPHABET_SIZE] = {0};

    process_input(counts);
    print_counts(counts);
    print_percents(counts);
    print_histogram(counts);

    return EXIT_SUCCESS;
}

void process_input(int counts[]) {
    int c;
    while ((c = getchar()) != EOF) {
        if (isalpha(c)) {
            c = tolower(c);
            counts[c - 'a']++;
        }
    }
}

void print_counts(const int counts[]) {
    printf("Counts:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    printf("\n");
}

void print_percents(const int counts[]) {
    int total = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) total += counts[i];

    printf("Percents:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0) {
            double percent = (100.0 * counts[i]) / total;
            printf("%c: %.1f%%\n", 'a' + i, percent);
        }
    }
    printf("\n");
}

void print_histogram(const int counts[]) {
    int max_count = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > max_count) max_count = counts[i];
    }

    printf("Chart:\n");
    for (int row = MAX_HEIGHT; row > 0; row--) {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (counts[i] > 0) {
                int bar_height = (counts[i] * MAX_HEIGHT) / max_count;
                if (bar_height >= row)
                    printf("# ");
                else
                    printf("  ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0)
            printf("%c ", 'a' + i);
        else
            printf("  ");
    }
    printf("\n");
}
