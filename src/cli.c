#include "cli.h"

#include "helper.h"
#include "wifi-interface.h"

#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define BLUE "\x1b[34m"
#define ORANGE "\x1b[38;2;255;165;0m"
#define RESET "\x1b[0m"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// Argument-Function declaration
static void help(const struct HandlerCTX *);
static void enumInterface(const struct HandlerCTX *);
static void scan(const struct HandlerCTX *);
static void selectNetwork(const struct HandlerCTX *);
static void disconnect(const struct HandlerCTX *);
static void status(const struct HandlerCTX *);
//

int main (int argc, char *argv[]) {
    const static struct Argument args[] = {
        {"--help", "-h", "Lists available options.", HELP, "", help},
        {"--enum-interfaces", "-ei", "Lists all Wifi-Interfaces and its GUID", FLAG, "", enumInterface},
        {"--scan", "-s", "Scan Network and all its Access-Points", OPTION,"[Interface-GUID]", scan},
        {"--select-network", "-sn", "Select Network", OPTION, "[Network-GUID]", selectNetwork},
        {"--disconnect-network", "-dn", "Disconnect from current network", OPTION, "[Interface-GUID]", disconnect},
        {"--status", "-st", "Show current Wi-Fi status", FLAG, "", status},
    };

    atexit(cleanup);
    return argHandler(argc, argv, args, ARRAY_SIZE(args));
}


/**
 * @brief Handles arguments and calls the defined handler-functions for the arguments.
 *
 * @param argc      amount of arguments on program call
 * @param argv      array of arguments on program call
 * @param args      array of predefined Argument structure to handle
 * @param arg_count  size of predefined Argument structure array
 * @return Error-Code 0 on success.
 */
int argHandler(int argc, char *argv[], struct Argument const *args, size_t arg_count) {
    struct HandlerCTX handler_ctx = {
        NULL,
        0
    };

    // starting by second index (first is the binary)
    for (int i = 1; i < argc; i++) {
        const int args_i = getArgument(argv[i], args, arg_count);

        if (args_i == -1) {
            fprintf(stderr, RED "Invalid argument: %s\nUse -h to show available commands\n" RESET, argv[i]);
            return 1;
        }

        const struct Argument *arg = &args[args_i];

        if (arg->type == HELP) {
            handler_ctx.data = args;
            handler_ctx.size = arg_count;
        }

        if(arg->type == OPTION){
            // maybe Multiple Values
            if(i + 1 >= argc || getArgument(argv[i+1], args, arg_count) >= 0){
                fprintf(stderr, RED "Missing value for %s\n" RESET, argv[i]);
                return 1;
            }
            handler_ctx.data = argv[++i];
        }
        arg->handler(&handler_ctx);
    }
    return 0;
}

/**
 * @brief Finds argument in predefined array of Argument structure.
 *
 * @param arg           the argument
 * @param args          the Argument structure array
 * @param arg_count      size of the array
 * @return Index of the argument inside Argument structure array. If not found -1.
 */
