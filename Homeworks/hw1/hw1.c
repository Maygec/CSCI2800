#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

//Function to find a value within a cache entry
int find_cache(int *entry, int size, int value) {
    for (int i = 0; i < size; i++)  {
        if (entry[i] == value)
            return i;
    }
    return -1;
}

//Function to reorder the cache entries
void reorder_cache(int *entry, int size, int position)  {
    int value = entry[position];
    for (int i = position; i < size - 1; i++)   {
        entry[i] = entry[i + 1];
    }
    entry[size - 1] = value;
}

int main(int argc, char *argv[])    {

    //Check command line 
    if (argc != 2)  {
        fprintf(stderr, "ERROR: Usage: %s <cache_size>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int cache_size = atoi(argv[1]);

    if (cache_size <= 0)    {
        fprintf(stderr, "ERROR: Invalid Cache Size\n");
        exit(EXIT_FAILURE);
    }

    //Allocate the array
    int **cache = calloc(cache_size, sizeof(int *));
    if (!cache) {
        perror("ERROR: Calloc Failed");
        exit(EXIT_FAILURE);
    }

    //Track the integers
    int *cache_counts = calloc(cache_size, sizeof(int));
    if (!cache_counts)  {
        perror("ERROR: Calloc Failed");
        free(cache);
        exit(EXIT_FAILURE);
    }

    printf("Enter integers below (CTRL-D to end).\n");

    int value;
    int max_cache_size = 3;

    while (1)   {
        int result = scanf("%d", &value);
        if (result == EOF)
            break;

        if (result == 0)    {
            //Invalid input
            fgetc(stdin);
            continue;
        }

        //Ensure that it works with both negative and positive numbers
        int index = abs(value) % cache_size;
        int count = cache_counts[index];

        //Empty cache situation
        if (cache[index] == NULL)   {
            cache[index] = calloc(1, sizeof(int));
            if (!cache[index])  {
                perror("ERROR: calloc failed");
                exit(EXIT_FAILURE);
            }
            cache[index][0] = value;
            cache_counts[index] = 1;
            printf("Value %d hashes to index %d (calloc)\n", value, index);
            continue;
        }

        //Existing value check
        int position = find_cache(cache[index], count, value);
        if (position != -1) {
            if (position == count - 1)  {
                printf("Value %d hashes to index %d (nop)\n", value, index);
            }
            else    {
                reorder_cache(cache[index], count, position);
                printf("Value %d hashes to index %d (reorder)\n", value, index);
            }
            continue;
        }

        //New value
        if (count < max_cache_size) {
            int *new_value = realloc(cache[index], (count + 1) * sizeof(int));
            if (!new_value) {
                perror("ERROR: realloc failed");
                exit(EXIT_FAILURE);
            }
            cache[index] = new_value;
            cache[index][count] = value;
            cache_counts[index]++;
            printf("Value %d hashes to index %d (realloc)\n", value, index);
        }
        else    {
            //Shift integer to make space
            for (int i = 0; i < max_cache_size - 1; i++)    {
                cache[index][i] = cache[index][i + 1];
            }
            cache[index][max_cache_size - 1] = value;
            printf("Value %d hashes to index %d (shift)\n", value, index);
        }
    }

    //Final output
    for (int i = 0; i < cache_size; i++)    {
        if (cache[i] != NULL && cache_counts[i] > 0)    {
            printf("[%d] ==> ", i);
            for (int j = 0; j < cache_counts[i]; j++)   {
                printf("%d", cache[i][j]);
                if (j < cache_counts[i] - 1)    {
                    printf(", ");
                }
            }
            printf("\n");
        }
    }

    //Free the memory
    for (int i = 0; i < cache_size; i++)    {
        free(cache[i]);
    }
    free(cache);
    free(cache_counts);

    return EXIT_SUCCESS;
}
