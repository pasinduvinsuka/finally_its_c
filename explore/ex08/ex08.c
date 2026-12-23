#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_memory(uint32_t source, uint32_t destination) {
  printf("Source: 0x%08" PRIX32 " | Destination: 0x%08" PRIX32 "\n", source,
         destination);
}

int main(void) {
  uint32_t source = 0xAABBCCDD;
  uint32_t destination = 0x12345678;
  print_memory( source, destination);

  // clear the destination
  memset(&destination, 0, sizeof(destination));
  print_memory( source, destination);

  // copy the entire source into the destination
  memcpy(&destination, &source, sizeof(destination));
  print_memory( source, destination);

  memset(&source, 0xff, sizeof(source));
  print_memory( source, destination);

  // clear first 2 bytes in the destination
  memset(&destination, 0, 2);
  print_memory( source, destination);

  // copy only the first two bytes of the current sourc into the destination
  memcpy(&destination, &source, 2);
  print_memory( source, destination);

  return EXIT_SUCCESS;
}
