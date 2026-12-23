#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int values[] = {5, 10, 15, 20, 25, 30};

  size_t number_of_elements = sizeof(values) / sizeof(values[0]);

  int *begin = values;
  int *end = values + number_of_elements;
  int *current = begin;
  int original_sum = 0;

  printf("--- Original values -\n");
  while (end - current > 0) {

    ptrdiff_t index = current - begin;
    printf("Index: %td | Address: %p | Value: %d\n", index, (void *)current,
           *current);
    original_sum += *current;
    *current *= 2;
    current++;
  }

  printf("--- Modified values ---\n");
  current = begin;
  while (end - current > 0) {
    ptrdiff_t index = current - begin;
    printf("%d ", *current);
    current++;
  }

  printf("--- Summary ---\n");
  printf("Element count : %td\n"
         "Total bytes   : %zu\n"
         "Original sum  : %d\n",
         end - begin, sizeof(values), original_sum);

  return EXIT_SUCCESS;
}