int getArgument(const char *arg, const struct Argument *args, size_t arg_count) {
    for (int i = 0; i < arg_count; i++) {
        if (strcmp(args[i].param, arg) == 0 || strcmp(args[i].shortParam, arg) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * @brief Displays a brief summary of the commands usage
 *
 * @param handler_ctx the Argument structure array
 */
void help(const struct HandlerCTX *handler_ctx) {
    printf( "Usage: " BLUE "wifi-manager.exe " ORANGE "[OPTION]" RESET "... " GREEN "[VALUE]\n" RESET
        "CLI-Tool to manage Wifi-Connections. Select / enumerate Interfaces, Networks or Access-Points.\n\n"
        "Arguments:\n");

    const struct Argument *args = (struct Argument *) handler_ctx->data;
    for (size_t i = 0; i < handler_ctx->size; i++) {
        printf(ORANGE "%s" RESET ",\t " ORANGE "%-20s" GREEN" %-20s" RESET "%s \n", args[i].shortParam, args[i].param,
        args[i].optionDescription,
        args[i].description);
    }
}

/**
 * @brief Calls enumerateInterface() of wifi-interface.
 *
 * @param handler_ctx Unused. Required by the CLI handler signature.
 */
 void enumInterface(const struct HandlerCTX *handler_ctx) {
     WLAN_INTERFACE_INFO_LIST *interfaces = enumerateInterface();
    if(interfaces->dwNumberOfItems == 0){
        puts("No enabled Wi-Fi interfaces found.");
    }else{
        puts("Wi-Fi interfaces:");
        for(DWORD i = 0; i < interfaces->dwNumberOfItems; ++i){
            printf(" %lu. %ls\t", i + 1, interfaces->InterfaceInfo[i].strInterfaceDescription);
            printGUID(interfaces->InterfaceInfo[i].InterfaceGuid);
        }
    }
    //The Native Wi-Fi API allocates the interface list.
    WlanFreeMemory(interfaces);
}

void scan(const struct HandlerCTX *handler_ctx) {
    GUID interfaceGUID = parseGUID((char*) handler_ctx->data);
    
    puts("Scanning for Wi-Fi networks...");
    
    WLAN_BSS_LIST *networks = scanNetworks(interfaceGUID);

    if(networks->dwNumberOfItems == 0){
        puts("No Wi-Fi networks found.");
    }
    else{
        puts("Available Wi-Fi networks:\n");

        for(DWORD i=0; i < networks->dwNumberOfItems; i++){
            WLAN_BSS_ENTRY *entry = &networks->wlanBssEntries[i];

            printf(GREEN "%lu. %.*s\n" RESET,
                i + 1,
                (int) entry->dot11Ssid.uSSIDLength,
                (char*) entry->dot11Ssid.ucSSID);

            printf("   BSSID: %02X:%02X:%02X:%02X:%02X:%02X\n",
                entry->dot11Bssid[0], entry->dot11Bssid[1],
                entry->dot11Bssid[2], entry->dot11Bssid[3],
                entry->dot11Bssid[4], entry->dot11Bssid[5]);

            printf("   Signal: %ld dBm\n", entry->lRssi);
            printf("   Quality: %lu%%\n", entry->uLinkQuality);
            printf("   Frequency: %lu MHz\n\n",
                entry->ulChCenterFrequency / 1000);
        }
    }

    WlanFreeMemory(networks);
}


void selectNetwork(const struct HandlerCTX *handler_ctx) {
    printf("Select network:\n");
}

void disconnect(const struct HandlerCTX *handler_ctx){
    GUID interfaceGUID = parseGUID((char*) handler_ctx->data);

    puts("Disconnecting from Wif-Fi network...");

    disconnectNetwork(interfaceGUID);

    puts(GREEN "Disconnect request successful." RESET);
}

void status(const struct HandlerCTX *handler_ctx){
    (void)handler_ctx;

    WLAN_INTERFACE_INFO_LIST *interfaces = enumerateInterface();

    if(interfaces->dwNumberOfItems == 0){
        puts("No Wi-Fi interfaces found.");
    }

    for (DWORD i = 0; i < interfaces->dwNumberOfItems; ++i){
        WLAN_INTERFACE_INFO *adapter = &interfaces->InterfaceInfo[i];

        printf("\nAdapter: %ls\n", adapter->strInterfaceDescription);

        if(adapter->isState != wlan_interface_state_connected){
            if(adapter->isState == wlan_interface_state_disconnected){
                puts(RED "Status: Disconnected" RESET);
            }else{
                puts(ORANGE "Status: Not connected" RESET);
            }

            continue;
        }

        WLAN_CONNECTION_ATTRIBUTES *info = getConnectionInfo(adapter->InterfaceGuid);

        if(info == NULL){
            puts("Connection details unavailable");
            continue;
        }

        WLAN_ASSOCIATION_ATTRIBUTES *ap = &info->wlanAssociationAttributes;

        //Connection status
        puts(GREEN "Status: Connected" RESET);

         // SSID
        printf("SSID: %.*s\n",
            (int)ap->dot11Ssid.uSSIDLength,
            (const char*)ap->dot11Ssid.ucSSID);

        // BSSID
        printf("BSSID: %02X:%02X:%02X:%02X:%02X:%02X\n",
            ap->dot11Bssid[0],
            ap->dot11Bssid[1],
            ap->dot11Bssid[2],
            ap->dot11Bssid[3],
            ap->dot11Bssid[4],
            ap->dot11Bssid[5]);

        // Signal quality
        printf("Quality: %lu%%\n", ap->wlanSignalQuality);

        WlanFreeMemory(info);
    }
}
