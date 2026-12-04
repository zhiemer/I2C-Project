#ifndef CLI_H
#define CLI_H

#include <stdio.h>

enum ArgumentType {
  OPTION,
  FLAG
};

typedef void (*HandlerFunction)();

struct Argument {
  const char *param;
  const char shortParam[4];
  const char *description;
  const enum ArgumentType type;
  const HandlerFunction handler;
};

int parseArgs(int argc, char *argv[], struct Argument const *args, size_t argCount);
int getArgument(char *arg, struct Argument const *args, size_t argCount);

#endif