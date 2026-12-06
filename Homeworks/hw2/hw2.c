#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAXWORDLENGTH 32

typedef struct trie
{
  char *word;        /* NULL if no valid word; otherwise, ptr to valid word string */
  struct trie *next; /* ptr to next level of trie; or NULL if no next level */
} trie_t;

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

    /* recurse to the next level, if present */
    if ((*(ptr + i)).next)
      printtrie((*(ptr + i)).next);
  }
}

int trieindex(char letter)
{
  return letter - 'A';
}

int isvalidword(trie_t *trie, const char *word, int wordlen)
{
  const trie_t *ptr = trie;

  for (int i = 0; i < wordlen; i++)
  {
    int index = trieindex(*(word + i));

    // If this is the last character, check the word here
    if (i == wordlen - 1)
    {
      if ((ptr + index)->word != NULL && strcmp((ptr + index)->word, word) == 0)
        return 1;
      else
        return 0;
    }

    // Continue down the trie
    if ((ptr + index)->next == NULL)
      return 0;
    ptr = (ptr + index)->next;
  }

  return 0;
}

void addword(trie_t *trie, const char *word, int wordlen)
{
  trie_t *ptr = trie;

  for (int i = 0; i < wordlen - 1; i++)
  {
    int index = trieindex(*(word + i));
    if ((ptr + index)->next == NULL)
    {
      (ptr + index)->next = calloc(26, sizeof(trie_t));

#ifndef QUIET
      printf("PARENT: creating new Trie layer for '%c' of \"%s\"\n", *(word + i), word);
#endif
    }
    ptr = (ptr + index)->next;
  }

  // Now assign word pointer to the last char node
  int last_index = trieindex(*(word + wordlen - 1));

  if ((ptr + last_index)->word != NULL)
    free((ptr + last_index)->word);
  (ptr + last_index)->word = strdup(word);
}

char *suggest_word(trie_t *trie, const char *word, int wordlen)
{
  trie_t *ptr = trie;
  int i;

  // Traverse into the Trie
  for (i = 0; i < wordlen; i++)
  {
    int index = trieindex(*(word + i));
    if ((ptr + index)->next == NULL)
      break;
    ptr = (ptr + index)->next;
  }

  // Case 1: Reached the full depth
  if (i == wordlen)
  {
    int start = trieindex(*(word + wordlen - 1));
    for (int offset = 0; offset < 26; offset++)
    {
      int idx = (start + offset) % 26;
      if ((ptr + idx)->word != NULL)
        return (ptr + idx)->word;
    }
  }
  // Case 2: Didn't reach full depth
  else if (i > 0)
  {
    trie_t *deepest = trie;
    for (int j = 0; j < i; j++)
    {
      int index = trieindex(*(word + j));
      deepest = (deepest + index)->next;
    }

    int start = trieindex(*(word + i));
    for (int offset = 0; offset < 26; offset++)
    {
      int idx = (start + offset) % 26;
      if ((deepest + idx)->word != NULL)
        return (deepest + idx)->word;
    }
  }

  // Case 3: No valid prefix found
  return NULL;
}

void freetrie(trie_t *trie)
{
  if (trie == NULL)
    return;

  for (int i = 0; i < 26; i++)
  {
    trie_t *node = trie + i;

    // Recursively free next layer
    if (node->next != NULL)
    {
      freetrie(node->next);
      node->next = NULL;
    }

    if (node->word != NULL)
    {
      free(node->word);
      node->word = NULL;
    }
  }

  free(trie);
}

