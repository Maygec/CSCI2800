#include <stdio.h>

//Recursive Fibonacci w/ unsigned int
unsigned int fib_int(unsigned int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fib_int(n - 1) + fib_int(n - 2);
}

//Recursive Fibonacci w/ unsigned long
unsigned long fib_long(unsigned long n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fib_long(n - 1) + fib_long(n - 2);
}

int main() {
    int n;
    
    while (1) {

        printf("Enter value for n (or -1 to exit): ");
        scanf("%d", &n);

        if (n == -1) break;
        if (n < 0) continue;

        printf("Using unsigned int, fib(%d) is %u.\n", n, fib_int(n));
        printf("Using unsigned long, fib(%d) is %lu.\n", n, fib_long(n));
    }

    return 0;
}

