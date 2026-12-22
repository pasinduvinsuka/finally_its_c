#include <stdio.h>
#include <stdlib.h>
int main(void) {
  // postfix increment
  int x = 10;
  int y = x++;
  printf("postfix increment --> x: %d, y: %d\n", x, y);

  // prefix increment
  int a = 10;
  int b = ++a;
  printf("prefix increment --> a: %d, b: %d\n", a, b);

  return EXIT_SUCCESS;
}