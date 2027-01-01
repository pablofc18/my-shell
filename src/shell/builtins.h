#ifndef BUILTINS_H
#define BUILTINS_H

// Returns 1 if args was a builtin (already handled), 0 if not.
int run_builtin(char *args[], int *running);

#endif // !BUILTINS_H
