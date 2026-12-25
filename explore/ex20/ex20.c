#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

volatile sig_atomic_t received = 0;

void handle_signal(int signo) { received = signo; }

int main(void) {

  // register the handler
    if (signal(SIGUSR1, handle_signal) == SIG_ERR) {
      fprintf(stderr, "Handler registration failed");
      return EXIT_FAILURE;
    };
  printf("Before raising signal --> received:%d\n", received);
  // sends a signal to the calling thread
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  };
  printf("After raising signal --> received:%d\n", received);

  return EXIT_SUCCESS;
}