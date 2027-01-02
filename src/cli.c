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
static void connectAccessPoint(const struct HandlerCTX *);
static void disconnect(const struct HandlerCTX *);
static void status(const struct HandlerCTX *);
//
// Event Listener & HANDLE
static HANDLE done;

static void CALLBACK onConnectEvent(PWLAN_NOTIFICATION_DATA data, PVOID ctx) {
    (void)ctx;

    if (data->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM)
        return;

    switch (data->NotificationCode) {
        case wlan_notification_acm_connection_start:
            printf("Connection Started...\n");
            break;
        case wlan_notification_acm_connection_attempt_fail:
            printf(ORANGE"Connection Attempt Failure, Retry...\n"RESET);
            break;
        case wlan_notification_acm_disconnecting:
            printf("Disconnecting Connection...\n");
            break;
        case wlan_notification_acm_disconnected:
            printf(ORANGE"Connection Disconnected\n"RESET);
            break;
        case wlan_notification_acm_connection_complete:
            PWLAN_CONNECTION_NOTIFICATION_DATA info = data->pData;

            if (info->wlanReasonCode == WLAN_REASON_CODE_SUCCESS) {
                printf(GREEN "Connected successfully to: "BLUE"%.*s\n" RESET,
                (int) info->dot11Ssid.uSSIDLength,
                (char*) info->dot11Ssid.ucSSID);
            } else {
                fprintf(stderr, RED"Connection FAILED: "RESET);
                WCHAR buf[256] = {};
                WlanReasonCodeToString(info->wlanReasonCode, 256, buf, NULL);
                fwprintf(stderr, L"%s\n", buf);
            }
            SetEvent(done);
        default:;
            //printf("Unknown notification code: %lu\n", data->NotificationCode);
    }
}
//



