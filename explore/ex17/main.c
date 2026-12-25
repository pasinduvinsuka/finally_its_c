#include <stdio.h>
#include <stdlib.h>

extern int active_tenants;
void enter_tenant(void);
void leave_tenant(void);
int get_active_tenants(void);

int main(void) {
  enter_tenant();
  enter_tenant();
  enter_tenant();

  leave_tenant();

  printf("Final active tenants: %d\n", get_active_tenants());
  printf("%d\n", active_tenants);

  active_tenants = 100;

  printf("Direct access: %d\n", active_tenants);
  printf("Getter access: %d\n", get_active_tenants());

  return EXIT_SUCCESS;
}