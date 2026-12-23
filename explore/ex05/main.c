#include <stdio.h>
#include <stdlib.h>
int main(void) {
  // postfix increment
  int x = 10;
  int y = x++;
  printf("postfix increment --> x: %d, y: %d\n", x, y);

  // prefix increment
  int l = 10;
  int m = ++l;
  printf("prefix increment --> a: %d, b: %d\n", l, m);

  return EXIT_SUCCESS;
}