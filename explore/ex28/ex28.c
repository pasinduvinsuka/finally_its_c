#define _GNU_SOURCE

#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

sigjmp_buf checkpoint;
volatile sig_atomic_t received_signo = 0;

void handle_signal(int signo, siginfo_t *info, void *context) {
  received_signo = signo;
  (void)info;
  (void)context;
  siglongjmp(checkpoint, 5);
}

int is_signal_blocked(int signo) {
  sigset_t current_mask;

  // retrieve the current signal mask
  if (sigprocmask(SIG_BLOCK, NULL, &current_mask) == -1) {
    perror("sigprocmask");
    return EXIT_FAILURE;
  }

  int is_member = sigismember(&current_mask, signo);
  if (is_member == -1) {
    perror("sigismember");
    return -1;
  }

  return is_member;
}

int main(void) {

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

  printf("Before checkpoint | SIGUSR1 blocked: %d\n",
         is_signal_blocked(SIGUSR1));

  if (sigsetjmp(checkpoint, 0) == 0) {
    // normal execution
    printf("Normal execution.\n");
    printf("Before raise | SIGUSR1 blocked: %d\n", is_signal_blocked(SIGUSR1));
    printf("Raising SIGUSR1\n");
    if (raise(SIGUSR1) != 0) {
      perror("raise");
      return EXIT_FAILURE;
    }
    printf("Signal raised successfully.\n");
  } else {
    // recovery path
    printf("Recovery execution\n");
    printf("Received signal no: %d\n", received_signo);
    printf("After recovery | SIGUSR1 blocked: %d\n",
           is_signal_blocked(SIGUSR1));
  }

  printf("Program finished.\n");

  return EXIT_SUCCESS;
}