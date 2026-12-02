#include <signal.h>
#include <stdio.h>

static volatile sig_atomic_t got;
static void handler (int sig) { got = 1; }

int
main (void)
{
  sigset_t set;
  int sig;

  signal (SIGPIPE, handler);
  sigemptyset (&set);
  sigaddset (&set, SIGPIPE);

  sigprocmask (SIG_BLOCK, &set, NULL);
  raise (SIGPIPE);
  sigwait (&set, &sig);
  sigprocmask (SIG_UNBLOCK, &set, NULL);

  raise (SIGPIPE);
  printf ("got=%d (expected 1)\n", (int) got);
  return got ? 0 : 1;
}
