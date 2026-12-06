#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

//Function to help sort the value in qsort()
int compare_values(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;
    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}

int main() {

    int *values = NULL;
    int count = 0;
    int input;

    printf("Enter a list of integers in non-descending order (CTRL-D to end):");
    
     while (scanf("%d", &input) == 1) {

        //Expand memory by one integer
        int *memory = realloc(values, (count + 1) * sizeof(int));

        if (memory == NULL) {
            perror("realloc failed");
            free(values);
            return 1;
        }

        values = memory;
        values[count] = input;
        count++;
    }

    if (count == 0) {
        fprintf(stderr, "ERROR: No integers entered.\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        free(values);
        return 1;
    }

    if (pid == 0) {

        // Child process
        int correct = 0;

        int *sorted_values = malloc(count * sizeof(int));
        if (sorted_values == NULL) {
            perror("malloc failed");
            exit(1);
        }

        //Copy of array
        for (int i = 0; i < count; i++) {
            sorted_values[i] = values[i];
        }
        
        //Sort the copied array
        qsort(sorted_values, count, sizeof(int), compare_values);

        //Check the number of numbers in the correct position
        for (int i = 0; i < count; i++) {
            if (values[i] == sorted_values[i]) {
                correct++;
            }
        }

        printf("\nCHILD: correct order is ");
        for (int i = 0; i < count; i++) {
            printf("%d ", sorted_values[i]);
        }
        printf("\n");

        free(sorted_values);
        free(values);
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

    free(values);

    return EXIT_SUCCESS;
}

   