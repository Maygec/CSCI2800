#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <fifo_name>\n", argv[0]);
    return EXIT_FAILURE;
  }

  const char *fifo_name = argv[1];

  if (mkfifo(fifo_name, 0666) == -1) {
    perror("mkfifo() failed");
  }

  int fp = open(fifo_name, O_WRONLY);
  if (fp == -1) {
    perror("open() failed");
    return EXIT_FAILURE;
  }

  unsigned int value = 0;
  do {

    printf("Enter positive integer (0 to exit): ");

    if (scanf("%u", &value) == 1) {
      int bytes_written = write(fp, &value, sizeof(unsigned int));

      if (bytes_written == -1) {
        perror("write() failed");
        close(fp);
        return EXIT_FAILURE;
      }

      if (value > 0)
        printf("Wrote %u to pipe (%d bytes)\n", value, bytes_written);
    }

  } 
  while (value != 0);

  close(fp);
  return EXIT_SUCCESS;
}
