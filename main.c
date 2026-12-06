#include <stdio.h>
#include <string.h>
#include "product.h"

static void empty_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int read_int(const char *prompt, int *out) {
    char line[64];
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (strchr(line, '\n') == NULL) {
        empty_buffer();
    }
    if (sscanf(line, "%d", out) != 1) {
        printf("Invalid input\n");
        return -1;
    }
    return 0;
}

static int read_string(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) {
        return -1;
    }
    if (strchr(out, '\n') == NULL) {
        empty_buffer();
    }
    out[strcspn(out, "\n")] = '\0';
    if (out[0] == '\0') {
        printf("Invalid input\n");
        return -1;
    }
    return 0;
}

int main(void) {
    struct Product *head = NULL;
    int choice;

    do {} while ();
}