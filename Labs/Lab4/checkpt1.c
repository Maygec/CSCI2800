#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int q = -3;
    char *name = malloc(16);
    int *x = calloc(-q, sizeof(int));
    int *numbers = calloc(16, sizeof(int));
    double *values = calloc(16, sizeof(double));
    strcpy(name, "QRSTUVWXYZ");
    x[0] = 22;
    x[1] = 24;
    numbers[5] = x[0] - x[1];
    values[5] = x[0] / x[1];
    sprintf(name, "ABCD%04dEFGH", x[0]);
    printf("%12s\n", &name[5]);
    printf("%*d%%", q, numbers[5]);
    printf("%8.4lf\n", values[5]);

    free(name);
    free(x);
    free(numbers);
    free(values);

    return EXIT_SUCCESS;
}

// Answers:

// Statically allocated bytes:
// - int q: 4 bytes
// - int*, char*, double*: 8 bytes
// Total: 36 bytes

// Dynamically allocated bytes:
// - malloc(16): 16 bytes
// - calloc(-q, sizeof(int)) : 12 bytes
// - calloc(16, sizeof(int)): 64 bytes
// - calloc(16, sizeof(double)): 128 bytes
//Total: 220 bytes

// Uninitialized bytes before program ends:
//Total: 0 bytes

//Exact output:
//     022EFGH
//-2 %  0.0000

// Pointer arithmetic equivalents:
// - x[0] -> *(x + 0) -> adds 0 bytes
// - x[1] -> *(x + 1) -> adds 4 bytes
// - numbers[5] -> *(numbers + 5) -> adds 20 bytes
// - values[5] -> *(values + 5) -> adds 40 bytes
// - &name[5] -> name + 5 -> adds 5 bytes


