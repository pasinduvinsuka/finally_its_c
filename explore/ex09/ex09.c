#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  long result = sysconf(_SC_PAGESIZE);
  size_t page_size = (size_t)result;
  size_t sizes[] = {1, 1000, 3000, 4095, 4096, 4097, 5000, 8192, 9000};
  size_t number_of_elements = sizeof(sizes) / sizeof(sizes[0]);
  printf("number of elements: %zu\n", number_of_elements);

  if (page_size <= 0) {
    fprintf(stderr, "Failed to determine page size\n");
    return EXIT_FAILURE;
  }

  printf("System page size: %zu bytes\n", page_size);

  printf("%-12s %-8s %-10s %-10s\n", "Requested", "Pages", "Aligned",
         "Padding\n");
  for (size_t i = 0; i < number_of_elements; i++) {
    size_t requested = *(sizes + i);
    size_t pages, aligned, padding;

    aligned = ((requested + page_size - 1) / page_size) * page_size;
    pages = aligned / page_size;
    padding = aligned - requested;

    printf("%-12zu %-8zu %-10zu %-10zu\n", requested, pages, aligned, padding);
  }
  return EXIT_SUCCESS;
}

// size_t offset = address % page_size;
// size_t pages_touched = (offset + size + page_size - 1) / page_size;