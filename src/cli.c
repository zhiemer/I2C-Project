#include "cli.h"
#include <string.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// Argument-Function declaration
void help();
void enumInterface();
void selectInterface();
void scan();
void setScanTime();
void selectNetwork();
void selectAccessPoint();
//

int main (int argc, char *argv[]) {
    static const struct Argument args[] = {
        {"--help", "-h", "Lists available options.", FLAG, help},
        {"--enum-interfaces", "-ei", "Lists all Wifi-Interfaces", FLAG, enumInterface},
        {"--select-interface", "-si", "Select a Interface", OPTION, selectInterface},
        {"--scan", "-s", "Scan Network and all its Access-Points", FLAG, scan},
        {"--scan-time", "-t", "Specifies the scan-time in s (default 10s)", FLAG, setScanTime},
        {"--select-network", "-sn", "Select Network", OPTION, selectNetwork},
        {"--select-accessp", "-sa", "Select specific Access-Point", OPTION, selectAccessPoint},
    };

    parseArgs(argc, argv, args, ARRAY_SIZE(args));
    return 0;
}

int parseArgs(int argc, char *argv[], struct Argument const *args, size_t argCount) {
    // starting by second index (first is the binary)
    for (int i = 1; i < argc; i++) {
        const int args_i = getArgument(argv[i], args, argCount);

        if (args_i == -1) {
            continue;
        }
        args[args_i].handler();
    }
    return 0;
}

int getArgument(char arg[], struct Argument const *args, size_t argCount) {
    for (int i = 0; i < argCount; i++) {
        if (strcmp(args[i].param, arg) == 0 || strcmp(args[i].shortParam, arg) == 0) {
            return i;
        }
    }
    return -1;
}

void help() {
    printf("Usage: \n");
}

void enumInterface() {
    printf("Enum interfaces:\n");
}

void selectInterface() {
    printf("Select interface:\n");
}

void scan() {
    printf("Scan network:\n");
}

void setScanTime() {
    printf("Set scan time:\n");
}

void selectNetwork() {
    printf("Select network:\n");
}

void selectAccessPoint() {
    printf("Select access point:\n");
}
