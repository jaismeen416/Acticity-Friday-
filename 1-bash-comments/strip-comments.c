// PID: 730708186
// I pledge the COMP211 honor code.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int c;
    int in_comment = 0;
    int in_string = 0;

    while ((c = getchar()) != EOF) {
        if (c == '"') {
            in_string = !in_string;  // toggle inside/outside string
            if (!in_comment) putchar(c);
        } else if (!in_string && c == '#') {
            in_comment = 1;  // start comment
        } else if (c == '\n') {
            in_comment = 0;  // reset at end of line
            putchar(c);
        } else {
            if (!in_comment) putchar(c);
        }
    }

    return EXIT_SUCCESS;
}