int main(int argc, char **argv)
{
  setvbuf(stdout, NULL, _IONBF, 0);

  if (argc != 4)
  {
    fprintf(stderr, "USAGE: ./hw2.out <dictionary-file> <read-fifo> <write-fifo>\n");
    return EXIT_FAILURE;
  }

  if (mkfifo(*(argv + 2), 0666) == -1 && errno != EEXIST)
  {
    perror("ERROR: <Fail to create read FIFO>");
    return EXIT_FAILURE;
  }
  if (mkfifo(*(argv + 3), 0666) == -1 && errno != EEXIST)
  {
    perror("ERROR: <Fail to create write FIFO>");
    return EXIT_FAILURE;
  }

  trie_t *trie = calloc(26, sizeof(trie_t));
  if (trie == NULL)
  {
    perror("calloc() failed");
    return EXIT_FAILURE;
  }

  int dict_fd = open(*(argv + 1), O_RDONLY);
  if (dict_fd == -1)
  {
    perror("ERROR: <Fail to open file>");
    return EXIT_FAILURE;
  }

  char *buffer = calloc(1024, sizeof(char));
  char *word = calloc(MAXWORDLENGTH + 1, sizeof(char));
  int word_len = 0, total_words = 0;
  ssize_t bytes_read;

  while ((bytes_read = read(dict_fd, buffer, 1024)) > 0)
  {
    for (ssize_t i = 0; i < bytes_read; i++)
    {
      char c = *(buffer + i);
      if (isalpha(c))
      {
        if (word_len < MAXWORDLENGTH)
        {
          *(word + word_len++) = toupper(c);
        }
      }
      else if (c == '\n' && word_len > 0)
      {
        *(word + word_len) = '\0';
        addword(trie, word, word_len);
        total_words++;
        word_len = 0;
      }
    }
  }

  free(buffer);
  buffer = NULL;

  free(word);
  word = NULL;

  close(dict_fd);

  printf("PARENT: added %d words to the Trie\n", total_words);

  int read_fd = open(*(argv + 2), O_RDONLY);
  if (read_fd == -1)
  {
    perror("ERROR: <Fail to open read FIFO>");
    return EXIT_FAILURE;
  }

  int write_fd = open(*(argv + 3), O_WRONLY);
  if (write_fd == -1)
  {
    perror("ERROR: <Fail to create write FIFO>");
    return EXIT_FAILURE;
  }

  char *cand = calloc(MAXWORDLENGTH + 1, sizeof(char));
  if (cand == NULL)
  {
    perror("calloc() failed");
    return EXIT_FAILURE;
  }

  int len = 0;
  char ch;
  while (1)
  {
    ssize_t bytes_read = read(read_fd, &ch, 1);

    if (bytes_read == -1)
    {
      perror("ERROR: <Failed to read from FIFO>");
      break;
    }

    if (bytes_read == 0)
    {
      break;
    }

    if (ch == '\n')
    {
      *(cand + len) = '\0';

      for (int i = 0; i < len; i++)
        *(cand + i) = toupper(*(cand + i));

      pid_t pid = fork();

      if (pid == -1)
      {
        perror("ERROR: fork failed");
        break;
      }
      else if (pid == 0)
      {
        if (isvalidword(trie, cand, len))
        {
          char *response = calloc(len + 2, sizeof(char));
          if (response != NULL)
          {
            sprintf(response, "%s\n", cand);
            write(write_fd, response, strlen(response));
            free(response);
          }
        }
        else
        {
          char *alt = suggest_word(trie, cand, len);
          char *response;

          if (alt != NULL)
          {
            response = calloc(len + 1 + strlen(alt) + 2, sizeof(char));
            if (response != NULL)
              sprintf(response, "%s>%s\n", cand, alt);
          }
          else
          {
            response = calloc(len + 3, sizeof(char));
            if (response != NULL)
              sprintf(response, "%s>\n", cand);
          }

          if (response != NULL)
          {
            write(write_fd, response, strlen(response));
            free(response);
          }
        }

        free(cand);
        freetrie(trie);
        close(read_fd);
        close(write_fd);
        _exit(EXIT_SUCCESS);
      }

      else
      {
        int status;
        waitpid(pid, &status, 0);
      }

      len = 0;
    }
    else
    {
      *(cand + len) = ch;
      len++;
    }
  }

  free(cand);
  cand = NULL;

  freetrie(trie);
  trie = NULL;

  close(read_fd);
  close(write_fd);

  return EXIT_SUCCESS;
}
