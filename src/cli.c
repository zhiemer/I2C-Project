#include "cli.h"
#include <string.h>
#include <windows.h>
#include <wlanapi.h>

#define RED     "\x1b[31m"
#define GREEN     "\x1b[32m"
#define BLUE     "\x1b[34m"
#define ORANGE     "\x1b[38;2;255;165;0m"
#define RESET   "\x1b[0m"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// Argument-Function declaration
static void help(void *);
static void enumInterface(void *);
static void selectInterface(void *);
static void scan(void *);
static void setScanTime(void *);
static void selectNetwork(void *);
static void selectAccessPoint(void *);
//

int main (int argc, char *argv[]) {
    static struct Argument args[] = {
        {"--help", "-h", "Lists available options.", FLAG, help},
        {"--enum-interfaces", "-ei", "Lists all Wifi-Interfaces", FLAG, enumInterface},
        {"--select-interface", "-si", "Select a Interface", OPTION, selectInterface},
        {"--scan", "-s", "Scan Network and all its Access-Points", FLAG, scan},
        {"--scan-time", "-t", "Specifies the scan-time in s (default 10s)", OPTION, setScanTime},
        {"--select-network", "-sn", "Select Network", OPTION, selectNetwork},
        {"--select-accessp", "-sa", "Select specific Access-Point", OPTION, selectAccessPoint},
    };

    argHandler(argc, argv, args, ARRAY_SIZE(args));
    return 0;
}


/**
 * @brief Handles arguments and calls the defined handler-functions for the arguments.
 *
 * @param argc      amount of arguments on program call
 * @param argv      array of arguments on program call
 * @param args      array of predefined Argument structure to handle
 * @param argCount  size of predefined Argument structure array
 * @return Error-Code 0 on success.
 */
int argHandler(int argc, char *argv[], struct Argument const *args, size_t argCount) {
    // starting by second index (first is the binary)
    for (int i = 1; i < argc; i++) {
        const int args_i = getArgument(argv[i], args, argCount);

        if (args_i == -1) {
            printf(RED "Invalid argument: %s\nUse -h to show available commands\n" RESET, argv[i]);
            continue;
        }
        args[args_i].handler(args);
    }
    return 0;
}

/**
 * @brief Finds argument in predefined array of Argument structure.
 *
 * @param arg           the argument
 * @param args          the Argument structure array
 * @param argCount      size of the array
 * @return Index of the argument inside Argument structure array. If not found -1.
 */
int getArgument(char arg[], struct Argument const *args, size_t argCount) {
    for (int i = 0; i < argCount; i++) {
        if (strcmp(args[i].param, arg) == 0 || strcmp(args[i].shortParam, arg) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * @brief Displays a brief summary of the commands usage
 *
 * @param data the Argument structure array
 */
void help(void *data) {
    printf( "Usage: " BLUE "wifi-manager.exe " ORANGE "[OPTION]" RESET "... " GREEN "[VALUE]\n" RESET
        "CLI-Tool to manage Wifi-Connections. Select / enumerate Interfaces, Networks or Access-Points.\n\n"
        "Arguments:\n");

    struct Argument *args = (struct Argument *)data;
    int i = 0;
    while (args[i].param != NULL) {
    printf(ORANGE "%s" RESET ",\t " ORANGE "%-20s" GREEN" %-10s" RESET "%s \n", args[i].shortParam, args[i].param,
        args[i].type == OPTION ? "[VALUE]" : "",
        args[i].description);
        i++;
    }
}

/**
 * @brief Lists enabled Wi-Fi interfaces with a number and description.
 *
 * Prints the interfaces to stdout and reports Windows API errors to stderr.
 *
 * @param data Unused. Required by the CLI handler signature.
 */

 void enumInterface(void *data) {
    (void) data;
    HANDLE client = NULL;
    DWORD negotiatedVersion = 0;
    DWORD result = WlanOpenHandle(WLAN_API_MAKE_VERSION(2, 0), NULL, &negotiatedVersion, &client);

    if(result != ERROR_SUCCESS){
        fprintf(stderr, "WlanOpenHandle failed (error %lu). \n", result);
        return;
    }

    WLAN_INTERFACE_INFO_LIST *interfaces = NULL;
    result = WlanEnumInterfaces(client, NULL, &interfaces);

    if(interfaces->dwNumberOfItems == 0){
        puts("No enabled Wi-Fi interfaces found.");
    }else{
        puts("Wi-Fi interfaces:");
        for(DWORD i = 0; i < interfaces->dwNumberOfItems; ++i){
            printf(" %lu. %ls\n", i + 1, interfaces->InterfaceInfo[i].strInterfaceDescription);
        }
    }
    //The Native Wi-Fi API allocates the interface list.
    WlanFreeMemory(interfaces);
    WlanCloseHandle(client, NULL);
}

void selectInterface(void *data) {
    printf("Select interface:\n");
}

void scan(void *data) {
    printf("Scan network:\n");
}

void setScanTime(void *data) {
    printf("Set scan time:\n");
}

void selectNetwork(void *data) {
    printf("Select network:\n");
}

void selectAccessPoint(void *data) {
    printf("Select access point:\n");
}
