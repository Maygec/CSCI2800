#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <ctype.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

//Function to print the binary reprseentation of a byte
void print_byte(unsigned char byte) {
    for (int i = 7; i >= 0; i--) {
        putchar((byte & (1 << i)) ? '1' : '0');
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "No %s <filename>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "open() failed: %s\n", strerror(errno));
        return 1;
    }

    int buffer_size = 1024;
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(fd, buffer, buffer_size)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            unsigned char byte = buffer[i];

            printf("char ");
            if (byte == '\n') {
                printf("'\\n'");
            } else if (isprint(byte)) {
                printf("'%c'", byte);
            } else {
                printf("<non-printable>");
            }

            printf(" ==> byte ");
            print_byte(byte);
            printf("\n");
        }
    }

    if (bytes_read == -1) {
        fprintf(stderr, "read() failed: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    close(fd);
    return EXIT_SUCCESS;
}
