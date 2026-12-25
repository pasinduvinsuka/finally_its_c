#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

volatile sig_atomic_t received_signo = 0;

void handle_signal(int signo, siginfo_t *info, void *context) {
  received_signo = signo;

  (void)info;
  (void)context;
}

int main(void) {

  // Step 1: Register the signal handler
  struct sigaction sa = {0};

  sa.sa_sigaction = handle_signal;
  sa.sa_flags = SA_SIGINFO;

  if (sigemptyset(&sa.sa_mask) == -1) {
    perror("sigemptyset");
    return EXIT_FAILURE;
  }

  if (sigaction(SIGUSR1, &sa, NULL) == -1) {
    perror("sigaction");
    return EXIT_FAILURE;
  }

  // Step 2: Create and initialize a separate signal set
  sigset_t mask;
  sigset_t pending;

  if (sigemptyset(&mask) == -1) {
    perror("sigemptyset");
    return EXIT_FAILURE;
  }

  if (sigaddset(&mask, SIGUSR1) == -1) {
    perror("sigaddset");
    return EXIT_FAILURE;
  }

  // Step 3: Block SIGUSR1
  printf("--- Before blocking ---\nReceived: %d\n", received_signo);

  if (sigprocmask(SIG_BLOCK, &mask, NULL) == -1) {
    perror("sigpromask");
    return EXIT_FAILURE;
  }

  printf("--- After blocking ---\nReceived: %d\n", received_signo);

  if (sigpending(&pending)) {
    perror("sigpending");
    return EXIT_FAILURE;
  }

  int sig_is_member = sigismember(&pending, SIGUSR1);
  if (sig_is_member == -1) {
    perror("sigismember");
    return EXIT_FAILURE;
  }
  printf("initially is pending\n: %d", sig_is_member);

  // Step 4: Raise SIGUSR1
  if (raise(SIGUSR1) != 0) {
    fprintf(stderr, "Failed to raise SIGUSR1\n");
    return EXIT_FAILURE;
  }
  
  // Step 5: Check pending signals
  // this will retrive the current set of the pending signals
  if (sigpending(&pending)) {
    perror("sigpending");
    return EXIT_FAILURE;
  }
  sig_is_member = sigismember(&pending, SIGUSR1);
  if (sig_is_member == -1) {
    perror("sigismember");
    return EXIT_FAILURE;
  }

  printf("--- After raising SIGUSR1 ---\nReceived: %d\n Pending: %d\n",
         received_signo, sig_is_member);

  // Step 6: Unblock SIGUSR1
  sigprocmask(SIG_UNBLOCK, &mask, NULL);

  // refresh pending signal
  if (sigpending(&pending)) {
    perror("sigpending");
    return EXIT_FAILURE;
  }

  // Step 7: Check pending signals again
  sig_is_member = sigismember(&pending, SIGUSR1);
  if (sig_is_member == -1) {
    perror("sigismember");
    return EXIT_FAILURE;
  }

  printf("--- After unblocking ---\nReceived: %d\n Pending: %d\n",
         received_signo, sig_is_member);

  return EXIT_SUCCESS;
}