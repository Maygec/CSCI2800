#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

//Function to sort three integers in non-descending order
void sort_values(int *a, int *b, int *c) {
    int value;
    if (*a > *b) { value = *a; *a = *b; *b = value; }
    if (*b > *c) { value = *b; *b = *c; *c = value; }
    if (*a > *b) { value = *a; *a = *b; *b = value; }
}

int main() {

    int x, y, z;

    printf("Enter three integers in non-descending order: ");
    
    if (scanf("%d %d %d", &x, &y, &z) != 3) {
        fprintf(stderr, "ERROR: incorrect input(s)\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {

        // Child process
        int a = x, b = y, c = z;
        sort_values(&a, &b, &c);
        printf("CHILD: correct order is %d %d %d\n", a, b, c);

        int correct = 0;
        if (x == a) correct++;
        if (y == b) correct++;
        if (z == c) correct++;

        exit(correct);
        
    } else {

        //Parent process
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            int result = WEXITSTATUS(status);
            printf("PARENT: child process reported %d in the correct position\n", result);

        } else if (WIFSIGNALED(status)) {
            int sig = WTERMSIG(status);
            printf("PARENT: child process was terminated by signal %d\n", sig);
        }
    }

    return EXIT_SUCCESS;
}
