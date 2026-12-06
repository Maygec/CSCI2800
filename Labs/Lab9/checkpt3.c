#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE_LEN 129 // 128 chars + null terminator

// Wait for a specific child and report if waitpid failed
void block_on_waitpid(pid_t pid)
{
    int status;
    pid_t child_pid = waitpid(pid, &status, 0);

    if (child_pid == -1)
    {
        perror("waitpid failed");
        return;
    }
}

// Toggle the case and print result
void toggle_case_and_print(const char *line)
{
    // Allocate memory
    char *p = (char *)malloc(strlen(line) + 1);

    if (!p)
    {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    // Copy and toggle case
    const char *src = line;
    char *dst = p;

    while (*src)
    {
        // Switch upper and lower
        *dst = isalpha(*src) ? (islower(*src) ? toupper(*src) : tolower(*src)) : *src; 
        src++;
        dst++;
    }

    *dst = '\0'; // Null terminate string

    printf("CHILD %d: %s (bytes: %ld)\n", getpid(), p, strlen(p));
    free(p);
}

int main(int argc, char **argv)
{
    setvbuf( stdout, NULL, _IONBF, 0 );
    //
    FILE *fp = fopen(*(argv + 1), "r");
    if (!fp)
    {
        perror("fopen failed");
        return EXIT_FAILURE;
    }

    char *line = (char *)malloc(MAX_LINE_LEN);
    if (!line)
    {
        perror("malloc failed");
        fclose(fp);
        return EXIT_FAILURE;
    }

    int children = 0;

    // Read file line by line
    while (fgets(line, MAX_LINE_LEN, fp))
    {

        // Make a private copy of the line BEFORE forking
        char *line_copy = strdup(line);
        if (!line_copy)
        {
            perror("strdup failed");
            free(line);
            fclose(fp);
            return EXIT_FAILURE;
        }

        pid_t pid = fork();

        if (pid == -1)
        {
            perror("fork failed");
            free(line_copy);
            free(line);
            fclose(fp);
            return EXIT_FAILURE;
        }

        if (pid == 0)
        {
            toggle_case_and_print(line_copy);
            free(line_copy);
            fclose(fp);
            _exit(EXIT_SUCCESS);
        }

        fflush(stdout);
        free(line_copy); 
        children++;
    }

// Wait for all child process to finish
while (children > 0)
{
    block_on_waitpid(-1);
    children--;
}

printf("PARENT: all done\n");

free(line);
fclose(fp);
return EXIT_SUCCESS;
}

