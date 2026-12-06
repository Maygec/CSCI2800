#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LEN 129 // 128 chars + null terminator

// Struct to pass arguments to the thread
typedef struct {
    char *line_data;
    pthread_t thread_id; 
} ThreadArgs;

// Function to toggle case and print the result
void *toggle_case_and_print(void *args) {
    ThreadArgs *thread_args = (ThreadArgs *)args;
    char *line = thread_args->line_data;

    // Allocate memory 
    char *p = (char *)malloc(strlen(line) + 1);
    if (!p) {
        perror("malloc failed");
        // Free memory 
        free(line);
        free(thread_args); 
        pthread_exit(NULL);
    }

    // Copy and toggle case
    const char *src = line;
    char *dst = p;
    while (*src) {
        // Switch upper and lower
        *dst = isalpha(*src) ? (islower(*src) ? toupper(*src) : tolower(*src)) : *src;
        src++;
        dst++;
    }
    *dst = '\0'; // Null terminate string

    printf("THREAD %lu: %s (bytes: %ld)\n", (long unsigned int)pthread_self(), p, strlen(p));

    // Free memory 
    free(p);
    free(line);
    free(thread_args); 

    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);

    FILE *fp = fopen(*(argv + 1), "r");
    if (!fp) {
        perror("fopen failed");
        return EXIT_FAILURE;
    }

    char *line = (char *)malloc(MAX_LINE_LEN);
    if (!line) {
        perror("malloc failed");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read file line by line
    while (fgets(line, MAX_LINE_LEN, fp)) {

        // Allocate memory for a copy of the line
        char *line_copy = strdup(line);
        if (!line_copy) {
            perror("strdup failed");
            break;
        }

        // Allocate memory 
        ThreadArgs *args = (ThreadArgs *)malloc(sizeof(ThreadArgs));
        if (!args) {
            perror("malloc failed");
            free(line_copy);
            break;
        }
        args->line_data = line_copy;

        // Create the thread 
        pthread_t tid;
        int rc = pthread_create(&tid, NULL, toggle_case_and_print, (void *)args);
        if (rc) {
            fprintf(stderr, "pthread_create failed %d\n", rc);
            free(line_copy);
            free(args);
            break;
        }

        rc = pthread_detach(tid);
    }

    sleep(1);

    printf("Main thread: all done\n");

    // Free memory in the main thread
    free(line);
    fclose(fp);

    return EXIT_SUCCESS;
}
