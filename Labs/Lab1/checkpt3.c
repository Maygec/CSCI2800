#include <stdio.h>
#include <stdlib.h>

void triangle(int n) {
    for (int i = 1; i <= n; i += 2) {    

        //Center Triangle Function
        for (int j = 0; j < (n - i) / 2; j++) {
            printf(" ");
        }

        //Triangle Print Function
        for (int k = 0; k < i; k++) {
            printf("^");
        }

        printf("\n");
    }
    printf("\n");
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

        triangle(n);
    }

    return EXIT_SUCCESS;
}
