#ifndef CLI_H
#define CLI_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <windows.h>

enum ArgumentType {
  OPTION,
  FLAG,
  HELP
};

struct HandlerCTX {
  const void *data;
  size_t size;
};

typedef void (*HandlerFunction)(const struct HandlerCTX *);

struct Argument {
  const char *param;
  const char shortParam[4];
  const char *description;
  const enum ArgumentType type;
  const int expectedValueNumber;
  const char *optionDescription;
  const HandlerFunction handler;
};

int argHandler(int argc, char *argv[], struct Argument const *args, size_t argCount);
int getArgument(const char *arg, const struct Argument *args, size_t argCount);

#endif