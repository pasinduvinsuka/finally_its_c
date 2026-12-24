#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  uintptr_t addresses[] = {0x1000, 0x1001, 0x1456, 0x1FFF,
                           0x2000, 0x3456, 0xABCD, 0xFFFF};
  long result = sysconf(_SC_PAGESIZE);
  if (result <= 0) {
    fprintf(stderr, "Unable to get the page size");
    return EXIT_FAILURE;
  }
  uintptr_t page_size = (uintptr_t)result;

  size_t number_of_elements = sizeof(addresses) / sizeof(addresses[0]);

  printf("%-8s %-8s %-9s %-8s %-8s\n", "Address", "Offset", "Aligned",
         "Down", "Up");
  for (size_t i = 0; i < number_of_elements; i++) {
    uintptr_t address = *(addresses + i);
    uintptr_t offset = (address ) & (page_size - 1);
    char *is_aligned = ((address ) & (page_size - 1)) == 0 ? "Yes" : "No";
    uintptr_t down = (address ) & ~(page_size - 1);
    uintptr_t up = (address + page_size - 1) & ~(page_size - 1);
    printf("0x%-8" PRIXPTR " %-8" PRIuPTR " %-9s 0x%-8" PRIXPTR " 0x%-8" PRIXPTR
           "\n",
           address, offset, is_aligned, down, up);
  }

  return EXIT_SUCCESS;
}