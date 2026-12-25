#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

volatile sig_atomic_t received = 0;
volatile sig_atomic_t received_signo, received_info_signo, received_code;

void handle_signal(int signo, siginfo_t *info, void *context) {
  received = signo;
  received_signo = signo;
  received_info_signo = info->si_signo;
  received_code = info->si_code;
  (void)context;
}

int main(void) {

  struct sigaction sa = {0};
  sa.sa_sigaction = handle_signal;
  if (sigemptyset(&sa.sa_mask) == -1) {
    fprintf(stderr, "Failed to initialize the signal mask");
    return EXIT_FAILURE;
  }
  sa.sa_flags = SA_SIGINFO;

  // register the configuration
  if (sigaction(SIGUSR1, &sa, NULL) == -1) {
    fprintf(stderr, "Failed to configure the signal registration");
    return EXIT_FAILURE;
  }

  printf("Before first signal --> received:%d\n", received);
  // sends a signal to the calling thread
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  }
  printf("After first signal --> received:%d\n", received);
  received = 0;
  printf("Before second signal --> received:%d\n", received);
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  }
  printf("After second signal --> received:%d\n", received);

  printf("--- Extended signal information ---\n");
  printf("Handler signo : %d\n"
         "Info signo    : %d\n"
         "Signal code   : %d\n",
         received_signo, received_info_signo, received_code);
  printf("Signal handled successfully.\n");

  if (received_code == SI_TKILL) {
    printf("Signal origin: SI_TKILL\n");
}
  return EXIT_SUCCESS;
}