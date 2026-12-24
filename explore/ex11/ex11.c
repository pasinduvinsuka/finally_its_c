#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  const size_t tenant_count = 8;
  const size_t page_size = 4096;
  const size_t pages_per_tenant = 2;
  size_t active_tenants = 0;
  const size_t memory_per_tenant = page_size * pages_per_tenant;
  const size_t total_memory = memory_per_tenant * tenant_count;

  printf("--- Tenant configuration ---\n");

  printf("Tenant count      : %zu\n"
         "Page size         : %zu bytes\n"
         "Pages per tenant  : %zu\n"
         "Memory per tenant : %zu bytes\n"
         "Total memory      : %zu bytes\n",
         tenant_count, page_size, pages_per_tenant, memory_per_tenant,
         total_memory);
  printf("Active tenants: %lu\n", active_tenants);
  while (active_tenants < 3) {
    active_tenants++;
  }
  printf("Active tenants: %lu\n", active_tenants);

  return EXIT_SUCCESS;
}