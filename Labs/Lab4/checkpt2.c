#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void process_file(const char *filename) {
    printf("CHILD %d: Processing \"%s\"...\n", getpid(), filename);

    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "CHILD %d: open() failed: %s\n", getpid(), strerror(errno));
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read;
    int uppercase = 0, lowercase = 0, digits = 0, punct = 0, lines = 0;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            if (isupper(buffer[i])) uppercase++;
            else if (islower(buffer[i])) lowercase++;
            else if (isdigit(buffer[i])) digits++;
            else if (ispunct(buffer[i])) punct++;
            if (buffer[i] == '\n') lines++;
        }
    }

    if (bytes_read == -1) {
        fprintf(stderr, "CHILD %d: read() failed: %s\n", getpid(), strerror(errno));
        close(fd);
        exit(EXIT_FAILURE);
    }

    close(fd);

    printf("CHILD %d: Lines: %d\n", getpid(), lines);
    printf("CHILD %d: Uppercase characters: %d\n", getpid(), uppercase);
    printf("CHILD %d: Lowercase characters: %d\n", getpid(), lowercase);
    printf("CHILD %d: Digit characters: %d\n", getpid(), digits);
    printf("CHILD %d: Punctuation characters: %d\n", getpid(), punct);

    exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Not enough arguments\n");
        return EXIT_FAILURE;
    }

    pid_t *child_pids = NULL;

    for (int i = 1; i < argc; i++) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork failed");
            free(child_pids);
            return EXIT_FAILURE;
        } else if (pid == 0) {
            //Child process -> no heap allocation
            process_file(argv[i]);
        } else {
            //Parent process -> allocate only after confirming it's the parent
            if (child_pids == NULL) {
                child_pids = malloc((argc - 1) * sizeof(pid_t));
                if (!child_pids) {
                    perror("malloc failed");
                    return EXIT_FAILURE;
                }
            }
            child_pids[i - 1] = pid;
        }
    }

    for (int i = 0; i < argc - 1; i++) {
        int status;
        pid_t pid = waitpid(child_pids[i], &status, 0);
        if (pid == -1) {
            perror("waitpid failed");
            continue;
        }

        if (WIFEXITED(status)) {
            printf("PARENT %d: Child process %d terminated with exit status %d\n",
                   getpid(), pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("PARENT %d: Child process %d terminated abnormally\n", getpid(), pid);
        }
    }

    free(child_pids);
    return EXIT_SUCCESS;
}
