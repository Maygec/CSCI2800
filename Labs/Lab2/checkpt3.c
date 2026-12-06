#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    //Allocate memory 
    char *str = (char *)calloc(17, sizeof(char));

    if (str == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    int ch;
    int count = 0;

    printf("Enter input (alphanumeric characters will be stored):\n");

    //Read the characters one at a time
    while (count < 16 && (ch = fgetc(stdin)) != EOF) {

        if (isalnum(ch)) {
            str[count++] = (char)ch;
        }

    }

    str[count] = '\0';
    printf("String: %s\n", str);

    //Free memory
    free(str);

    return EXIT_SUCCESS;
}
