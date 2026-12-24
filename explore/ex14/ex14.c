#include <stdio.h>
#include <stdlib.h>
int main(void) {
  volatile int x = 10;

  x = 20;
  x = 30;
  x = 40;

  printf("%d\n", x);

  return EXIT_SUCCESS;
}