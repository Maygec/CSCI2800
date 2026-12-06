#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
  if (argc != 2 && argc != 3) {
    fprintf(stderr, "Not enough args\n");
    return EXIT_FAILURE;
  }

  const char *target = NULL;
  int fd = -1;
  int file = 0;

  if (argc == 3 && argv[1][0] == '-' && argv[1][1] == 'f' && argv[1][2] == '\0') {
    target = argv[2];
    fd = open(target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    file = 1;
  } else if (argc == 2) {
    target = argv[1];
    fd = open(target, O_WRONLY);
  } else {
    fprintf(stderr, "Invalid arguments\n");
    return EXIT_FAILURE;
  }

  if (fd == -1) {
    perror("open() failed");
    return EXIT_FAILURE;
  }

  unsigned int value = 0;
  do {

    printf("Enter positive integer (0 to exit): ");

    if (scanf("%u", &value) == 1) {
      int bytes_written = write(fd, &value, sizeof(unsigned int));

      if (bytes_written == -1) {
        perror("write() failed");
        close(fd);
        return EXIT_FAILURE;
      }

      if (value > 0) {
        if (file)
          printf("Wrote %u to \"%s\" (%d bytes)\n", value, target, bytes_written);
        else
          printf("Wrote %u to fifo (%d bytes)\n", value, bytes_written);
      }
    }

  } while (value != 0);

  close(fd);
  return EXIT_SUCCESS;
}
