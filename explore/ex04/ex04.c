#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int tenant[5] = {10, 20, 30, 40, 50};
  int *ptr = tenant;
  size_t number_of_elements = sizeof(tenant) / sizeof(tenant[0]);

  printf("--- Before modification ---\n");
  for (size_t x = 0; x < number_of_elements; x++) {
    printf("index: %zu | memory address: %p | value: %d\n", x,
           (void *)(ptr + x), *(ptr + x));
  }

  *(ptr + 2) = 300;
  *(ptr + 4) = 500;

  printf("--- After modification ---\n");
  for (size_t x = 0; x < number_of_elements; x++) {
    printf("index: %zu | memory address: %p | value: %d\n", x,
           (void *)(ptr + x), *(ptr + x));
  }

  printf("--- Memory information ---\n");

  printf("Array size : %zu bytes\nPointer size : %zu bytes\nElement size : %zu "
         "bytes\nElement "
         "count : %zu\n",
         sizeof(tenant), sizeof(ptr), sizeof(*ptr), number_of_elements);
  return EXIT_SUCCESS;
}