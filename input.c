#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        printf("\nInput berakhir. Program ditutup.\n");
        exit(0);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;                               /* buang sisa input yang kepanjangan */
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

int read_int(const char *prompt) {
    char buf[32];
    char *end;
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    if (buf[0] == '\0') return -1;
    long v = strtol(buf, &end, 10);
    if (*end != '\0' || v < 0 || v > 1000000) return -1;
    return (int)v;
}

void read_str(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    read_line(buf, size);
}