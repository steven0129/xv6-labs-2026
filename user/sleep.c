#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "Usage: sleep <seconds>\n");
    exit(1);
  }

  int tenth_of_a_second = atoi(argv[1]);
  pause(tenth_of_a_second * 10);
  exit(0);
}