int main (int argc, char *argv[]) {
    const static struct Argument args[] = {
        {"--help", "-h", "Lists available options.", HELP, 0, "", help},
        {"--enum-interfaces", "-ei", "Lists all Wifi-Interfaces and its GUID", FLAG, 0, "", enumInterface},
        {"--scan", "-s", "Scan Network and all its Access-Points", OPTION, 1,"[Interface-GUID]", scan},
        {"--connect", "-c", "Connect to an Access-Point", OPTION, 3, "[Interface-GUID] [BSSID]\n\t\t\t      [Profile Name]\t       ", connectAccessPoint},
        {"--disconnect-network", "-dn", "Disconnect from current network", OPTION, 1, "[Interface-GUID]", disconnect},
        {"--status", "-st", "Show current Wi-Fi status", FLAG, 0,"", status},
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

        if(arg->type == OPTION) {
            const char *optionName = argv[i];
            const int firstValueIndex = i + 1;

            for (int j = 0; j < arg->expectedValueNumber; j++) {
                if (i + 1 >= argc || getArgument(argv[i+1], args, arg_count) >= 0) {
                    fprintf(stderr, RED "Missing value for %s\n" RESET, optionName);
                    return 1;
                }
                i++;
            }
            handler_ctx.data = &argv[firstValueIndex];
            handler_ctx.size = arg->expectedValueNumber;
        }
        arg->handler(&handler_ctx);
        handler_ctx.data = NULL;
        handler_ctx.size = 0;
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
        printf(ORANGE "%s" RESET ",\t " ORANGE "%-20s" GREEN" %-25s" RESET "%s \n", args[i].shortParam, args[i].param,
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
    (void)handler_ctx;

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
    char *str = ((char**) handler_ctx->data)[0];
    GUID interfaceGUID;

    const bool result = parseGUID(str, &interfaceGUID);
    if (!result) {
        fprintf(stderr, "Failed to parse GUID: %s\n", str);
        exit(1);
    }

    puts("Scanning for Wi-Fi networks...");

    struct ScanResult scan_result = scanNetworks(&interfaceGUID);
    WLAN_BSS_LIST *bss_list = scan_result.bss_list;
    WLAN_AVAILABLE_NETWORK_LIST *network_list = scan_result.network_list;

    if(bss_list->dwNumberOfItems == 0 || network_list->dwNumberOfItems == 0) {
        puts("No Wi-Fi networks found.");
    }
    else{
        puts("Available Wi-Fi networks:\n");
        int c1 = 0;
        for(DWORD i=0; i < network_list->dwNumberOfItems; i++) {
            /* Network List */
            WLAN_AVAILABLE_NETWORK  *network = &network_list->Network[i];
            //skip if same SSID with Profile exists
            if (isDuplicateNetwork(network_list, i)) continue;
            //SSID
            printf(GREEN "%d. %.*s\n" RESET,
            ++c1,
            (int) network->dot11Ssid.uSSIDLength,
            (char*) network->dot11Ssid.ucSSID);
            //Profile
            printf("   Saved Configuration (Profile): "BLUE"%ls"RESET"\n", network->strProfileName);
            // Active Security
            if (network->bSecurityEnabled == TRUE) {
                printf("   Security: "GREEN"yes\n"RESET);
            } else {
                printf("   Security: "RED"no\n"RESET);
            }
            //connectable
            if (network->bNetworkConnectable == TRUE) {
                    printf("   Connectable: "GREEN"yes\n"RESET);
            } else {
                printf("   Connectable: "RED"no\n"RESET);
                WCHAR reason[256];
                DWORD response = WlanReasonCodeToString(network->wlanNotConnectableReason, ARRAYSIZE(reason), reason, NULL);
                if (response == ERROR_SUCCESS) {
                    printf("   Reason: %ls\n", reason);
                } else {
                    printf("   Reason: 0x%lx (lookup failed: %lu)\n",
                    network->wlanNotConnectableReason, response);
                }
            }
            //Number of AP
            printf("   Available Access-Points: %lu\n", network->uNumberOfBssids);
            int c2 = 0;
            /* BSS List */
            for (DWORD j = 0; j < bss_list->dwNumberOfItems; j++) {
                WLAN_BSS_ENTRY *entry = &bss_list->wlanBssEntries[j];
                //only AP for current Network
                if (isSameSSID(&entry->dot11Ssid, &network->dot11Ssid)) {
                    //BSSID
                    printf("\t%d. BSSID: "ORANGE"%02X:%02X:%02X:%02X:%02X:%02X\n"RESET,
                        ++c2,
                        entry->dot11Bssid[0], entry->dot11Bssid[1],
                        entry->dot11Bssid[2], entry->dot11Bssid[3],
                        entry->dot11Bssid[4], entry->dot11Bssid[5]);
                    //Signal Strength & Quality
                    printf("\t   Signal: %ld dBm\n", entry->lRssi);
                    printf("\t   Quality: %lu%%\n", entry->uLinkQuality);
                    printf("\t   Frequency: "BLUE"%lu MHz\n"RESET,
                        entry->ulChCenterFrequency / 1000);
                }
            }
        }
    }
    WlanFreeMemory(bss_list);
    WlanFreeMemory(network_list);
}


void connectAccessPoint(const struct HandlerCTX *handler_ctx) {
    char **values = (char**) handler_ctx->data;
    GUID interfaceGUID;
    DOT11_MAC_ADDRESS mac;

    bool result = parseGUID(values[0], &interfaceGUID);
    if (!result) {
        fprintf(stderr, "Failed to parse GUID: %s\n", values[0]);
        exit(1);
    }

    result = parseBSSID(values[1], &mac);
    if (!result) {
        fprintf(stderr, "Failed to parse BSSID: %s\n", values[1]);
        exit(1);
    }

    struct ScanResult scan_result = scanNetworks(&interfaceGUID);
    WLAN_BSS_LIST *bss_list = scan_result.bss_list;
    WLAN_AVAILABLE_NETWORK_LIST *network_list = scan_result.network_list;


    if(bss_list->dwNumberOfItems == 0){
        fprintf(stderr, "No Access-Points found. Something went wrong.\n");
    } else {
        for(DWORD i=0; i < bss_list->dwNumberOfItems; i++) {
            WLAN_BSS_ENTRY *entry = &bss_list->wlanBssEntries[i];
            if (memcmp(entry->dot11Bssid, mac, sizeof(DOT11_MAC_ADDRESS)) == 0) {
                // Convert profile to LPCWSTR
                WCHAR profile[WLAN_MAX_NAME_LENGTH];
                if (MultiByteToWideChar(CP_ACP, 0, values[2], -1, profile, WLAN_MAX_NAME_LENGTH) == 0) {
                    DWORD err = GetLastError();
                    fprintf(stderr, "Conversion failed: %lu\n", err);
                }

                DOT11_BSSID_LIST bssid_list = {
                    NDIS_OBJECT_TYPE_DEFAULT,
                    DOT11_BSSID_LIST_REVISION_1,
                    sizeof(DOT11_BSSID_LIST),
                    1,
                    1,
                };
                memcpy(bssid_list.BSSIDs, mac, sizeof(DOT11_MAC_ADDRESS));

                WLAN_CONNECTION_PARAMETERS param = {
                    0,
                    profile,
                    &entry->dot11Ssid,
                    &bssid_list,
                    entry->dot11BssType,
                    0,
                };
                done = CreateEventW(NULL, TRUE, FALSE, NULL);
                registerListener(WLAN_NOTIFICATION_SOURCE_ACM, onConnectEvent);

                connectToAccessPoint(&interfaceGUID, &param);
                WaitForSingleObject(done, 30000);

                WlanFreeMemory(bss_list);
                WlanFreeMemory(network_list);
                return;
            }
        }
        fprintf(stderr, "No Access-Points found with this BSSID: %s\n", values[1]);
    }
    WlanFreeMemory(bss_list);
    WlanFreeMemory(network_list);
}

void disconnect(const struct HandlerCTX *handler_ctx){
    char *str = ((char**) handler_ctx->data)[0];
    GUID interfaceGUID;

    const bool result = parseGUID(str, &interfaceGUID);
    if (!result) {
        fprintf(stderr, "Failed to parse GUID: %s\n", str);
        exit(1);
    }

    puts("Disconnecting from Wif-Fi network...");

    disconnectNetwork(interfaceGUID);

    puts(GREEN "Disconnect request successful." RESET);
}

void status(const struct HandlerCTX *handler_ctx) {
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
        WlanFreeMemory(interfaces);
    }
}
