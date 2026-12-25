#define _GNU_SOURCE

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

volatile sig_atomic_t sig_no = 0;

void handle_signal(int signo, siginfo_t *info, void *context) {

  // Step 1: Save errno
  int saved_errno = errno;

  // Step 2: Store the signal number
  sig_no = signo;
  // Step 3: Declare a constant character array
  const char message[] = "Inside signal handler\n";

  // Step 4: Print the message using write()
  write(STDOUT_FILENO, message, sizeof(message)-1);

  // Step 5: Restore errno
  errno = saved_errno;

  (void)info;
  (void)context;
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

  // Step 6: Print "Before signal"
  printf("Before signal\n");

  // Step 7: Flush stdout
  fflush(stdout);

  // Step 8: Raise SIGUSR1 and check for failure
  if (raise(SIGUSR1) != 0) {
    perror("raise error");
    return EXIT_FAILURE;
  }

  // Step 9: Print "After signal"
  printf("After signal\n");

  // Step 10: Print the received signal number
  printf("Received signal no: %d\n", sig_no);

  return EXIT_SUCCESS;
}