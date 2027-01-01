#ifndef SIGNALS_H
#define SIGNALS_H

void catch_sigint(void);   // shell: empty handler, interrupts getline
void restore_sigint(void); // child: SIG_DFL

#endif
