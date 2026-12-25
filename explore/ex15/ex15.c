#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// An atomic operation guarantees that the relevant observer sees either the
// original value or the completed value, without observing a partially completed
// value
volatile sig_atomic_t stop_requested = 0;

void handle_signal(int signo) {
  // this will indicate that the parameter was intentionally unused.
  (void)signo;
  stop_requested = 1;
}

int main(void) {
  if (signal(SIGINT, handle_signal) == SIG_ERR) {
    perror("signal");
    return EXIT_FAILURE;
  }
  while (stop_requested == 0) {
    printf("Running...\n");
    sleep(1);
  }
  printf("Stop requested.\n Exiting normally.\n");
  return EXIT_SUCCESS;
}