#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main() {

    int dynamic_size = 17;

    //Allocate memory 
    char *str = (char *)calloc(dynamic_size, sizeof(char));

    if (str == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    int ch;
    int count = 0;

    printf("Enter input (alphanumeric characters will be stored):\n");

    //Read the characters one at a time
    while ((ch = fgetc(stdin)) != EOF) {

        if (isalnum(ch)) {
            if (count >= dynamic_size) {

                //Expand the memory by 32 bytes.
                int new_size = dynamic_size + 32;
                char *new_str = (char *)realloc(str, new_size * sizeof(char));

                if (new_str == NULL) {
                    fprintf(stderr, "Memory reallocation failed.\n");
                    break;
                }

                //Update string 
                str = new_str;
                dynamic_size = new_size;
            }

            str[count++] = (char)ch;
        }
    }

    str[count] = '\0';
    printf("String: %s\n", str);

    //Free memory
    free(str);

    return EXIT_SUCCESS;
}
