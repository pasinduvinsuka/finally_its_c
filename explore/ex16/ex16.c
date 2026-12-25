#include <stdio.h>
#include <stdlib.h>

void normal_counter(void) {
  int val = 0; // local integer
  val++;
  printf("value: %d | address: %p\n", val, (void *)&val);
}
void static_counter(void) {
  static int val = 0; // static local integer
  val++;
  printf("value: %d | address: %p\n", val, (void *)&val);
}

int main(void) {
  int i = 0;
  int j = 0;
  printf("---Normal counter---\n");
  while (i < 5) {
    normal_counter();
    i++;
  }
  printf("---Static counter---\n");

  while (j < 5) {
    static_counter();
    j++;
  }
  return EXIT_SUCCESS;
}