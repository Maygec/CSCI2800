/* lab11-checkpoint1.c */

/* check out "man 2 lstat" and "man 3 stat" and "man 7 inode"
 * --- also "man stat" */

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

/**
 *  A "file" is essentially a stream of bytes
 *
 *  A "file" is used to represent a text file, binary/image file,
 *   a device (/dev), named pipes (fifos), pipes, socket-based
 *    connections, etc. -- but a directory is also a file
 *
 *    .   is the current directory
 *    ..  is the parent directory
 */

/* TO DO: this global variable will contain the total number
 *  of bytes in all files in given current directory
 */
unsigned int bytes = 0;
pthread_mutex_t lock;
const char *dirname;

void *handlefile(void *arg);

int main(int argc, char **argv)
{
  // command line args
  dirname = *(argv + 1);
  // open directory
  DIR *dir = opendir(dirname);
  if (dir == NULL)
  {
    perror("opendir() failed");
    return EXIT_FAILURE;
  }

  struct dirent *file;
  pthread_t *tids = NULL;
  int count = 0;

  // Count the number of files
  while ((file = readdir(dir)) != NULL)
  {
    count++;
  }

  rewinddir(dir);

  // Allocate memory for thread IDs
  tids = malloc(count * sizeof(pthread_t));
  if (tids == NULL)
  {
    perror("malloc failed");
    return EXIT_FAILURE;
  }

  pthread_mutex_init(&lock, NULL);

  int i = 0;
  while ((file = readdir(dir)) != NULL)
  {
    printf("MAIN: assigning file \"%s\" to new child thread...\n", file->d_name);

    // Copy file name so that each thread has its own copy
    char *fname = strdup(file->d_name);
    if (fname == NULL)
    {
      perror("strdup failed");
      continue;
    }

    // Create thread to handle file
    int rc = pthread_create(tids + i, NULL, handlefile, fname);
    if (rc != 0)
    {
      fprintf(stderr, "MAIN: ERROR: pthread_create() failed\n");
      free(fname);
      continue;
    }
    i++;
  }

  // Join all threads after creation
  for (int j = 0; j < i; j++)
  {
    pthread_join(*(tids + j), NULL);
  }

  // Free memory
  closedir(dir);
  free(tids);
  pthread_mutex_destroy(&lock);

  printf("MAIN: total bytes across all files: %u\n", bytes);

  return EXIT_SUCCESS;
}

void *handlefile(void *arg)
{
  struct stat fileinfo;
  char *fname = (char *)arg;

  char *fullpath = malloc(PATH_MAX * sizeof(*fullpath));
  snprintf(fullpath, PATH_MAX * sizeof(*fullpath), "%s/%s", dirname, fname);

  int rc = lstat(fullpath, &fileinfo);
  if (rc == -1)
  {
    perror("THREAD: lstat() failed");
    free(fname);
    return NULL;
  }

  /* refer to "man 7 inode" */

  printf("THREAD: file \"%s\" (%ld bytes)", fname, fileinfo.st_size);

  if (S_ISREG(fileinfo.st_mode))
    printf(" -- regular file");
  else if (S_ISDIR(fileinfo.st_mode))
    printf(" -- directory");
  else if (S_ISLNK(fileinfo.st_mode))
    printf(" -- symlink");
  else if (S_ISFIFO(fileinfo.st_mode))
    printf(" -- fifo");
  else
    printf(" -- unknown?");

  printf(" -- last modified %s", ctime(&fileinfo.st_mtime));

  // Update number of global bytes
  pthread_mutex_lock(&lock);
  bytes += fileinfo.st_size;
  pthread_mutex_unlock(&lock);

  free(fname);
  return NULL;
}
