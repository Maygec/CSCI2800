#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <ctype.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "USAGE: %s <filename> ...\n", argv[0]);
        return 1;
    }

    int total_upper = 0;
    int total_lower = 0;
    int total_digit = 0;
    int total_punct = 0;
    int total_lines = 0;
    int files_processed = 0;

    int buffer_size = 1024;
    char buffer[1024];

    for (int i = 1; i < argc; i++) {
        printf("Processing \"%s\"...\n", argv[i]);

        int fd = open(argv[i], O_RDONLY);
        if (fd == -1) {
            fprintf(stderr, "open() failed: %s\n", strerror(errno));
            continue;
        }

        int bytes_read;
        while ((bytes_read = read(fd, buffer, buffer_size)) > 0) {
            for (int j = 0; j < bytes_read; j++) {
                if (isupper(buffer[j])) {
                    total_upper++;
                } else if (islower(buffer[j])) {
                    total_lower++;
                } else if (isdigit(buffer[j])) {
                    total_digit++;
                } else if (ispunct(buffer[j])) {
                    total_punct++;
                }
                if (buffer[j] == '\n') {
                    total_lines++;
                }
            }
        }

        if (bytes_read == -1) {
            fprintf(stderr, "read() failed on \"%s\": %s\n", argv[i], strerror(errno));
            close(fd);
            continue;
        }

        close(fd);
        files_processed++;
    }

    printf("SUMMARY AFTER PROCESSING %d LINES IN %d FILES:\n", total_lines, files_processed);
    printf("==> uppercase characters: %d\n", total_upper);
    printf("==> lowercase characters: %d\n", total_lower);
    printf("==> digit characters: %d\n", total_digit);
    printf("==> punctuation characters: %d\n", total_punct);

    return EXIT_SUCCESS;
}
