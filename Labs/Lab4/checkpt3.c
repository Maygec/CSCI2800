#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: No file\n");
        return EXIT_FAILURE;
    }

    // Open the file in binary read mode
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    //Read the file and store info
    size_t buffer_size = 1024;
    size_t file_size = 0;
    char *buffer = malloc(buffer_size);
    if (buffer == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        //Resize the buffer if needed
        if (file_size >= buffer_size) {
            //Double memory size
            buffer_size *= 2;
            char *new_buffer = realloc(buffer, buffer_size);
            if (new_buffer == NULL) {
                perror("Memory reallocation failed");
                free(buffer);
                fclose(file);
                return EXIT_FAILURE;
            }
            buffer = new_buffer;
        }
        buffer[file_size++] = (char)ch;
    }

    //Display the file
    size_t i = 0;
    while (i < file_size) {
        char *current = buffer + i;
        if (isprint((unsigned char)*current)) {
            //Print as text
            printf("%c", *current);
        }
        i++;
    }

    printf("\n");

    free(buffer);
    fclose(file);
    return EXIT_SUCCESS;
}
