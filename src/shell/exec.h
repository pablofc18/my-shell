#ifndef EXEC_H
#define EXEC_H

// runs args[0] and waits
// returns its exit code, or -1 on error.
int run_command(char *args[]);

#endif
