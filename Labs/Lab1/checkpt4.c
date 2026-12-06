#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void triangle_v2(int n) {

    //Dynamic Allocation
    char * line = malloc(sizeof(char) * n);

    //Set up line 
    memset(line, ' ', n);
    
    int mini_tri = 1;
    int space = n / 2;
    
    for (int i = 0; i < (n + 1) / 2; i++) {

        //Triangle Setup
        memset(line + space, '^', mini_tri);
        
        printf("%s\n", line);
        
        //Reset Line
        memset(line + space, ' ', mini_tri);
        
        mini_tri += 2;
        space--;
    }

    printf("\n");
    free (line);
}

int main() {
    int n;

    while (1) {
        printf("Enter positive integer (-1 to exit): ");
        scanf("%d", &n);

        if (n == -1) {
            break; 
        }

        //Check Integer
        if (n <= 0 || n % 2 == 0) {
            printf("ERROR - TRY AGAIN!\n\n");
            continue;
        }

        triangle_v2(n);
    }

    return EXIT_SUCCESS;
}
