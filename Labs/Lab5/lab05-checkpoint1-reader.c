#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "Error: Not enough args");
    return EXIT_FAILURE;
  }

  const char *fifo_path = argv[1];

  int fp = open(fifo_path, O_RDONLY);
  if (fp == -1) {
    perror("open() failed");
    return EXIT_FAILURE;
  }

  int bytes_read = 0;
  do {
    unsigned int value = 0;
    bytes_read = read(fp, &value, sizeof(unsigned int));
    if (bytes_read == -1) {
      perror("read() failed");
      close(fp);
      return EXIT_FAILURE;
    }
    if (bytes_read > 0)
      printf("Read %u from pipe (%d bytes)\n", value, bytes_read);
  } while (bytes_read != 0);

  close(fp);
  return EXIT_SUCCESS;
}
