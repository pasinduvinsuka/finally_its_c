#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

volatile sig_atomic_t received = 0;

void handle_signal(int signo) { received = signo; }

int main(void) {

  struct sigaction sa = {0};
  sa.sa_handler = handle_signal;
  if (sigemptyset(&sa.sa_mask) == -1) {
    fprintf(stderr, "Failed to initialize the signal mask");
    return EXIT_FAILURE;
  };
  sa.sa_flags = 0;

  // register the configuration
  if (sigaction(SIGUSR1, &sa, NULL) == -1) {
    fprintf(stderr, "Failed to configure the signal registration");
    return EXIT_FAILURE;
  };

  printf("Before first signal --> received:%d\n", received);
  // sends a signal to the calling thread
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  };
  printf("After first signal --> received:%d\n", received);
  received = 0;
  printf("Before second signal --> received:%d\n", received);
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  };
  printf("After second signal --> received:%d\n", received);

  return EXIT_SUCCESS;
}