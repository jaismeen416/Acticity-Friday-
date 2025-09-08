// PID: 730708186
// I pledge the COMP211 honor code.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define ALPHA 26
#define MAX_BAR 10

// Count only alphabetical characters (case-insensitive)
static void process_input(int counts[ALPHA]) {
    int ch;
    while ((ch = getchar()) != EOF) {
        if (isalpha(ch)) {
            counts[tolower(ch) - 'a']++;
        }
    }
}

// Print non-zero counts
static void print_counts(const int counts[ALPHA]) {
    for (int i = 0; i < ALPHA; i++) {
        if (counts[i] > 0) {
            printf("%c: %d\n", 'a' + i, counts[i]);
        }
    }
    putchar('\n');
}

// Get total letters
static int total_letters(const int counts[ALPHA]) {
    int t = 0;
    for (int i = 0; i < ALPHA; i++) {
        t += counts[i];
    }
    return t;
}

// Print percentages with one decimal (skip zeros)
static void print_percents(const int counts[ALPHA]) {
    int t = total_letters(counts);
    if (t == 0) {
        putchar('\n');
        return;
    }
    for (int i = 0; i < ALPHA; i++) {
        if (counts[i] > 0) {
            double pct = (100.0 * counts[i]) / (double)t;
            printf("%c: %.1f%%\n", 'a' + i, pct);
        }
    }
    putchar('\n');
}

// Find max count in array
static int max_int_in_array(const int a[], int n) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > m) m = a[i];
    }
    return m;
}

// Print vertical histogram scaled so tallest bar is 10
static void print_chart(const int counts[ALPHA]) {
    int maxc = max_int_in_array(counts, ALPHA);

    for (int row = MAX_BAR; row >= 1; row--) {
        for (int i = 0; i < ALPHA; i++) {
            int h = 0;
            if (maxc > 0) {
                // truncated scaling
                h = (counts[i] * MAX_BAR) / maxc;
            }
            putchar(h >= row ? '#' : ' ');
            putchar(' ');
        }
        putchar('\n');
    }

    for (int i = 0; i < ALPHA; i++) {
        printf("%c ", 'a' + i);
    }
    putchar('\n');
}

int main(void) {
    int counts[ALPHA] = {0};
    process_input(counts);
    print_counts(counts);
    print_percents(counts);
    print_chart(counts);
    return EXIT_SUCCESS;
}
