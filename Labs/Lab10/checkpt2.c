#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>

#define CHUNK_SIZE 32   // size of each chunk assigned to a thread

// Struct to hold arguments for the thread
typedef struct {
    char *start;   // pointer to the start of chunk
    int length;    // length of chunk 
} ThreadArgs;

// Thread function -> Process memory chunks
void *process_chunk(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    char *p = args->start;

    printf("THREAD %lu: processing my %d bytes\n", pthread_self(), args->length);

    // Loop through each byte in the chunk
    for (int i = 0; i < args->length; i++, p++) {
        if (*p == '\n') {
            *p = '$';  // replace newline with '$'
        } else if (isspace((unsigned char)*p)) {
            *p = '.';  // replace whitespace with '.'
        } else if (islower((unsigned char)*p)) {
            *p = toupper((unsigned char)*p);  // convert lowercase to uppercase
        }
    }

    free(arg); 
    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "USAGE: %s <filename> <bytes-to-read>\n", *(argv+0));
        return EXIT_FAILURE;
    }

    char *filename = *(argv+1);
    int nbytes = atoi(*(argv+2));

    // Open file for reading
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Allocate memory
    char *buffer = malloc(nbytes);
    if (!buffer) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read file into the buffer
    int bytes_read = fread(buffer, 1, nbytes, fp);
    fclose(fp);

    printf("MAIN: initial file contents:\n");
    fwrite(buffer, 1, bytes_read, stdout);
    printf("\n");

    // Calculate the # of threads needed
    int nthreads = (bytes_read + CHUNK_SIZE - 1) / CHUNK_SIZE;
    printf("MAIN: creating %d child threads\n", nthreads);

    pthread_t *tids = calloc(nthreads, sizeof(pthread_t));

    // Create the threads
    for (int i = 0; i < nthreads; i++) {
        ThreadArgs *args = malloc(sizeof(ThreadArgs));
        args->start = buffer + (i * CHUNK_SIZE);
        args->length = (i == nthreads - 1) ? (bytes_read - i * CHUNK_SIZE) : CHUNK_SIZE;

        pthread_create(tids + i, NULL, process_chunk, args);
    }

    // Join all threads 
    for (int i = 0; i < nthreads; i++) {
        pthread_join(*(tids + i), NULL);
        printf("MAIN: joined a child thread\n");
    }

    // Print final statement
    printf("MAIN: final file contents:\n");
    fwrite(buffer, 1, bytes_read, stdout);
    printf("\n");

    // Free allocated memory
    free(buffer);
    free(tids);

    return EXIT_SUCCESS;
}
