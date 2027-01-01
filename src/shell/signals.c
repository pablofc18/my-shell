#include "signals.h"

#include <signal.h>
#include <stdio.h>

static void on_sigint(int sig) { (void)sig; }

void catch_sigint(void) {
    struct sigaction sa;
    sa.sa_handler = on_sigint;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) < 0)
        perror("sigaction");
}

void restore_sigint(void) {
    struct sigaction sa;
    sa.sa_handler = SIG_DFL;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGINT, &sa, NULL) < 0)
        perror("sigaction");
}
