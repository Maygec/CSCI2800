/* lab05-checkpoint3.c */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>

#define MAXWORDLENGTH 32

typedef struct trie
{
  char *word;        /* NULL if no valid word; otherwise, ptr to valid word */
  struct trie *next; /* ptr to next level of trie; or NULL if no next level */
} 
trie_t;

/* Display all words in the given Trie */
void printtrie(const trie_t *trie)
{
  if (trie == NULL)
    return; /* safeguard against NULL pointer */

  const trie_t *ptr = trie;

  /* visit each of the 26 elements of this layer of the Trie */
  for (int i = 0; i < 26; i++)
  {
    /* display valid word, if present */
    if ((*(ptr + i)).word)
      printf("%s\n", (*(ptr + i)).word);
#if 0
    if (   (ptr + i)->word ) printf( "%s\n",   (ptr + i)->word );
    /*   ^^^^^^^^^^^^^^^                       ^^^^^^^^^^^^^^^     */
    /* these are equivalent, but know how to write both forms...!  */
#endif

    /* recurse to the next level, if present */
    if ((*(ptr + i)).next)
      printtrie((*(ptr + i)).next);
  }
}

/* use the toupper() function of ctype.h to convert the
 *  given word to UPPERCASE
 *
 * [OPTIONAL] implement this function using only pointers,
 *             i.e., do not use any int variables or wordlen
 *
 * [OPTIONAL] implement this function without using any
 *             new variables at all, i.e., only use word
 */
void upcaseword(char *word, int wordlen)
{
  for (int i = 0; i < wordlen; i++)
  {
    word[i] = (char)toupper((unsigned char)word[i]);
  }
}

/* map the given UPPERCASE letter to an index,
 *  i.e., 'A' maps to index 0, 'B' maps to index 1, etc.
 *
 * [HINT] you can achieve this with one calculation
 */
int trieindex(char letter)
{
  return letter - 'A';
}

/* given a word in UPPERCASE, determine if it is valid
 *  according to the given Trie data structure;
 *   return 1 if valid or 0 otherwise
 *
 * [OPTIONAL] use recursion to implement this function
 */
int isvalidword(const trie_t *trie, const char *word, int wordlen)
{
  if (trie == NULL)
    return 0;

  const trie_t *ptr = trie;
  for (int i = 0; i < wordlen; i++)
  {
    int index = trieindex(word[i]);
    if (ptr[index].next == NULL)
    {
      return 0;
    }
    ptr = ptr[index].next;
  }

  const trie_t *curr = trie;
    for (int i = 0; i < wordlen; i++)
    {
        int index = trieindex(word[i]);
        if (curr[index].next == NULL)
        {
          return 0; 
        }
        curr = curr[index].next;
    }

   return curr != NULL && curr->word != NULL && strcmp(curr->word, word) == 0;
}

/* given a word in UPPERCASE that is NOT valid according
 *  to the given Trie data structure, determine an alternate
 *   word from the Trie; consider using a helper function
 *    that iterates through the current Trie layer
 *
 * function returns a pointer to the alternate word
 *  or NULL if no alternate is found
 *
 * [OPTIONAL] use recursion to implement this function
 */
char *suggestword(const trie_t *trie, const char *word, int wordlen)
{
  return NULL;
}

/* deallocate all dynamically allocated memory for
 *  the given Trie data structure
 *
 * [OPTIONAL] use recursion to implement this function
 */
void freetrie(trie_t *trie)
{
  if (trie == NULL)
    return;

  for (int i = 0; i < 26; i++)
  {
    freetrie(trie[i].next);
    if (trie[i].word != NULL)
    {
      free(trie[i].word);
    }
  }

  free(trie);
}

/* add the given word to the Trie data structure,
 *  expanding the data structure as necessary
 *
 * be sure to dynamically allocate memory for the word
 *  and also each new Trie layer that you add
 *
 * [OPTIONAL] use recursion to implement this function
 */
void addword(trie_t *trie, const char *word, int wordlen)
{
  trie_t *ptr = trie;

  for (int i = 0; i < wordlen; i++)
  {
    int index = trieindex(word[i]);
    if (ptr[index].next == NULL)
    {
      ptr[index].next = calloc(26, sizeof(trie_t));
      if (ptr[index].next == NULL)
      {
        perror("calloc() failed");
        return;
      }
    }
    ptr = ptr[index].next;
  }

  ptr->word = strdup(word);
}

int main(int argc, char **argv)
{
  /* create array to hold top layer of the Trie */
  trie_t *trie = calloc(26, sizeof(trie_t));
  if (trie == NULL)
  {
    perror("calloc() failed");
    return EXIT_FAILURE;
  }

  /* add words to the Trie; modify/expand as you like */
  addword(trie, "AA", 2);
  addword(trie, "AAH", 3);
  addword(trie, "AAHED", 5);
  addword(trie, "AAHING", 6);
  addword(trie, "AAHS", 4);
  addword(trie, "AAL", 3);
  addword(trie, "AALII", 5);
  addword(trie, "AALIIS", 6);
  addword(trie, "AALS", 4);
  addword(trie, "AARDVARK", 8);
  addword(trie, "CAOS", 4);

  printf("Trie contains valid words:\n");
  printtrie(trie);

  /* loop to repeatedly ask the user to input a word to look up */
  while (1)
  {
    char buffer[33];
    char *alternate = NULL;
    printf("Enter word to look up (CTRL-D to exit): ");
    if (scanf("%32s", buffer) != 1)
      break;
    upcaseword(buffer, strlen(buffer));
    int rc = isvalidword(trie, buffer, strlen(buffer));
    printf("==> %s is %s", buffer, rc == 1 ? "valid" : "not valid");
    alternate = suggestword(trie, buffer, strlen(buffer));
    if (rc == 0 && alternate)
      printf(" (%s)", alternate);
    printf("\n");
  }

  /* free up all dynamically allocated memory for the given Trie */
  freetrie(trie);

  return EXIT_SUCCESS;
}