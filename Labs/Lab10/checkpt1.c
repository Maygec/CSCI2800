/* multiple-threads-v1.c */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

typedef struct
{
  int t;         // countdown stop value
  char *message; // display message
} ThreadArgs;

void *threadcountdown(void *arg);

int main(int argc, char **argv)
{
  srand(time(NULL) * getpid());

  if (argc < 2)
  {
    fprintf(stderr, "ERROR: invalid arguments\n");
    fprintf(stderr, "USAGE: %s <#-of-child-threads>\n", *(argv + 0));
    return EXIT_FAILURE;
  }

  char *message;
  if (argc == 3)
  {
    message = *(argv + 2); // optional message
  }
  else
  {
    message = "The end is here."; // default message
  }

  int children = atoi(*(argv + 1));

  pthread_t *tids = calloc(children, sizeof(pthread_t));

  int i, rc;

  /* create the child threads (in the main thread) */
  for (i = 0; i < children; i++)
  {
    /* dynamically allocate an int to pass into the thread code/function...
     * ...this will ensure that each thread has
     *  its own dedicated separate t variable to work with
     */
    ThreadArgs *args = malloc(sizeof(ThreadArgs));
    args->t = 10 + (rand() % 21); // random stop between 10–30
    args->message = message;

    printf("MAIN: creating child thread with %d...\n", args->t);

    rc = pthread_create(tids + i, NULL, threadcountdown, args);
    if (rc != 0)
    {
      fprintf(stderr, "MAIN: ERROR: pthread_create() failed (%d)\n", rc);
    }
  }

  /* join all child threads, i.e., acknowledge each child thread's termination */
  for (i = 0; i < children; i++)
  {
    pthread_join(*(tids + i), NULL); /* BLOCKING CALL */
    printf("MAIN: joined a child thread\n");
  }

  printf("MAIN: bye -- entire process shuts down here!\n");

  free(tids);
  return EXIT_SUCCESS;
}

void *threadcountdown(void *arg)
{
  ThreadArgs *args = (ThreadArgs *)arg;
  int t = args->t;
  char *message = args->message;
  free(arg); // prevent memory leak

#if 0
  /* This child thread is set up to *not* be joined by its parent thread */
  pthread_detach( pthread_self() );
#endif

  int s = 32;
  printf("THREAD %lu: Counting down from %d...\n", pthread_self(), s);

  while (s > t)
  {
    printf("THREAD %lu: %d\n", pthread_self(), s);
    s--;
    sleep(1);
  }
  printf("THREAD %lu: %d -- %s\n", pthread_self(), s, message);

  return NULL;
}
