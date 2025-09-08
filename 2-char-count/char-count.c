// PID: 730708186
// I pledge the COMP211 honor code.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26

// Function prototypes
void process_input(int counts[]);
void print_counts(const int counts[]);
void print_percents(const int counts[]);
void print_histogram(const int counts[]);

int main(void) {
    int counts[ALPHABET_SIZE] = {0};

    // Step 1: Count characters
    process_input(counts);

    // Step 2: Print counts
    print_counts(counts);

    // Step 3: Print percents
    print_percents(counts);

    // Step 4: Print histogram
    print_histogram(counts);

    return EXIT_SUCCESS;
}

// Process input and fill counts[]
void process_input(int counts[]) {
    int c;
    while ((c = getchar()) != EOF) {
        if (isalpha(c)) {
            c = tolower(c);
            counts[c - 'a']++;
        }
    }
}

// Print counts
void print_counts(const int counts[]) {
    printf("Counts:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    printf("\n");
}

// Print percentages
void print_percents(const int counts[]) {
    int total = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        total += counts[i];
    }

    printf("Percents:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0) {
            double percent = (100.0 * counts[i]) / total;
            printf("%c: %.1f%%\n", 'a' + i, percent);
        }
    }
    printf("\n");
}

// Print histogram (scaled so tallest bar = 10)
void print_histogram(const int counts[]) {
    int max_count = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > max_count) {
            max_count = counts[i];
        }
    }

    printf("Chart:\n");
    for (int row = 10; row > 0; row--) {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (counts[i] > 0) {
                int bar_height = (counts[i] * 10) / max_count;
                if (bar_height >= row) {
                    printf("# ");
                } else {
                    printf("  ");
                }
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    // print labels
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (counts[i] > 0) {
            printf("%c ", 'a' + i);
        } else {
            printf("  ");
        }
    }
    printf("\n");
}
