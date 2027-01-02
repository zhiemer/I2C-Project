#include "wifi-interface.h"

/**
 * @brief Registers the clientHandle for the session with the native Wi-Fi API.
 *
 * (Singleton-Function)
 *
 * @return HANDLE - Singleton
 */
static HANDLE getClientHandle(void) {
    static HANDLE client = NULL;
    if (client == NULL) {
        DWORD negotiatedVersion = 0;
        DWORD result = WlanOpenHandle(WLAN_API_MAKE_VERSION(2, 0), NULL, &negotiatedVersion, &client);

        if(result != ERROR_SUCCESS){
            printError("WlanOpenHandle", result);
            exit(1);
        }
    }
    return client;
}

/**
 * @brief Lists enabled Wi-Fi interfaces with a number and description.
 *
 * Prints the interfaces to stdout and reports Windows API errors to stderr.
 * @return WLAN_INTERFACE_INFO_LIST* - Pointer to interfaces
 */
WLAN_INTERFACE_INFO_LIST* enumerateInterface() {
    HANDLE client = getClientHandle();

    WLAN_INTERFACE_INFO_LIST *interfaces = NULL;
    DWORD result = WlanEnumInterfaces(client, NULL, &interfaces);
    if(result != ERROR_SUCCESS) {
        printError("WlanEnumInterfaces", result);
        exit(1);
    }
    return interfaces;
}

struct ScanResult scanNetworks(GUID *interfaceGUID) {
    HANDLE client = getClientHandle();

    WLAN_BSS_LIST *bss_list = NULL;
    WLAN_AVAILABLE_NETWORK_LIST *network_list = NULL;

    DWORD result = WlanScan(client, interfaceGUID, NULL, NULL, NULL);

    if(result != ERROR_SUCCESS) {
        printError("WlanScan", result);
        if (result == ERROR_ACCESS_DENIED) {
            fprintf(stderr, "Try enabling Location-Services in Settings:\t(Settings > Privacy & Security > Location)\n"
                            "Turn on:\n\tLocation service\n\tLet apps access your location\n\tLet desktop apps access your location");
        }
        exit(1);
    }
    
    //wait for scan to finish
    Sleep(4000);

    result = WlanGetNetworkBssList(
        client,
        interfaceGUID,
        NULL,
        dot11_BSS_type_any,
        FALSE,
        NULL,
        &bss_list
    );

    if(result != ERROR_SUCCESS){
        printError("WlanGetNetworkBssList", result);
        exit(1);
    }

    result = WlanGetAvailableNetworkList(
       client,
       interfaceGUID,
       WLAN_AVAILABLE_NETWORK_INCLUDE_ALL_ADHOC_PROFILES,
       NULL,
       &network_list);

    if(result != ERROR_SUCCESS){
        printError("WlanGetAvailableNetworkList", result);
        exit(1);
    }

    struct ScanResult scan_result = {bss_list, network_list};
    return scan_result;
}

void connectToAccessPoint(GUID *interfaceGUID, PWLAN_CONNECTION_PARAMETERS pConnectionParameters) {
    HANDLE client = getClientHandle();

    DWORD result = WlanConnect(client, interfaceGUID, pConnectionParameters, NULL);

    if(result != ERROR_SUCCESS) {
        printError("WlanConnect", result);
        if (result == ERROR_ACCESS_DENIED) {
            fprintf(stderr, "User has no execute Access on this Profile.");
        }
        exit(1);
    }
}

void registerListener(DWORD notifSource, WLAN_NOTIFICATION_CALLBACK notifCallback) {
    HANDLE client = getClientHandle();
    DWORD result = WlanRegisterNotification(client, notifSource, TRUE, notifCallback, NULL, NULL, NULL);
    if(result != ERROR_SUCCESS) {
        printError("WlanRegisterNotification", result);
    }
}


void printError(const char *function, DWORD code)
{
    wchar_t msg[512];
    DWORD len = FormatMessageW(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, code, 0, msg, ARRAYSIZE(msg), NULL);

    if (len > 0)
        fwprintf(stderr, L"\n%hs failed (%lu): %ls\n", function, code, msg);
    else
        fprintf(stderr, "\n%s failed (%lu)\n\n", function, code);
}

/**
 * @brief Disconnects the specified Wi-Fi interface
 *        from its current network.
 *
 * @param interfaceGUID GUID of the Wi-Fi interface.
 */
void disconnectNetwork(GUID interfaceGUID){
    HANDLE client = getClientHandle();

    DWORD result = WlanDisconnect(client, &interfaceGUID, NULL);

    if(result != ERROR_SUCCESS){
        printError("WlanDisconnect", result);
        exit(1);
    }
}

WLAN_CONNECTION_ATTRIBUTES* getConnectionInfo(GUID interfaceGUID){
    HANDLE client = getClientHandle();

    DWORD size = 0;
    PVOID data = NULL;

    DWORD result = WlanQueryInterface(client, &interfaceGUID, wlan_intf_opcode_current_connection, NULL, &size, &data, NULL);

    if(result != ERROR_SUCCESS){
        printError("WlanQueryInterface", result);
        return NULL;
    }

    return data;
}


/**
 * @brief Performs cleanup of registered Handlers, etc.
 *
 * This function has to be called in main() with atexit().
 */
void cleanup(void) {
    HANDLE client = getClientHandle();
    WlanCloseHandle(client, NULL);
}
