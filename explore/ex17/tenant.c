// File-scope variable with external linkage
#include <stdio.h>
 int active_tenants = 0;

// private helper function
static void log_change(void) {
  printf("Active tenants: %d\n", active_tenants);
}

// public functions
void enter_tenant(void) {
  active_tenants++;
  log_change();
}

void leave_tenant(void) {
  if (active_tenants != 0) {
    active_tenants--;
  }
  log_change();
}

int get_active_tenants(void) { return active_tenants; }