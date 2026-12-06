#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    printf("  x ln(x)           e^x\n");
    printf("--- --------------- ------------------\n");

    for (int i = 0; i <= 7; i++) {
        double x = pow(2, i);
        double ln_x = log(x);
        double exp_x = exp(x);

        printf("%-3.0f %-15.13f %-18.13f\n", x, ln_x, exp_x);
    }

    printf("--- --------------- ------------------\n");
    return EXIT_SUCCESS;
}