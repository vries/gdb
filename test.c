  #include <signal.h>
  #include <stdio.h>
  #include <unistd.h>
  #include <errno.h>
  #include <time.h>

  static volatile sig_atomic_t got;
  static void handler (int sig) { got = 1; }
  static int fd[2];

  static volatile sig_atomic_t got_usr1;
  static void usr1_handler (int sig) { got_usr1 = 1; }

  static void
  do_write (const char *what)
  {
    char c = 0;
    got = 0;
    errno = 0;
    int r = write (fd[1], &c, 1);
    int e = errno;
    printf ("%s: r=%d errno=%d got=%d\n", what, r, e, (int) got);
  }

  static void
  show_pending (const char *what)
  {
    sigset_t p;
    sigpending (&p);
    printf ("%s: pending=%d\n", what, sigismember (&p, SIGPIPE));
  }

  int
  main (void)
  {
    sigset_t set;
    sigemptyset (&set);
    sigaddset (&set, SIGPIPE);

    signal (SIGPIPE, handler);
    pipe (fd);
    close (fd[0]);

    do_write ("unblocked 1");

    sigprocmask (SIG_BLOCK, &set, NULL);
    do_write ("blocked 1");
    do_write ("blocked 2");
    show_pending ("before sigtimedwait");

    struct timespec zero = { 0, 0 };
    errno = 0;
    int s = sigtimedwait (&set, NULL, &zero);
    int e = errno;
    printf ("sigtimedwait: %d errno=%d\n", s, e);
    show_pending ("after sigtimedwait");

    sigprocmask (SIG_UNBLOCK, &set, NULL);
    printf ("after unblock: got=%d\n", (int) got);

    do_write ("unblocked 2");
    sleep (1);
    printf ("after sleep: got=%d\n", (int) got);

    sigset_t cur;
    sigprocmask (SIG_BLOCK, NULL, &cur);
    printf ("end: blocked=%d\n", sigismember (&cur, SIGPIPE));
    show_pending ("end");
    struct sigaction sa;
    sigaction (SIGPIPE, NULL, &sa);
    printf ("end: handler ok=%d\n", sa.sa_handler == handler);

    got = 0;
    raise (SIGPIPE);
    printf ("end: after raise got=%d\n", (int) got);

    signal (SIGUSR1, usr1_handler);
    got_usr1 = 0;
    raise (SIGUSR1);
    printf ("end: after raise SIGUSR1 got_usr1=%d\n", (int) got_usr1);

    sigprocmask (SIG_BLOCK, &set, NULL);
    raise (SIGPIPE);
    show_pending ("end: after blocked raise");
    errno = 0;
    s = sigtimedwait (&set, NULL, &zero);
    e = errno;
    printf ("end: sigtimedwait: %d errno=%d\n", s, e);
    show_pending ("end: after sigtimedwait");
    sigprocmask (SIG_UNBLOCK, &set, NULL);

    return 0;
  }
