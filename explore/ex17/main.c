#include <stdio.h>
#include <stdlib.h>

void enter_tenant(void);
void leave_tenant(void);
int get_active_tenants(void);

int main(void) {
  enter_tenant();
  enter_tenant();
  enter_tenant();

  leave_tenant();

  printf("Final active tenants: %d\n", get_active_tenants());
  return EXIT_SUCCESS;
}