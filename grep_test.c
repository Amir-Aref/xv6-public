#include "types.h"
#include "user.h"
#include "fcntl.h"

#define BUF_SIZE 128

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf(1, "Usage: grep_test <keyword> <filename>\n");
    exit();
  }

  char buf[BUF_SIZE];
  int res = grep_syscall(argv[1], argv[2], buf, BUF_SIZE);

  if (res < 0)
    printf(1, "grep_syscall failed.\n");
  else
    printf(1, "Result (length %d): \"%s\"\n", res, buf);

  exit();
}
